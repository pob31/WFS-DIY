#pragma once

#include <JuceHeader.h>
#include "HeadTrackerFirmwareData.h"
#include <functional>
#include <mutex>
#include <optional>
#include <set>
#include <vector>

/**
 * HeadTrackerBoards
 *
 * Makes a new XIAO nRF52840 Sense into the dongle or a head unit of the USB
 * head tracker. Its reset button pressed twice, the board is a small USB drive
 * (UF2 bootloader) with a text file that says what it is; a .uf2 file written
 * to it goes into its flash, and the board starts anew and the drive is gone.
 *
 * Nothing here knows the window (HeadTrackerSetupWindow): what is found, what
 * was written and what the dongle then says are judged on values, and tested on
 * a folder in the place of a drive (WFS_TEST_HEADTRACK_SETUP).
 */
namespace HeadTrackerBoards
{

enum class Role { dongle, headUnit };

inline juce::String bundledVersion()
{
    using namespace HeadTrackerFirmwareData;
    return juce::String (versionMajor) + "." + juce::String (versionMinor) + "." + juce::String (versionPatch);
}

inline uint32_t crc32 (const juce::MemoryBlock& data)
{
    uint32_t crc = 0xFFFFFFFFu;
    for (const auto byte : data)
    {
        crc ^= (uint8_t) byte;
        for (int bit = 0; bit < 8; ++bit)
            crc = (crc >> 1) ^ ((crc & 1u) != 0 ? 0xEDB88320u : 0u);
    }
    return ~crc;
}

/** The .uf2 file of a role, as it was released. Empty if the data is damaged. */
inline juce::MemoryBlock makeUf2 (Role role)
{
    const auto& source = role == Role::dongle ? HeadTrackerFirmwareData::dongle : HeadTrackerFirmwareData::headUnit;

    juce::MemoryOutputStream packed;
    for (auto* piece = source.base64; *piece != nullptr; ++piece)
        if (! juce::Base64::convertFromBase64 (packed, *piece))
            return {};

    juce::MemoryInputStream input (packed.getData(), packed.getDataSize(), false);
    juce::GZIPDecompressorInputStream unpacker (&input, false, juce::GZIPDecompressorInputStream::zlibFormat, source.size);
    juce::MemoryBlock image ((size_t) source.size, true);
    if (unpacker.read (image.getData(), source.size) != source.size)
        return {};

    constexpr int payload = 256;
    const int blocks = source.size / payload;
    juce::MemoryOutputStream uf2;
    for (int n = 0; n < blocks; ++n)
    {
        for (const auto word : { 0x0A324655u, 0x9E5D5157u, 0x2000u, source.address + (uint32_t) (n * payload),
                                 (uint32_t) payload, (uint32_t) n, (uint32_t) blocks, 0xADA52840u /* nRF52840 */ })
            uf2.writeInt ((int) word);
        uf2.write (juce::addBytesToPointer (image.getData(), n * payload), (size_t) payload);
        uf2.writeRepeatedByte (0, 512 - 32 - payload - 4);
        uf2.writeInt (0x0AB16F30);
    }

    auto result = uf2.getMemoryBlock();
    return crc32 (result) == source.uf2Crc32 ? result : juce::MemoryBlock();
}

//==============================================================================
/** A board in setup mode. */
struct Drive
{
    juce::File root;
    juce::String boardId;
    bool isXiao = false;              // a XIAO nRF52840, and no other board with such a drive
    bool hasMotionSensor = false;     // the "Sense": without it, a dongle only

