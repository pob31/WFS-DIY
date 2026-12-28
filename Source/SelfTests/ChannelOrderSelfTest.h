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

} // namespace ChannelOrderSelfTest
