/*
    wfs_headtrack — webcam head-tracking plugin for WFS-DIY.

    Implements the C ABI in spatcore/binaural/plugin/HeadTrackPluginApi.h: the
    app dlopens this library, and OpenCV (camera capture, the YuNet detector,
    the PnP solve) stays entirely on this side of the boundary.

    Threading: start() spawns ONE inference thread that owns the FaceTracker
    and invokes the app's callback — the ABI promises a single producer for the
    lifetime of a start()/stop() pair, which is what lets the app publish into
    its lock-free snapshot without synchronisation. Capture runs its own reader
    thread inside Capture (latest-frame mailbox, see Capture.h).

    Everything crossing the ABI is POD; the handle is opaque and only ever
    freed by wfs_headtrack_destroy.
*/

#include "../../../spatcore/binaural/plugin/HeadTrackPluginApi.h"
#include "Capture.h"
#include "FaceTracker.h"

#include <atomic>
#include <chrono>
#include <cstring>
#include <fstream>
#include <iterator>
#include <new>
#include <string>
#include <thread>
#include <vector>

#if defined(_WIN32)
  #include <windows.h>
#else
  #include <dlfcn.h>
#endif

namespace
{

/** Resolve the model next to this shared library, so the plugin stays
    relocatable and needs no configuration. In a macOS app the model is in
    Contents/Resources: codesign takes every file in Contents/MacOS for code
    and refuses to sign the app with a data file there. */
#if defined(_WIN32)
/** The model's bytes. Its folder may have a name outside the system's code page,
    and OpenCV takes a path as a narrow string: so the file is read here. */
std::vector<uchar> modelBesideThisLibrary()
{
    std::wstring path = L"face_detection_yunet_2023mar.onnx";       // last resort: current working directory
    HMODULE self = nullptr;
    if (GetModuleHandleExW (GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS
                                | GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT,
                            reinterpret_cast<LPCWSTR> (&modelBesideThisLibrary), &self))
    {
        std::wstring own (32768, L'\0');
        own.resize (GetModuleFileNameW (self, own.data(), (DWORD) own.size()));
        if (const auto slash = own.find_last_of (L"\\/"); slash != std::wstring::npos)
            path = own.substr (0, slash + 1) + path;
    }

    std::ifstream file (path.c_str(), std::ios::binary);
    return { std::istreambuf_iterator<char> (file), std::istreambuf_iterator<char>() };
}
#else
std::string modelPathBesideThisLibrary()
{
    const char* kModelName = "face_detection_yunet_2023mar.onnx";

    Dl_info info {};
    if (dladdr (reinterpret_cast<void*> (&modelPathBesideThisLibrary), &info) != 0
        && info.dli_fname != nullptr)
    {
        std::string dir (info.dli_fname);
        const auto slash = dir.find_last_of ('/');
        if (slash != std::string::npos)
        {
            dir.resize (slash + 1);
  #if defined(__APPLE__)
            const std::string inResources = dir + "../Resources/" + kModelName;
            if (std::ifstream (inResources).good())
                return inResources;
  #endif
            return dir + kModelName;
        }
    }

    return kModelName;   // last resort: current working directory
}
#endif

struct Instance
{
    wfs::headtrack::Capture capture;
    wfs::headtrack::FaceTracker tracker;

    std::thread worker;
    std::atomic<bool> running { false };

    WfsHeadtrackPoseCb callback = nullptr;
    void* userData = nullptr;

    int cameraIndex = 0, width = 640, height = 480, fps = 60;
    std::string lastError;

    /** Ends when the camera does, or when something fails: no pose comes any
        more, not even one without a face, and the app starts it again. */
    void inferenceLoop()
    {
        try { followFaces(); }
        catch (...) {}      // one that left the thread would end the app
    }

