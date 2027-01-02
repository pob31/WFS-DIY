#pragma once

#include <JuceHeader.h>
#include "../../spatcore/binaural/HeadOrientationSource.h"
#include "../../spatcore/binaural/HeadFrame.h"
#include "../../spatcore/binaural/HeadAttitudePipeline.h"
#include "../../spatcore/binaural/plugin/HeadTrackPluginApi.h"
#include "../../spatcore/gpu/PlatformDynLib.h"
#include "../WFSLogger.h"
#include "../AppSettings.h"
#include <atomic>
#include <cstring>
#include <utility>

/**
 * CameraHeadTrackerSource
 *
 * Webcam head tracking through the wfs_headtrack plugin DLL — the same
 * split as the GPU vendor plugins: OpenCV, the face detector and the pose
 * solve live in the plugin (built out of tree, tools/headtrack/), the app
 * dlopens it through the versioned C ABI and never links any of it. If the
 * plugin or a camera is absent, the reason is logged, the renderer stays on
 * manual orientation, and the camera is tried again every few seconds.
 *
 * The plugin reports RAW attitude from its inference thread. That thread is
 * the ONE producer this source publishes from (RtSnapshot contract), and the
 * publish path owns the two refinements the plugin deliberately doesn't:
 *
 *  - Zero calibration: setZero() (message thread) flags a request; the next
 *    pose stores R_zeroInv and every report is PRE-multiplied by it (matrix
 *    composition via spatcore::binaural::headframe — never per-angle
 *    subtraction, rotations don't commute). Pre-multiplying is the right side
 *    for a camera: what the calibration cancels is the CAMERA's placement
 *    relative to the stage, which is a world-side rotation. A head-mounted
 *    sensor's mounting offset is body-side and tares on the other side —
 *    see HeadAttitudePipeline.h, which is why the tare is NOT shared.
 *  - Yaw unwrap and 1-Euro filtering, via the shared
 *    spatcore::binaural::HeadAttitudePipeline (radian-scaled: minCutoff
 *    1.5 Hz, beta 3.0), so landmark jitter dies at rest while fast head turns
 *    pass essentially unfiltered.
 *
 * Staleness: getOrientation() reports valid=false when no pose arrived for
 * 300 ms (camera unplugged, plugin died, face lost with the plugin also gone)
 * — the render worker then slews back to the manual parameters. "Face briefly
 * lost" keeps arriving as faceDetected=0 packets and is handled the same way,
 * but distinguishes a live tracker from a dead one in the logs.
 */
