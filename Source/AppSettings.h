#pragma once
#include <JuceHeader.h>

struct AppSettings
{
    static juce::File getLastFolder (const juce::String& key,
                                     const juce::File& defaultDir = juce::File::getSpecialLocation (juce::File::userHomeDirectory))
    {
        juce::PropertiesFile props (getOptions());
        juce::String path = props.getValue (key, "");
        if (path.isNotEmpty())
        {
            juce::File f (path);
            if (f.isDirectory())
                return f;
        }
        return defaultDir;
    }

    /** The stored path as it is, there or not. getLastFolder gives the default
        for a folder that is not there, which loses where it should be. */
    static juce::String getLastFolderPath (const juce::String& key)
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue (key, "");
    }

    static void setLastFolder (const juce::String& key, const juce::File& folder)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue (key, folder.getFullPathName());
        props.saveIfNeeded();
    }

    static int getStreamDeckBrightness()
    {
        juce::PropertiesFile props (getOptions());
        return props.getIntValue ("streamDeckBrightness", 100);
    }

    static void setStreamDeckBrightness (int percent)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("streamDeckBrightness", percent);
        props.saveIfNeeded();
    }

    static juce::String getUpdateDismissedVersion()
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue ("updateDismissedVersion", "");
    }

    static void setUpdateDismissedVersion (const juce::String& version)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("updateDismissedVersion", version);
        props.saveIfNeeded();
    }

    /** Camera index for the webcam head tracker (machine-local, like all
        settings here — which camera exists is a property of this computer,
        not of the show file). No UI yet: edit WFS-DIY.settings directly. */
    static int getHeadtrackCameraIndex()
    {
        juce::PropertiesFile props (getOptions());
        return props.getIntValue ("headtrackCameraIndex", 0);
    }

    static void setHeadtrackCameraIndex (int index)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("headtrackCameraIndex", index);
        props.saveIfNeeded();
    }

    /** USB head-tracker dongle. Machine-local like everything here: which
        hardware is attached is a property of this computer, not of the show
        file. No UI — edit WFS-DIY.settings directly.

        headtrackUsbEnabled     false skips all port probing, for machines that
                                will never have a dongle.
        headtrackUsbPort        explicit port ("COM7", "/dev/ttyACM0",
                                "/dev/cu.usbmodem1401"); empty = auto-discover.
        headtrackUsbReplayFile  path to an htgen capture. Non-empty replays it
                                instead of opening a port, which is how the
                                whole tracker path is exercised with no
                                hardware present.
        headtrackUsbSmoothingHz 1-Euro minimum cutoff for USB trackers; 0
                                bypasses filtering. A fused IMU is quiet enough
                                that heavy smoothing costs more in latency than
                                it buys in steadiness, so this is tunable
                                without a rebuild during bring-up. */
    static bool getHeadtrackUsbEnabled()
    {
        juce::PropertiesFile props (getOptions());
        return props.getBoolValue ("headtrackUsbEnabled", true);
    }

    static void setHeadtrackUsbEnabled (bool enabled)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("headtrackUsbEnabled", enabled);
        props.saveIfNeeded();
    }

    static juce::String getHeadtrackUsbPort()
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue ("headtrackUsbPort", "");
    }

    static void setHeadtrackUsbPort (const juce::String& port)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("headtrackUsbPort", port);
        props.saveIfNeeded();
    }

    static juce::String getHeadtrackUsbReplayFile()
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue ("headtrackUsbReplayFile", "");
    }

    static void setHeadtrackUsbReplayFile (const juce::String& path)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("headtrackUsbReplayFile", path);
        props.saveIfNeeded();
    }

    static double getHeadtrackUsbSmoothingHz()
    {
        juce::PropertiesFile props (getOptions());
        return props.getDoubleValue ("headtrackUsbSmoothingHz", 10.0);
    }

    static void setHeadtrackUsbSmoothingHz (double hz)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("headtrackUsbSmoothingHz", hz);
        props.saveIfNeeded();
    }

    /** Wear-detection threshold for the tracker's auto-level, in degrees of
        gravity micro-motion. Auto-level only learns the mounting tilt while
        the unit is judged WORN, which is what stops headphones parked at an
        angle on a desk from teaching a wrong level.

        This is the one constant the library ships explicitly unvalidated: a
        desk reads around 1e-3 deg and a worn head 0.05-0.5 deg, so 0.02 sits
        between them by estimate rather than by measurement. Too high and
        auto-level never engages; too low and a desk looks worn. Exposed here
        so it can be calibrated against real captures without a rebuild. */
    static double getHeadtrackUsbWearThresholdDeg()
    {
        juce::PropertiesFile props (getOptions());
        return props.getDoubleValue ("headtrackUsbWearThresholdDeg", 0.02);
    }

    static void setHeadtrackUsbWearThresholdDeg (double deg)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("headtrackUsbWearThresholdDeg", deg);
        props.saveIfNeeded();
    }

    /** MIDI input feeding snapshot note triggers. Machine-local like everything
        here -- which MIDI interface is plugged into this computer is a property
        of the computer, not of the show file. (The note bindings themselves are
        show data and live in the snapshot files.)

        Both halves are stored because juce::MidiDeviceInfo::identifier is
        OS-formatted and is NOT documented as stable across reboots; the
        identifier is tried first and the name is the fallback, mirroring JUCE's
        own openLastRequestedMidiDevices. Empty identifier = recall off. */
    static juce::String getMidiSnapshotInputId()
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue ("midiSnapshotInputId", "");
    }

    static void setMidiSnapshotInputId (const juce::String& identifier)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("midiSnapshotInputId", identifier);
        props.saveIfNeeded();
    }

    static juce::String getMidiSnapshotInputName()
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue ("midiSnapshotInputName", "");
    }

    static void setMidiSnapshotInputName (const juce::String& deviceName)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("midiSnapshotInputName", deviceName);
        props.saveIfNeeded();
    }

    /** Open, at launch, the show that was open last. Machine-local: a computer
        that starts by itself (a backup behind a KVM switch, a rig that powers
        up with the venue) is a property of that computer, not of the show.
        Off by default: a plain launch opens nothing, as before. The launch
        option --open-last does the same for one launch. No UI yet: edit
        WFS-DIY.settings directly. */
    static bool getOpenLastShowAtLaunch()
    {
        juce::PropertiesFile props (getOptions());
        return props.getBoolValue ("openLastShowAtLaunch", false);
    }

    static void setOpenLastShowAtLaunch (bool open)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("openLastShowAtLaunch", open);
        props.saveIfNeeded();
    }

    /** A main and a backup processor (Source/Network/Pair/). Machine-local on
        purpose: copying a show to the other computer must never copy a role.
          pairRole       "none" (default), "main" or "backup"
          pairPeers      a backup's: the main's addresses, "host" or "host:port",
                         separated by spaces (two for two network paths)
          pairPort       the main listens on it, the backup dials it (8002)
          pairTimeoutMs  silence that loses the link (1000)
          pairTakePatch  a backup takes the main's audio patch (true) */
    /** The Redundancy section of the Network tab is shown where a role is set,
        or where this says so (pairShowPanel=1). Until the stages that make a
        following backup real are in, a computer that was never set up as part
        of a pair shows nothing of it: a section that only looked like a
        protection would be worse than none. */
    static bool getPairShowPanel()
    {
        juce::PropertiesFile props (getOptions());
        return props.getBoolValue ("pairShowPanel", false);
    }

    static juce::String getPairRole()
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue ("pairRole", "none");
    }

    static void setPairRole (const juce::String& role)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("pairRole", role);
        props.saveIfNeeded();
    }

    static juce::String getPairPeers()
    {
        juce::PropertiesFile props (getOptions());
        return props.getValue ("pairPeers", "");
    }

    static void setPairPeers (const juce::String& peers)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("pairPeers", peers);
        props.saveIfNeeded();
    }

    static int getPairPort()
    {
        juce::PropertiesFile props (getOptions());
        return props.getIntValue ("pairPort", 8002);
    }

    static void setPairPort (int port)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("pairPort", port);
        props.saveIfNeeded();
    }

    static int getPairTimeoutMs()
    {
        juce::PropertiesFile props (getOptions());
        return props.getIntValue ("pairTimeoutMs", 1000);
    }

    static void setPairTimeoutMs (int milliseconds)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("pairTimeoutMs", milliseconds);
        props.saveIfNeeded();
    }

    static bool getPairTakePatch()
    {
        juce::PropertiesFile props (getOptions());
        return props.getBoolValue ("pairTakePatch", true);
    }

    static void setPairTakePatch (bool take)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("pairTakePatch", take);
        props.saveIfNeeded();
    }

    static bool getCleanShutdown()
    {
        juce::PropertiesFile props (getOptions());
        return props.getBoolValue ("cleanShutdown", true);
    }

    static void setCleanShutdown (bool clean)
    {
        juce::PropertiesFile props (getOptions());
        props.setValue ("cleanShutdown", clean);
        props.saveIfNeeded();
    }

private:
    static juce::PropertiesFile::Options getOptions()
    {
        juce::PropertiesFile::Options options;
        options.applicationName = "WFS-DIY";
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
        options.folderName = juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                                .getChildFile ("WFS-DIY").getFullPathName();
        return options;
    }
};
