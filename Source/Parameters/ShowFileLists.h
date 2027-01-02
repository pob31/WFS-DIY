#pragma once

#include <JuceHeader.h>
#include <algorithm>
#include <set>
#include <vector>

#include "InputChannelIdentity.h"
#include "WFSParameterIDs.h"

/**
    The channel lists of a show's files.

    system.xml says which inputs, outputs, effects and reverbs a show has, in
    what order and on what hardware; their settings are in inputs.xml,
    outputs.xml, effects.xml and reverbs.xml. Written on its own (at quit, after a patch edit, by Store
    System Configuration) it used to take the session's list along, and a channel
    added or deleted since the last store left a folder whose files disagree: no
    longer opened by a launch with nobody at the screen, a deleted output back
    on another hardware output.

    So a file written on its own never leaves two lists in the folder: system.xml
    keeps the list of the file beside it, and a section file that is stored
    brings its list into system.xml.

    Pure: works on the trees of the files.
*/
namespace ShowFileLists
{
    struct Family
    {
        juce::Identifier section, channel;      // <Inputs>, <Input>
        juce::Identifier list, count;           // in <Config><IO>; no list for the reverbs, which are 1 to their count
        juce::Identifier patch;                 // in <AudioPatch>; null for a family without one
        const char* file;                       // for the log
    };

    inline const Family& inputs()
    {
        static const Family f { WFSParameterIDs::Inputs, WFSParameterIDs::Input, WFSParameterIDs::InputChannelList,
                                WFSParameterIDs::inputChannels, WFSParameterIDs::InputPatch, "inputs.xml" };
        return f;
    }

    inline const Family& outputs()
    {
        static const Family f { WFSParameterIDs::Outputs, WFSParameterIDs::Output, WFSParameterIDs::OutputChannelList,
                                WFSParameterIDs::outputChannels, WFSParameterIDs::OutputPatch, "outputs.xml" };
        return f;
    }

    inline const Family& effects()
    {
        static const Family f { WFSParameterIDs::Effects, WFSParameterIDs::Effect, WFSParameterIDs::EffectChannelList,
                                WFSParameterIDs::effectChannels, {}, "effects.xml" };
        return f;
    }

    inline const Family& reverbs()
    {
        static const Family f { WFSParameterIDs::Reverbs, WFSParameterIDs::Reverb, {},
                                WFSParameterIDs::reverbChannels, {}, "reverbs.xml" };
        return f;
    }

    struct Channel
    {
        int number = 0;
        bool stereo = false;
        juce::String row;                       // its cells in the hardware patch, "0,1,0..."
        std::vector<int> hardware;              // of a section file: the inputs it was saved on, from 1

        bool isSameAs (const Channel& other) const { return number == other.number && stereo == other.stereo; }
    };
    using Channels = std::vector<Channel>;

    inline juce::ValueTree ioOf (const juce::ValueTree& systemFile)
    {
        return systemFile.getChildWithName (WFSParameterIDs::Config).getChildWithName (WFSParameterIDs::IO);
    }

    inline juce::ValueTree patchOf (const juce::ValueTree& systemFile, const Family& family)
    {
        return family.patch.isNull() ? juce::ValueTree()
                                     : systemFile.getChildWithName (WFSParameterIDs::AudioPatch).getChildWithName (family.patch);
    }

    /** The list a system.xml has, with the patch rows; from its count alone when
        it was written before there were lists. */
    inline Channels ofSystemFile (const juce::ValueTree& systemFile, const Family& family)
    {
        Channels out;
        std::set<int> seen;
        for (const auto& ch : family.list.isNull() ? juce::ValueTree() : ioOf (systemFile).getChildWithName (family.list))
            if (const int number = static_cast<int> (ch.getProperty (WFSParameterIDs::chNumber, 0));
                number > 0 && seen.insert (number).second)
                out.push_back ({ number, ch.getProperty (WFSParameterIDs::chType).toString() == WFSParameterDefaults::inputChannelTypeStereo, {}, {} });

        if (out.empty())
            for (int n = 1; n <= static_cast<int> (ioOf (systemFile).getProperty (family.count, 0)); ++n)
                out.push_back ({ n, false, {}, {} });

        const auto rows = juce::StringArray::fromTokens (patchOf (systemFile, family).getProperty (WFSParameterIDs::patchData).toString(), ";", "");
        for (size_t i = 0; i < out.size(); ++i)
            out[i].row = rows[static_cast<int> (i)];
        return out;
    }