    bool operator== (const Drive& other) const { return root == other.root && boardId == other.boardId; }
};

inline juce::File infoFileOf (const juce::File& root)   { return root.getChildFile ("INFO_UF2.TXT"); }

/** What lies at `root`, if it is a board in setup mode. */
inline std::optional<Drive> readDrive (const juce::File& root)
{
    const auto info = infoFileOf (root);
    if (! info.existsAsFile() || info.getSize() > 4096)
        return {};

    Drive drive;
    drive.root = root;
    for (const auto& line : juce::StringArray::fromLines (info.loadFileAsString()))
        if (line.startsWithIgnoreCase ("Board-ID:"))
            drive.boardId = line.fromFirstOccurrenceOf (":", false, false).trim();
    if (drive.boardId.isEmpty())
        return {};

    drive.isXiao = drive.boardId.containsIgnoreCase ("xiao") && drive.boardId.containsIgnoreCase ("nrf52840");
    drive.hasMotionSensor = drive.isXiao && drive.boardId.containsIgnoreCase ("sense");
    return drive;
}

/** Where the system puts a USB drive. */
inline juce::Array<juce::File> possibleRoots()
{
    juce::Array<juce::File> roots;
   #if JUCE_WINDOWS
    juce::File::findFileSystemRoots (roots);
    for (int i = roots.size(); --i >= 0;)
        if (! roots.getReference (i).isOnRemovableDrive() || roots.getReference (i).isOnCDRomDrive())
            roots.remove (i);
   #elif JUCE_MAC
    roots = juce::File ("/Volumes").findChildFiles (juce::File::findDirectories, false);
   #else
    for (const auto* base : { "/media", "/run/media" })
        for (const auto& first : juce::File (base).findChildFiles (juce::File::findDirectories, false))
        {
            roots.add (first);
            roots.addArray (first.findChildFiles (juce::File::findDirectories, false));
        }
   #endif
    return roots;
}

/** Writes the firmware of `role` to a board, and waits until its drive has gone.
    Empty when that went well, or else what stood in the way.

    Gone is the sign: the board takes the last block and starts anew at once,
    and the system may report that as an error of the file it was writing. What
    it has not taken whole, it does not start: the drive stays. */
inline juce::String write (const Drive& drive, Role role, int waitMs, const std::function<bool()>& shouldStop)
{
    const auto uf2 = makeUf2 (role);
    if (uf2.isEmpty())
        return "damaged firmware data";

    const auto target = drive.root.getChildFile ("HTKFIRM.UF2");
    juce::String error;
    {
        juce::FileOutputStream out (target);
        if (out.failedToOpen())
            return out.getStatus().getErrorMessage();
        out.setPosition (0);
        if (! out.write (uf2.getData(), uf2.getSize()))
            error = out.getStatus().getErrorMessage();
        out.flush();
        if (error.isEmpty() && out.getStatus().failed())
            error = out.getStatus().getErrorMessage();
    }

    for (const auto until = juce::Time::getMillisecondCounter() + (uint32_t) waitMs;;)
    {
        if (! infoFileOf (drive.root).existsAsFile())
            return {};
        if (shouldStop() || (int) (until - juce::Time::getMillisecondCounter()) <= 0)
            break;
        juce::Thread::sleep (100);
    }
    return error.isNotEmpty() ? error : juce::String ("the board did not start with it");
}

//==============================================================================
/** What the app hears of the tracker's boards, when it asks. */
struct Receiver
{
    struct Unit
    {
        uint16_t id = 0;
        juce::String version;         // empty: not said yet
        bool live = false;            // heard within the last moments
    };

    bool enabled = true;              // off by a setting
    bool ready = false;               // a dongle answers
    bool otherProtocol = false;       // one is there that this app cannot talk to
    int sessions = 0;                 // how many times one has answered
    juce::String version;             // of the dongle
    std::vector<Unit> units;

