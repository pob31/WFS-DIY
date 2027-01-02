/*
    Tests of the tracker's parts that need no camera and no face: the angles of a
    made-up head, whose face is followed, and a made-up camera that goes away.

    Exit code 0: all passed.
*/

#include "src/Capture.h"
#include "src/FaceTracker.h"

#include <chrono>
#include <cstdio>

namespace
{
    using wfs::headtrack::FaceTracker;

    int failures = 0;

    void check (bool ok, const char* what)
    {
        failures += ok ? 0 : 1;
        std::printf ("%s %s\n", ok ? "PASS" : "FAIL", what);
    }

    //==========================================================================
    /** Degrees read for a head turned by `yaw` and nodded by `pitch`: eyes 64 mm
        apart, a nose as long and as low as the tracker takes it for, 600 mm
        from the camera. */
    FaceTracker::Pose read (double yawDeg, double pitchDeg)
    {
        constexpr double rad = 3.14159265358979 / 180.0, eyes = 64.0, away = 600.0, focal = 600.0;
        const double y = yawDeg * rad, p = pitchDeg * rad;
        const auto seen = [&] (double x, double down, double out)
        {
            // Nodded about the axis of the ears, then turned about the neck's
            const double down2 = down * std::cos (p) - out * std::sin (p), out2 = down * std::sin (p) + out * std::cos (p);
            const double x3 = x * std::cos (y) - out2 * std::sin (y), out3 = x * std::sin (y) + out2 * std::cos (y);
            const double scale = focal / (away - out3);
            return cv::Point2f ((float) (320.0 + x3 * scale), (float) (240.0 + down2 * scale));
        };
        FaceTracker::Pose pose;
        pose.valid = FaceTracker::anglesFromLandmarks (seen (-eyes / 2, 0, 0), seen (eyes / 2, 0, 0),
                                                       seen (0, 0.55 * eyes, 0.45 * eyes), pose);
        pose.yawRad = (float) (pose.yawRad / rad);
        pose.pitchRad = (float) (pose.pitchRad / rad);
        pose.rollRad = (float) (pose.rollRad / rad);
        return pose;
    }

    void angles()
    {
        bool turns = true, level = true, nods = true;
        for (const double yaw : { -45.0, -30.0, -10.0, 0.0, 10.0, 20.0, 30.0, 40.0, 45.0, 60.0 })
        {
            const auto pose = read (yaw, 0.0);
            std::printf ("     turned %+5.0f: yaw %+6.1f  pitch %+6.1f  roll %+5.1f\n", yaw, pose.yawRad, pose.pitchRad, pose.rollRad);
            turns = turns && pose.valid && std::abs (pose.yawRad - yaw) < 3.0;
            level = level && std::abs (pose.pitchRad) < 5.0 && std::abs (pose.rollRad) < 2.0;
        }
        check (turns, "a turn reads as it is, to 3 degrees");
        check (level, "and does not read as a nod");
        for (const double pitch : { -20.0, -10.0, 10.0, 20.0 })
        {
            const auto pose = read (0.0, pitch);
            std::printf ("     nodded %+5.0f: yaw %+6.1f  pitch %+6.1f\n", pitch, pose.yawRad, pose.pitchRad);
            nods = nods && pose.valid && std::abs (pose.pitchRad - pitch) < 5.0 && std::abs (pose.yawRad) < 1.0;
        }
        check (nods, "a nod reads as it is, to 5 degrees");
    }

    //==========================================================================
    void whoseFace()
    {
        FaceTracker::ChosenFace chosen;
        const cv::Rect2f operatorsFace (200, 100, 100, 120), behind (420, 90, 80, 100);

        check (chosen.pick ({}, 0.0) == -1 && chosen.number == 0, "nobody there");
        check (chosen.pick ({ behind, operatorsFace }, 0.1) == 1, "the largest face is the first one followed");
        const auto number = chosen.number;

        bool stays = true;
        cv::Rect2f moving = operatorsFace;
        for (int i = 0; i < 100; ++i)
        {
            moving.x += 1.0f;
            const cv::Rect2f closer (430, 80, 160, 190);        // somebody leans in
            stays = stays && chosen.pick ({ closer, moving }, 0.2 + i * 0.02) == 1;
        }
        check (stays && chosen.number == number, "it is followed while it moves, whoever else is there");

        check (chosen.pick ({ behind }, 2.5) == -1 && chosen.pick ({ behind }, 3.0) == -1, "gone for a moment: not the other one");
        check (chosen.pick ({ moving, behind }, 3.05) == 0 && chosen.number == number, "back: the same one goes on");
        check (chosen.pick ({ behind }, 4.5) == 0 && chosen.number != number, "gone for a second: the other one, and it is said to be another");
    }