class CameraHeadTrackerSource : public spatcore::binaural::SnapshotHeadOrientationSource,
                                private juce::Thread
{
public:
    CameraHeadTrackerSource() : juce::Thread ("WFS-DIY webcam") {}

    ~CameraHeadTrackerSource() override
    {
        wanted.store (false);
        // A driver that hangs holds this thread in the plugin. JUCE kills a
        // thread that overruns its time, and it may hold a lock then: so it has
        // longer than any of OpenCV's own waits.
        stopThread (15000);
        // The library handle is deliberately never closed (vtable-free C ABI,
        // but the plugin owns running threads' code) — same policy as the GPU
        // plugin loader.
    }

    juce::String getSourceId() const override      { return "camera:0"; }
    juce::String getDisplayName() const override   { return "Webcam"; }

    bool isConnected() const override
    {
        return isLive() && sinceLastPose() < kStaleMs;
    }

    spatcore::binaural::HeadOrientation getOrientation() const noexcept override
    {
        // The last pose stays in the snapshot, which only the tracker's own
        // thread writes to, after the camera is switched off or has gone
        if (! isLive() || sinceLastPose() > kStaleMs)
            return {};
        return SnapshotHeadOrientationSource::getOrientation();
    }

    /** With no face in the picture there is nothing to call zero: the request is
        kept for a moment, for a detection that failed, and not until a face
        comes back at whatever pose. As the USB tracker does. */
    void setZero() override
    {
        zeroRequestedMs.store (juce::jmax (juce::uint32 (1), juce::Time::getMillisecondCounter()), std::memory_order_release);
    }

    /** The camera is an EXCLUSIVE device: it is held only while selected, so
        deselecting hands it straight back to any other application.

        Both return at once. Opening a camera can take ten seconds, one that
        sends no picture among them, and closing it as long: a thread of its own
        does it, tries again for as long as the camera is selected, and opens it
        anew when its pictures stop (a cable pulled out). Until it works there is
        no valid orientation, and the manual one is used. */
    bool activate() override
    {
        if (! wanted.exchange (true))
            zeroForgotten.store (true);
        if (! isThreadRunning())
            startThread();
        notify();
        return true;
    }

    void deactivate() override
    {
        wanted.store (false);
        notify();
    }

private:
    bool isLive() const noexcept { return wanted.load (std::memory_order_acquire) && opened.load (std::memory_order_acquire); }

    //==========================================================================
    // The camera's thread: everything that can wait for a driver

    void run() override
    {
        int pauseMs = kFirstPauseMs;
        while (! threadShouldExit())
        {
            if (! wanted.load())
            {
                pauseMs = kFirstPauseMs;
                lastReason.clear();
                wait (-1);
                continue;
            }

            if (! open())
            {
                // Counted from here: the try itself may have taken longer
                wait (pauseMs);
                pauseMs = juce::jmin (pauseMs * 2, kLongestPauseMs);
                continue;
            }

            const auto openedMs = juce::Time::getMillisecondCounter();
            while (wanted.load() && ! threadShouldExit() && sinceLastPose() < kGoneMs)
                wait (200);

            const bool gone = wanted.load() && ! threadShouldExit();
            opened.store (false, std::memory_order_release);
            close();
            if (gone)
            {
                // By its number in the list: with another camera there, that one
                // can have it until the first is plugged in again
                WFSLogger::getInstance().logWarning ("Head tracker: the webcam sends no pictures any more, opening camera "
                                                     + juce::String (AppSettings::getHeadtrackCameraIndex()) + " again");
                // One that stops each time just after it has started is not
                // switched on and off without a pause
                if (juce::Time::getMillisecondCounter() - openedMs > 20000)
                    pauseMs = kFirstPauseMs;
                wait (pauseMs);
                pauseMs = juce::jmin (pauseMs * 2, kLongestPauseMs);
            }
        }
    }

    /** Loads the plugin (first time), opens the camera and starts the pose
        stream. False with the reason logged, once for as long as it stays the same. */
    bool open()
    {
        if (! loadPlugin())
            return false;

        WfsHeadtrackConfig config {};
        config.structSize = sizeof (config);
        config.cameraIndex = AppSettings::getHeadtrackCameraIndex();

        handle = api.create (&config);
        if (handle == nullptr)
            return refuse ("create failed - " + juce::String::fromUTF8 (api.lastError (nullptr)));

        // No callback runs now: what belongs to the tracker's thread can be set here
        pipeline.reset();
        face = 0;
        zeroRequestedMs.store (0, std::memory_order_release);
        publishOrientation ({});
        lastPoseMs.store (juce::Time::getMillisecondCounter(), std::memory_order_release);

        if (api.start (handle, &poseTrampoline, this) == 0)
        {
            const auto why = juce::String::fromUTF8 (api.lastError (handle));
            api.destroy (handle);
            handle = nullptr;
            return refuse ("could not start webcam tracking - " + why
                           + " (camera index " + juce::String (config.cameraIndex)
                           + "; change it with the 'headtrackCameraIndex' entry in WFS-DIY.settings)");
        }

        lastPoseMs.store (juce::Time::getMillisecondCounter(), std::memory_order_release);
        opened.store (true, std::memory_order_release);
        lastReason.clear();
        WFSLogger::getInstance().logInfo ("Head tracker: webcam tracking started ("
                                          + juce::String (api.name()) + ", camera index "
                                          + juce::String (config.cameraIndex) + ")");
        return true;
    }

    /** After this no callback is in flight (the plugin joins its worker). */
    void close()
    {
        api.stop (handle);
        api.destroy (handle);
        handle = nullptr;
    }

    bool refuse (const juce::String& reason)
    {
        if (reason != lastReason)
            WFSLogger::getInstance().logWarning ("Head tracker: " + reason);
        lastReason = reason;
        return false;
    }

    juce::uint32 sinceLastPose() const noexcept
    {
        // In this order: a pose that comes between the two would be from the future
        const auto last = lastPoseMs.load (std::memory_order_acquire);
        return juce::Time::getMillisecondCounter() - last;
    }

    //==========================================================================
    // Plugin loading (once per process; PlatformDynLib policy: exe dir first,
    // then the loader's default search path; handles never closed)

    struct Api
    {
        int32_t     (*abiVersion) (void) = nullptr;
        const char* (*name) (void) = nullptr;
        void*       (*create) (const WfsHeadtrackConfig*) = nullptr;
        int32_t     (*start) (void*, WfsHeadtrackPoseCb, void*) = nullptr;
        void        (*stop) (void*) = nullptr;
        void        (*destroy) (void*) = nullptr;
        const char* (*lastError) (void*) = nullptr;

        bool complete() const
        {
            return abiVersion && name && create && start && stop && destroy && lastError;
        }
    };

    bool loadPlugin()
    {
        if (api.complete())
            return true;

        namespace dyn = spatcore::gpu::wfsdyn;
        const std::string so = dyn::pluginName ("headtrack");

        // The reason of the first try is the one that counts: the second, by the
        // name alone, only says that it is in none of the system's folders
        dyn::LibHandle lib = nullptr;
        juce::String why;
        bool isThere = false;
        if (const std::string beside = dyn::exeDir(); ! beside.empty())
        {
            const auto path = beside + "/" + so;
            lib = dyn::openLib (path.c_str());
            if (lib == nullptr)
            {
                why = juce::String::fromUTF8 (dyn::openError().c_str());
                isThere = juce::File (juce::String::fromUTF8 (path.c_str())).existsAsFile();
            }
        }
        if (lib == nullptr)
            lib = dyn::openLib (so.c_str());

        if (lib == nullptr)
            return refuse (juce::String (so)
                           + (isThere ? " is next to the application and could not be loaded: " + why
                                          + " - a library that it needs, OpenCV's for one, may be missing"
                                      : juce::String (" not found next to the application - webcam tracking unavailable"
                                                      " (build it with tools/headtrack/build-headtrack-plugin)")));

        Api fresh;
        fresh.abiVersion = (int32_t (*)(void))                           dyn::sym (lib, "wfs_headtrack_abi_version");
        fresh.name       = (const char* (*)(void))                       dyn::sym (lib, "wfs_headtrack_name");
        fresh.create     = (void* (*)(const WfsHeadtrackConfig*))        dyn::sym (lib, "wfs_headtrack_create");
        fresh.start      = (int32_t (*)(void*, WfsHeadtrackPoseCb, void*)) dyn::sym (lib, "wfs_headtrack_start");
        fresh.stop       = (void (*)(void*))                             dyn::sym (lib, "wfs_headtrack_stop");
        fresh.destroy    = (void (*)(void*))                             dyn::sym (lib, "wfs_headtrack_destroy");
        fresh.lastError  = (const char* (*)(void*))                      dyn::sym (lib, "wfs_headtrack_last_error");

        if (! fresh.complete())
            return refuse (juce::String (so) + " is missing exports - rebuild the plugin");

        if (const auto abi = fresh.abiVersion(); abi != WFS_HEADTRACK_ABI)
            return refuse (juce::String (so) + " ABI " + juce::String (abi) + " != expected "
                           + juce::String (WFS_HEADTRACK_ABI) + " - rebuild the plugin against this app version");

        api = fresh;
        return true;
    }

    //==========================================================================
    // Pose path (plugin inference thread — the one producer)

    static void poseTrampoline (const WfsHeadtrackPose* pose, void* user)
    {
        static_cast<CameraHeadTrackerSource*> (user)->handlePose (*pose);
    }

    void handlePose (const WfsHeadtrackPose& pose)
    {
        lastPoseMs.store (juce::Time::getMillisecondCounter(), std::memory_order_release);

        if (pose.structSize < sizeof (WfsHeadtrackPose) || pose.faceDetected == 0)
        {
            publishOrientation ({});   // alive but nothing tracked → manual fallback, slewed
            return;
        }

        // The ABI hands over RAW attitude, so this is untrusted input: a
        // degenerate face box makes the estimator divide by a vanishing eye
        // distance and emit inf/NaN. Reject it HERE, before the zero capture
        // and the smoothing filters — publishOrientation would keep it off the
        // render thread either way, but by then rZeroInv and the 1-Euro state
        // would be latched non-finite and tracking would never come back
        // (the filters carry prevFiltered forward forever).
        if (! (std::isfinite (pose.yawRad) && std::isfinite (pose.pitchRad)
               && std::isfinite (pose.rollRad)))
        {
            publishOrientation ({});
            return;
        }

        // Another person's head: from there at once, not gliding from the last one's
        static_assert (sizeof (WfsHeadtrackPose) == 40, "as before faceNumber: an older plugin's poses are still taken");
        if (std::exchange (face, pose.faceNumber) != pose.faceNumber)
            pipeline.reset();

        namespace hf = spatcore::binaural::headframe;

        float rRaw[9];
        hf::yawPitchRollToMatrix (pose.yawRad, pose.pitchRad, pose.rollRad, rRaw);

        // Selected anew. A camera that was only unplugged is where it was: its zero stays.
        if (zeroForgotten.exchange (false, std::memory_order_acq_rel))
            hasZero = false;

        if (const auto requested = zeroRequestedMs.exchange (0, std::memory_order_acq_rel);
            requested != 0 && juce::Time::getMillisecondCounter() - requested < kZeroRequestWindowMs)
        {
            hf::transpose (rRaw, rZeroInv);
            hasZero = true;
            pipeline.reset();
        }

        float corrected[9];
        if (hasZero)
            hf::multiply (rZeroInv, rRaw, corrected);
        else
            std::memcpy (corrected, rRaw, sizeof (corrected));

        float yaw, pitch, roll;
        hf::matrixToYawPitchRoll (corrected, yaw, pitch, roll);

        publishOrientation (pipeline.process (yaw, pitch, roll,
                                              juce::Time::getMillisecondCounterHiRes() * 0.001));
    }

    //==========================================================================

    // 1-Euro tuning, radian-scaled (beta multiplies rad/s — head turns reach
    // a few rad/s, so 3.0 fully opens the cutoff during real motion while
    // 1.5 Hz at rest kills sub-degree landmark jitter). The ~106 ms of at-rest
    // group delay this buys is invisible next to the webcam's own pipeline;
    // a hardware IMU tunes far higher (see UsbHeadTrackerSource).
    static constexpr float kMinCutoffHz   = 1.5f;
    static constexpr float kBeta          = 3.0f;
    static constexpr float kDerivCutoffHz = 1.0f;
    static constexpr uint32_t kStaleMs    = 300;
    static constexpr uint32_t kGoneMs     = 3000;   // without a pose, with a face or without: after the plugin's own 2 s
    static constexpr uint32_t kZeroRequestWindowMs = 2000;
    static constexpr int kFirstPauseMs = 500, kLongestPauseMs = 5000;

    // The camera's thread
    Api api;
    void* handle = nullptr;
    juce::String lastReason;

    std::atomic<bool> wanted { false };             // selected
    std::atomic<bool> opened { false };             // and its poses come
    std::atomic<bool> zeroForgotten { false };
    std::atomic<juce::uint32> zeroRequestedMs { 0 };
    std::atomic<juce::uint32> lastPoseMs { 0 };

    // The tracker's thread only (the plugin guarantees one callback thread
    // per start/stop pair, and start/stop bracket its lifetime).
    float rZeroInv[9] = {};
    bool hasZero = false;
    uint32_t face = 0;
    spatcore::binaural::HeadAttitudePipeline pipeline {
        spatcore::binaural::HeadAttitudeTuning { kMinCutoffHz, kBeta, kDerivCutoffHz } };
};
