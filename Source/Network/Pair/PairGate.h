#pragma once

#include <JuceHeader.h>
#include <atomic>
#include <cstring>
#include <deque>
#include <functional>

#include "../OSCProtocolTypes.h"

/**
    The gate and the hold of a processor that follows the other one. Stage R2
    of Documentation/redundancy-plan.md.

    THE GATE stands between the receiving threads and the ingest queue. While
    this machine follows, what the controllers send it directly is not acted
    on: the main's stream is (stage R3). It is kept for a few seconds in a
    ring, so that the day the main falls silent, what arrived since its last
    frame is acted on after all: the controllers sent it to both machines, and
    only this one is left to hear it.

    THE HOLD is the same idea on the way out: a machine that does not send
    says nothing to its targets, except the few words that keep a tablet's
    path proven (sendsWhileHolding).

    The gate is closed while the machine FOLLOWS, the hold is on whenever it
    does not SEND: a backup that waits for a main it has never seen acts on
    what it is sent, as a processor alone would, and says nothing.

    WHAT THE STREAM BRINGS LEAVES THE RING (stage R3). The controllers send
    each message to both machines; the leader acts on its copy and sends a
    record of it down the link. The follower takes its own copy out of the
    ring when the record comes (stream), with what the same sender sent before
    it: the leader acts in the order of arrival, so those were acted on, or
    replaced by a newer value. What is left in the ring is what the leader has
    not been seen to act on, and that is what goes by when the gate opens.
*/
namespace Pair
{

/** Whether a message goes out from a machine that holds: the tablets'
    handshake, so that the path to it is proven before it is needed, and the
    operator's own "find device". */
inline bool sendsWhileHolding (const juce::String& address)
{
    // (/remote/pair: what this machine is in its pair, for a tablet that
    // listens to both and shows the one that sends)
    return address == "/remote/ping" || address == "/remote/heartbeat" || address == "/remote/pair"
        || address == "/remote/disconnect" || address == "/findDevice";
}

class Gate
{
public:
    Gate() = default;

    using ConnectionMode = WFSNetwork::ConnectionMode;

    /** Where a datagram goes when the gate lets it by: the ingest queue. */
    using Pass = std::function<void (juce::MemoryBlock data, juce::String senderIP, int port,
                                     ConnectionMode transport, int senderPort)>;

    /** Set once, before any thread receives. */
    void setPass (Pass toUse)               { pass = std::move (toUse); }

    /** This computer's own addresses. A controller on one of the two
        computers is seen under a loopback address by the machine it runs on
        and under a network address by the other: for telling whose copy a
        record stands for, everything local is one sender. */
    void setLocalAddresses (const juce::StringArray& addresses)
    {
        const juce::ScopedLock sl (lock);
        localAddresses = addresses;
    }

    /** The addresses of the computer whose stream this is: the one the link runs
        over and the one its controllers use may be two networks. A controller
        that runs on it is one sender, whichever of them it was seen under. */
    void setLeaderAddresses (const juce::StringArray& addresses)
    {
        const juce::ScopedLock sl (lock);
        leaderAddresses = addresses;
    }

    /** How long a held datagram is kept: the silence that loses the link,
        and some more. */
    void setKeepMs (int ms) noexcept        { keepMs.store (juce::jmax (1000, ms)); }

    /** Closed, or opening: what arrives still goes to the ring. */
    bool isClosed() const noexcept          { return closed.load(); }

    /** Between open() and the last of what it left to go by. */
    bool isDraining() const noexcept        { return draining.load(); }

    /** Any receiving thread. */
    void receive (juce::MemoryBlock data, juce::String senderIP, int port,
                  ConnectionMode transport, int senderPort = 0)
    {
        receiveAt (juce::Time::getMillisecondCounter(), std::move (data), std::move (senderIP),
                   port, transport, senderPort);
    }

    /** The same with the clock given, for the self-test. */
    void receiveAt (juce::uint32 nowMs, juce::MemoryBlock data, juce::String senderIP, int port,
                    ConnectionMode transport, int senderPort = 0)
    {
        if (closed.load())
        {
            const juce::ScopedLock sl (lock);

            // Again, under the lock: open() empties the ring and opens under it,
            // so nothing lands in a ring that has been emptied for good
            if (closed.load()
                && ! passesWhileClosed (static_cast<const char*> (data.getData()), static_cast<int> (data.getSize())))
            {
                // A controller that sends its cues' messages in bundles: the
                // command goes by, on its own, the rest is held. (Acted on again
                // from the ring, it is refused: the seat has just changed.)
                if (pass)
                    for (auto& command : commandsIn (static_cast<const char*> (data.getData()), static_cast<int> (data.getSize())))
                        pass (std::move (command), senderIP, port, transport, senderPort);

                hold (nowMs, std::move (data), std::move (senderIP), port, transport, senderPort);
                return;
            }
        }
        else if (earlyCount.load() > 0)
        {
            // Just opened: the copy of something that came by the other
            // machine's record, and was acted on, can still be on its way
            const juce::ScopedLock sl (lock);
            if (wasEarly (nowMs, data, senderOf (senderIP)))
                return;
        }

        if (pass)
            pass (std::move (data), std::move (senderIP), port, transport, senderPort);
    }