    void followFaces()
    {
        cv::Mat frame;
        uint64_t seen = 0;
        const auto epoch = std::chrono::steady_clock::now();

        while (running.load (std::memory_order_acquire))
        {
            if (! capture.waitForFrame (frame, seen))
                break;

            const auto now = [epoch] { return std::chrono::duration<double> (std::chrono::steady_clock::now() - epoch).count(); };
            const auto pose = tracker.process (frame, now());

            WfsHeadtrackPose out {};
            out.structSize = static_cast<uint32_t> (sizeof (WfsHeadtrackPose));
            out.timestampMs = now() * 1000.0;
            out.yawRad = pose.yawRad;
            out.pitchRad = pose.pitchRad;
            out.rollRad = pose.rollRad;
            out.confidence = pose.confidence;
            out.faceDetected = pose.valid ? 1 : 0;
            out.faceNumber = pose.faceNumber;

            // Deliver every frame, face or not: the "no face" packets are what
            // tell the app the tracker is alive but has nothing to report,
            // which is different from the tracker having died.
            if (auto cb = callback)
                cb (&out, userData);
        }
    }
};

std::string globalError = "";

} // namespace

//==============================================================================

int32_t wfs_headtrack_abi_version (void)
{
    return WFS_HEADTRACK_ABI;
}

const char* wfs_headtrack_name (void)
{
    return "Webcam (YuNet)";
}

void* wfs_headtrack_create (const WfsHeadtrackConfig* config)
{
    auto* instance = new (std::nothrow) Instance();
    if (instance == nullptr)
    {
        globalError = "Out of memory creating head tracker";
        return nullptr;
    }

    if (config != nullptr && config->structSize >= sizeof (WfsHeadtrackConfig))
    {
        instance->cameraIndex = config->cameraIndex;
        if (config->width  > 0) instance->width  = config->width;
        if (config->height > 0) instance->height = config->height;
        if (config->fps    > 0) instance->fps    = config->fps;
    }

    return instance;
}

int32_t wfs_headtrack_start (void* handle, WfsHeadtrackPoseCb cb, void* userData)
{
    auto* instance = static_cast<Instance*> (handle);
    if (instance == nullptr || cb == nullptr)
    {
        globalError = "wfs_headtrack_start called with a null handle or callback";
        return 0;
    }

    if (instance->running.load (std::memory_order_acquire))
        return 1;   // idempotent

#if defined(_WIN32)
    const std::string modelPath;
    const auto model = modelBesideThisLibrary();
    if (model.empty())
    {
        instance->lastError = "The face detector's model is not beside the plugin";
        return 0;
    }
#else
    const auto modelPath = modelPathBesideThisLibrary();
    const std::vector<uchar> model;
#endif
    if (! instance->tracker.load (modelPath, model, instance->width, instance->height))
    {
        instance->lastError = instance->tracker.getLastError();
        return 0;
    }

    if (! instance->capture.start (instance->cameraIndex, instance->width,
                                   instance->height, instance->fps))
    {
        instance->lastError = instance->capture.getLastError();
        return 0;
    }

    instance->callback = cb;
    instance->userData = userData;
    instance->running.store (true, std::memory_order_release);
    instance->worker = std::thread ([instance] { instance->inferenceLoop(); });
    return 1;
}

void wfs_headtrack_stop (void* handle)
{
    auto* instance = static_cast<Instance*> (handle);
    if (instance == nullptr)
        return;

    instance->running.store (false, std::memory_order_release);
    instance->capture.stop();          // unblocks waitForFrame
    if (instance->worker.joinable())
        instance->worker.join();       // no callback can be in flight after this

    instance->callback = nullptr;
    instance->userData = nullptr;
}

void wfs_headtrack_destroy (void* handle)
{
    auto* instance = static_cast<Instance*> (handle);
    if (instance == nullptr)
        return;

    wfs_headtrack_stop (handle);
    delete instance;
}

const char* wfs_headtrack_last_error (void* handle)
{
    if (auto* instance = static_cast<Instance*> (handle))
        return instance->lastError.c_str();
    return globalError.c_str();
}
