#pragma once

#include <JuceHeader.h>
#include <algorithm>
#include <atomic>
#include <functional>
#include <memory>
#include <vector>

#include "PairSeat.h"
#include "../../../spatcore/control/osc/OSCParser.h"
#include "../../../spatcore/control/osc/OSCSerializer.h"
#include "../../WFSLogger.h"

/**
    The connection between a main and a backup processor (wire W1 of
    Documentation/redundancy-plan.md).

    One TCP connection: the main listens, the backup dials, as with Go.dot's own
    pair. Each frame is a four-byte big-endian length and one OSC message, the
    framing of the app's TCP OSC (spatcore OSCTCPReceiver), on a port of its own
    so that nothing meant for the show is ever read here.

    The thread only moves frames. What they mean is PairManager's.

    NOTHING IS WRITTEN FROM THE CALLER'S THREAD. send() leaves the frame for a
    writer thread of the link's own, which offers it to the socket until all
    of it is taken. A machine that reads slowly, or has stopped reading
    (frozen, suspended, its cable half out) lets the system's send buffer
    fill: the caller must neither wait for it nor lose the frame, and a backup
    that froze must never hold the main's message thread up.
*/
namespace Pair
{

class Link : private juce::Thread
{
public:
    static constexpr int protocolVersion = 1;
    static constexpr int defaultPort = 8002;
    static constexpr int maxFrameBytes = 4 << 20;      // a snapshot's file, packed, is the largest thing sent

    Link() : juce::Thread ("Pair link"), writer (*this)
    {
        // Made here, on the thread that builds the link: the first weak
        // reference sets up what the others share, and the link's own thread
        // takes them from then on
        const juce::WeakReference<Link> first (this);
    }

    ~Link() override
    {
        stop();
        masterReference.clear();
    }

    /** A numeric IPv4 address, with or without ":port". Names are not taken: a
        name that does not resolve holds the link's thread up for seconds at a
        time, beyond what stop() will wait for. */
    static bool isNumericAddress (const juce::String& peer)
    {
        const auto host = peer.upToLastOccurrenceOf (":", false, false).trim();
        const auto parts = juce::StringArray::fromTokens (host, ".", "");

        if (parts.size() != 4)
            return false;

        for (const auto& part : parts)
            if (part.isEmpty() || ! part.containsOnly ("0123456789") || part.getIntValue() > 255)
                return false;

        if (peer.containsChar (':'))
        {
            const auto portText = peer.fromLastOccurrenceOf (":", false, false).trim();
            return portText.isNotEmpty() && portText.containsOnly ("0123456789")
                   && portText.getIntValue() > 0 && portText.getIntValue() <= 65535;
        }

        return true;
    }

    /** A main listens on `port`; with addresses in `peers` it takes a connection
        from those only (its backup's), with none from whoever asks. A backup
        dials each of `peers` in turn, "address" or "address:port", until one
        answers: two network paths to one main. */
    void start (Role roleToPlay, const juce::StringArray& peerAddresses, int portToUse)
    {
        stop();

        role = roleToPlay;
        peers = peerAddresses;
        port = portToUse;

        if (role == Role::none)
            return;

        startThread();
        writer.startThread();
    }

    void stop()
    {
        signalThreadShouldExit();
        writer.signalThreadShouldExit();

        {
            const juce::ScopedLock lock (socketLock);
            if (listener != nullptr)   listener->close();     // lets waitForNextConnection return
            if (socket != nullptr)     socket->close();       // and a write that waits
        }

        writer.notify();
        writer.stopThread (4000);
        stopThread (4000);

        {
            const juce::ScopedLock lock (socketLock);
            socket.reset();
            listener.reset();
            connected = false;
        }

        const juce::ScopedLock lock (outboxLock);
        outbox.clear();
    }

    bool isConnected() const noexcept { return connected.load(); }

    juce::String getPeerAddress() const
    {
        const juce::ScopedLock lock (socketLock);
        return peerAddress;
    }

    /** Ends the connection there is, so that the next one can be taken: the other
        machine has been silent for too long and a pulled cable tells TCP nothing. */
    void dropConnection (const char* why = "asked to")
    {
        const juce::ScopedLock lock (socketLock);
        if (socket != nullptr)
        {
            droppedBecause = why;       // read by the link's thread when its wait fails
            socket->close();
        }
    }

    /** From any thread, and never waits: the frame is left for the writer.
        `connection` is the one it is meant for (currentConnection, or the number
        the caller was told); a frame for a connection that is gone is not sent
        on the next. False when there is no such connection, or no room. */
    bool send (const juce::OSCMessage& message, int connection)
    {
        const auto body = spatcore::control::osc::OSCSerializer::serializeMessage (message);
        return sendFrame (body.getData(), body.getSize(), connection);
    }

