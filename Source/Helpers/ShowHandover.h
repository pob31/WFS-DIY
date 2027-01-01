#pragma once

#include <JuceHeader.h>
#include <functional>

/**
    The command line of a second launch, given to the instance that is running.

    For Linux: JUCE finds the running instance there but has no way to tell it
    anything. The first instance holds a lock and looks once a second for a file;
    a second one that finds the lock taken leaves the file and ends. Each account
    has its own lock: they are all in one folder, and JUCE takes one that belongs
    to somebody else, which it cannot open, for its own.
*/
class ShowHandover : private juce::Timer
{
public:
    explicit ShowHandover (const juce::String& name = "WFS-DIY-show-handover")
        : lock (name + "-" + juce::File::createLegalFileName (juce::SystemStats::getLogonName())), lockName (name) {}
    ~ShowHandover() override { stopTimer(); }

    /** True for the instance that asked first; it stays the first until it ends.
        A file left from before is dropped with the lock just taken: from here on
        one comes from a launch that this instance has to answer, and the window may
        take seconds until listen(). */
    bool isFirst()
    {
        if (! first && lock.enter (0))
        {
            first = true;
            file().deleteFile();
        }
        return first;
    }

    /** From the second instance: what it was started with, empty for nothing. */
    bool leave (const juce::String& commandLine) const { return file().replaceWithText (commandLine + "\n"); }

    /** In the first one, on the message thread. */
    void listen (std::function<void (const juce::String&)> onLaunch)
    {
        callback = std::move (onLaunch);
        startTimer (1000);
    }

private:
    juce::File file() const
    {
        return juce::File::getSpecialLocation (juce::File::userApplicationDataDirectory)
                   .getChildFile ("WFS-DIY").getChildFile (lockName + ".txt");
    }

    void timerCallback() override
    {
        const auto left = file();
        if (! left.existsAsFile())
            return;

        const auto commandLine = left.loadFileAsString().trim();
        if (left.deleteFile() && callback)
            callback (commandLine);
    }

    juce::InterProcessLock lock;
    juce::String lockName;
    bool first = false;
    std::function<void (const juce::String&)> callback;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ShowHandover)
};
