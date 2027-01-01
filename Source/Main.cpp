/*
  ==============================================================================

    This file contains the basic startup code for a JUCE application.

  ==============================================================================
*/

#include <JuceHeader.h>
#include "MainComponent.h"
#include "Helpers/LaunchOptions.h"
#include "Helpers/ShowHandover.h"
#include "Parameters/WFSFileManager.h"
#include "gui/WindowUtils.h"
#include "gui/ScreenShareRendering.h"
#include "gui/ColorScheme.h"
#include "WFSLogger.h"
#include "UpdateChecker.h"
#include "AppSettings.h"
#include "gui/MessageBoxes.h"

#include <iterator>

#if ! JUCE_WINDOWS
 #include <csignal>
#endif

//==============================================================================
// Windows crash handler to release ASIO driver on unhandled exceptions
//==============================================================================
#if JUCE_WINDOWS
#include <Windows.h>
#include <timeapi.h>    // timeBeginPeriod / timeEndPeriod
#pragma comment(lib, "winmm.lib")

// Opening a .wfs from Explorer starts the app in the show's folder, and Windows
// searches the current folder for a DLL or a program named without a path (GPU
// runtimes, taskkill). Take it out of both searches, so that a show cannot bring
// code with it. A namespace-scope initialiser: it runs before JUCE starts. DLLs
// the exe links to load even earlier: see /DEPENDENTLOADFLAG in the .jucer.
static const bool currentFolderNotSearched = []
{
    const bool dlls = SetDllDirectoryW (L"") != FALSE;
    const bool programs = SetEnvironmentVariableW (L"NoDefaultCurrentDirectoryInExePath", L"1") != FALSE;
    return dlls && programs;
}();

// Global pointer for emergency audio cleanup
static juce::AudioDeviceManager* g_audioDeviceManager = nullptr;

LONG WINAPI asioCleanupCrashHandler(EXCEPTION_POINTERS* exceptionInfo)
{
    juce::ignoreUnused(exceptionInfo);

    // Best-effort crash logging
    try
    {
        WFSLogger::getInstance().logError ("CRASH: Unhandled exception");
        WFSLogger::getInstance().logStateSnapshot ("Crash");
    }
    catch (...) {}

    // Attempt emergency audio device shutdown to release ASIO driver
    if (g_audioDeviceManager != nullptr)
    {
        try
        {
            g_audioDeviceManager->closeAudioDevice();
        }
        catch (...) { /* Best effort - ignore any exceptions during cleanup */ }
    }

    // Let Windows handle the crash (show error dialog, generate dump, etc.)
    return EXCEPTION_CONTINUE_SEARCH;
}
#endif

//==============================================================================
class WFSDIYApplication  : public juce::JUCEApplication
{
public:
    //==============================================================================
    WFSDIYApplication() {}

    const juce::String getApplicationName() override       { return ProjectInfo::projectName; }
    const juce::String getApplicationVersion() override    { return ProjectInfo::versionString; }
    bool moreThanOneInstanceAllowed() override
    {
       #if JUCE_LINUX || JUCE_BSD
        // JUCE asks this before it looks for a running instance. It does not
        // pass on the command line of the second one here (broadcastMessage is
        // empty on Linux), so that one leaves it in a file for the first.
        if (! handover.isFirst())
        {
            // As a full path: the first instance has a current folder of its own.
            // In quotes, since that one reads the line again and the path may
            // hold a space. Of the options, only that nobody is there to answer.
            const auto options = LaunchOptions::parse (getCommandLineParameters());
            const auto path = options.showPath;
            handover.leave (path.isEmpty() ? path
                                           : juce::String (options.unattended ? "--unattended " : "")
                                                 + juce::File::getCurrentWorkingDirectory().getChildFile (path).getFullPathName().quoted());
        }
       #endif
        return false;
    }