    /** The same for a frame built by hand: one OSC message's bytes. */
    bool sendFrame (const void* body, size_t bodySize, int connection)
    {
        if (bodySize == 0 || bodySize > static_cast<size_t> (maxFrameBytes))
            return false;

        bool full = false;
        {
            const juce::ScopedLock lock (outboxLock);

            // Under the lock: three threads leave frames here, and one that
            // was held up with a frame for a connection that has ended must
            // not empty what the next connection has left since (its hello)
            if (connection != connectionSerial.load())
                return false;

            if (outboxFor != connection)
            {
                outbox.clear();         // what waited was for a connection that is gone
                outboxFor = connection;
            }

            if (outbox.size() + bodySize + 4 > maxOutboxBytes)
            {
                // The other machine does not take what it is sent: it is out of
                // step by now whatever happens, and the link is made again
                outbox.clear();
                full = true;
            }
            else
            {
                // A vector: it grows by doubling, so a record costs its own
                // bytes and not a copy of everything that waits
                const auto size = static_cast<juce::uint32> (bodySize);
                const char length[4] = { static_cast<char> (size >> 24), static_cast<char> (size >> 16),
                                         static_cast<char> (size >> 8), static_cast<char> (size) };
                const auto* bytes = static_cast<const char*> (body);
                outbox.insert (outbox.end(), length, length + 4);
                outbox.insert (outbox.end(), bytes, bytes + bodySize);
            }
        }

        if (full)
        {
            WFSLogger::getInstance().logWarning ("Pair: the other computer does not take what it is sent ("
                                                 + juce::String (static_cast<int> (maxOutboxBytes >> 20)) + " MB waiting), link closed");
            dropConnection ("too much waiting to be sent");
            return false;
        }

        writer.notify();
        return true;
    }

    /** Each connection has a number of its own. What reaches the message thread
        says which connection it is from, since by then that one may be gone
        and another in its place. */
    int currentConnection() const noexcept { return connectionSerial.load(); }

    /** On the link's own thread, the moment a connection is made: the hello
        to send on it, as one OSC message's bytes. The hello does not wait for
        the message thread: a machine busy opening its show says who it is
        all the same, and the other one does not give up on it. */
    std::function<juce::MemoryBlock (int connection)> onHelloOnLinkThread;

    /** On the writer's thread, every beatIntervalMs while a connection is up:
        the beat to send. The beats do not wait for the message thread either:
        the link is lost when the computer or the network is, not when a
        window takes a second to lay itself out. */
    std::function<juce::MemoryBlock()> onBeatOnWriterThread;

    static constexpr int beatIntervalMs = 20;

    /** On the link's own thread, for every frame, before it is read as OSC:
        return true for one that is dealt with there from its bytes (the
        stream's records, of which there is one for every message of the show). */
    std::function<bool (const char* data, int size)> onRawFrameOnLinkThread;

    /** On the link's own thread, for every other frame, before anything else:
        return true for one that is dealt with there (the beats, which must be
        counted even while the message thread is held up). */
    std::function<bool (const juce::OSCMessage&)> onFrameOnLinkThread;

    /** On the message thread, in the order the frames came. */
    std::function<void (const juce::OSCMessage&, int connection)> onMessage;