    //==========================================================================
    /** A camera whose cable can be pulled out. */
    struct MadeUpCamera
    {
        static inline std::atomic<bool> plugged { true };
        static inline std::atomic<bool> sends { true };         // false: it opens, and no picture comes
        static inline std::atomic<int> waitsMs { 2 };           // for a picture, as the driver does
        static inline std::atomic<int> asked { 0 };
        bool opened = false;

        bool open (int)                 { return opened = plugged.load(); }
        bool open (int index, int)      { return open (index); }
        bool isOpened() const           { return opened; }
        void release()                  { opened = false; }
        bool set (int, double)          { return true; }
        double get (int) const          { return 30.0; }
        // As OpenCV's with DirectShow: unplugged, it still "grabs", and the
        // picture has its size although none has come
        bool grab()                     { return opened; }
        bool retrieve (cv::Mat& out)
        {
            out.create (48, 64, CV_8UC3);
            ++asked;
            std::this_thread::sleep_for (std::chrono::milliseconds (waitsMs.load()));
            return plugged.load() && sends.load();
        }
        bool read (cv::Mat& out)        { return grab() && (retrieve (out), ! out.empty()); }
    };

    void cameraThatGoes()
    {
        using Clock = std::chrono::steady_clock;
        wfs::headtrack::CaptureFrom<MadeUpCamera> capture;
        cv::Mat picture;
        uint64_t seen = 0;

        check (capture.start (0, 640, 480, 60) && capture.waitForFrame (picture, seen) && capture.waitForFrame (picture, seen), "pictures come");
        MadeUpCamera::plugged = false;
        const auto pulled = Clock::now();
        while (capture.waitForFrame (picture, seen)) {}
        const auto ms = std::chrono::duration_cast<std::chrono::milliseconds> (Clock::now() - pulled).count();
        check (ms > 1500 && ms < 4000, "its cable pulled out, the waiting ends after two seconds");
        check (! capture.start (0, 640, 480, 60), "it does not open while it is out");
        MadeUpCamera::plugged = true;
        seen = 0;
        check (capture.start (0, 640, 480, 60) && capture.waitForFrame (picture, seen), "plugged in again, it is opened again");
        capture.stop();

        // Started and stopped with a reader that waits: the stop must wake it
        for (int i = 0; i < 2000; ++i)
        {
            MadeUpCamera::plugged = true;
            capture.start (0, 640, 480, 60);
            MadeUpCamera::plugged = false;
            std::thread waiter ([&capture] { cv::Mat m; uint64_t s = 0; while (capture.waitForFrame (m, s)) {} });
            capture.stop();
            waiter.join();
        }
        check (true, "2000 starts and stops of a camera that sends nothing");

        // It opens and no picture comes, and the driver waits long for each, as
        // on Linux: the start gives up by the time, not after four such waits
        MadeUpCamera::plugged = true;
        MadeUpCamera::sends = false;
        MadeUpCamera::waitsMs = 2500;
        MadeUpCamera::asked = 0;
        const auto began = Clock::now();
        const bool started = capture.start (0, 640, 480, 60);
        const auto took = std::chrono::duration_cast<std::chrono::milliseconds> (Clock::now() - began).count();
        check (! started && MadeUpCamera::asked.load() == 2 && took < 6000, "a camera without a picture whose driver waits long is given up after four seconds");
        MadeUpCamera::waitsMs = 2;
        MadeUpCamera::asked = 0;
        check (! capture.start (0, 640, 480, 60) && MadeUpCamera::asked.load() == 4, "and one whose driver waits a moment is asked four times");
        MadeUpCamera::sends = true;
    }
}

int main()
{
    angles();
    whoseFace();
    cameraThatGoes();
    std::printf ("%s\n", failures == 0 ? "ALL PASS" : "FAILED");
    return failures == 0 ? 0 : 1;
}