    //==============================================================================
    void initialise (const juce::String& commandLine) override
    {
       #if ! JUCE_WINDOWS
        // A TCP peer that hangs up must cost a failed write, not the whole application:
        // juce::StreamingSocket::write is a plain send(), which raises SIGPIPE on macOS
        // and Linux (TCP OSC targets, the MQTT tracking broker).
        // See docs/SIGPIPE_TCP_Writes_Handoff.md.
        std::signal (SIGPIPE, SIG_IGN);
       #endif

        // Start session logger before anything else
        WFSLogger::getInstance().initialise();

        WFSLogger::getInstance().logInfo ("Session started - " + getApplicationName()
                                          + " v" + getApplicationVersion());
        WFSLogger::getInstance().logInfo ("OS: " + juce::SystemStats::getOperatingSystemName());
        WFSLogger::getInstance().logInfo ("CPU: " + juce::SystemStats::getCpuModel()
                                          + " (" + juce::String (juce::SystemStats::getNumCpus()) + " cores)");
       #if JUCE_WINDOWS
        if (! currentFolderNotSearched)
            WFSLogger::getInstance().logWarning ("Could not take the current folder out of the DLL and program search");
       #endif

        // The show to open and what else the launch asks for. MainComponent
        // reads the options while it is built, so they are set before the window.
        auto& launch = LaunchOptions::ofThisLaunch();
        launch = LaunchOptions::parse (commandLine);

        for (const auto& option : launch.unknown)
            WFSLogger::getInstance().logWarning ("Launch option " + option + " is not known to this version, ignored");

        // The show this launch opens by itself: the one it names or, with none
        // named, the one that was open last (asked for on the command line, or
        // by this computer's setting). A computer told to open its last show
        // starts by itself: that launch is unattended.
        launchUnattendedAsked = launch.unattended;

        if (launch.showPath.isNotEmpty())
        {
            // As a full path, whether it was given whole or from the current folder
            // (the .wfs of a show, or its folder)
            const auto named = juce::File::getCurrentWorkingDirectory().getChildFile (launch.showPath);
            launchShowPath = named.getFullPathName();
            launchShowFolder = named.hasFileExtension ("wfs") ? named.getParentDirectory() : named;
            launchNamesAShow = namesAShow (launch.showPath);
            launchShowPending = true;
        }
        else if (launch.openLast || AppSettings::getOpenLastShowAtLaunch())
        {
            launchOpensLastShow = true;
            launch.unattended = true;

            // As it is stored, there or not: a disk or a share may mount after the login
            const auto lastPath = AppSettings::getLastFolderPath ("lastProjectFolder");

            if (lastPath.isNotEmpty())
            {
                launchShowFolder = juce::File (lastPath);
                launchShowPending = true;
            }
            else
            {
                WFSLogger::getInstance().logWarning ("Open last show at launch: there is no last show to open");
                noLastShow = true;
            }
        }

        if (launch.unattended)
            WFSLogger::getInstance().logInfo ("Unattended launch: no question will wait for an answer");

        // Idle until System Config's Screen Rendering is set to Compatible
        screenShareWatcher = std::make_unique<ScreenShareRendering::Watcher>();

        // macOS: green button / Ctrl+Cmd+F fill the display on the current Space
        WindowUtils::installFakeFullScreen();

        mainWindow.reset (new MainWindow (getApplicationName()));

       #if JUCE_LINUX || JUCE_BSD
        handover.listen ([this] (const juce::String& commandLineOfTheOther) { anotherInstanceStarted (commandLineOfTheOther); });
       #endif

        if (noLastShow)
            nothingOpened = LOC ("fileManager.warnings.noLastShow");    // now that the window has loaded the language
        if (nothingOpened.isNotEmpty())
            if (auto* mainComp = dynamic_cast<MainComponent*> (mainWindow->getContentComponent()))
                mainComp->sayInStatusBar (nothingOpened, 60000);

        // Mark session as dirty until clean shutdown (crash detection).
        // Must be AFTER MainWindow creation so SystemConfigTab can read the previous state.
        AppSettings::setCleanShutdown (false);

#if JUCE_WINDOWS
        // Real-time audio: raise process priority so Windows won't deprioritize
        // our worker threads when the window is minimized.
        SetPriorityClass(GetCurrentProcess(), HIGH_PRIORITY_CLASS);

        // Opt out of EcoQoS / Efficiency Mode power throttling.
        PROCESS_POWER_THROTTLING_STATE throttlingState = {};
        throttlingState.Version = PROCESS_POWER_THROTTLING_CURRENT_VERSION;
        throttlingState.ControlMask = PROCESS_POWER_THROTTLING_EXECUTION_SPEED;
        throttlingState.StateMask = 0;  // 0 = disable throttling
        SetProcessInformation(GetCurrentProcess(), ProcessPowerThrottling,
                              &throttlingState, sizeof(throttlingState));

        // Request 1ms timer/wait resolution for audio worker thread polling.
        timeBeginPeriod(1);

        // Register crash handler to release ASIO driver on unhandled exceptions
        if (auto* mainComp = dynamic_cast<MainComponent*>(mainWindow->getContentComponent()))
        {
            g_audioDeviceManager = &mainComp->getDeviceManager();
            SetUnhandledExceptionFilter(asioCleanupCrashHandler);
        }
#endif

        // Real-time audio (macOS): opt out of App Nap + timer coalescing so the
        // DSP worker threads stay on the performance cores even when the window
        // is not frontmost (e.g. operator switches to QLab mid-show). Counterpart
        // to the Windows block above. No-op on other platforms.
        WindowUtils::beginRealtimeAudioActivity();

        // Deferred project open: MainComponent constructor has finished but we need
        // the message loop running before loading configs
        if (launchShowPending)
            juce::MessageManager::callAsync ([this] { openLaunchShow (0); });

        // Check for updates on GitHub (non-blocking background thread)
        updateChecker = std::make_unique<UpdateChecker> (
            [this] (const juce::String& version, const juce::String& url)
            {
                if (auto* mainComp = dynamic_cast<MainComponent*> (mainWindow->getContentComponent()))
                    mainComp->showUpdateBanner (version, url);
            });
        updateChecker->checkNow();
    }