    /** On the message thread: a connection was made, or the one there was ended. */
    std::function<void (bool connected, const juce::String& peer, int connection)> onConnection;

private:
    void run() override
    {
        std::unique_ptr<juce::StreamingSocket> next;
        int endedSerial = 0;            // a connection whose end is told once the next is in place
        juce::String endedPeer;

        while (! threadShouldExit())
        {
            if (next == nullptr)
                next = role == Role::main ? acceptOne() : dialOne (1000);

            if (next == nullptr)
            {
                wait (1000);
                continue;
            }

            juce::String peer;
            int serial = 0;
            {
                const juce::ScopedLock lock (socketLock);
                socket = std::shared_ptr<juce::StreamingSocket> (std::move (next));
                peerAddress = socket->getHostName();
                peer = peerAddress;
                serial = ++connectionSerial;
                connected = true;
            }

            const auto began = juce::Time::getMillisecondCounter();

            // The hello first, from here; the beats follow it from the writer
            if (onHelloOnLinkThread)
            {
                const auto hello = onHelloOnLinkThread (serial);
                sendFrame (hello.getData(), hello.getSize(), serial);
            }
            beatsFor.store (serial);

            if (endedSerial != 0)
            {
                notifyConnection (false, endedPeer, endedSerial);
                endedSerial = 0;
            }

            notifyConnection (true, peer, serial);
            endedBecause.clear();
            droppedBecause.store (nullptr);
            readFrames (serial);
            beatsFor.store (0);
            if (! threadShouldExit())
                WFSLogger::getInstance().logInfo ("Pair: the connection to " + peer + " ended: "
                                                  + (endedBecause.isNotEmpty() ? endedBecause : juce::String ("its reading stopped")));

            {
                const juce::ScopedLock lock (socketLock);
                connected = false;
                if (socket != nullptr)
                    socket->close();
                socket.reset();
            }

            const bool lasted = juce::Time::getMillisecondCounter() - began >= 2000;

            // A BREAK IS NOT A MACHINE LOST. The one that dials tries once
            // more, at once, before it tells of the end, and the one that
            // listens gives it the time to: when the other machine is there,
            // the end of the old connection is told with the new one in
            // place, and whoever hears of it can tell a mended break from a
            // lost machine without racing this thread. (A machine that is
            // gone refuses at once; one that is off is found by its silence,
            // long before its connection ends.)
            if (lasted && ! threadShouldExit())
                next = role == Role::backup ? dialOne (redialMs) : acceptOne (2 * redialMs);

            if (next != nullptr)
            {
                endedSerial = serial;
                endedPeer = peer;
                continue;
            }

            notifyConnection (false, peer, serial);

            // A connection that ended at once (a peer that was refused, something
            // else on that port) is not tried again in a tight loop
            if (! lasted)
                wait (1000);
        }
    }

    /** Waits for a connection: for good with a negative time, else for so long. */
    std::unique_ptr<juce::StreamingSocket> acceptOne (int waitMs = -1)
    {
        {
            const juce::ScopedLock lock (socketLock);

            if (listener == nullptr)
            {
                auto fresh = std::make_unique<juce::StreamingSocket>();

                if (! fresh->createListener (port))
                {
                    if (! listenFailureLogged)
                        WFSLogger::getInstance().logWarning ("Pair: cannot listen on TCP port " + juce::String (port)
                                                             + ", still trying");
                    listenFailureLogged = true;
                    return nullptr;
                }

                listenFailureLogged = false;
                listener = std::move (fresh);
            }
        }

        if (waitMs >= 0 && listener->waitUntilReady (true, waitMs) <= 0)
            return nullptr;

        // Blocks until a backup dials, or until stop() closes the listener
        std::unique_ptr<juce::StreamingSocket> accepted (listener->waitForNextConnection());

        if (accepted == nullptr && ! threadShouldExit())
        {
            // The listener gave up for a reason of its own: make another
            const juce::ScopedLock lock (socketLock);
            listener.reset();
        }

        // A main that names its backup takes nobody else: the link's port is
        // open to the whole network, and whoever holds the one connection
        // can ask this machine to hold
        if (accepted != nullptr && ! peers.isEmpty())
        {
            const auto from = accepted->getHostName();
            bool known = false;

            for (const auto& peer : peers)
                known = known || peer.upToLastOccurrenceOf (":", false, false).trim() == from;

            if (! known)
            {
                if (from != lastStrangerLogged)
                    WFSLogger::getInstance().logWarning ("Pair: a connection from " + from
                                                         + " is refused, it is not the backup's address");
                lastStrangerLogged = from;
                accepted->close();
                return nullptr;
            }
        }

        return accepted;
    }

    std::unique_ptr<juce::StreamingSocket> dialOne (int timeoutMs)
    {
        for (const auto& peer : peers)
        {
            if (threadShouldExit())
                break;

            const auto host = peer.upToLastOccurrenceOf (":", false, false).trim();
            const bool hasPort = peer.containsChar (':');
            const int peerPort = hasPort ? peer.fromLastOccurrenceOf (":", false, false).getIntValue() : port;

            if (! isNumericAddress (peer) || peerPort <= 0 || peerPort > 65535)
                continue;

            auto dialled = std::make_unique<juce::StreamingSocket>();
            if (dialled->connect (host, peerPort, timeoutMs))
                return dialled;
        }

        return nullptr;
    }

