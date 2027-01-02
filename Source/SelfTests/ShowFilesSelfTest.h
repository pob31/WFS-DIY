#pragma once

#include <JuceHeader.h>
#include "ChannelOrderSelfTest.h"
#include "../gui/ShowFilesCopy.h"
#include "../Parameters/WFSFileManager.h"
#include "../Parameters/WFSValueTreeState.h"

/** What must hold between a show in memory and its folder (WFS_TEST_SHOW_FILES):
    a file written on its own never leaves two channel lists behind, a channel
    that comes back is on its own hardware, and a show nobody opened is told
    from one that was. On states and in folders of its own. */
namespace ShowFilesSelfTest
{

using Check = ChannelOrderSelfTest::Check;

/** One session: a state, its files, a folder. */
struct Session
{
    explicit Session (const juce::File& folder) : files (state)
    {
        files.setProjectFolder (folder);
        files.createProjectFolderStructure();
    }

    WFSValueTreeState state;
    WFSFileManager files;
};

inline juce::String inputOrder (const WFSValueTreeState& s)
{
    std::vector<int> numbers;
    for (int slot = 0; slot < s.getNumInputChannels(); ++slot)
        numbers.push_back (s.getInputChannelNumber (slot));
    return ChannelOrderSelfTest::text (numbers);
}

/** "number>hardware" for each input, by number. */
inline juce::String hardwareInputs (const WFSValueTreeState& s)
{
    std::map<int, juce::String> byNumber;
    for (int slot = 0; slot < s.getNumInputChannels(); ++slot)
        byNumber[s.getInputChannelNumber (slot)] = InputChannelIdentityDetail::hwInputsToString (s.getInputPatchHardwareInputs (slot));
    juce::StringArray all;
    for (const auto& [number, hardware] : byNumber)
        all.add (juce::String (number) + ">" + hardware);
    return all.joinIntoString (" ");
}

inline void run (const Check& check, const juce::File& scratch)
{
    using namespace WFSParameterIDs;
    const auto is = [&check] (const juce::String& got, const juce::String& wanted, const juce::String& what)
    {
        check (got == wanted, what + " (" + got + (got == wanted ? ")" : ", wanted " + wanted + ")"));
    };
    int folders = 0;
    const auto newFolder = [&] { return scratch.getChildFile ("show" + juce::String (++folders)); };
    const auto setUp = [] (Session& s)
    {
        s.state.setInputChannelCounts (8, 0);
        s.state.setNumOutputChannels (16);
        s.state.setNumEffectChannels (2);
        s.state.markChannelNumbersUserOwned ("self-test");
    };
    const juce::String eightInputs ("1>1 2>2 3>3 4>4 5>5 6>6 7>7 8>8");
    const juce::String sixteenOutputs ("1>1 2>2 3>3 4>4 5>5 6>6 7>7 8>8 9>9 10>10 11>11 12>12 13>13 14>14 15>15 16>16");

    // SF1: channels changed, not stored, the system config auto-saved as at quit
    {
        const auto folder = newFolder();
        Session a (folder);
        setUp (a);
        check (a.files.saveCompleteConfig(), "SF1: (set-up) the show is stored");

        a.state.addInputChannel (false);
        a.state.removeOutputChannel (5);
        a.state.removeEffectChannel (1);
        a.state.patchInputWhereFree (0, { 20 });        // a patch edit the auto-save is there for
        a.state.getConfigState().getChildWithName (Master).setProperty (masterLevel, -7.0f, nullptr);
        check (a.files.autoSaveSystemConfig() == WFSFileManager::AutoSave::saved && a.files.didLastStoreKeepFileLists(),
               "SF1: the auto-save keeps the lists of the stored files");

        Session b (folder);
        check (b.files.isUnopenedShowInFolder(), "SF1: the folder holds a show this session has not opened");
        check (b.files.loadCompleteConfig(), "SF1: it opens without a question: " + b.files.getLastError());
        check (! b.files.isUnopenedShowInFolder() && b.files.getLoadNotes().isEmpty(), "SF1: opened, and nothing to say about its lists");
        is (hardwareInputs (b.state), "1>20 2>2 3>3 4>4 5>5 6>6 7>7 8>8", "SF1: the stored inputs, with the new patch of input 1");
        is (ChannelOrderSelfTest::hardwareOutputs (b.state), sixteenOutputs, "SF1: output 5 is on its own hardware output");
        check (b.state.getNumEffectChannels() == 2, "SF1: both effects are there");
        check (std::abs (static_cast<float> (b.state.getConfigState().getChildWithName (Master).getProperty (masterLevel, 0)) + 7.0f) < 0.01f,
               "SF1: the rest of the system config was saved");

        // The first session stores its inputs, and only them
        check (a.files.saveInputConfig(), "SF1: (set-up) Store Input Config");
        Session c (folder);
        check (c.files.loadCompleteConfig(), "SF1: the show opens after one section was stored");
        is (inputOrder (c.state), "1 2 3 4 5 6 7 8 9", "SF1: with the input that was added");
        is (hardwareInputs (c.state), hardwareInputs (a.state), "SF1: on the hardware it had");
        is (ChannelOrderSelfTest::hardwareOutputs (c.state), sixteenOutputs, "SF1: the outputs are still those of outputs.xml");

        check (a.files.saveCompleteConfig(), "SF1: (set-up) the whole show is stored");
        Session d (folder);
        check (d.files.loadCompleteConfig(), "SF1: and opens");
        is (ChannelOrderSelfTest::outputOrder (d.state), "1 2 3 4 6 7 8 9 10 11 12 13 14 15 16", "SF1: output 5 stays away once that was stored");
        check (d.state.getNumEffectChannels() == 1 && d.state.getEffectChannelNumber (0) == 2, "SF1: and effect 1 too");
    }

    // SF2: a folder whose files disagree, from a version that wrote them so
    {
        const auto folder = newFolder();
        Session a (folder);
        setUp (a);
        check (a.files.saveCompleteConfig(), "SF2: (set-up) the show is stored");
        const auto outputsFile = a.files.getOutputConfigFile().loadFileAsString();
        a.state.removeOutputChannel (5);
        check (a.files.saveCompleteConfig(), "SF2: (set-up) stored without output 5");
        a.files.getOutputConfigFile().replaceWithText (outputsFile);

        Session b (folder);
        check (b.files.loadCompleteConfig(), "SF2: it opens");
        check (b.files.getLoadNotes().contains ("5"), "SF2: and says that output 5 came back: " + b.files.getLoadNotes());
    }

    // SF3: an input deleted, then Reload Input Config
    for (const bool stereo : { false, true })
    {
        const juce::String what = stereo ? "SF3 stereo: " : "SF3: ";
        const auto folder = newFolder();
        Session a (folder);
        setUp (a);
        if (stereo)
        {
            a.state.addInputChannel (true);
            a.state.moveInputChannel (9, 2);
        }
        const auto before = hardwareInputs (a.state), order = inputOrder (a.state);
        check (a.files.saveCompleteConfig(), what + "(set-up) the show is stored");
        a.state.removeInputChannel (stereo ? 9 : 5);
        a.files.grantChannelIdentityClearance (a.files.getInputConfigFile());     // "Load anyway"
        check (a.files.loadInputConfig(), what + "the input file is loaded again");
        is (inputOrder (a.state), order, what + "the input is back in its place");
        is (hardwareInputs (a.state), before, what + "and every input on its own hardware");
    }

    // SF4: a show taken without its patch (a backup processor that keeps its own)
    {
        const auto folder = newFolder(), own = newFolder();
        Session a (folder), b (own);
        setUp (a);
        setUp (b);
        a.state.moveInputChannel (1, 7);
        a.state.removeInputChannel (3);
        a.state.moveOutputChannel (1, 4);
        check (a.files.saveCompleteConfig() && b.files.saveCompleteConfig(), "SF4: (set-up) two shows");
        check (b.files.loadCompleteConfigFromFolder (folder, false), "SF4: the other computer's show is taken without its patch");
        is (inputOrder (b.state), "2 4 5 6 7 8 1", "SF4: its inputs, in its order");
        is (hardwareInputs (b.state), "1>1 2>2 4>4 5>5 6>6 7>7 8>8", "SF4: each on the hardware it has here");
        is (ChannelOrderSelfTest::hardwareOutputs (b.state), sixteenOutputs, "SF4: and so the outputs");
        check (b.files.isSystemConfigSynced() && ! b.files.isUnopenedShowInFolder(), "SF4: the folder of this computer is still its own, opened show");
    }

    // SF5: what is, and is not, a show nobody opened
    {
        const auto folder = newFolder();
        Session a (folder);
        setUp (a);
        check (! a.files.isUnopenedShowInFolder(), "SF5: an empty folder holds no show");
        check (a.files.saveInputConfig() && ! a.files.isUnopenedShowInFolder(), "SF5: the first store into it makes it this session's");
        check (a.files.saveCompleteConfig(), "SF5: (set-up) stored");

        Session b (folder);
        setUp (b);
        check (b.files.isUnopenedShowInFolder(), "SF5: a new session has not opened it");
        b.files.loadCompleteConfig();
        b.files.holdAutoSaves();
        check (! b.files.isUnopenedShowInFolder(), "SF5: holding the auto-saves does not make it unopened");
        b.files.setProjectFolder (newFolder());
        b.files.setProjectFolder (folder);
        check (b.files.isUnopenedShowInFolder(), "SF5: another folder in between does");
    }

    // SF6: a show whose system.xml is missing does not get the last show's
    {
        const auto folder = newFolder();
        Session a (folder);
        setUp (a);
        check (a.files.saveCompleteConfig(), "SF6: (set-up) stored");
        a.files.getSystemConfigFile().deleteFile();

        Session b (folder);
        b.files.loadCompleteConfig();
        check (b.files.autoSaveSystemConfig() == WFSFileManager::AutoSave::skipped && ! b.files.getSystemConfigFile().existsAsFile(),
               "SF6: the auto-save writes no system.xml into it");
        check (b.files.saveCompleteConfig() && b.files.autoSaveSystemConfig() == WFSFileManager::AutoSave::saved, "SF6: until the show is stored");

        Session c (newFolder());
        setUp (c);
        check (c.files.saveInputConfig() && c.files.autoSaveSystemConfig() == WFSFileManager::AutoSave::saved,
               "SF6: a new folder with only an input file still gets one");
    }

    // SF7: the show's disk is gone at the time of the auto-save
    {
        const auto folder = newFolder();
        Session a (folder);
        setUp (a);
        check (a.files.saveCompleteConfig(), "SF7: (set-up) stored");
        folder.deleteRecursively();
        check (a.files.autoSaveSystemConfig() == WFSFileManager::AutoSave::failed, "SF7: a folder that is gone is a failed save, not a skipped one");
    }

    // SF8: a snapshot says nothing of the channels made after it. A send row has
    // a column for every number there can be, "off" for those too.
    {
        const auto folder = newFolder();
        Session a (folder);
        setUp (a);
        auto& s = a.state;
        s.setEffectSendOnFromInput (0, 2, true);
        s.setEffectSendLevelFromInput (0, 2, -6.0f);
        const WFSFileManager::ExtendedSnapshotScope everything;
        check (a.files.saveInputSnapshotWithExtendedScope ("old", everything), "SF8: (set-up) stored with 8 inputs and 2 effects");

        s.addInputChannel (false);
        s.addEffectChannel();
        const int newInput = s.getHighestChannelNumber(), newEffect = s.getSlotForEffectNumber (s.getHighestEffectNumber());
        s.setEffectSendOnFromInput (0, newInput, true);
        s.setEffectSendLevelFromInput (0, newInput, -3.0f);
        s.setEffectFxSendOnFromEffect (0, newEffect, true);
        s.setEffectFxSendLevelFromEffect (0, newEffect, -9.0f);
        s.setEffectSendOnFromInput (0, 2, false);
        check (a.files.loadInputSnapshotWithExtendedScope ("old", everything), "SF8: recalled");
        check (s.getEffectSendOnFromInput (0, 2) && std::abs (s.getEffectSendLevelFromInput (0, 2) + 6.0f) < 0.01f,
               "SF8: the sends it knows are as they were stored");
        check (s.getEffectSendOnFromInput (0, newInput) && std::abs (s.getEffectSendLevelFromInput (0, newInput) + 3.0f) < 0.01f,
               "SF8: the send of an input made since is left alone");
        check (s.getEffectFxSendOnFromEffect (0, newEffect) && std::abs (s.getEffectFxSendLevelFromEffect (0, newEffect) + 9.0f) < 0.01f,
               "SF8: and that of an effect made since");
    }

    // SF9: a show whose system.xml says nothing of its channels (an old one). Once
    // its inputs are read, a row belongs to its input, and the next file read
    // must not move an input without its row
    {
        const auto folder = newFolder();
        {
            Session a (folder);
            setUp (a);
            check (a.files.saveCompleteConfig(), "SF9: (set-up) stored");
        }
        const auto systemFile = folder.getChildFile ("system.xml");
        if (auto xml = juce::parseXML (systemFile))
        {
            if (auto* io = xml->getChildByName ("Config") != nullptr ? xml->getChildByName ("Config")->getChildByName ("IO") : xml->getChildByName ("IO"))
                io->deleteAllChildElementsWithTagName ("InputChannelList");
            xml->writeTo (systemFile);
        }
        Session b (folder);
        check (! systemFile.loadFileAsString().contains ("InputChannelList") && b.files.loadCompleteConfig() && b.files.doInputRowsFollowChannels(),
               "SF9: read from a show without a list of its channels, the rows follow the inputs from then on");
    }

    // SF10: the files of a show copied into a new folder while the show goes on
    {
        const auto from = newFolder(), to = newFolder();
        const auto put = [] (const juce::File& file, const juce::String& text) { return file.create().wasOk() && file.replaceWithText (text); };
        const auto snapshots = from.getChildFile ("snapshots");
        const auto tilde = snapshots.getChildFile ("./~intro.xml");
        check (put (from.getChildFile ("samples/bell.wav"), "bell") && put (snapshots.getChildFile ("one.xml"), "<a/>")
                   && put (tilde, "<b/>") && to.createDirectory().wasOk(), "SF10: (set-up) a show with three files");

        ShowFilesCopy::Copied copied;
        const auto left = [&] (juce::Time since = {}) { return ShowFilesCopy::missing (from, to, copied, since).files.size(); };
        check (left() == 3 && ShowFilesCopy::copy (ShowFilesCopy::missing (from, to, copied), from, to, copied).isEmpty() && left() == 0,
               "SF10: all of them are copied, one whose name begins with ~ too, and then none is missing");
        check (to.getChildFile ("snapshots").getChildFile ("./~intro.xml").loadFileAsString() == "<b/>"
                   && to.getNumberOfChildFiles (juce::File::findFiles, "*.part") == 0, "SF10: under its own name, and nothing half made is left");

        const auto before = juce::Time::getCurrentTime() - juce::RelativeTime::seconds (3.0);
        put (snapshots.getChildFile ("one.xml"), "<c/>");       // the same length
        put (snapshots.getChildFile ("two.xml"), "<d/>");
        tilde.deleteFile();
        check (left (before) == 2 && ShowFilesCopy::missing (from, to, {}).files.size() == 2,
               "SF10: a snapshot stored again and one stored since are missing, for this copy and for one tried again later");
        ShowFilesCopy::copy (ShowFilesCopy::missing (from, to, copied), from, to, copied);
        ShowFilesCopy::removeWhatWent (from, to, copied);
        check (left() == 0 && to.getChildFile ("snapshots/one.xml").loadFileAsString() == "<c/>"
                   && ! to.getChildFile ("snapshots").getChildFile ("./~intro.xml").existsAsFile()
                   && to.getChildFile ("samples/bell.wav").loadFileAsString() == "bell",
               "SF10: they are copied over, and one deleted meanwhile does not come back");
    }

    // SF11: the reverbs, which have a count and no list of numbers
    {
        const auto folder = newFolder();
        const auto reverbsOf = [] (const Session& s) { return s.state.getNumReverbChannels(); };
        Session a (folder);
        setUp (a);
        a.state.setNumReverbChannels (3);
        check (a.files.saveCompleteConfig(), "SF11: (set-up) stored with 3 reverbs");

        // One less, then one more, and the system config auto-saved as at quit
        for (const int count : { 1, 5 })
        {
            a.state.setNumReverbChannels (count);
            check (a.files.autoSaveSystemConfig() == WFSFileManager::AutoSave::saved && a.files.didLastStoreKeepFileLists(),
                   "SF11: " + juce::String (count) + " reverbs now: the auto-save keeps the count of reverbs.xml");
            Session b (folder);
            check (b.files.loadCompleteConfig() && reverbsOf (b) == 3 && b.files.getLoadNotes().isEmpty(),
                   "SF11: the show opens with the 3 that were stored, and nothing to say (" + juce::String (reverbsOf (b)) + ")");
        }

        a.state.setNumReverbChannels (1);
        check (a.files.saveReverbConfig(), "SF11: (set-up) Store Reverb Config with 1");
        Session c (folder);
        check (c.files.loadCompleteConfig() && reverbsOf (c) == 1 && c.files.getLoadNotes().isEmpty(), "SF11: the show opens with that one");

        // A folder from a version that let the two disagree
        a.state.setNumReverbChannels (3);
        check (a.files.saveCompleteConfig(), "SF11: (set-up) 3 again");
        const auto reverbsFile = a.files.getReverbConfigFile().loadFileAsString();
        a.state.setNumReverbChannels (1);
        check (a.files.saveCompleteConfig(), "SF11: (set-up) stored with 1");
        a.files.getReverbConfigFile().replaceWithText (reverbsFile);
        Session d (folder);
        check (d.files.loadCompleteConfig() && reverbsOf (d) == 3 && d.files.getLoadNotes().contains ("2 3"),
               "SF11: one whose files disagree opens with all of them, and says which came back: " + d.files.getLoadNotes());

        // None stored, as in a new show; and no file at all, as in an old one
        a.state.setNumReverbChannels (0);
        check (a.files.saveCompleteConfig(), "SF11: (set-up) stored without reverbs");
        a.state.setNumReverbChannels (2);
        check (a.files.autoSaveSystemConfig() == WFSFileManager::AutoSave::saved, "SF11: (set-up) 2 added and not stored");
        Session e (folder);
        check (e.files.loadCompleteConfig() && reverbsOf (e) == 0 && e.files.getLoadNotes().isEmpty(), "SF11: a show stored without reverbs opens without");
        a.files.getReverbConfigFile().deleteFile();
        Session f (folder);
        f.files.loadCompleteConfig();
        check (f.files.getLoadNotes().isEmpty(), "SF11: a show without a reverbs.xml says nothing of its list");
    }

    // SF12: a store while "load this backup?" is on the screen
    {
        Session a (newFolder());
        setUp (a);
        check (a.files.saveCompleteConfig() && a.files.saveCompleteConfig(), "SF12: (set-up) stored twice");
        const auto before = a.files.getCompleteBackups();
        if (before.isEmpty())
            check (false, "SF12: there is a backup");
        else
        {
            const auto asked = before[0].system;
            check (a.files.indexOfCompleteBackup (asked) == 0, "SF12: it asks about the newest set");
            juce::Thread::sleep (1100);         // the sets are told apart by the second
            check (a.files.saveCompleteConfig() && a.files.indexOfCompleteBackup (asked) == 1, "SF12: stored meanwhile, the one it asked about is found in its new place");
            check (a.files.indexOfCompleteBackup (asked.getSiblingFile ("gone.xml")) == -1 && ! a.files.loadCompleteConfigBackup (-1),
                   "SF12: and one that is not there any more loads nothing");
        }
    }
}

} // namespace ShowFilesSelfTest