    void shutdown() override
    {
        AppSettings::setCleanShutdown (true);

#if JUCE_WINDOWS
        // Clear global pointer before window destruction
        g_audioDeviceManager = nullptr;

        // Release 1ms timer resolution requested in initialise()
        timeEndPeriod(1);
#endif

        // End the macOS real-time activity started in initialise() (no-op elsewhere)
        WindowUtils::endRealtimeAudioActivity();

        updateChecker.reset();
        mainWindow = nullptr; // (deletes our window)
        screenShareWatcher.reset();

        // Shutdown logger last so all other destructors can still log
        WFSLogger::shutdown();
    }

    //==============================================================================
    void systemRequestedQuit() override
    {
        auto* mainComp = dynamic_cast<MainComponent*> (mainWindow->getContentComponent());

        if (mainComp != nullptr && mainComp->isProcessingActive())
        {
            auto options = juce::MessageBoxOptions()
                .withIconType (juce::MessageBoxIconType::WarningIcon)
                .withTitle ("Audio Processing Active")
                .withMessage ("Audio processing is currently running.\n\n"
                              "Are you sure you want to quit?")
                .withButton ("Quit", 1)
                .withButton (juce::MessageBoxButtonOptions ("Cancel", 0).withRole (juce::MessageBoxButtonRole::cancel));

            MessageBoxes::showAsync (options, [] (int result)
            {
                if (result == 1)
                    JUCEApplication::getInstance()->quit();
            });
        }
        else
        {
            quit();
        }
    }

    void anotherInstanceStarted (const juce::String& commandLine) override
    {
        if (mainWindow == nullptr)
            return;

        // A second launch brings the app forward, with or without a show to open
        mainWindow->toFront (true);

        // The show, and whether somebody is there to answer for it. The other
        // options of a launch are for the instance it starts.
        const auto options = LaunchOptions::parse (commandLine);
        auto folder = projectFolderOf (options.showPath);
        if (! folder.isDirectory())
        {
            if (namesAShow (options.showPath))
                sayNothingOpened ("Another launch asked for a show: none at " + options.showPath,
                                  LOC ("fileManager.warnings.noShowAt").replace ("{path}", options.showPath));
            return;
        }

        // macOS also hands the show of the command line here (AppKit takes an
        // argument that is a file for a document to open), ahead of the open
        // initialise has queued: that one opens it, once, with what the launch
        // asked for. The same show named by hand while it waits (a second
        // launch, the Finder) makes it somebody's: it is then opened as theirs,
        // unless the launch itself said that nobody is there.
        if (isSameFolder (folder, launchShowFolder))
        {
            if (launchShowPending)
            {
                if (! options.unattended && ! launchUnattendedAsked)
                    launchShowByHand = true;
                return;
            }

           #if JUCE_MAC
            // Its copy, late: the show was opened, or declined, a moment ago.
            // Elsewhere nothing makes such a copy: somebody asks for the show.
            if (launchShowOpenedMs != 0 && juce::Time::getMillisecondCounter() - launchShowOpenedMs < 10000)
                return;
           #endif
        }

        const bool unattended = options.unattended;

        auto open = [folder, unattended]
        {
            auto* app = dynamic_cast<WFSDIYApplication*> (JUCEApplication::getInstance());
            if (app != nullptr && app->mainWindow != nullptr)
                if (auto* mainComp = dynamic_cast<MainComponent*> (app->mainWindow->getContentComponent()))
                    mainComp->openProjectFromFile (folder, unattended);
        };

        // A double-click in a file browser must not take a running show down
        auto* mainComp = dynamic_cast<MainComponent*> (mainWindow->getContentComponent());
        if (mainComp == nullptr || ! mainComp->isProcessingActive())
        {
            open();
            return;
        }

        // Nobody to ask whether the show that is playing may go: it stays
        if (unattended)
        {
            WFSLogger::getInstance().logWarning ("Launch: \"" + folder.getFileName()
                                                 + "\" not opened, audio processing is running and nobody is there to confirm (unattended)");
            return;
        }

        MessageBoxes::showAsync (juce::MessageBoxOptions()
                                          .withIconType (juce::MessageBoxIconType::WarningIcon)
                                          .withTitle ("Audio Processing Active")
                                          .withMessage ("Audio processing is currently running.\n\n"
                                                        "Open \"" + folder.getFileName() + "\" and replace the show that is playing?")
                                          .withButton ("Open", 1)
                                          .withButton (juce::MessageBoxButtonOptions ("Cancel", 0).withRole (juce::MessageBoxButtonRole::cancel)),
                                      [open] (int result) { if (result == 1) open(); });
    }