    bool hears (uint16_t id) const
    {
        for (const auto& unit : units)
            if (unit.id == id)
                return unit.live;
        return false;
    }
};

inline juce::String unitName (uint16_t id)   { return juce::String::toHexString ((int) id).paddedLeft ('0', 4).toUpperCase(); }

enum class Outcome
{
    wait,
    works,               // the board answers, or is heard, with the firmware that was written
    notChecked,          // written; there is no dongle to hear it with
    otherDongle,         // a dongle answers, with other firmware than was written
    dongleSilent,
    unitSilent,
    unitSilentOldDongle  // the dongle has other firmware than the unit: they do not hear each other
};

/** After a board was written: does it work? `before` is what was heard when the
    writing began: the board was in setup mode then, and sent nothing. */
inline Outcome judge (Role role, const Receiver& before, const Receiver& now, int elapsedMs, uint16_t& unit)
{
    const auto wanted = bundledVersion();

    if (role == Role::dongle)
    {
        if (! now.enabled)
            return Outcome::notChecked;
        // (not the answer of a dongle that was there all the time)
        const bool answered = now.ready && (! before.ready || now.sessions != before.sessions);
        if (answered && now.version == wanted)
            return Outcome::works;
        if (elapsedMs < 25000)
            return Outcome::wait;
        return now.ready && now.version != wanted ? Outcome::otherDongle : Outcome::dongleSilent;
    }

    // (without a dongle at the start, a unit that is heard now may have been
    // there all the time)
    if (! now.enabled || ! before.ready || (! now.ready && elapsedMs > 6000))
        return Outcome::notChecked;
    for (const auto& heard : now.units)
        if (now.ready && heard.live && heard.version == wanted && ! before.hears (heard.id))
        {
            unit = heard.id;
            return Outcome::works;
        }
    if (elapsedMs < 20000)
        return Outcome::wait;
    return now.version == wanted ? Outcome::unitSilent : Outcome::unitSilentOldDongle;
}

//==============================================================================
/** Looks for boards, and writes to one, off the message thread: a drive that is
    being pulled out can hold up whoever asks it. Runs while the window is open. */
class Worker : private juce::Thread
{
public:
    Worker() : juce::Thread ("Head tracker boards") {}
    ~Worker() override { stop(); }

    void start()   { startThread(); }

    /** (A writing that has begun is finished: a few seconds.) */
    void stop()    { stopThread (30000); }

    std::vector<Drive> getDrives() const
    {
        const std::lock_guard<std::mutex> lock (mutex);
        return drives;
    }

    /** False while another writing runs. */
    bool beginWriting (const Drive& drive, Role role)
    {
        const std::lock_guard<std::mutex> lock (mutex);
        if (job.has_value())
            return false;
        job = Job { drive, role, {}, false };
        notify();
        return true;
    }

    bool isWriting() const
    {
        const std::lock_guard<std::mutex> lock (mutex);
        return job.has_value();
    }

    /** Once after each writing: what stood in the way, empty if nothing did. */
    std::optional<juce::String> takeResult()
    {
        const std::lock_guard<std::mutex> lock (mutex);
        if (! job.has_value() || ! job->done)
            return {};
        auto error = job->error;
        job.reset();
        return error;
    }

private:
    struct Job { Drive drive; Role role; juce::String error; bool done; };

    void run() override
    {
        while (! threadShouldExit())
        {
            std::optional<Job> next;
            {
                const std::lock_guard<std::mutex> lock (mutex);
                if (job.has_value() && ! job->done)
                    next = job;
            }

            if (next.has_value())
            {
                const auto error = write (next->drive, next->role, 20000, [this] { return threadShouldExit(); });
                const std::lock_guard<std::mutex> lock (mutex);
                drives.clear();
                job->error = error;
                job->done = true;
            }
            else
            {
                look();
                wait (600);
            }
        }
    }

    void look()
    {
        std::vector<Drive> found;
        for (const auto& root : possibleRoots())
        {
            if (threadShouldExit())
                return;
            if (slow.count (root.getFullPathName()) > 0)
                continue;

            const auto began = juce::Time::getMillisecondCounter();
            if (const auto drive = readDrive (root))
                found.push_back (*drive);
            else if (juce::Time::getMillisecondCounter() - began > 2000)
                slow.insert (root.getFullPathName());     // a network drive that does not answer: not again
        }

        const std::lock_guard<std::mutex> lock (mutex);
        drives = std::move (found);
    }

    mutable std::mutex mutex;
    std::vector<Drive> drives;
    std::optional<Job> job;
    std::set<juce::String> slow;      // this thread only

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Worker)
};

} // namespace HeadTrackerBoards
