#pragma once

#include <JuceHeader.h>
#include <set>
#include "../Parameters/WFSFileManager.h"
#include "../Parameters/WFSValueTreeState.h"
#include "../gui/ChannelOrderListEditor.h"

/** What must hold when outputs are put in another order, added or taken out:
    whatever names an output goes on naming the same speaker. On states of its
    own, so that both regimes can be tried whatever the session is; the live
    engine is in MainComponent::runChannelOrderSelfTest (WFS_TEST_CHANNEL_ORDER). */
namespace ChannelOrderSelfTest
{

using Check = std::function<void (bool ok, const juce::String& what)>;

/** Numbers as text, "9 10 1 2". */
inline juce::String text (const std::vector<int>& numbers)
{
    juce::StringArray s;
    for (const int n : numbers)
        s.add (juce::String (n));
    return s.joinIntoString (" ");
}

inline juce::String outputOrder (const WFSValueTreeState& s)
{
    std::vector<int> numbers;
    for (int slot = 0; slot < s.getNumOutputChannels(); ++slot)
        numbers.push_back (s.getOutputChannelNumber (slot));
    return text (numbers);
}

/** The outputs a row mutes, by number, dormant columns included. */
inline juce::String mutedIn (const juce::var& row)
{
    std::vector<int> numbers;
    const auto tokens = juce::StringArray::fromTokens (row.toString(), ",", "");
    for (int i = 0; i < tokens.size(); ++i)
        if (tokens[i].getIntValue() != 0)
            numbers.push_back (i + 1);
    return text (numbers);
}

/** "number>hardware" for each output, by number. */
inline juce::String hardwareOutputs (WFSValueTreeState& s)
{
    std::map<int, juce::String> byNumber;
    const auto rows = juce::StringArray::fromTokens (s.getAudioPatchState().getChildWithName (WFSParameterIDs::OutputPatch)
                                                         .getProperty (WFSParameterIDs::patchData).toString(), ";", "");
    for (int slot = 0; slot < juce::jmax (rows.size(), s.getNumOutputChannels()); ++slot)
    {
        juce::StringArray on;
        const auto cells = juce::StringArray::fromTokens (rows[slot], ",", "");
        for (int c = 0; c < cells.size(); ++c)
            if (cells[c].getIntValue() != 0)
                on.add (juce::String (c + 1));
        byNumber[s.getOutputChannelNumber (slot)] = on.joinIntoString ("+");
    }
    juce::StringArray all;
    for (const auto& [number, hardware] : byNumber)
        all.add (juce::String (number) + ">" + hardware);
    return all.joinIntoString (" ");
}

inline void outputs (const Check& check)
{
    using namespace WFSParameterIDs;
    const auto is = [&check] (const juce::String& got, const juce::String& wanted, const juce::String& what)
    {
        check (got == wanted, what + " (" + got + (got == wanted ? ")" : ", wanted " + wanted + ")"));
    };
    const auto mutes = [] (WFSValueTreeState& s)
    {
        return "in " + mutedIn (s.getInputParameter (0, inputMutes)) + " / reverb " + mutedIn (s.getReverbParameter (0, reverbMutes))
             + " / fx " + mutedIn (s.getEffectParameter (0, effectMutes));
    };

    // Eight speakers, 7 and 8 the subs, muted for a voice
    const auto setUp = [] (WFSValueTreeState& s)
    {
        s.setNumOutputChannels (8);
        s.setNumReverbChannels (1);
        s.setNumEffectChannels (1);
        s.setInputParameter (0, inputMutes, "0,0,0,0,0,0,1,1");
        s.setReverbParameter (0, reverbMutes, "0,0,0,0,0,0,1,0");
        s.setEffectParameter (0, effectMutes, "0,0,0,0,0,0,0,1");
        s.setOutputParameter (6, outputName, "Sub L");
    };

    // ---- A session in use -----------------------------------------------------
    WFSValueTreeState used;
    setUp (used);
    used.markChannelNumbersUserOwned ("channel order self-test");
    const auto mutesBefore = mutes (used);
    is (mutesBefore, "in 7 8 / reverb 7 / fx 8", "O1: (set-up) the subs are muted");

    for (int i = 0; i < 4; ++i)
        used.addOutputChannel();
    is (outputOrder (used), "1 2 3 4 5 6 7 8 9 10 11 12", "O2: front fills get the next numbers");
    used.rearrangeOutputs ({ 9, 10, 11, 12 });
    is (outputOrder (used), "9 10 11 12 1 2 3 4 5 6 7 8", "O2: ...and go first in the list");
    is (mutes (used), mutesBefore, "O2: the same speakers are muted");
    is (hardwareOutputs (used), "1>1 2>2 3>3 4>4 5>5 6>6 7>7 8>8 9>9 10>10 11>11 12>12", "O2: ...on the same hardware outputs");

    const auto bySlot = used.perOutputRowBySlot (used.getInputParameter (0, inputMutes));
    check (bySlot.size() == 12 && std::count (bySlot.begin(), bySlot.end(), 1) == 2 && bySlot[10] != 0 && bySlot[11] != 0,
           "O2: the engine is given the mutes by place: the 11th and 12th");

    used.removeOutputChannel (3);
    is (outputOrder (used), "9 10 11 12 1 2 4 5 6 7 8", "O3: one taken out of the middle leaves a gap");
    is (mutes (used), mutesBefore, "O3: the same speakers are muted");
    is (hardwareOutputs (used), "1>1 2>2 4>4 5>5 6>6 7>7 8>8 9>9 10>10 11>11 12>12", "O3: ...on the same hardware outputs");

    used.addOutputChannel();
    is (outputOrder (used), "9 10 11 12 1 2 4 5 6 7 8 13", "O4: the next one gets a new number, not the gap");
    is (hardwareOutputs (used), "1>1 2>2 4>4 5>5 6>6 7>7 8>8 9>9 10>10 11>11 12>12 13>13", "O4: ...and a free hardware output");
    used.setInputOutputMute (0, used.getSlotForOutputNumber (13), true);
    is (mutes (used), "in 7 8 13 / reverb 7 / fx 8", "O4: a place in the list mutes the speaker that is there");
    used.setNumOutputChannels (11);
    used.setNumOutputChannels (12);
    is (mutes (used), "in 7 8 13 / reverb 7 / fx 8", "O5: an output count that drops and comes back keeps its mutes");
    used.removeOutputChannel (13);
    used.addOutputChannel();
    is (outputOrder (used), "9 10 11 12 1 2 4 5 6 7 8 13", "O5: (set-up) a number used again after a delete");
    is (mutes (used), mutesBefore, "O5: ...starts unmuted");

    used.setInputParameter (1, inputMutes, "1,1");
    is (mutedIn (used.getInputParameter (1, inputMutes)), "1 2", "O6: a short list speaks for the first numbers, not the first places");
    used.applyMuteMacro (inputMuteMacro, 1, 4);
    is (mutedIn (used.getInputParameter (1, inputMutes)), "1 5 7 9 11 13", "O6: Mute Odd goes by number");
    used.setOutputParameter (used.getSlotForOutputNumber (9), outputArray, 1);
    used.applyMuteMacro (inputMuteMacro, 1, 2);
    used.applyMuteMacro (inputMuteMacro, 1, 6);
    is (mutedIn (used.getInputParameter (1, inputMutes)), "9", "O6: Mute Array finds its speakers");

    // ---- Its files -------------------------------------------------------------
    const auto folder = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("wfs-selftest-channel-order");
    folder.deleteRecursively();
    folder.createDirectory();
    const auto file = [&folder] (const char* name) { return folder.getChildFile (juce::String (name) + ".xml"); };

    WFSFileManager files (used);
    check (files.exportSystemConfig (file ("system")) && files.exportInputConfig (file ("inputs")) && files.exportOutputConfig (file ("outputs"))
               && files.exportReverbConfig (file ("reverbs")) && files.exportEffectsConfig (file ("effects")), "O7: (set-up) exported");
    const auto order = outputOrder (used), patch = hardwareOutputs (used), rowsNow = mutes (used);
    {
        WFSValueTreeState other;
        WFSFileManager otherFiles (other);
        const WFSFileManager::ScopedChannelIdentityBypass bypass (otherFiles);
        check (otherFiles.importSystemConfig (file ("system")), "O7: the system file loads on its own");
        is (outputOrder (other), order, "O7: ...with the outputs' numbers and order");
        is (hardwareOutputs (other), patch, "O7: ...and the patch on the right ones");
        check (otherFiles.importInputConfig (file ("inputs")) && otherFiles.importOutputConfig (file ("outputs"))
                   && otherFiles.importReverbConfig (file ("reverbs")) && otherFiles.importEffectsConfig (file ("effects")), "O7: the others load after it");
        is (outputOrder (other), order, "O7: ...and leave the order");
        is (hardwareOutputs (other), patch, "O7: ...the patch");
        is (mutes (other), rowsNow, "O7: ...and the mutes");
        is (other.getOutputParameter (other.getSlotForOutputNumber (7), outputName).toString(), "Sub L", "O7: 7 is the left sub");
        check (! other.getIOState().getChildWithName (OutputChannelList).isValid(), "O7: the list in the file does not stay in the session");

        // The outputs alone, over a session that has the same ones in another order
        other.rearrangeOutputs ({ 1, 2, 4, 5, 6, 7, 8 });
        check (otherFiles.importOutputConfig (file ("outputs")), "O8: the output file loads on its own");
        is (outputOrder (other), order, "O8: ...in its order");
        is (hardwareOutputs (other), patch, "O8: ...each speaker on its hardware output");
    }

    // A file from before outputs could be rearranged, over a rearranged session
    {
        WFSValueTreeState old;
        setUp (old);
        WFSFileManager oldFiles (old);
        oldFiles.exportSystemConfig (file ("old-system"));
        oldFiles.exportInputConfig (file ("old-inputs"));
        oldFiles.exportOutputConfig (file ("old-outputs"));
        auto xml = juce::parseXML (file ("old-system"));
        if (auto* io = xml != nullptr ? xml->getChildByName (Config.toString())->getChildByName (IO.toString()) : nullptr)
            io->deleteAllChildElementsWithTagName (OutputChannelList.toString());
        check (xml != nullptr && xml->writeTo (file ("old-system")) && ! file ("old-system").loadFileAsString().contains ("OutputChannelList"),
               "O9: (set-up) a system file with no list of outputs");

        const WFSFileManager::ScopedChannelIdentityBypass bypass (files);
        check (files.importSystemConfig (file ("old-system")) && files.importInputConfig (file ("old-inputs"))
                   && files.importOutputConfig (file ("old-outputs")), "O9: ...loads over a rearranged session");
        is (outputOrder (used), "1 2 3 4 5 6 7 8", "O9: its outputs are 1 to 8, in order");
        is (hardwareOutputs (used), "1>1 2>2 3>3 4>4 5>5 6>6 7>7 8>8", "O9: ...on their own hardware outputs");
        check (used.getInputParameter (0, inputMutes).toString().startsWith ("0,0,0,0,0,0,1,1"), "O9: ...with the mute row as it was written");
    }

    // Numbers no list can have
    {
        auto xml = juce::parseXML (file ("old-outputs"));
        if (auto* list = xml != nullptr ? xml->getChildByName (Outputs.toString()) : nullptr)
            list->getChildElement (3)->setAttribute (id.toString(), 400);
        xml->writeTo (file ("odd-outputs"));
        WFSValueTreeState odd;
        odd.setNumOutputChannels (3);
        WFSFileManager oddFiles (odd);
        check (oddFiles.importOutputConfig (file ("odd-outputs")), "O10: a file with an output number of 400 loads");
        is (outputOrder (odd), "1 2 3 4 5 6 7 8", "O10: ...numbered 1 to 8 again");
    }

    // ---- A snapshot stored before the rig changed ---------------------------------
    {
        WFSValueTreeState show;
        setUp (show);
        WFSFileManager showFiles (show);
        folder.getChildFile ("show").createDirectory();
        showFiles.setProjectFolder (folder.getChildFile ("show"));
        const WFSFileManager::ExtendedSnapshotScope everything;
        check (showFiles.saveInputSnapshotWithExtendedScope ("before", everything), "O11: (set-up) a snapshot of the first venue");
        for (int i = 0; i < 2; ++i)
            show.addOutputChannel();
        show.rearrangeOutputs ({ 9, 10 });
        show.removeOutputChannel (2);
        show.setInputParameter (0, inputMutes, "0,0,0,0,0,0,0,0,0,0");
        check (showFiles.loadInputSnapshotWithExtendedScope ("before", everything), "O11: ...recalled at the next one");
        is (mutedIn (show.getInputParameter (0, inputMutes)), "7 8", "O11: mutes the subs again");
        is (outputOrder (show), "9 10 1 3 4 5 6 7 8", "O11: ...and leaves the outputs alone");
    }

    // ---- A fresh session: the numbers follow the order -----------------------------
    {
        WFSValueTreeState fresh;
        setUp (fresh);
        check (! fresh.areChannelNumbersUserOwned(), "O12: (set-up) a fresh session");
        fresh.addOutputChannel();
        fresh.addOutputChannel();
        fresh.rearrangeOutputs ({ 9, 10 });
        is (outputOrder (fresh), "1 2 3 4 5 6 7 8 9 10", "O12: the numbers follow the order");
        is (mutes (fresh), "in 9 10 / reverb 9 / fx 10", "O12: ...the mutes follow the speakers");
        is (hardwareOutputs (fresh), "1>9 2>10 3>1 4>2 5>3 6>4 7>5 8>6 9>7 10>8", "O12: ...which keep their hardware outputs");
        is (fresh.getOutputParameter (0, outputName).toString() + "/" + fresh.getOutputParameter (8, outputName).toString()
                + "/" + fresh.getOutputParameter (9, outputName).toString(), "Output 1/Sub L/Output 10", "O12: a name nobody typed follows the number");
        fresh.removeOutputChannel (4);
        is (outputOrder (fresh), "1 2 3 4 5 6 7 8 9", "O12: a delete leaves no gap");
        is (mutes (fresh), "in 8 9 / reverb 8 / fx 9", "O12: ...and moves the mutes with their speakers");
    }

    // ---- Outputs switched off for the show -------------------------------------------
    {
        const auto off = [] (const WFSValueTreeState& s)
        {
            std::vector<int> numbers;
            for (int slot = 0; slot < s.getNumOutputChannels(); ++slot)
                if (! s.isOutputEnabled (slot))
                    numbers.push_back (s.getOutputChannelNumber (slot));
            std::sort (numbers.begin(), numbers.end());
            return text (numbers);
        };

        WFSValueTreeState show;
        setUp (show);
        show.markChannelNumbersUserOwned ("channel order self-test");
        show.rearrangeOutputs ({ 3, 1, 2, 4, 5, 6, 7, 8 });
        const auto rowsBefore = mutes (show);
        is (off (show), "", "O14: (set-up) every output is on");

        show.setOutputEnabled (show.getSlotForOutputNumber (3), false);
        show.setOutputEnabled (show.getSlotForOutputNumber (7), false);
        is (off (show), "3 7", "O14: two outputs switched off");
        is (mutes (show), rowsBefore, "O14: ...and no mute row is written");
        check (show.getNumOutputChannels() == 8 && show.getNumEnabledOutputs() == 6, "O14: they stay in the list");
        check (! WFSValueTreeState::isArrayLinkedParameter (outputEnabled), "O14: the switch is one output's, not its array's");

        // What its array is given, and a mute, reach it all the same
        const int slot3 = show.getSlotForOutputNumber (3), slot4 = show.getSlotForOutputNumber (4);
        for (const int slot : { slot3, slot4 })
        {
            show.setOutputParameter (slot, outputArray, 2);
            show.setOutputParameter (slot, outputApplyToArray, 1);
        }
        show.setOutputParameterWithArrayPropagation (slot4, outputAttenuation, -6.0f, true);
        check (std::abs (static_cast<float> (show.getOutputParameter (slot3, outputAttenuation)) + 6.0f) < 0.001f,
               "O14: what its array is given reaches it all the same");
        is (off (show), "3 7", "O14: ...and switches nothing on");
        show.setInputOutputMute (0, slot3, true);
        is (mutedIn (show.getInputParameter (0, inputMutes)), "3 7 8", "O14: ...and so does a mute");

        show.rearrangeOutputs ({ 8, 7, 6, 5, 4, 3, 2, 1 });
        is (off (show), "3 7", "O14: put elsewhere in the list, they are still off");

        // Saved with the outputs
        WFSFileManager showFiles (show);
        check (showFiles.exportOutputConfig (file ("off-outputs")), "O15: (set-up) exported");
        {
            WFSValueTreeState other;
            setUp (other);
            WFSFileManager otherFiles (other);
            const WFSFileManager::ScopedChannelIdentityBypass bypass (otherFiles);
            check (otherFiles.importOutputConfig (file ("off-outputs")), "O15: the output file loads");
            is (off (other), "3 7", "O15: ...with the same outputs off");
        }

        // A file from before outputs could be switched off, over a session that has some off
        auto xml = juce::parseXML (file ("off-outputs"));
        int stripped = 0;
        if (auto* list = xml != nullptr ? xml->getChildByName (Outputs.toString()) : nullptr)
            for (auto* output : list->getChildIterator())
                if (auto* channel = output->getChildByName (Channel.toString()))
                {
                    channel->removeAttribute (outputEnabled.toString());
                    ++stripped;
                }
        check (stripped == 8 && xml->writeTo (file ("plain-outputs")) && ! file ("plain-outputs").loadFileAsString().contains ("outputEnabled"),
               "O15: (set-up) an output file that says nothing of it");
        const WFSFileManager::ScopedChannelIdentityBypass bypass (showFiles);
        check (showFiles.importOutputConfig (file ("plain-outputs")), "O15: ...loads");
        is (off (show), "", "O15: ...and has every output on");
    }

    // ---- The window ------------------------------------------------------------------
    {
        using Editor = ChannelOrderListEditor;
        is (text (Editor::orderAfterDrop ({ 1, 2, 3, 4, 5 }, { 4, 5 }, 0)), "4 5 1 2 3", "O13: two rows dropped at the top");
        is (text (Editor::orderAfterDrop ({ 1, 2, 3, 4, 5 }, { 1 }, 5)), "2 3 4 5 1", "O13: one dropped at the end");
        is (text (Editor::orderAfterDrop ({ 1, 2, 3, 4, 5 }, { 2, 4 }, 3)), "1 3 2 4 5", "O13: rows from both sides end up together");
        is (text (Editor::orderAfterDrop ({ 1, 2, 3, 4, 5 }, { 3 }, 3)), "1 2 3 4 5", "O13: dropped where it was, nothing moves");
    }

    folder.deleteRecursively();
}

inline juce::String effectOrder (const WFSValueTreeState& s)
{
    std::vector<int> numbers;
    for (int slot = 0; slot < s.getNumEffectChannels(); ++slot)
        numbers.push_back (s.getEffectChannelNumber (slot));
    return text (numbers);
}

/** Who feeds whom, by number, as the engine reads it: "2<3 4<1". */
inline juce::String effectFeeds (const WFSValueTreeState& s)
{
    std::set<juce::String> feeds;
    for (int slot = 0; slot < s.getNumEffectChannels(); ++slot)
    {
        std::array<float, WFSParameterDefaults::maxInputChannels> inLevels;
        std::array<uint8_t, WFSParameterDefaults::maxInputChannels> inOns;
        std::array<float, WFSParameterDefaults::maxEffectChannels> levels;
        std::array<uint8_t, WFSParameterDefaults::maxEffectChannels> ons;
        s.readEffectSendRows (slot, inLevels, inOns, levels, ons);
        for (int from = 0; from < s.getNumEffectChannels(); ++from)
        {
            jassert ((ons[(size_t) from] != 0) == s.getEffectFxSendOnFromEffect (slot, from));
            if (ons[(size_t) from] != 0)
                feeds.insert (juce::String (s.getEffectChannelNumber (slot)) + "<" + juce::String (s.getEffectChannelNumber (from))
                              + "@" + juce::String (levels[(size_t) from], 0));
        }
        for (size_t in = 0; in < inOns.size(); ++in)
            if (inOns[in] != 0)
                feeds.insert (juce::String (s.getEffectChannelNumber (slot)) + "<in" + juce::String ((int) in + 1));
    }
    juce::StringArray all;
    for (const auto& f : feeds)
        all.add (f);
    return all.joinIntoString (" ");
}

inline void effects (const Check& check)
{
    using namespace WFSParameterIDs;
    const auto is = [&check] (const juce::String& got, const juce::String& wanted, const juce::String& what)
    {
        check (got == wanted, what + " (" + got + (got == wanted ? ")" : ", wanted " + wanted + ")"));
    };

    // Four effects: 3 feeds 2, 1 feeds 4, 4 feeds 1, and input 2 feeds 3
    const auto setUp = [] (WFSValueTreeState& s)
    {
        s.setNumOutputChannels (4);
        s.setNumEffectChannels (4);
        for (const auto& [to, from, level] : { std::tuple (2, 3, -3.0f), std::tuple (4, 1, -6.0f), std::tuple (1, 4, -9.0f) })
        {
            s.setEffectFxSendLevelFromEffect (to - 1, from - 1, level);
            s.setEffectFxSendOnFromEffect (to - 1, from - 1, true);
        }
        s.setEffectSendOnFromInput (2, 2, true);
        s.setEffectParameter (1, effectName, "Plate");
        s.setEffectParameter (1, effectMutes, "0,0,0,1");
    };
    const juce::String asSetUp = "1<4@-9 2<3@-3 3<in2 4<1@-6";

    WFSValueTreeState used;
    setUp (used);
    used.markChannelNumbersUserOwned ("channel order self-test");
    is (effectFeeds (used), asSetUp, "F1: (set-up) the sends");

    used.addEffectChannel();
    used.moveEffectChannel (5, 0);
    is (effectOrder (used), "5 1 2 3 4", "F2: a new effect goes first");
    is (effectFeeds (used), asSetUp, "F2: ...and every send stays between the same two");
    is (used.getEffectParameter (used.getSlotForEffectNumber (2), effectName).toString() + " "
            + mutedIn (used.getEffectParameter (used.getSlotForEffectNumber (2), effectMutes)), "Plate 4", "F2: ...with their settings");
    check (! used.setEffectFxSendOnFromEffect (0, 0, true), "F2: it cannot feed itself");
    used.setEffectParameter (0, effectFxSendOns, "1,1,1,1,1");
    is (effectFeeds (used), "1<4@-9 2<3@-3 3<in2 4<1@-6 5<1@0 5<2@0 5<3@0 5<4@0", "F2: ...nor through a row that says so");
    used.setEffectParameter (0, effectFxSendOns, "0,0,0,0,0");

    used.removeEffectChannel (1);
    is (effectOrder (used), "5 2 3 4", "F3: one taken out leaves a gap");
    is (effectFeeds (used), "2<3@-3 3<in2", "F3: ...and its sends are gone, no other has moved");
    used.addEffectChannel();
    is (effectOrder (used), "5 2 3 4 6", "F3: the next one gets a new number");

    // ---- Its files
    const auto folder = juce::File::getSpecialLocation (juce::File::tempDirectory).getChildFile ("wfs-selftest-effect-order");
    folder.deleteRecursively();
    folder.getChildFile ("show").createDirectory();
    const auto file = [&folder] (const char* name) { return folder.getChildFile (juce::String (name) + ".xml"); };
    const auto order = effectOrder (used), feeds = effectFeeds (used);
    WFSFileManager files (used);
    check (files.exportSystemConfig (file ("system")) && files.exportEffectsConfig (file ("effects")), "F4: (set-up) exported");
    {
        WFSValueTreeState other;
        WFSFileManager otherFiles (other);
        const WFSFileManager::ScopedChannelIdentityBypass bypass (otherFiles);
        check (otherFiles.importSystemConfig (file ("system")), "F4: the system file loads on its own");
        is (effectOrder (other), order, "F4: ...with the effects' numbers and order");
        check (otherFiles.importEffectsConfig (file ("effects")), "F4: the effects file loads after it");
        is (effectOrder (other) + " / " + effectFeeds (other), order + " / " + feeds, "F4: ...and brings the sends");
        check (! other.getIOState().getChildWithName (EffectChannelList).isValid(), "F4: the list in the file does not stay in the session");

        other.rearrangeEffects ({ 6, 4 });
        check (otherFiles.importEffectsConfig (file ("effects")), "F5: the effects file on its own");
        is (effectOrder (other) + " / " + effectFeeds (other), order + " / " + feeds, "F5: ...puts them back in its order");
    }
    {
        // A show from before, over a rearranged session
        WFSValueTreeState old;
        setUp (old);
        WFSFileManager oldFiles (old);
        oldFiles.exportSystemConfig (file ("old-system"));
        oldFiles.exportEffectsConfig (file ("old-effects"));
        auto xml = juce::parseXML (file ("old-system"));
        if (auto* io = xml != nullptr ? xml->getChildByName (Config.toString())->getChildByName (IO.toString()) : nullptr)
            io->deleteAllChildElementsWithTagName (EffectChannelList.toString());
        xml->writeTo (file ("old-system"));
        const WFSFileManager::ScopedChannelIdentityBypass bypass (files);
        check (files.importSystemConfig (file ("old-system")) && files.importEffectsConfig (file ("old-effects")), "F6: an older show loads over it");
        is (effectOrder (used) + " / " + effectFeeds (used), "1 2 3 4 / " + asSetUp, "F6: ...as it was saved");
    }

    // ---- A snapshot, with its scope, stored before
    {
        WFSValueTreeState show;
        setUp (show);
        WFSFileManager showFiles (show);
        showFiles.setProjectFolder (folder.getChildFile ("show"));
        WFSFileManager::ExtendedSnapshotScope scope;
        scope.applyMode = WFSFileManager::ExtendedSnapshotScope::ApplyMode::OnRecall;
        scope.effects.setIncluded ("fxMutes", 3, false);        // effect 4's
        show.setEffectParameter (2, effectMutes, "1,0,0,0");
        show.setEffectParameter (3, effectMutes, "0,1,0,0");
        check (showFiles.saveInputSnapshotWithExtendedScope ("before", scope), "F7: (set-up) a snapshot that leaves effect 4's mutes alone");

        show.addEffectChannel();
        show.moveEffectChannel (5, 0);
        show.removeEffectChannel (1);
        for (int slot = 0; slot < show.getNumEffectChannels(); ++slot)
            show.setEffectParameter (slot, effectMutes, "1,1,1,1");
        const auto stored = showFiles.getExtendedSnapshotScope ("before");
        check (! stored.effects.isIncluded ("fxMutes", show.getSlotForEffectNumber (4)) && stored.effects.isIncluded ("fxMutes", 0)
                   && stored.effects.isIncluded ("fxMutes", 1), "F7: its scope is read back onto effect 4, wherever it is now");
        check (showFiles.loadInputSnapshotWithExtendedScope ("before", stored), "F7: recalled after effects came, went and moved");
        const auto mutesOf = [&show] (int number) { return mutedIn (show.getEffectParameter (show.getSlotForEffectNumber (number), effectMutes)); };
        is (mutesOf (2) + " / " + mutesOf (3) + " / " + mutesOf (4) + " / " + mutesOf (5), "4 / 1 / 1 2 3 4 / 1 2 3 4", "F7: each effect gets its own back");

        // Stored again now: effect 1 is not there, and neither its data nor its scope is lost
        auto again = stored;
        again.effects.setIncluded ("fxChain", WFSFileManager::effectScopeColumn (show, 1), false);
        check (showFiles.saveInputSnapshotWithExtendedScope ("before", again), "F8: stored again without effect 1");
        const auto xml = juce::parseXML (folder.getChildFile ("show").getChildFile ("snapshots/inputs/before.xml"));
        const auto kept = xml != nullptr ? xml->toString() : juce::String();
        check (xml != nullptr && xml->getChildByName ("Effects") != nullptr
                   && xml->getChildByName ("Effects")->getChildByAttribute ("id", "1") != nullptr, "F8: ...which keeps effect 1's part");
        const auto back = showFiles.getExtendedSnapshotScope ("before");
        check (! back.effects.isIncluded ("fxChain", WFSFileManager::effectScopeColumn (show, 1))
                   && ! back.effects.isIncluded ("fxMutes", show.getSlotForEffectNumber (4)), "F8: ...and both scopes");
    }

    // ---- A fresh session: the numbers follow the order
    {
        WFSValueTreeState fresh;
        setUp (fresh);
        fresh.rearrangeEffects ({ 4 });         // 4 1 2 3 become 1 2 3 4
        is (effectOrder (fresh), "1 2 3 4", "F9: fresh, the numbers follow the order");
        is (effectFeeds (fresh), "1<2@-6 2<1@-9 3<4@-3 4<in2", "F9: ...and the sends their effects");
        is (fresh.getEffectParameter (0, effectName).toString() + "/" + fresh.getEffectParameter (2, effectName).toString(), "Effect 1/Plate",
            "F9: a name nobody typed follows the number");
        fresh.removeEffectChannel (1);
        is (effectOrder (fresh) + " / " + effectFeeds (fresh), "1 2 3 / 2<3@-3 3<in2", "F9: a delete leaves no gap");
    }

    folder.deleteRecursively();
}

} // namespace ChannelOrderSelfTest