    //==============================================================================
    /*
        This class implements the desktop window that contains an instance of
        our MainComponent class.
    */
    class MainWindow    : public juce::DocumentWindow
    {
    public:
        MainWindow (juce::String name)
            : DocumentWindow (name,
                              ColorScheme::get().background,  // Dark background to avoid white flash
                              DocumentWindow::allButtons)
        {
            setUsingNativeTitleBar (true);
            setContentOwned (new MainComponent(), true);

           #if JUCE_IOS || JUCE_ANDROID
            setFullScreen (true);
           #else
            setResizable (true, true);
            WindowUtils::centreWithSize (*this, getWidth(), getHeight());
           #endif

            ScreenShareRendering::apply (*this);
            setVisible (true);
            WindowUtils::enableDarkTitleBar (this);
            WindowUtils::enableRawMultiTouch (this);
        }

        void closeButtonPressed() override
        {
            // This is called when the user tries to close this window. Here, we'll just
            // ask the app to quit when this happens, but you can change this to do
            // whatever you need.
            JUCEApplication::getInstance()->systemRequestedQuit();
        }

        /* Note: Be careful if you override any DocumentWindow methods - the base
           class uses a lot of them, so by overriding you might break its functionality.
           It's best to do all your work in your content component instead, but if
           you really have to override any DocumentWindow methods, make sure your
           subclass also calls the superclass's method.
        */

    private:
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainWindow)
    };