    /** A record of the leader's stream, on the link's thread: its bytes are
        what one of the controllers sent both machines. Taken only while the
        gate is closed and not opening, which is exactly while this machine
        follows; `take` is then called, under the gate's lock, to hand the
        record on: nothing can open the gate between the two. The copy this
        machine holds leaves the ring, with what the same address sent before
        it. Returns whether the record was taken. */
    template <typename Take>
    bool stream (const void* bytes, size_t numBytes, const juce::String& senderIP, juce::uint32 nowMs, Take&& take)
    {
        const juce::ScopedLock sl (lock);

        if (! closed.load() || draining.load())
            return false;

        confirm (bytes, numBytes, senderIP, nowMs);
        take();
        return true;
    }

    juce::uint64 getConfirmedTotal() const noexcept     { return confirmedTotal.load(); }

    /** A machine that begins to follow still has in its queue what arrived
        just before its gate closed. That is not acted on: it goes to the ring
        as if it had just arrived, and the new leader's stream brings it. (The
        new leader acts on its own copy and streams it; acted on here too, it
        would be acted on twice.) Message thread, for an item about to be
        dispatched. Returns whether it was held back. */
    bool takeBack (const juce::MemoryBlock& data, const juce::String& senderIP, int port,
                   ConnectionMode transport, int senderPort)
    {
        if (! closed.load())
            return false;

        const juce::ScopedLock sl (lock);

        if (! closed.load() || draining.load()
            || passesWhileClosed (static_cast<const char*> (data.getData()), static_cast<int> (data.getSize())))
            return false;

        hold (juce::Time::getMillisecondCounter(), data, senderIP, port, transport, senderPort);
        return true;
    }

    /** From now on, what arrives is held. What still waited to go by after
        an open() stays held with it. */
    void close()
    {
        const juce::ScopedLock sl (lock);
        draining.store (false);
        closed.store (true);
        early.clear();
        earlyCount.store (0);
    }

    /** Begins to open the gate. What was held before `sinceMs` (the clock of
        juce::Time::getMillisecondCounter) is forgotten; the rest waits to go
        by, oldest first, as pump() is called. Until the last of it has gone,
        what arrives goes to the ring behind it: nothing overtakes. Returns how
        many wait; with none, the gate is open on return.

        lostSome: whether something that should have waited is gone already,
        for want of room or because it was taken for too old. */
    int open (juce::uint32 sinceMs, bool* lostSome = nullptr, bool evenWithNoneWaiting = false)
    {
        const juce::ScopedLock sl (lock);

        // Signed: the counter wraps, and the two can be either way round.
        // The ring is in the order of arrival, so the older ones are its head.
        while (! ring.empty() && static_cast<juce::int32> (ring.front().arrivedMs - sinceMs) < 0)
        {
            ringBytes -= ring.front().data.getSize();
            ring.pop_front();
        }

        if (lostSome != nullptr)
            *lostSome = hasForgotten && static_cast<juce::int32> (newestForgottenMs - sinceMs) >= 0;
        hasForgotten = false;       // (`early` stays: those copies may still come, see receiveAt)

        // evenWithNoneWaiting: the caller has something of its own to let by
        // first (the stream's records still in their queue), and the gate
        // stays closed until its first pump() that is given room
        const int waiting = static_cast<int> (ring.size());
        const bool stays = waiting > 0 || evenWithNoneWaiting;
        draining.store (stays);
        closed.store (stays);
        return waiting;
    }

    /** Lets by up to `most` of what waits since open(), oldest first; the gate
        is open once nothing waits. Returns how many went by. The caller paces
        it on what the queue behind can take: all at once, a long silence's
        worth would overrun it and lose its newest. */
    int pump (int most)
    {
        const juce::ScopedLock sl (lock);
        if (! draining.load() || most <= 0)
            return 0;

        int gone = 0;
        while (gone < most && ! ring.empty())
        {
            auto& item = ring.front();
            ringBytes -= item.data.getSize();
            if (pass)
                pass (std::move (item.data), std::move (item.senderIP), item.port, item.transport, item.senderPort);
            ring.pop_front();
            ++gone;
        }

        if (ring.empty())
        {
            draining.store (false);
            closed.store (false);
        }

        replayedTotal += static_cast<juce::uint64> (gone);
        return gone;
    }

