#pragma once

#include <JuceHeader.h>
#include <vector>

/**
    What a launch asks for besides a show.

        WFS-DIY [options] [show.wfs]

      --open-last     open the show that was open last, as the machine setting
                      openLastShowAtLaunch does at every launch
      --unattended    nobody is there to answer: the launch never waits on a
                      question, and a missing audio device is tried again
      --role=main|backup|none   this computer's part in a pair, over its settings
      --peer="host[:port] ..."  a backup's: where its main is
      --link-port=N             the pair's TCP port
      --link-timeout=seconds    silence that loses the link
                      (Source/Network/Pair/PairManager.h reads these four)

    An option is a word `--name` or `--name=value`, its name made of letters,
    digits and dashes after a first letter. Options stand before the show and
    after it, never inside it. A value with spaces is quoted, either way a
    launcher writes it: --peer="a b" as typed on Windows, "--peer=a b" as JUCE
    (macOS, Linux), Python and PowerShell rebuild an argument that holds a
    space. The options later versions add are read too: one this version does
    not know is kept in `unknown` so that the log can say so, and never taken
    for part of the path.

    The show is everything between the options, as it was typed: the whole
    line used to be the path, so one with spaces that nobody quoted still
    opens, whatever its words look like ("Tour --final mix"). A folder named
    "Hall --tour" stays a folder too: "--tour/x.wfs" is not an option's
    spelling.
*/
struct LaunchOptions
{
    juce::String showPath;       // unquoted, empty for none
    bool openLast = false;
    bool unattended = false;     // asked for, or made true by the application: see Main.cpp
    juce::StringPairArray values;   // name -> value of the --name=value options this version knows
    juce::StringArray unknown;   // "--name" of each option this version does not know

    static LaunchOptions parse (const juce::String& commandLine)
    {
        LaunchOptions options;

        // The words of the line, each up to the next space that is not between quotes
        struct Word { int start, end; };
        std::vector<Word> words;

        const int length = commandLine.length();

        for (int i = 0; i < length;)
        {
            if (juce::CharacterFunctions::isWhitespace (commandLine[i]))
            {
                ++i;
                continue;
            }

            const int start = i;
            bool quoted = false;
            while (i < length && (quoted || ! juce::CharacterFunctions::isWhitespace (commandLine[i])))
            {
                if (commandLine[i] == '"')
                    quoted = ! quoted;
                ++i;
            }

            words.push_back ({ start, i });
        }

        // A launcher that quotes each argument quotes an option whole
        auto bare = [&commandLine] (const Word& word)
        {
            return commandLine.substring (word.start, word.end).unquoted();
        };

        // Options are taken from both ends only: whatever stands between two
        // words of the path is the path's, however it is spelled
        size_t first = 0, last = words.size();

        while (first < last && isOption (bare (words[first])))
            options.take (bare (words[first++]));

        while (last > first && isOption (bare (words[last - 1])))
            options.take (bare (words[--last]));

        if (first < last)
            options.showPath = commandLine.substring (words[first].start, words[last - 1].end).trim().unquoted().trim();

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
        else if (hasValue && (name == "role" || name == "peer" || name == "link-port" || name == "link-timeout"))
            values.set (name, word.fromFirstOccurrenceOf ("=", false, false).unquoted());
        else
            unknown.addIfNotAlreadyThere ("--" + name);
    }
};