private:
    std::unique_ptr<MainWindow> mainWindow;
   #if JUCE_LINUX || JUCE_BSD
    ShowHandover handover;
   #endif
    std::unique_ptr<UpdateChecker> updateChecker;
    std::unique_ptr<ScreenShareRendering::Watcher> screenShareWatcher;

    // The show this launch opens by itself (see initialise): named on its
    // command line (launchShowPath, the .wfs) or the last one, in launchShowFolder
    juce::String launchShowPath;
    bool launchNamesAShow = false;          // as against something a launcher added
    juce::File launchShowFolder;
    bool launchOpensLastShow = false;
    bool launchUnattendedAsked = false;     // --unattended on its command line
    bool launchShowPending = false;         // its open has not run yet
    bool launchShowByHand = false;          // somebody named that same show meanwhile
    juce::uint32 launchShowOpenedMs = 0;    // when its open ran

    /** Opens the show of this launch, or leaves it out when somebody's show is
        open by then. Unattended, a show that is not there yet (a disk or a
        share that mounts after the login) is looked for again after 3, 6, 12,
        24, 48 and 96 s; attended, once, as before. */
    void openLaunchShow (int tries)
    {
        static constexpr int retryDelaysSeconds[] = { 3, 6, 12, 24, 48, 96 };
        const int numRetries = (int) std::size (retryDelaysSeconds);

        auto* mainComp = mainWindow != nullptr ? dynamic_cast<MainComponent*> (mainWindow->getContentComponent()) : nullptr;
        if (mainComp == nullptr)
        {
            launchShowPending = false;
            return;
        }

        // A show is open by now: a later launch or the Finder named one (macOS
        // hands a show opened from the Finder to anotherInstanceStarted, with
        // the app closed too, and ahead of this), or the operator opened one
        // while this waited for its folder. Theirs stays.
        if (mainComp->isShowOpen())
        {
            launchShowPending = false;
            WFSLogger::getInstance().logInfo ("Launch: its own show is left out, a show was opened meanwhile");
            if (launchOpensLastShow)
                LaunchOptions::ofThisLaunch().unattended = launchUnattendedAsked;
            return;
        }

        // Nor over an engine that runs, or a show somebody has begun here
        if (const auto why = tries > 0 && ! (launchShowByHand && ! launchUnattendedAsked) ? mainComp->whyNotOpenOver() : juce::String(); why.isNotEmpty())
        {
            launchShowPending = false;
            WFSLogger::getInstance().logWarning ("Launch: its own show is left out, " + why
                                                 + ". Open it from System Config when it is wanted.");
            if (launchOpensLastShow)
                LaunchOptions::ofThisLaunch().unattended = launchUnattendedAsked;
            return;
        }

        const auto what = launchOpensLastShow ? launchShowFolder.getFullPathName() : launchShowPath;
        const auto folder = launchOpensLastShow
                                ? (launchShowFolder.isDirectory() && WFSFileManager::hasSectionFiles (launchShowFolder)
                                       ? launchShowFolder : juce::File())
                                : projectFolderOf (launchShowPath);

        if (! folder.isDirectory())
        {
            // What a launcher adds to a command line (macOS's -psn, Xcode's own
            // arguments) names no show: nothing to look for, nothing to say
            const bool meansAShow = launchOpensLastShow || launchNamesAShow;

            if (meansAShow && LaunchOptions::ofThisLaunch().unattended && tries < numRetries)
            {
                WFSLogger::getInstance().logWarning ("Launch: no show at " + what + " yet, next look in "
                                                     + juce::String (retryDelaysSeconds[tries]) + " s");
                juce::Timer::callAfterDelay (retryDelaysSeconds[tries] * 1000, [this, tries] { openLaunchShow (tries + 1); });
                return;
            }

            launchShowPending = false;
            if (meansAShow)
                sayNothingOpened ((launchOpensLastShow ? "Open last show at launch: no show at "
                                                       : "Launch: no show file at ") + what,
                                  LOC ("fileManager.warnings.noShowAt").replace ("{path}", what));
            return;
        }

        launchShowPending = false;
        launchShowFolder = folder;
        launchShowOpenedMs = juce::Time::getMillisecondCounter();

        const bool byHand = launchShowByHand && ! launchUnattendedAsked;
        if (byHand && launchOpensLastShow)
            LaunchOptions::ofThisLaunch().unattended = false;

        mainComp->openProjectFromFile (folder, LaunchOptions::ofThisLaunch().unattended && ! byHand);
    }

    /** The same folder, also when one path goes through a link (/tmp and
        /private/tmp on macOS, where the Finder names the second). */
    static bool isSameFolder (const juce::File& a, const juce::File& b)
    {
        if (a == b)
            return true;

        const auto idA = a.getFileIdentifier();
        return idA != 0 && idA == b.getFileIdentifier()
               && a.getVolumeSerialNumber() == b.getVolumeSerialNumber();
    }

    /** The project folder of a .wfs file named on a command line, or the folder of
        a show named itself; none for no path */
    static juce::File projectFolderOf (const juce::String& showPath)
    {
        if (showPath.isEmpty())
            return {};

        const auto named = juce::File::getCurrentWorkingDirectory().getChildFile (showPath);
        if (named.isDirectory() && WFSFileManager::hasSectionFiles (named))
            return named;
        return WFSFileManager::getProjectFolderFromManifest (named);
    }

    /** Whether a text on the command line was meant as a show, there or not. */
    static bool namesAShow (const juce::String& text)
    {
        return text.endsWithIgnoreCase (".wfs") || text.containsAnyOf ("/\\");
    }

    /** A launch asked for a show and none is opened: in the log, and on the screen
        for whoever comes to look. */
    void sayNothingOpened (const juce::String& forTheLog, const juce::String& forTheScreen)
    {
        WFSLogger::getInstance().logWarning (forTheLog);
        if (auto* mainComp = mainWindow != nullptr ? dynamic_cast<MainComponent*> (mainWindow->getContentComponent()) : nullptr)
            mainComp->sayInStatusBar (forTheScreen, 60000);
    }

    juce::String nothingOpened;     // what to say on the screen once there is one
    bool noLastShow = false;        // told to open the last show, and there is none
};

//==============================================================================
// This macro generates the main() routine that launches the app.
START_JUCE_APPLICATION (WFSDIYApplication)