    /** How many are held now. */
    int getNumHeld() const
    {
        const juce::ScopedLock sl (lock);
        return static_cast<int> (ring.size());
    }

    juce::uint64 getHeldTotal() const noexcept      { return heldTotal.load(); }
    juce::uint64 getReplayedTotal() const noexcept  { return replayedTotal.load(); }
    /** Held datagrams that went for want of room, younger than the time kept. */
    juce::uint64 getForgottenTotal() const noexcept { return forgottenTotal.load(); }

    /** What a machine that follows still hears for itself: a tablet's answers
        to its handshake, and the commands that belong to the machine (wire W2).
        A bundle does not pass; the commands in it do (commandsIn). */
    static bool passesWhileClosed (const char* data, int size) noexcept
    {
        static constexpr const char* exact[] = { "/remote/pong", "/remote/heartbeatAck", "/remote/disconnect" };

        for (const auto* address : exact)
        {
            const int length = static_cast<int> (std::strlen (address));
            if (size > length && std::memcmp (data, address, static_cast<size_t> (length)) == 0 && data[length] == 0)
                return true;
        }

        static constexpr const char prefix[] = "/wfs/pair/";
        const int prefixLength = static_cast<int> (sizeof (prefix)) - 1;
        return size > prefixLength && std::memcmp (data, prefix, static_cast<size_t> (prefixLength)) == 0;
    }

    /** The messages under /wfs/pair/ of a bundle, as they stand in it. */
    static std::vector<juce::MemoryBlock> commandsIn (const char* data, int size, int depth = 0)
    {
        std::vector<juce::MemoryBlock> found;
        if (depth > 4 || size < 16 || std::memcmp (data, "#bundle", 8) != 0)
            return found;

        for (int at = 16; at + 4 <= size;)
        {
            const auto length = juce::ByteOrder::bigEndianInt (data + at);
            at += 4;
            if (length == 0 || length > static_cast<juce::uint32> (size - at))
                break;
            const auto* element = data + at;
            const int elementSize = static_cast<int> (length);
            if (elementSize > 10 && std::memcmp (element, "/wfs/pair/", 10) == 0)
                found.emplace_back (element, static_cast<size_t> (elementSize));
            else if (*element == '#')
                for (auto& inner : commandsIn (element, elementSize, depth + 1))
                    found.push_back (std::move (inner));
            at += elementSize;
        }
        return found;
    }

    static constexpr size_t maxHeld = 8192;                     // datagrams
    static constexpr size_t maxHeldBytes = 8 * 1024 * 1024;

private:
    struct Held
    {
        juce::MemoryBlock data;
        juce::String senderIP;
        juce::String sender;        // senderOf (senderIP): for telling whose copy a record stands for
        int port = 0;
        int senderPort = 0;
        ConnectionMode transport = ConnectionMode::UDP;
        juce::uint32 arrivedMs = 0;
    };

    static juce::uint64 hashOf (const void* bytes, size_t numBytes, const juce::String& senderIP) noexcept
    {
        // FNV-1a over the sender and the bytes
        juce::uint64 h = 1469598103934665603ull;
        auto mix = [&h] (const unsigned char* p, size_t n)
        {
            for (size_t i = 0; i < n; ++i)
            {
                h ^= p[i];
                h *= 1099511628211ull;
            }
        };
        const auto ip = senderIP.toRawUTF8();
        mix (reinterpret_cast<const unsigned char*> (ip), std::strlen (ip));
        mix (static_cast<const unsigned char*> (bytes), numBytes);
        return h;
    }

    // Under the lock. Who sent it, for telling copies from records: see setLocalAddresses
    juce::String senderOf (const juce::String& senderIP) const
    {
        if (senderIP.startsWith ("127.") || localAddresses.contains (senderIP))
            return "127.0.0.1";
        return leaderAddresses.contains (senderIP) ? leaderAddresses[0] : senderIP;
    }

    // Under the lock: everything in the ring from that sender
    void forgetAllFrom (const juce::String& sender)
    {
        for (auto it = ring.begin(); it != ring.end();)
        {
            if (it->sender == sender)
            {
                ringBytes -= it->data.getSize();
                ++confirmedTotal;
                it = ring.erase (it);
            }
            else
                ++it;
        }
    }

