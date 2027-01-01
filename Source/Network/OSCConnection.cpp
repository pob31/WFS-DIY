#include "../../spatcore/control/osc/HostLookup.h"     // first

#include "OSCConnection.h"
#include "Pair/PairGate.h"
#include "../WFSLogger.h"
#include "../../spatcore/control/osc/OSCSerializer.h"
#include <thread>
#include <cerrno>

namespace WFSNetwork
{

bool HostLookup::isAddress(const juce::String& host)
{
    return spatcore::control::osc::HostLookup::isAddress(host);
}

juce::StringArray HostLookup::addressesOf(const juce::String& host)
{
    return spatcore::control::osc::HostLookup::addressesOf(host);
}

//==============================================================================
// Construction/Destruction
//==============================================================================

OSCConnection::OSCConnection(int index)
    : juce::Thread("OSCConnection_" + juce::String(index)),
      targetIndex(index)
{
    jassert(index >= 0 && index < MAX_TARGETS);
}

OSCConnection::~OSCConnection()
{
    disconnect();

    // At most one connection attempt, two seconds, to wait for
    signalThreadShouldExit();
    notify();
    stopThread(4000);
}

//==============================================================================
// Configuration
//==============================================================================

void OSCConnection::configure(const TargetConfig& newConfig)
{
    const juce::ScopedLock sl(sendLock);

    const bool addressChanged = (config.ipAddress != newConfig.ipAddress
                              || config.port != newConfig.port
                              || config.mode != newConfig.mode);
    config = newConfig;

    if (!config.isActive() || !config.txEnabled)
        disconnect();
    else if (addressChanged || status == ConnectionStatus::Disconnected)
        connect();
}

//==============================================================================
// Connection Control
//==============================================================================

bool OSCConnection::connect()
{
    const juce::ScopedLock sl(sendLock);

    if (!config.isValid())
    {
        disconnect();
        setStatus(ConnectionStatus::Error);
        return false;
    }

    if (config.mode == ConnectionMode::TCP)
    {
        destroySender();
        setWanted(Wanted::tcp);
        return true;
    }

    // By name: JUCE would take the first address it finds, an IPv6 one more often
    // than not, which its IPv4 socket cannot send to, and wait for it here.
    if (! HostLookup::isAddress(config.ipAddress))
    {
        // Every edit on the Network tab connects every target again
        if (sender != nullptr && senderName == config.ipAddress + ":" + juce::String(config.port))
            return true;

        destroySender();
        setWanted(Wanted::udpByName);
        return true;
    }

    // UDP is "connected" as soon as the sender is created
    setWanted(Wanted::nothing);
    if (createSender() && sender->connect(config.ipAddress, config.port))
    {
        setStatus(ConnectionStatus::Connected);
        resetStats();
        DBG("OSCConnection[" << targetIndex << "]: Connected to "
            << config.ipAddress << ":" << config.port << " (UDP)");
        return true;
    }

    setStatus(ConnectionStatus::Error);
    DBG("OSCConnection[" << targetIndex << "]: Failed to connect to "
        << config.ipAddress << ":" << config.port << " (UDP)");
    return false;
}

void OSCConnection::disconnect()
{
    const juce::ScopedLock sl(sendLock);

    destroySender();
    setWanted(Wanted::nothing);
    setStatus(ConnectionStatus::Disconnected);
}

bool OSCConnection::isConnected() const
{
    const juce::ScopedLock sl(sendLock);

    return status == ConnectionStatus::Connected
        && (config.mode == ConnectionMode::TCP || sender != nullptr);
}

juce::String OSCConnection::getStatusString() const
{
    switch (status.load())
    {
        case ConnectionStatus::Disconnected: return "Disconnected";
        case ConnectionStatus::Connecting:   return "Connecting...";
        case ConnectionStatus::Connected:    return "Connected";
        case ConnectionStatus::Error:        return "Error";
        default:                             return "Unknown";
    }
}

//==============================================================================
// Message Sending
//==============================================================================

bool OSCConnection::send(const juce::OSCMessage& message)
{
    if (held.load() && ! Pair::sendsWhileHolding(message.getAddressPattern().toString()))
        return false;

    const juce::ScopedLock sl(sendLock);

    if (!isConnected() || !config.txEnabled)
        return false;

    bool success = false;

    if (config.mode == ConnectionMode::TCP)
    {
        success = queueForTCP(OSCSerializer::serializeMessage(message));
    }
    else
    {
       #if ! JUCE_WINDOWS
        errno = 0;
       #endif
        success = sender->send(message);

        // Why the system refused it, for whoever reads the session log: a
        // datagram to a computer that is there fails only for a reason worth
        // knowing (on macOS, an app not allowed on the local network)
       #if ! JUCE_WINDOWS
        lastSendError.store (success ? 0 : errno);
       #endif
    }

    if (success)
    {
        ++messagesSent;
        return true;
    }
    else
    {
        ++sendErrors;
        return false;
    }
}

bool OSCConnection::send(const juce::OSCBundle& bundle)
{
    if (held.load())
        return false;   // nothing a holding machine says goes in a bundle

    const juce::ScopedLock sl(sendLock);

    if (!isConnected() || !config.txEnabled)
        return false;

    bool success = false;

    if (config.mode == ConnectionMode::TCP)
    {
        success = queueForTCP(OSCSerializer::serializeBundle(bundle));
    }
    else
    {
        success = sender->send(bundle);
    }

    if (success)
    {
        messagesSent += bundle.size();
        return true;
    }
    else
    {
        ++sendErrors;
        DBG("OSCConnection[" << targetIndex << "]: Send error for bundle");
        return false;
    }
}

//==============================================================================
// Statistics
//==============================================================================

void OSCConnection::resetStats()
{
    messagesSent = 0;
    sendErrors = 0;
}

//==============================================================================
// Private Methods
//==============================================================================

void OSCConnection::setStatus(ConnectionStatus newStatus)
{
    status = newStatus;
}

bool OSCConnection::createSender()
{
    if (sender == nullptr)
    {
        sender = std::make_unique<juce::OSCSender>();
    }
    return sender != nullptr;
}

void OSCConnection::destroySender()
{
    if (sender != nullptr)
    {
        sender->disconnect();
        sender.reset();
        senderName.clear();
    }
}

//==============================================================================
// TCP-specific Methods
//==============================================================================

void OSCConnection::setWanted(Wanted what)
{
    {
        const juce::ScopedLock sl(tcpLock);

        if (what == wantedNow
            && (what == Wanted::nothing || (tcpAddress == config.ipAddress && tcpPort == config.port)))
            return;

        wantedNow = what;
        tcpAddress = config.ipAddress;
        tcpPort = config.port;
        ++tcpGeneration;
        tcpQueue.clear();
        tcpQueuedBytes = 0;

        // Here, so that it cannot overwrite what the thread says next
        if (what != Wanted::nothing)
            setStatus(ConnectionStatus::Connecting);
    }

    if (what != Wanted::nothing && ! isThreadRunning())
        startThread();
    else
        notify();
}

bool OSCConnection::queueForTCP(const juce::MemoryBlock& oscData)
{
    // 4-byte big-endian length, as OSCTCPReceiver expects, then the message
    juce::MemoryOutputStream out(oscData.getSize() + 4);
    out.writeIntBigEndian(static_cast<int>(oscData.getSize()));
    out.write(oscData.getData(), oscData.getSize());

    {
        const juce::ScopedLock sl(tcpLock);
        if (wantedNow != Wanted::tcp || tcpQueuedBytes + out.getDataSize() > maxQueuedBytes)
            return false;

        tcpQueue.push_back(out.getMemoryBlock());
        tcpQueuedBytes += out.getDataSize();
    }

    notify();
    return true;
}

bool OSCConnection::writeAll(juce::StreamingSocket& socket, const juce::MemoryBlock& data)
{
    const auto* bytes = static_cast<const char*>(data.getData());
    auto left = static_cast<int>(data.getSize());
    int refusals = 0;

    // The socket does not block (see run), so a write takes what there is room
    // for. A peer that has read nothing for two seconds is given up: the rest of
    // a message half sent is all it could make sense of.
    while (left > 0 && ! threadShouldExit())
    {
        if (socket.waitUntilReady(false, 2000) != 1)
            return false;

        const int written = socket.write(bytes, left);
        if (written <= 0)
        {
            if (++refusals > 3)
                return false;
            juce::Thread::sleep(2);
            continue;
        }

        refusals = 0;
        bytes += written;
        left -= written;
    }
    return left == 0;
}

juce::String OSCConnection::lookUp(const juce::String& host, int generation)
{
    // On a thread that is left behind when nobody waits for it any more: the
    // lookup takes no time limit, and killing the thread it runs on at quit
    // took the app down with it.
    struct Lookup { juce::StringArray addresses; std::atomic<bool> done { false }; };
    const auto lookup = std::make_shared<Lookup>();
    std::thread([lookup, name = host.toStdString()]
    {
        lookup->addresses = HostLookup::addressesOf(juce::String::fromUTF8(name.c_str()));
        lookup->done = true;
    }).detach();

    while (! lookup->done)
    {
        if (threadShouldExit())
            return {};
        {
            const juce::ScopedLock sl(tcpLock);
            if (generation != tcpGeneration)
                return {};
        }
        juce::Thread::sleep(10);
    }
    if (! lookup->addresses.isEmpty())
    {
        const juce::ScopedLock sl(knownNameLock);
        knownName = host;
        knownAddresses = lookup->addresses;
    }
    return lookup->addresses[0];
}

juce::StringArray OSCConnection::getAddressesOf(const juce::String& name) const
{
    const juce::ScopedLock sl(knownNameLock);
    return name.isNotEmpty() && knownName == name ? knownAddresses : juce::StringArray();
}

bool OSCConnection::isAddressOf(const juce::String& name, const juce::String& numeric) const
{
    const juce::ScopedLock sl(knownNameLock);
    return name.isNotEmpty() && knownName == name && knownAddresses.contains(numeric);
}

void OSCConnection::waitFor(int ms, int generation)
{
    // A message that is queued wakes the thread, and what is waited for here is
    // the time: one queued while a target took the connection and closed it had
    // it dialled again at once, many times a second
    const auto began = juce::Time::getMillisecondCounter();
    while (! threadShouldExit())
    {
        const int left = ms - static_cast<int>(juce::Time::getMillisecondCounter() - began);
        if (left <= 0)
            return;
        {
            const juce::ScopedLock sl(tcpLock);
            if (generation != tcpGeneration)
                return;
        }
        wait(left);
    }
}

void OSCConnection::lookUpAgain()
{
    addressAskedFor.store(true);
    notify();
}

void OSCConnection::run()
{
    std::unique_ptr<juce::StreamingSocket> socket;
    int generation = -1;
    int retryMs = 0;
    juce::uint32 connectedMs = 0;
    juce::String openedAt;                  // the address a named UDP target is sent to
    juce::uint32 lookedUpMs = 0;

    while (! threadShouldExit())
    {
        juce::String address;
        int port = 0;
        Wanted wanted = Wanted::nothing;
        std::vector<juce::MemoryBlock> toSend;
        {
            const juce::ScopedLock sl(tcpLock);
            if (generation != tcpGeneration)
            {
                generation = tcpGeneration;
                socket.reset();
                retryMs = 0;
                openedAt.clear();
            }
            wanted = wantedNow;
            address = tcpAddress;
            port = tcpPort;
            if (socket != nullptr)
            {
                toSend.swap(tcpQueue);
                tcpQueuedBytes = 0;
            }
        }

        // Only while it is still the connection that was asked for
        const auto report = [this, generation](ConnectionStatus newStatus)
        {
            const juce::ScopedLock sl(tcpLock);
            if (generation != tcpGeneration)
                return false;
            if (newStatus != ConnectionStatus::Connected)
            {
                tcpQueue.clear();
                tcpQueuedBytes = 0;
            }
            else
                resetStats();
            setStatus(newStatus);
            return true;
        };

        if (wanted == Wanted::nothing)
        {
            wait(-1);
            continue;
        }

        if (wanted == Wanted::udpByName)
        {
            // A name stands for another address when its computer or tablet has
            // been given one: looked up again every minute, and when asked to
            const auto sinceMs = juce::Time::getMillisecondCounter() - lookedUpMs;      // once: wait() of less than 0 is for ever
            if (openedAt.isNotEmpty() && ! addressAskedFor.exchange(false) && sinceMs < nameAgainMs)
            {
                wait(nameAgainMs - static_cast<int>(sinceMs));
                continue;
            }

            const auto numeric = lookUp(address, generation);
            lookedUpMs = juce::Time::getMillisecondCounter();
            if (openedAt.isNotEmpty() && (numeric.isEmpty() || numeric == openedAt || isAddressOf(address, openedAt)))
                continue;       // as it was, or nobody answers for the name just now
            if (openedAt.isNotEmpty())
                WFSLogger::getInstance().logInfo("OSC target " + juce::String(targetIndex + 1) + ": \"" + address
                                                 + "\" is at " + numeric + " now, no longer at " + openedAt);

            bool open = false;
            if (numeric.isNotEmpty())
            {
                const juce::ScopedLock sl(sendLock);
                const juce::ScopedLock tl(tcpLock);
                if (generation != tcpGeneration)
                    continue;
                open = createSender() && sender->connect(numeric, port);
                if (open)
                {
                    openedAt = numeric;
                    retryMs = 0;
                    senderName = address + ":" + juce::String(port);
                    resetStats();
                    setStatus(ConnectionStatus::Connected);
                }
            }
            if (! open)
            {
                report(ConnectionStatus::Error);
                waitFor(retryMs = juce::jlimit(1000, 15000, retryMs * 2), generation);
            }
            continue;
        }

        if (socket == nullptr)
        {
            auto attempt = std::make_unique<juce::StreamingSocket>();
            const auto numeric = lookUp(address, generation);
            if (numeric.isNotEmpty() && attempt->connect(numeric, port, 2000))
            {
                // Reading without waiting is what makes the socket non-blocking
                char nothing[1];
                attempt->read(nothing, 1, false);

                if (report(ConnectionStatus::Connected))
                    socket = std::move(attempt);
                connectedMs = juce::Time::getMillisecondCounter();
                continue;
            }

            report(ConnectionStatus::Error);
            retryMs = juce::jlimit(1000, 15000, retryMs * 2);
            waitFor(retryMs, generation);
            continue;
        }

        bool alive = true;
        for (const auto& message : toSend)
            if (alive && ! writeAll(*socket, message))
            {
                ++sendErrors;
                alive = false;
            }

        // Nothing is expected from the other end but its goodbye
        while (alive && socket->waitUntilReady(true, 0) != 0)
        {
            char ignored[256];
            alive = socket->read(ignored, sizeof(ignored), false) > 0;
        }

        if (! alive)
        {
            socket.reset();
            report(ConnectionStatus::Disconnected);

            // One that takes the connection only to close it is not tried at once for ever
            const bool lasted = juce::Time::getMillisecondCounter() - connectedMs > lastingMs;
            retryMs = lasted ? 0 : juce::jlimit(500, 15000, retryMs * 2);
            waitFor(juce::jmax(500, retryMs), generation);
            continue;
        }

        if (toSend.empty())
            wait(500);
    }
}

} // namespace WFSNetwork
