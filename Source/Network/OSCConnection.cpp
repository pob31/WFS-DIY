#include "OSCConnection.h"
#include "../../spatcore/control/osc/OSCSerializer.h"

namespace WFSNetwork
{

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
        setTCPWanted(true);
        return true;
    }

    // UDP is "connected" as soon as the sender is created
    setTCPWanted(false);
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
    setTCPWanted(false);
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
        success = sender->send(message);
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
    }
}

//==============================================================================
// TCP-specific Methods
//==============================================================================

void OSCConnection::setTCPWanted(bool wanted)
{
    {
        const juce::ScopedLock sl(tcpLock);

        if (wanted == tcpWanted
            && (! wanted || (tcpAddress == config.ipAddress && tcpPort == config.port)))
            return;

        tcpWanted = wanted;
        tcpAddress = config.ipAddress;
        tcpPort = config.port;
        ++tcpGeneration;
        tcpQueue.clear();
        tcpQueuedBytes = 0;

        // Here, so that it cannot overwrite what the thread says next
        if (wanted)
            setStatus(ConnectionStatus::Connecting);
    }

    if (wanted && ! isThreadRunning())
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
        if (! tcpWanted || tcpQueuedBytes + out.getDataSize() > maxQueuedBytes)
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

void OSCConnection::run()
{
    std::unique_ptr<juce::StreamingSocket> socket;
    int generation = -1;
    int retryMs = 0;

    while (! threadShouldExit())
    {
        juce::String address;
        int port = 0;
        bool wanted = false;
        std::vector<juce::MemoryBlock> toSend;
        {
            const juce::ScopedLock sl(tcpLock);
            if (generation != tcpGeneration)
            {
                generation = tcpGeneration;
                socket.reset();
                retryMs = 0;
            }
            wanted = tcpWanted;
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

        if (! wanted)
        {
            wait(-1);
            continue;
        }

        if (socket == nullptr)
        {
            auto attempt = std::make_unique<juce::StreamingSocket>();
            if (attempt->connect(address, port, 2000))
            {
                // Reading without waiting is what makes the socket non-blocking
                char nothing[1];
                attempt->read(nothing, 1, false);

                if (report(ConnectionStatus::Connected))
                    socket = std::move(attempt);
                retryMs = 0;
                continue;
            }

            report(ConnectionStatus::Error);
            retryMs = juce::jlimit(1000, 15000, retryMs * 2);
            wait(retryMs);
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
            retryMs = 0;
            wait(500);
            continue;
        }

        if (toSend.empty())
            wait(500);
    }
}

} // namespace WFSNetwork
