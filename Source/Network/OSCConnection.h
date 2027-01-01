#pragma once

#include <JuceHeader.h>
#include "OSCProtocolTypes.h"

namespace WFSNetwork
{

namespace HostLookup
{
    /** The numeric addresses of a computer given by name, itself when it is an
        address already; none when it is not known. Waits for the DNS server,
        which can be long when it does not answer: never on the message thread. */
    juce::StringArray addressesOf(const juce::String& host);

    bool isAddress(const juce::String& host);
}

/**
 * OSCConnection - Manages a single OSC connection to a network target.
 *
 * Wraps juce::OSCSender for outgoing messages and tracks connection state.
 * Each instance represents one of the 6 configurable network targets.
 *
 * TCP belongs to a thread of its own, which connects, connects again when the
 * other end comes back, and writes. The caller only leaves messages for it: a
 * machine that is off, or that has stopped reading, never holds the caller up.
 */
class OSCConnection : private juce::Thread
{
public:
    //==========================================================================
    // Construction/Destruction
    //==========================================================================

    explicit OSCConnection(int targetIndex);
    ~OSCConnection();

    //==========================================================================
    // Configuration
    //==========================================================================

    /** Configure the connection with target settings */
    void configure(const TargetConfig& config);

    /** Get the current configuration */
    const TargetConfig& getConfig() const { return config; }

    /** Get the target index (0-5) */
    int getTargetIndex() const { return targetIndex; }

    //==========================================================================
    // Connection Control
    //==========================================================================

    /** Connect to the target (for TCP) or prepare sender (for UDP).
        For TCP, or a UDP target given by name, this returns at once; getStatus() says how it goes, and goes
        back to Connected by itself when a lost target returns. A TCP target
        connected to the same address already is left alone. */
    bool connect();

    /** Disconnect from the target */
    void disconnect();

    /** Check if connected/ready to send */
    bool isConnected() const;

    /** Get current connection status */
    ConnectionStatus getStatus() const { return status; }

    /** Get status as string for display */
    juce::String getStatusString() const;

    //==========================================================================
    // Message Sending
    //==========================================================================

    /** Send a single OSC message. Returns true if sent successfully; for TCP,
        if handed to the connection. */
    bool send(const juce::OSCMessage& message);

    /** Send an OSC bundle. Returns true if sent successfully. */
    bool send(const juce::OSCBundle& bundle);

    //==========================================================================
    // Properties
    //==========================================================================

    juce::String getTargetIP() const { return config.ipAddress; }
    int getTargetPort() const { return config.port; }
    Protocol getProtocol() const { return config.protocol; }
    ConnectionMode getConnectionMode() const { return config.mode; }
    bool isRxEnabled() const { return config.rxEnabled; }
    bool isTxEnabled() const { return config.txEnabled; }
    bool isActive() const { return config.isActive(); }

    /** A TCP connection the other end closes sooner than this was no connection:
        the wait before the next attempt goes on growing. */
    static constexpr juce::uint32 lastingMs = 5000;

    //==========================================================================
    // Statistics
    //==========================================================================

    /** Get number of messages sent since connection */
    int64_t getMessagesSent() const { return messagesSent; }

    /** Get number of send errors since connection */
    int64_t getSendErrors() const { return sendErrors; }

    /** The system's reason for the last UDP send that failed (errno), 0 when
        none was given or the last send went. macOS and Linux; 0 on Windows. */
    int getLastSendError() const noexcept { return lastSendError.load(); }

    /** Reset statistics */
    void resetStats();

    //==========================================================================
    // A processor that holds (Network/Pair/PairGate.h)
    //==========================================================================

    /** While held, nothing goes out but the few messages a holding machine
        still says (Pair::sendsWhileHolding): send() returns false for the
        rest, and counts no error. The one switch for every way out. */
    void setHeld(bool shouldHold) noexcept { held.store(shouldHold); }
    bool isHeld() const noexcept { return held.load(); }

    /** Whether `name`, the target's, was last found to stand for this numeric
        address: a message that comes from there does not say the name. */
    bool isAddressOf(const juce::String& name, const juce::String& numeric) const;

    /** A UDP target given by name that does not answer: its name is looked up
        once more, on this connection's own thread. */
    void lookUpAgain();

    /** The numeric addresses last found for that name; none when it was not looked up. */
    juce::StringArray getAddressesOf(const juce::String& name) const;

private:
    //==========================================================================
    // Private Members
    //==========================================================================

    int targetIndex;
    TargetConfig config;
    std::unique_ptr<juce::OSCSender> sender;          // For UDP
    juce::String senderName;                          // the target given by name it is open to
    std::atomic<ConnectionStatus> status { ConnectionStatus::Disconnected };
    juce::CriticalSection sendLock;

    // Statistics
    std::atomic<int64_t> messagesSent { 0 };
    std::atomic<int64_t> sendErrors { 0 };
    std::atomic<int> lastSendError { 0 };
    std::atomic<bool> held { false };

    //==========================================================================
    // Private Methods
    //==========================================================================

    void setStatus(ConnectionStatus newStatus);
    bool createSender();
    void destroySender();

    //==========================================================================
    // TCP: what the thread is asked to do, and what waits to be sent

    bool queueForTCP(const juce::MemoryBlock& oscData);
    /** What the thread is to do: keep a TCP connection up, or find the address of
        a UDP target given by name and open its sender. */
    enum class Wanted { nothing, tcp, udpByName };
    void setWanted(Wanted what);
    void run() override;
    juce::String lookUp(const juce::String& host, int generation);
    bool writeAll(juce::StreamingSocket& socket, const juce::MemoryBlock& data);

    static constexpr size_t maxQueuedBytes = 1 << 20;

    juce::CriticalSection tcpLock;       // held for moments only, on either side; taken after sendLock
    Wanted wantedNow = Wanted::nothing;
    juce::String tcpAddress;
    int tcpPort = 0;
    int tcpGeneration = 0;               // goes up with every change of the three above
    std::atomic<bool> addressAskedFor { false };
    static constexpr int nameAgainMs = 60000;
    void waitFor(int ms, int generation);
    std::vector<juce::MemoryBlock> tcpQueue;
    size_t tcpQueuedBytes = 0;

    mutable juce::CriticalSection knownNameLock;    // held for moments only
    juce::String knownName;
    juce::StringArray knownAddresses;               // of that name

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OSCConnection)
};

} // namespace WFSNetwork
