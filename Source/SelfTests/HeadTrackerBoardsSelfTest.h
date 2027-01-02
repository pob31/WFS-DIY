#pragma once

#include <JuceHeader.h>
#include "ChannelOrderSelfTest.h"
#include "../DSP/HeadTrackerBoards.h"

/** Setting up a head tracker's boards (WFS_TEST_HEADTRACK_SETUP), without a
    board: the firmware the app brings is the released one, a board is told from
    anything else by its text file, and what is said after the writing is true.
    A folder stands for the drive, and a thread for the board that restarts. */
namespace HeadTrackerBoardsSelfTest
{

using Check = ChannelOrderSelfTest::Check;

inline void run (const Check& check, const juce::File& scratch)
{
    using namespace HeadTrackerBoards;
    scratch.createDirectory();

    // The files, compared with the checksums of the release inside makeUf2
    const auto dongle = makeUf2 (Role::dongle), unit = makeUf2 (Role::headUnit);
    check (dongle.getSize() == 2u * (size_t) HeadTrackerFirmwareData::dongle.size, "HT1 the dongle's file is the released one (" + juce::String ((int) dongle.getSize()) + " bytes)");
    check (unit.getSize() == 2u * (size_t) HeadTrackerFirmwareData::headUnit.size, "HT2 the head unit's file is the released one (" + juce::String ((int) unit.getSize()) + " bytes)");
    check (dongle != unit, "HT3 they are not the same");

    // Drives
    const auto drive = [&] (const juce::String& name, const juce::String& info)
    {
        const auto root = scratch.getChildFile (name);
        root.createDirectory();
        if (info.isNotEmpty())
            infoFileOf (root).replaceWithText (info);
        return root;
    };
    const juce::String lines = "UF2 Bootloader 0.6.1 lib/nrfx (v2.0.0)\r\nModel: Seeed XIAO nRF52840\r\nBoard-ID: ";
    const auto sense = readDrive (drive ("sense", lines + "Seeed_XIAO_nRF52840_Sense\r\nSoftDevice: S140 version 7.3.0\r\n"));
    check (sense.has_value() && sense->isXiao && sense->hasMotionSensor, "HT4 a XIAO nRF52840 Sense can be both");
    const auto plain = readDrive (drive ("plain", lines + "Seeed_XIAO_nRF52840\r\n"));
    check (plain.has_value() && plain->isXiao && ! plain->hasMotionSensor, "HT5 one without the sensor can be a dongle only");
    const auto other = readDrive (drive ("other", "UF2 Bootloader v3.0\nModel: Raspberry Pi RP2\nBoard-ID: RPI-RP2\n"));
    check (other.has_value() && ! other->isXiao, "HT6 another board is not taken for one");
    check (! readDrive (drive ("stick", {})).has_value(), "HT7 a USB stick is no board");
    check (! readDrive (drive ("text", "Board: none\n")).has_value(), "HT8 nor is a text file without a board");

    // Writing: the board takes the file, starts anew, and its drive is gone
    struct Board : juce::Thread
    {
        Board (juce::File r, size_t s) : juce::Thread ("made-up board"), root (std::move (r)), size (s) { startThread(); }
        ~Board() override { stopThread (2000); }
        void run() override
        {
            while (! threadShouldExit())
            {
                for (const auto& file : root.findChildFiles (juce::File::findFiles, false, "*.UF2"))
                    if (file.getSize() == (juce::int64) size && file.loadFileAsData (taken) && taken.getSize() == size)
                    {
                        infoFileOf (root).deleteFile();
                        return;
                    }
                wait (20);
            }
        }
        juce::File root;
        size_t size;
        juce::MemoryBlock taken;
    };
    if (sense.has_value())
    {
        juce::String error;
        {
            Board board (sense->root, unit.getSize());
            error = write (*sense, Role::headUnit, 5000, [] { return false; });
            board.stopThread (2000);
            check (error.isEmpty() && board.taken == unit, "HT9 a board that restarts has taken the whole file" + (error.isEmpty() ? juce::String() : " (" + error + ")"));
        }
        infoFileOf (sense->root).replaceWithText (lines + "Seeed_XIAO_nRF52840_Sense\r\n");
        check (write (*sense, Role::dongle, 400, [] { return false; }).isNotEmpty(), "HT10 one that stays in setup mode has not");
    }
    check (write ({ scratch.getChildFile ("not there"), "x", true, true }, Role::dongle, 400, [] { return false; }).isNotEmpty(),
           "HT11 a drive that has gone before is an error");

    // What is said afterwards
    const auto version = bundledVersion();
    const auto receiver = [] (bool ready, int sessions, const juce::String& v, std::vector<Receiver::Unit> units)
    {
        Receiver r;
        r.ready = ready;
        r.sessions = sessions;
        r.version = v;
        r.units = std::move (units);
        return r;
    };
    uint16_t found = 0;
    const auto none = receiver (false, 1, {}, {});
    check (judge (Role::dongle, none, receiver (true, 2, version, {}), 3000, found) == Outcome::works, "HT12 a dongle that answers works");
    check (judge (Role::dongle, receiver (true, 1, version, {}), receiver (true, 1, version, {}), 3000, found) == Outcome::wait, "HT13 but not by the answer of one that was there before");
    check (judge (Role::dongle, none, none, 26000, found) == Outcome::dongleSilent, "HT14 one that does not answer is said to be silent");
    check (judge (Role::dongle, none, receiver (true, 2, "0.1.0", {}), 26000, found) == Outcome::otherDongle, "HT15 another dongle is not taken for it");

    const auto old = receiver (true, 1, version, { { 0x21F7, version, true }, { 0x79D0, version, false } });
    check (judge (Role::headUnit, old, old, 3000, found) == Outcome::wait, "HT16 a unit that was heard all the time is not the new one");
    const bool works = judge (Role::headUnit, old, receiver (true, 1, version, { { 0x21F7, version, true }, { 0x79D0, version, true } }), 3000, found) == Outcome::works;
    check (works && unitName (found) == "79D0", "HT17 the one that begins to be heard is, and is named (" + unitName (found) + ")");
    check (judge (Role::headUnit, old, receiver (true, 1, version, { { 0x21F7, version, true }, { 0x79D0, {}, true } }), 3000, found) == Outcome::wait,
           "HT18 not before it has said its version");
    check (judge (Role::headUnit, old, old, 21000, found) == Outcome::unitSilent, "HT19 one that is not heard is said to be silent");
    const auto oldDongle = receiver (true, 1, "0.2.0", {});
    check (judge (Role::headUnit, oldDongle, oldDongle, 21000, found) == Outcome::unitSilentOldDongle, "HT20 and that the dongle has other firmware, if it has");
    check (judge (Role::headUnit, none, none, 100, found) == Outcome::notChecked, "HT21 without a dongle there is nothing to check it with");
    check (judge (Role::headUnit, none, receiver (true, 2, version, { { 0x21F7, version, true } }), 9000, found) == Outcome::notChecked,
           "HT22 nor can the new one be told when the dongle comes later");
    check (unitName (0x0A1) == "00A1", "HT23 a name has four characters");

    // The thread that looks and writes ends when it is told to
    const auto began = juce::Time::getMillisecondCounter();
    {
        Worker worker;
        worker.start();
        juce::Thread::sleep (300);
        check (! worker.isWriting() && ! worker.takeResult().has_value(), "HT24 nothing is written without being asked for");
    }
    check (juce::Time::getMillisecondCounter() - began < 5000, "HT25 the search ends with the window");
}

} // namespace HeadTrackerBoardsSelfTest