    // Under the lock
    void confirm (const void* bytes, size_t numBytes, const juce::String& fromIP, juce::uint32 nowMs)
    {
        const auto senderIP = senderOf (fromIP);

        // The FIRST copy with these bytes from that address: two equal steps
        // are two records, and each takes one copy out
        size_t found = ring.size();
        for (size_t i = 0; i < ring.size(); ++i)
        {
            const auto& item = ring[i];
            if (item.data.getSize() == numBytes && item.sender == senderIP
                && std::memcmp (item.data.getData(), bytes, numBytes) == 0)
            {
                found = i;
                break;
            }
        }

        if (found == ring.size())
        {
            // The record got here before this machine's own copy did: that
            // copy is taken out when it arrives (hold), for a short while
            while (! early.empty() && (early.size() >= maxEarly
                                       || static_cast<juce::int32> (nowMs - early.front().ms) > earlyKeepMs))
                early.pop_front();
            early.push_back ({ hashOf (bytes, numBytes, senderIP), nowMs });
            earlyCount.store (static_cast<int> (early.size()));
            return;
        }

        // That copy, and what the same address sent before it
        size_t kept = 0;
        for (size_t i = 0; i <= found; ++i)
        {
            if (ring[i].sender == senderIP)
            {
                ringBytes -= ring[i].data.getSize();
                ++confirmedTotal;
            }
            else
            {
                if (kept != i)
                    ring[kept] = std::move (ring[i]);
                ++kept;
            }
        }

        // The ones kept are at the head; close the gap behind them
        if (kept <= found)
            ring.erase (ring.begin() + static_cast<std::ptrdiff_t> (kept), ring.begin() + static_cast<std::ptrdiff_t> (found + 1));
    }

    // Under the lock
    /** Whether this is the copy of a record that came before it. Under the lock. */
    bool wasEarly (juce::uint32 nowMs, const juce::MemoryBlock& data, const juce::String& sender)
    {
        while (! early.empty() && static_cast<juce::int32> (nowMs - early.front().ms) > earlyKeepMs)
            early.pop_front();

        bool was = false;
        if (! early.empty())
        {
            const auto h = hashOf (data.getData(), data.getSize(), sender);
            for (auto it = early.begin(); it != early.end(); ++it)
                if (it->hash == h)
                {
                    early.erase (it);
                    ++confirmedTotal;
                    if (closed.load() && ! draining.load())
                        forgetAllFrom (sender);
                    was = true;
                    break;
                }
        }
        earlyCount.store (static_cast<int> (early.size()));
        return was;
    }

    void hold (juce::uint32 nowMs, juce::MemoryBlock data, juce::String senderIP, int port,
               ConnectionMode transport, int senderPort)
    {
        const auto sender = senderOf (senderIP);

        // Already brought by the stream, a moment ago? Then what that sender
        // sent before it goes too, as when the record finds its copy here.
        if (wasEarly (nowMs, data, sender))
            return;

        // The oldest go: too old to be asked for, or more than the ring takes.
        // Not by age once the gate is opening: what is left waits to go by.
        const auto keep = static_cast<juce::int32> (keepMs.load());
        while (! draining.load() && ! ring.empty() && static_cast<juce::int32> (nowMs - ring.front().arrivedMs) > keep)
            forgetOldest (false);

        const auto bytes = data.getSize();
        while (! ring.empty() && (ring.size() >= maxHeld || ringBytes + bytes > maxHeldBytes))
            forgetOldest (true);

        if (bytes > maxHeldBytes)
        {
            ++forgottenTotal;
            hasForgotten = true;
            newestForgottenMs = nowMs;
            return;
        }

        Held item;
        item.data = std::move (data);
        item.sender = sender;
        item.senderIP = std::move (senderIP);
        item.port = port;
        item.senderPort = senderPort;
        item.transport = transport;
        item.arrivedMs = nowMs;
        ring.push_back (std::move (item));
        ringBytes += bytes;
        ++heldTotal;
    }

    // Too old is the ring's ordinary life; no room is a loss, and counted.
    // Either way open() is told when what went was something it wanted.
    void forgetOldest (bool forRoom)
    {
        hasForgotten = true;
        newestForgottenMs = ring.front().arrivedMs;
        ringBytes -= ring.front().data.getSize();
        ring.pop_front();
        if (forRoom)
            ++forgottenTotal;
    }

    Pass pass;
    std::atomic<bool> closed { false };
    std::atomic<bool> draining { false };
    std::atomic<int> keepMs { 3000 };
    juce::StringArray localAddresses;       // under the lock, as the ring
    juce::StringArray leaderAddresses;
    bool hasForgotten = false;
    juce::uint32 newestForgottenMs = 0;     // when the newest one that went had arrived

    juce::CriticalSection lock;
    std::deque<Held> ring;
    size_t ringBytes = 0;

    // Records that came before the copy they stand for
    struct Early { juce::uint64 hash; juce::uint32 ms; };
    static constexpr size_t maxEarly = 512;
    static constexpr juce::int32 earlyKeepMs = 300;
    std::deque<Early> early;
    std::atomic<int> earlyCount { 0 };

    std::atomic<juce::uint64> heldTotal { 0 }, replayedTotal { 0 }, forgottenTotal { 0 }, confirmedTotal { 0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Gate)
};

} // namespace Pair
