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
*/
namespace Pair
{

/** Whether a message goes out from a machine that holds: the tablets'
    handshake, so that the path to it is proven before it is needed, and the
    operator's own "find device". */
inline bool sendsWhileHolding (const juce::String& address)
{
    return address == "/remote/ping" || address == "/remote/heartbeat"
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
                hold (nowMs, std::move (data), std::move (senderIP), port, transport, senderPort);
                return;
            }
        }

        if (pass)
            pass (std::move (data), std::move (senderIP), port, transport, senderPort);
    }

    /** From now on, what arrives is held. What still waited to go by after
        an open() stays held with it. */
    void close()
    {
        const juce::ScopedLock sl (lock);
        draining.store (false);
        closed.store (true);
    }

    /** Begins to open the gate. What was held before `sinceMs` (the clock of
        juce::Time::getMillisecondCounter) is forgotten; the rest waits to go
        by, oldest first, as pump() is called. Until the last of it has gone,
        what arrives goes to the ring behind it: nothing overtakes. Returns how
        many wait; with none, the gate is open on return.

        lostSome: whether something that should have waited is gone already,
        for want of room or because it was taken for too old. */
    int open (juce::uint32 sinceMs, bool* lostSome = nullptr)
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
        hasForgotten = false;

        const int waiting = static_cast<int> (ring.size());
        draining.store (waiting > 0);
        closed.store (waiting > 0);
        return waiting;
    }

    /** Lets by up to `most` of what waits since open(), oldest first; the gate
        is open once nothing waits. Returns how many went by. The caller paces
        it on what the queue behind can take: all at once, a long silence's
        worth would overrun it and lose its newest. */
    int pump (int most)
    {
        const juce::ScopedLock sl (lock);
        if (! draining.load())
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
        A bundle never passes: none of these is sent in one. */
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

    static constexpr size_t maxHeld = 8192;                     // datagrams
    static constexpr size_t maxHeldBytes = 8 * 1024 * 1024;

private:
    struct Held
    {
        juce::MemoryBlock data;
        juce::String senderIP;
        int port = 0;
        int senderPort = 0;
        ConnectionMode transport = ConnectionMode::UDP;
        juce::uint32 arrivedMs = 0;
    };

    // Under the lock
    void hold (juce::uint32 nowMs, juce::MemoryBlock data, juce::String senderIP, int port,
               ConnectionMode transport, int senderPort)
    {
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
    bool hasForgotten = false;              // under the lock, as the ring
    juce::uint32 newestForgottenMs = 0;     // when the newest one that went had arrived

    juce::CriticalSection lock;
    std::deque<Held> ring;
    size_t ringBytes = 0;

    std::atomic<juce::uint64> heldTotal { 0 }, replayedTotal { 0 }, forgottenTotal { 0 };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Gate)
};

} // namespace Pair