    void readFrames (int serial)
    {
        juce::HeapBlock<char> buffer (maxFrameBytes);

        while (! threadShouldExit())
        {
            juce::StreamingSocket* s = nullptr;
            {
                const juce::ScopedLock lock (socketLock);
                s = socket.get();
            }

            // Why a connection ends is said, each way it can: "the connection
            // ended" alone has cost an hour more than once
            if (s == nullptr || ! s->isConnected())
            {
                endedBecause = s == nullptr ? "the socket was closed here" : "the socket is no longer connected";
                return;
            }

            const int ready = s->waitUntilReady (true, 100);
            if (ready < 0)
            {
                // Closed from here (and why), or the socket itself failed
                const char* dropped = droppedBecause.exchange (nullptr);
                endedBecause = dropped != nullptr ? juce::String ("closed here: ") + dropped
                             : s->isConnected()   ? juce::String ("the wait for its next frame failed on a socket that is still open")
                                                  : juce::String ("the socket was closed");
                return;
            }
            if (ready == 0)
                continue;

            juce::uint8 lengthBytes[4];
            if (! readExactly (*s, lengthBytes, 4))
            {
                endedBecause = "the other end closed it, or reading failed";
                return;
            }

            const auto size = (static_cast<juce::uint32> (lengthBytes[0]) << 24)
                            | (static_cast<juce::uint32> (lengthBytes[1]) << 16)
                            | (static_cast<juce::uint32> (lengthBytes[2]) << 8)
                            |  static_cast<juce::uint32> (lengthBytes[3]);

            if (size == 0 || size > static_cast<juce::uint32> (maxFrameBytes))
            {
                WFSLogger::getInstance().logWarning ("Pair: a frame of " + juce::String (size) + " bytes, link closed");
                return;
            }

            if (! readExactly (*s, buffer.getData(), static_cast<int> (size)))
            {
                endedBecause = "a frame of " + juce::String (size) + " bytes did not come whole";
                return;
            }

            if (onRawFrameOnLinkThread && onRawFrameOnLinkThread (buffer.getData(), static_cast<int> (size)))
                continue;

            try
            {
                int pos = 0;
                auto message = spatcore::control::osc::OSCParser::parseMessage (buffer.getData(), static_cast<int> (size), pos);

                if (onFrameOnLinkThread && onFrameOnLinkThread (message))
                    continue;

                juce::MessageManager::callAsync ([weak = juce::WeakReference<Link> (this), message, serial]
                {
                    if (weak != nullptr && weak->onMessage)
                        weak->onMessage (message, serial);
                });
            }
            catch (const juce::OSCFormatError&)
            {
                WFSLogger::getInstance().logWarning ("Pair: a frame that does not read as OSC, link closed");
                return;
            }
        }
    }

    /** As spatcore's OSCTCPReceiver reads: a socket that says readable and gives
        nothing has been closed by the other side. */
    bool readExactly (juce::StreamingSocket& s, void* destination, int numBytes)
    {
        auto* dest = static_cast<char*> (destination);
        int remaining = numBytes;
        int emptyWaits = 0;

        while (remaining > 0 && ! threadShouldExit())
        {
            int bytesRead = s.read (dest, remaining, false);

            if (bytesRead < 0)
                return false;

            if (bytesRead == 0)
            {
                const int ready = s.waitUntilReady (true, 100);
                if (ready < 0 || (ready == 0 && ++emptyWaits >= 50))
                    return false;
                if (ready == 0)
                    continue;

                bytesRead = s.read (dest, remaining, false);
                if (bytesRead <= 0)
                    return false;
            }

            emptyWaits = 0;
            dest += bytesRead;
            remaining -= bytesRead;
        }

        return remaining == 0;
    }

    /** The writer's turn: everything that waits, in one write. */
    void writeWhatWaits()
    {
        std::vector<char> frames;
        int meantFor = 0;
        {
            const juce::ScopedLock lock (outboxLock);
            if (outbox.empty())
                return;
            frames.swap (outbox);
            outbox.reserve (std::min (frames.capacity(), size_t (1) << 16));
            meantFor = outboxFor;
        }

        // Its own hold on the socket: the link's thread lets go of it the
        // moment the connection ends, while this write may still be waiting
        std::shared_ptr<juce::StreamingSocket> s;
        {
            const juce::ScopedLock lock (socketLock);
            if (meantFor == connectionSerial.load())
                s = socket;
        }

        if (s == nullptr || ! s->isConnected())
            return;

        // THE SOCKET DOES NOT WAIT. The link's thread reads it without
        // blocking, and JUCE makes the whole socket non-blocking for that: a
        // write takes what the system's send buffer has room for (64 to 128 KB)
        // and returns, with less than it was given or with -1. So what is
        // left is offered again, a moment later, for as long as the
        // connection is this one. Not behind waitUntilReady: JUCE takes the
        // socket's read lock for that, which the link's thread holds while it
        // waits for a frame, so the wait fails at once.
        const auto* bytes = frames.data();
        const int size = static_cast<int> (frames.size());
        int written = 0;
        auto lastProgress = juce::Time::getMillisecondCounter();

        while (written < size && ! writer.threadShouldExit())
        {
            if (meantFor != connectionSerial.load() || ! s->isConnected())
                return;     // that connection is gone, and what was for it with it

            const int taken = s->write (bytes + written, size - written);

            if (taken > 0)
            {
                written += taken;
                lastProgress = juce::Time::getMillisecondCounter();
                continue;
            }

            // No room, or an error the reading side will find too. A machine
            // that takes nothing for this long is not following anything.
            if (juce::Time::getMillisecondCounter() - lastProgress > stalledWriteMs)
            {
                WFSLogger::getInstance().logWarning ("Pair: the other computer has taken nothing for "
                                                     + juce::String (static_cast<int> (stalledWriteMs)) + " ms, link closed");
                closeIfCurrent (s);
                return;
            }

            writer.wait (2);
        }
    }

