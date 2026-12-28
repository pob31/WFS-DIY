#pragma once

#include <JuceHeader.h>
#include <atomic>
#include <functional>
#include <memory>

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
*/
namespace Pair
{

class Link : private juce::Thread
{
public:
    static constexpr int protocolVersion = 1;
    static constexpr int defaultPort = 8002;
    static constexpr int maxFrameBytes = 1 << 20;

    Link() : juce::Thread ("Pair link")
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
    }

    void stop()
    {
        signalThreadShouldExit();

        {
            const juce::ScopedLock lock (socketLock);
            if (listener != nullptr)   listener->close();     // lets waitForNextConnection return
            if (socket != nullptr)     socket->close();
        }

        stopThread (4000);

        const juce::ScopedLock lock (socketLock);
        socket.reset();
        listener.reset();
        connected = false;
    }

    bool isConnected() const noexcept { return connected.load(); }

    juce::String getPeerAddress() const
    {
        const juce::ScopedLock lock (socketLock);
        return peerAddress;
    }

    /** Ends the connection there is, so that the next one can be taken: the other
        machine has been silent for too long and a pulled cable tells TCP nothing. */
    void dropConnection()
    {
        const juce::ScopedLock lock (socketLock);
        if (socket != nullptr)
            socket->close();
    }

    /** From any thread. False with no connection, or when the write failed; the
        connection is closed then, and the thread takes the next one. */
    bool send (const juce::OSCMessage& message)
    {
        const auto body = spatcore::control::osc::OSCSerializer::serializeMessage (message);
        const auto size = static_cast<juce::uint32> (body.getSize());

        if (size == 0 || size > static_cast<juce::uint32> (maxFrameBytes))
            return false;

        juce::MemoryBlock frame (body.getSize() + 4);
        auto* bytes = static_cast<juce::uint8*> (frame.getData());
        bytes[0] = static_cast<juce::uint8> (size >> 24);
        bytes[1] = static_cast<juce::uint8> (size >> 16);
        bytes[2] = static_cast<juce::uint8> (size >> 8);
        bytes[3] = static_cast<juce::uint8> (size);
        std::memcpy (bytes + 4, body.getData(), body.getSize());

        const juce::ScopedLock lock (socketLock);

        if (socket == nullptr || ! socket->isConnected())
            return false;

        // Written straight away. Not behind waitUntilReady: JUCE takes the
        // socket's read lock for that, which the link's own thread holds while
        // it waits for a frame, so the wait fails at once. A peer that stopped
        // reading is dropped by PairManager after its timeout, long before the
        // system's send buffer could fill and hold this write up.
        if (socket->write (frame.getData(), static_cast<int> (frame.getSize())) != static_cast<int> (frame.getSize()))
        {
            socket->close();
            return false;
        }

        return true;
    }

    /** Each connection has a number of its own. What reaches the message thread
        says which connection it is from, since by then that one may be gone
        and another in its place. */
    int currentConnection() const noexcept { return connectionSerial.load(); }

    /** On the link's own thread, for every frame, before anything else: return
        true for one that is dealt with there (the beats, which must be counted
        even while the message thread is held up). */
    std::function<bool (const juce::OSCMessage&)> onFrameOnLinkThread;

    /** On the message thread, in the order the frames came. */
    std::function<void (const juce::OSCMessage&, int connection)> onMessage;

    /** On the message thread: a connection was made, or the one there was ended. */
    std::function<void (bool connected, const juce::String& peer, int connection)> onConnection;

private:
    void run() override
    {
        while (! threadShouldExit())
        {
            auto next = role == Role::main ? acceptOne() : dialOne();

            if (next == nullptr)
            {
                wait (1000);
                continue;
            }

            juce::String peer;
            int serial = 0;
            {
                const juce::ScopedLock lock (socketLock);
                socket = std::move (next);
                peerAddress = socket->getHostName();
                peer = peerAddress;
                serial = ++connectionSerial;
                connected = true;
            }

            const auto began = juce::Time::getMillisecondCounter();
            notifyConnection (true, peer, serial);
            readFrames (serial);

            {
                const juce::ScopedLock lock (socketLock);
                connected = false;
                if (socket != nullptr)
                    socket->close();
                socket.reset();
            }

            notifyConnection (false, peer, serial);

            // A connection that ended at once (a peer that was refused, something
            // else on that port) is not tried again in a tight loop
            if (juce::Time::getMillisecondCounter() - began < 2000)
                wait (1000);
        }
    }

    std::unique_ptr<juce::StreamingSocket> acceptOne()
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

    std::unique_ptr<juce::StreamingSocket> dialOne()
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
            if (dialled->connect (host, peerPort, 1000))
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

            if (s == nullptr || ! s->isConnected())
                return;

            const int ready = s->waitUntilReady (true, 100);
            if (ready < 0)
                return;
            if (ready == 0)
                continue;

            juce::uint8 lengthBytes[4];
            if (! readExactly (*s, lengthBytes, 4))
                return;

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
                return;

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

    juce::CriticalSection socketLock;
    std::unique_ptr<juce::StreamingSocket> listener;
    std::unique_ptr<juce::StreamingSocket> socket;
    juce::String peerAddress;
    std::atomic<bool> connected { false };
    std::atomic<int> connectionSerial { 0 };
    bool listenFailureLogged = false;
    juce::String lastStrangerLogged;

    JUCE_DECLARE_WEAK_REFERENCEABLE (Link)
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (Link)
};

} // namespace Pair
