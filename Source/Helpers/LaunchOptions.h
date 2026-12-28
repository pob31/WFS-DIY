#pragma once

#include <JuceHeader.h>

/**
    What a launch asks for besides a show.

        WFS-DIY [options] [show.wfs]

      --open-last     open the show that was open last, as the machine setting
                      openLastShowAtLaunch does at every launch
      --unattended    nobody is there to answer: the launch never waits on a
                      question, and a missing audio device is tried again

    An option is a word `--name` or `--name=value`, anywhere on the line, its
    name made of letters, digits and dashes after a first letter. A value with
    spaces is quoted, either way a launcher writes it: --peer="a b" as typed
    on Windows, "--peer=a b" as JUCE (macOS, Linux), Python and PowerShell
    rebuild an argument that holds a space. The options later versions add
    are read too: one this version does not know is kept in `unknown` so that
    the log can say so, and never taken for part of the path.

    The show is what is left once the options are out, as it was typed: the
    whole line used to be the path, so one with spaces that nobody quoted
    still opens. A folder named "Hall --tour" stays a folder: "--tour/x.wfs"
    is not an option's spelling.
*/
struct LaunchOptions
{
    juce::String showPath;       // unquoted, empty for none
    bool openLast = false;
    bool unattended = false;     // asked for, or made true by the application: see Main.cpp
    juce::StringArray unknown;   // "--name" of each option this version does not know

    static LaunchOptions parse (const juce::String& commandLine)
    {
        LaunchOptions options;
        juce::String rest;

        const int length = commandLine.length();
        int i = 0;

        while (i < length)
        {
            if (juce::CharacterFunctions::isWhitespace (commandLine[i]))
            {
                rest << commandLine[i++];
                continue;
            }

            // One word: up to the next space that is not between quotes
            const int start = i;
            bool quoted = false;
            while (i < length && (quoted || ! juce::CharacterFunctions::isWhitespace (commandLine[i])))
            {
                if (commandLine[i] == '"')
                    quoted = ! quoted;
                ++i;
            }

            const auto word = commandLine.substring (start, i);

            // A launcher that quotes each argument quotes an option whole
            const auto bare = word.unquoted();

            if (isOption (bare))
                options.take (bare);
            else
                rest << word;
        }

        options.showPath = rest.trim().unquoted().trim();
        return options;
    }

    /** What this process was launched with. The application sets it once,
        before the window exists; everything else only reads it. */
    static LaunchOptions& ofThisLaunch()
    {
        static LaunchOptions options;
        return options;
    }

private:
    static bool isOption (const juce::String& word)
    {
        if (! word.startsWith ("--") || ! juce::CharacterFunctions::isLetter (word[2]))
            return false;

        // The name runs to the end of the word or to its '='
        for (int i = 3; i < word.length(); ++i)
        {
            const auto c = word[i];

            if (c == '=')
                return true;

            if (! (juce::CharacterFunctions::isLetterOrDigit (c) || c == '-'))
                return false;
        }

        return true;
    }

    void take (const juce::String& word)
    {
        const auto name = word.substring (2).upToFirstOccurrenceOf ("=", false, false).toLowerCase();
        const bool hasValue = word.containsChar ('=');

        if (name == "open-last" && ! hasValue)
            openLast = true;
        else if (name == "unattended" && ! hasValue)
            unattended = true;
        else
            unknown.addIfNotAlreadyThere ("--" + name);
    }
};