    /** The list a section file has. */
    inline Channels ofSectionFile (const juce::ValueTree& sectionFile, const Family& family)
    {
        Channels out;
        const auto section = sectionFile.getChildWithName (family.section);

        if (family.channel == WFSParameterIDs::Input)
        {
            for (const auto& ref : InputChannelIdentity::fromInputNodes (section, 0).slots)
                out.push_back ({ ref.number, ref.stereo, {}, ref.hwInputs });
            return out;
        }

        std::set<int> seen;
        for (const auto& node : section)
            if (const int number = static_cast<int> (node.getProperty (WFSParameterIDs::id, 0));
                node.hasType (family.channel) && number > 0 && seen.insert (number).second)
                out.push_back ({ number, false, {}, {} });
        return out;
    }

    /** The same channels, in whatever order: an order that differs crosses
        nothing when the show is opened. */
    inline bool sameChannels (const Channels& a, const Channels& b)
    {
        return a.size() == b.size()
            && std::all_of (a.begin(), a.end(), [&b] (const Channel& c)
               {
                   return std::any_of (b.begin(), b.end(), [&c] (const Channel& other) { return c.isSameAs (other); });
               });
    }

    /** Puts `channels` into a system.xml: the list, the count and the patch rows. */
    inline void write (juce::ValueTree& systemFile, const Family& family, const Channels& channels)
    {
        auto io = ioOf (systemFile);
        if (! io.isValid())
            return;

        if (family.list.isValid())
            io.removeChild (io.getChildWithName (family.list), nullptr);
        if (family.list.isValid() && ! channels.empty())
        {
            juce::ValueTree list (family.list);
            for (const auto& c : channels)
            {
                juce::ValueTree ch (WFSParameterIDs::Ch, { { WFSParameterIDs::chNumber, c.number } });
                if (family.channel == WFSParameterIDs::Input)
                    ch.setProperty (WFSParameterIDs::chType, juce::String (c.stereo ? WFSParameterDefaults::inputChannelTypeStereo
                                                                                    : WFSParameterDefaults::inputChannelTypeMono), nullptr);
                list.appendChild (ch, nullptr);
            }
            io.appendChild (list, nullptr);
        }
        io.setProperty (family.count, static_cast<int> (channels.size()), nullptr);

        if (auto patch = patchOf (systemFile, family); patch.isValid())
        {
            juce::StringArray rows;
            for (const auto& c : channels)
                rows.add (c.row);
            patch.setProperty (WFSParameterIDs::patchData, rows.joinIntoString (";"), nullptr);
            patch.setProperty (WFSParameterIDs::rows, rows.size(), nullptr);
        }
    }

    /** `wanted` (a section file's list) with a patch row each: the session's for
        a channel the session still has, else the one the system.xml on disk had
        for it, else the hardware inputs the section file names. A row that is
        not the session's gives way where the session has put another channel. */
    inline Channels withRows (Channels wanted, const Channels& session, const Channels& onDisk, int columns)
    {
        const auto cellsOn = [] (const juce::String& row)
        {
            std::set<int> on;
            const auto cells = juce::StringArray::fromTokens (row, ",", "");
            for (int c = 0; c < cells.size(); ++c)
                if (cells[c].getIntValue() != 0)
                    on.insert (c);
            return on;
        };
        const auto rowOf = [] (const Channels& list, const Channel& c) -> const juce::String*
        {
            for (const auto& other : list)
                if (c.isSameAs (other) && other.row.isNotEmpty())
                    return &other.row;
            return nullptr;
        };

        std::set<int> taken;
        for (auto& c : wanted)
            if (const auto* row = rowOf (session, c))
            {
                c.row = *row;
                taken.merge (cellsOn (c.row));
            }

        for (auto& c : wanted)
        {
            if (rowOf (session, c) != nullptr)
                continue;

            std::set<int> on;
            if (const auto* row = rowOf (onDisk, c))
                on = cellsOn (*row);
            else
                for (const int hardware : c.hardware)
                    on.insert (hardware - 1);

            juce::StringArray cells;
            for (int i = 0; i < juce::jmax (columns, on.empty() ? 0 : *on.rbegin() + 1); ++i)
            {
                const bool mine = on.count (i) > 0 && taken.insert (i).second;
                cells.add (mine ? "1" : "0");
            }
            c.row = cells.joinIntoString (",");
        }
        return wanted;
    }

    inline juce::String describe (const Channels& channels)
    {
        juce::StringArray numbers;
        for (const auto& c : channels)
            numbers.add (juce::String (c.number));
        return numbers.isEmpty() ? juce::String ("none") : numbers.joinIntoString (" ");
    }
}