    /** Closes a socket only while it is still the link's: under the lock, as
        every other close, so that no handle is closed twice. */
    void closeIfCurrent (const std::shared_ptr<juce::StreamingSocket>& s)
    {
        const juce::ScopedLock lock (socketLock);
        if (socket == s && socket != nullptr)
            socket->close();
    }

    class Writer : public juce::Thread
    {
    public:
        explicit Writer (Link& l) : juce::Thread ("Pair link writer"), link (l) {}

        void run() override
        {
            auto nextBeat = juce::Time::getMillisecondCounter();

            while (! threadShouldExit())
            {
                // The beat of a connection that has said its hello
                const int beatsFor = link.beatsFor.load();
                const auto now = juce::Time::getMillisecondCounter();

                // With no connection the next beat is "now": left where it
                // was, it would be behind the counter's half turn after 25
                // days without a backup, and no beat would ever be due again
                if (beatsFor == 0)
                    nextBeat = now;

                if (beatsFor != 0 && static_cast<juce::int32> (now - nextBeat) >= 0)
                {
                    nextBeat = now + static_cast<juce::uint32> (beatIntervalMs);
                    if (link.onBeatOnWriterThread)
                    {
                        const auto beat = link.onBeatOnWriterThread();
                        link.sendFrame (beat.getData(), beat.getSize(), beatsFor);
                    }
                }

                link.writeWhatWaits();

                bool more = false;
                {
                    const juce::ScopedLock lock (link.outboxLock);
                    more = ! link.outbox.empty();
                }

                if (! more)
                {
                    // Until the next beat, or until send() says there is something
                    const auto untilBeat = static_cast<juce::int32> (nextBeat - juce::Time::getMillisecondCounter());
                    wait (link.beatsFor.load() != 0 ? juce::jlimit (1, beatIntervalMs, static_cast<int> (untilBeat)) : 200);
                }
            }
        }

    private:
        Link& link;
    };

    void notifyConnection (bool isConnected, const juce::String& peer, int serial)
    {
        juce::MessageManager::callAsync ([weak = juce::WeakReference<Link> (this), isConnected, peer, serial]
        {
            if (weak != nullptr && weak->onConnection)
                weak->onConnection (isConnected, peer, serial);
        });
    }

    Role role = Role::none;
    juce::StringArray peers;
    int port = defaultPort;

    static constexpr size_t maxOutboxBytes = 8u << 20;
    static constexpr juce::uint32 stalledWriteMs = 3000;
    static constexpr int redialMs = 150;        // a break: how long the dialler tries again before it tells

    juce::CriticalSection socketLock;
    std::unique_ptr<juce::StreamingSocket> listener;
    std::shared_ptr<juce::StreamingSocket> socket;

    juce::CriticalSection outboxLock;       // never held while socketLock is asked for, nor the other way
    std::vector<char> outbox;               // frames that wait for the writer, each with its length
    int outboxFor = 0;                      // the connection they are for
    Writer writer;
    juce::String peerAddress;
    std::atomic<bool> connected { false };
    std::atomic<int> connectionSerial { 0 };
    std::atomic<int> beatsFor { 0 };        // the connection the writer beats on, 0 for none
    juce::String endedBecause;              // why the connection being read ended (the link's thread only)
    std::atomic<const char*> droppedBecause { nullptr };    // set by whoever closes the connection from another thread
    bool listenFailureLogged = false;
    juce::String lastStrangerLogged;

    JUCE_DECLARE_WEAK_REFERENCEABLE (Link)
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Link)
};

} // namespace Pair
