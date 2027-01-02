#pragma once

#include <atomic>
#include <JuceHeader.h>
#include <functional>
#include <optional>
#include <array>
#include "OSCProtocolTypes.h"
#include "RemoteProtocol.h"
#include "RemoteMapGeometry.h"
#include "OSCConnection.h"
#include "Pair/PairGate.h"
#include "Pair/PairStream.h"
#include "Pair/PairWriteScopes.h"
#include "../../spatcore/control/osc/OSCRateLimiter.h"
#include "OSCLogger.h"
#include "OSCMessageBuilder.h"
#include "OSCMessageRouter.h"
#include "../../spatcore/control/osc/OSCReceiverWithSenderIP.h"
#include "../../spatcore/control/osc/OSCTCPReceiver.h"
#include "OSCQueryServer.h"
#include "GoDotProtocol.h"
#include "OSCParameterRamper.h"
#include "TrackingOSCReceiver.h"
#include "TrackingPSNReceiver.h"
#include "TrackingRTTrPReceiver.h"
#include "TrackingMQTTReceiver.h"
#include "ADMOSCMapping.h"
#include "../Parameters/WFSValueTreeState.h"
#include "../../spatcore/dsp/TrackingPositionFilter.h"

namespace WFSNetwork
{

// Forward declaration for sendToQLab parameter
struct QLabCueSequence;

/**
 * OSCManager
 *
 * Central coordinator for all OSC communication.
 * Manages bidirectional OSC for up to 6 targets with rate limiting.
 * Supports IP filtering for incoming messages (UDP and TCP).
 */
class OSCManager : public juce::ValueTree::Listener,
                   public juce::Timer,
                   private ArrayMuteState::Listener,
                   private juce::AsyncUpdater
{
public:
    //==========================================================================
    // Construction / Destruction
    //==========================================================================

    OSCManager(WFSValueTreeState& valueTreeState);
    ~OSCManager() override;

    //==========================================================================
    // Configuration
    //==========================================================================

    /**
     * Apply global network configuration.
     * Called when network settings change in UI.
     */
    void applyGlobalConfig(const GlobalConfig& config);

    /**
     * Apply configuration for a specific target.
     */
    void applyTargetConfig(int targetIndex, const TargetConfig& config);

    /**
     * Get current target configuration.
     */
    TargetConfig getTargetConfig(int targetIndex) const;

    /**
     * Get current global configuration.
     */
    GlobalConfig getGlobalConfig() const;

    //==========================================================================
    // Connection Control
    //==========================================================================

    /** A port of ours that another program holds: what it is for, and its number.
        Message thread. */
    std::function<void(const juce::String& what, int port)> onPortUnavailable;

    /** A message that controls the show passed the filters and is about to be
        applied (message thread). A main or a backup processor that applied
        something of its own is no longer fresh: Network/Pair/PairManager.h. */
    std::function<void()> onControlMessageDispatched;

    /** Whether an address controls the show. The tablets' handshake, their
        requests for data and Go.dot's answers do not; a pad touch does. */
    static bool isControlAddress (const juce::String& address)
    {
        if (address.startsWith ("/godot/") || address == "/findDevice")
            return false;

        return ! address.startsWith ("/remote/") || address.startsWith ("/remote/pad/");
    }

    //==========================================================================
    // A main and a backup processor (Network/Pair/, stage R2 of
    // Documentation/redundancy-plan.md)
    //==========================================================================

    /** What this machine's seat asks of the network side. Message thread.

        holds: this machine does not send. Nothing goes to its targets but the
        tablets' handshake (Pair::sendsWhileHolding), whichever path it would
        have taken. When the hold ends the targets are started again: every
        tablet that answers gets the whole state, Go.dot is declared to.

        follows: this machine acts on the other one's stream only. What the
        controllers send it directly is held back (Pair::Gate), except a
        tablet's answers to the handshake and the commands of wire W2.

        replaySinceMs: when the gate opens, what was held back since then
        (juce::Time::getMillisecondCounter) is acted on after all, in the order
        it arrived: the last the other machine was heard. */
    void setPairSeat (bool holds, bool follows, juce::uint32 replaySinceMs);

    /** How long what is held back is kept: the silence that loses the link, and some more. */
    void setPairHoldBackMs (int ms)             { pairGate.setKeepMs (ms); }

    bool isPairHolding() const noexcept         { return pairHolding.load(); }

    /** Whether anything the other processor of a pair sent still waits to be
        acted on here. Message thread. */
    bool isPairQueueEmpty() const               { return pairStreamWaitingInQueue() == 0; }

    /** W2, the pair for its controllers (stage R7). `pairValuesProvider`
        gives the values of the read-only nodes /wfs/pair/<name>;
        pairValuesChanged() tells OSCQuery's listeners of the ones that are
        not what they were; `onPairCommandAsked` gets /wfs/pair/takeOver,
        handOver, keep and realign as they arrive, past the source filter,
        with the sender's address. Message thread. */
    /** W3: what this machine is in its pair, for the tablets (`/remote/pair`).
        Sent to every connected tablet when it changes, and after every ping
        and heartbeat; nothing with an empty role. Message thread. */
    void setPairForRemotes (const juce::String& role, const juce::String& state, bool linked, int inStep, const juce::String& alarm);

    /** W4: where the other processor of this machine's pair takes its control
        messages, for Go.dot (`/godot/cmd/mount/pair`). Said by the machine
        that sends, after each declare, every ten seconds and when it changes;
        nothing with an empty role or host. Message thread. */
    void setPairForGoDot (const juce::String& role, const juce::String& peerHost, int peerPort, int peerQueryPort);

    std::function<std::vector<std::pair<juce::String, juce::var>>()> pairValuesProvider;
    std::function<void (const juce::String& command, const juce::String& senderIP)> onPairCommandAsked;

    /** A /wfs/pair/ command as it arrived, alone or in a bundle. A surface
        that says 1 on a press and 0 on its release has pressed once: the 0
        is nothing. */
    void pairCommandArrived (const juce::OSCMessage& message, const juce::String& senderIP, int port, ConnectionMode transport);
    void pairValuesChanged();
    const Pair::Gate& getPairGate() const       { return pairGate; }

    /** Every address the leading machine is seen under (Pair::Gate). */
    void setPairLeaderAddresses (const juce::StringArray& addresses) { pairGate.setLeaderAddresses (addresses); }

    /** Whether a timed fade is on its way for this input's parameter. */
    bool isParameterRamping (int inputSlot, const juce::Identifier& parameter) const { return parameterRamper.isRamping (inputSlot, parameter); }

    /** An operator asked this machine to write cues into QLab or Go.dot while
        it holds: not done, and said. Message thread, after the caller's own
        "started" text. */
    std::function<void()> onExportHeld;

    /** The leader's half of the stream (stage R3). A message, or a bundle,
        that controls the show has passed this machine's filters and is about
        to be acted on: its bytes as they came, for the machine that follows.
        Message thread. Never the tablets' handshake and requests, Go.dot's
        answers, nor the commands of wire W2: those are each machine's own. */
    std::function<void (const juce::MemoryBlock& bytes, const juce::String& senderIP, int senderPort,
                        int port, ConnectionMode transport)> onPairStream;

    /** The follower's half: a record of the leader's stream, from the link's
        thread. Taken only while this machine follows (its gate closed); acted
        on in the order given, through a queue of its own, without this
        machine's source filter: the leader's passed it. Returns whether it
        was taken. */
    bool pushPairStreamItem (const juce::MemoryBlock& bytes, const juce::String& senderIP, int senderPort,
                             int port, ConnectionMode transport);

    /** The mirror (stage R4): a batch of the other machine's local edits,
        from the link's thread: the whole /pair/tree frame. It goes through the
        same queue as the stream's records, so that the two are acted on in
        the order they were sent, and comes out on the message thread through
        onPairTreeBatch. */
    void pushPairTreeItem (const juce::MemoryBlock& frame);

    /** Message thread: one batch of the other machine's local edits, to apply. */
    std::function<void (const char* batch, int batchSize)> onPairTreeBatch;

    /** Message thread: a /pair/cmd or /pair/file of the other machine, in its
        turn (the counter is its first argument). */
    std::function<void (const juce::OSCMessage& message)> onPairCommand;

    /** Whether an address goes down the stream. */
    static bool isStreamedAddress (const juce::String& address)
    {
        // Never an address of the link's own: on the machine that follows, the
        // mirror's frames are told from a record's message by where they came
        // from, and a datagram sent to this machine's OSC port must not be
        // able to stand for one
        return isControlAddress (address) && ! address.startsWith ("/wfs/pair/") && ! address.startsWith ("/pair/");
    }

    /** Where the mirror's frames are said to come from in the pair's queue: no
        address a record of the stream can carry. */
    static const juce::String& pairMirrorSender()
    {
        static const juce::String marker ("\x01pair");
        return marker;
    }

    /** How far before the moment a machine stops following its gate opens:
        the leader acts on a message up to a few drain ticks after it arrived,
        so one that came just before the leader was last heard may never have
        been acted on. What the stream brought is out of the ring by then. */
    static constexpr juce::uint32 pairReplayAllowanceMs = 500;

    /**
     * Start listening on configured ports.
     */
    bool startListening();

    /**
     * Stop listening.
     */
    void stopListening();

    /**
     * Check if listening is active.
     */
    bool isListening() const { return listening; }

    /**
     * Get the protocol type of the incoming message currently being processed.
     * Returns Protocol::Disabled when no incoming message is being processed.
     * Used by ParameterDirtyTracker to determine change source.
     */
    Protocol getIncomingProtocol() const { return incomingProtocol; }

    /**
     * Provide the snapshot-scope dirty tracker so tracking receivers can suppress
     * dirty flagging while writing live (transient) position/rotation updates.
     */
    void setDirtyTracker(ParameterDirtyTracker* tracker) { dirtyTracker = tracker; }

    /**
     * Connect a specific target.
     */
    bool connectTarget(int targetIndex);

    /**
     * Disconnect a specific target.
     */
    void disconnectTarget(int targetIndex);

    /**
     * Disconnect all targets.
     */
    void disconnectAll();

    /**
     * Get connection status for a target.
     */
    ConnectionStatus getTargetStatus(int targetIndex) const;

    //==========================================================================
    // Message Sending (Manual)
    //==========================================================================

    /**
     * Send an OSC message to a specific target.
     * Goes through rate limiter.
     */
    void sendMessage(int targetIndex, const juce::OSCMessage& message);

    /**
     * Send an OSC message to all connected targets.
     */
    void broadcastMessage(const juce::OSCMessage& message);

    /**
     * Send all queued messages immediately (bypasses rate limiter).
     */
    void flushMessages();

    //==========================================================================
    // REMOTE Protocol
    //==========================================================================

    /**
     * Resend full state to all connected REMOTE targets.
     * Call after config reload to ensure Android clients have current data.
     */
    void resendStateToRemoteTargets();

    /**
     * Send /findDevice command to all connected REMOTE targets.
     * Makes the remote device flash/buzz to help locate it.
     * @param password The password string (can be empty)
     */
    void sendFindDevice(const juce::String& password);

    /**
     * Send composite position delta to all connected REMOTE targets.
     * The delta is the difference between the composite (final DSP) position and the target position.
     * @param inputId 1-based input channel ID
     * @param deltaX Delta X in meters (composite - target)
     * @param deltaY Delta Y in meters (composite - target)
     */
    void sendCompositeDeltaToRemote(int inputId, float deltaX, float deltaY);

    /**
     * Build the /remote/channelList payload (protocol v4): element 0 is the live
     * channel count N, then one (permanent number, isStereo) pair per channel in
     * slot order — slot order IS the tablet's display order. 1 + 2N elements.
     * Public so the channel-list self-test can assert the payload without a socket.
     * Must be called on the message thread (reads ValueTree state).
     */
    std::vector<int> buildRemoteChannelListPayload() const;

    /**
     * Push /remote/channelList to every connected Remote target after a structural
     * channel edit (add, remove, move, type flip, config load). A full-replacement
     * snapshot with no sequence number, so repeats are harmless — but an identical
     * payload is skipped, see the de-spam guard at the definition.
     */
    void sendRemoteChannelList();

    /**
     * /remote/array/mute <count> <state array 1> ... <state array count>: the
     * session array mutes (ArrayMuteState), 0/1 per array, count = 10. Rides the
     * state dump, goes to every connected tablet after any change (coalesced,
     * the sending tablet included, which is its confirmation), and repeats every
     * arrayMuteRepeatIntervalMs so a lost datagram heals. Message thread only.
     */
    juce::OSCMessage buildRemoteArrayMuteMessage() const;

    /** @param quietRepeat  leave it out of the Network Log (the periodic repeat). */
    void sendRemoteArrayMutes(bool quietRepeat);

    //==========================================================================
    // REMOTE Visualisation mirroring (protocol v3, /remote/vis/*)
    //==========================================================================

    /**
     * Send /remote/vis/config (channel counts) and /remote/vis/outputArrays
     * (per-output array assignment for label tinting) as one bundle.
     * @param targetIndex Specific Remote target, or -1 for all connected remotes
     */
    void sendRemoteVisConfig(int numOutputs, int numReverbs, int targetIndex = -1);

    /**
     * Send /remote/vis/selection: the desktop's current input selection.
     * @param primaryChannel Permanent channel number of the InputsTab channel,
     *                       never 0 (tablets up to 1.0-beta_12 drop the whole
     *                       selection for it; the caller falls back to the
     *                       first live channel)
     * @param clusterId Selected map cluster/barycenter (0 = none, 1-10)
     * @param multiSelection Permanent channel numbers of the map multi-selection
     *                       (or cluster members when a cluster is selected)
     */
    void sendRemoteVisSelection(int primaryChannel, int clusterId,
                                const std::vector<int>& multiSelection, int targetIndex = -1);

    /**
     * Send one channel's visualisation rows as two datagrams, a
     * /remote/vis/delays one and a /remote/vis/levels one: each is <= 860 B at
     * 128 outputs + 32 reverbs, so it is never IP-fragmented. Arrays are the
     * engine's flat matrices indexed slot*stride + i, the slot resolved from
     * the permanent channelId; levels are linear and converted to dB here
     * (clamped [-60, 0]) to match the desktop bargraph labels.
     */
    void sendRemoteVisRows(int channelId,
                           const float* delaysMs, const float* levelsLinear,
                           int outputStride, int numOutputs,
                           const float* reverbDelaysMs, const float* reverbLevelsLinear,
                           int reverbStride, int numReverbs,
                           int targetIndex = -1);

    /** Channel pinned by a tablet via /remote/vis/pin (0 = none). */
    int getRemoteVisPinnedChannel(int targetIndex) const;

    /** All (targetIndex, pinnedChannel) pairs for connected remotes with an active pin. */
    std::vector<std::pair<int, int>> getConnectedRemoteVisPins() const;

    /**
     * While alive with quiet == true, /remote/vis/* sends leave the selection
     * and the delays/levels rows out of the Network Log; config and
     * outputArrays are still logged, so the log keeps showing what each tablet
     * is told about the rig. For the quiet-scene keepalive, whose unchanged
     * repeat every 2 s (up to ~130 entries per tablet) would otherwise bury the
     * messages being looked for. The datagrams and the sent count are
     * unaffected. quiet == false leaves the current setting alone. Message
     * thread only, like every /remote/vis/* send.
     */
    class ScopedQuietRemoteVisLog
    {
    public:
        ScopedQuietRemoteVisLog (OSCManager& owner, bool quiet) noexcept
            : manager (owner), wasQuiet (owner.remoteVisLogQuiet)
        {
            manager.remoteVisLogQuiet = wasQuiet || quiet;
        }

        ~ScopedQuietRemoteVisLog() noexcept
        {
            manager.remoteVisLogQuiet = wasQuiet;
        }

        ScopedQuietRemoteVisLog (const ScopedQuietRemoteVisLog&) = delete;
        ScopedQuietRemoteVisLog& operator= (const ScopedQuietRemoteVisLog&) = delete;

    private:
        OSCManager& manager;
        const bool wasQuiet;
    };

    //==========================================================================
    // IP Filtering
    //==========================================================================

    /**
     * Enable/disable IP filtering.
     * When enabled, only messages from target IPs are processed.
     */
    void setIPFilteringEnabled(bool enabled);
    bool isIPFilteringEnabled() const { return ipFilteringEnabled; }

    //==========================================================================
    // OSC Query
    //==========================================================================

    /**
     * Start the OSC Query server for parameter discovery.
     * @param oscPort UDP port for OSC messages (typically same as UDP receive port)
     * @param httpPort HTTP port for OSC Query discovery (e.g., 5005)
     * @return true if server started successfully
     */
    bool startOSCQuery(int oscPort, int httpPort);

    /**
     * Stop the OSC Query server.
     */
    void stopOSCQuery();

    /**
     * Check if OSC Query server is running.
     */
    bool isOSCQueryRunning() const;

    /**
     * @return The HTTP port the OSC Query server is bound on, or 0 if not running.
     */
    int getOSCQueryHttpPort() const;

    //==========================================================================
    // Tracking OSC
    //==========================================================================

    /**
     * Start the tracking OSC receiver.
     * @param port UDP port to listen on for tracking data
     * @param pathPattern OSC path pattern (e.g., "/wfs/tracking <ID> <x> <y> <z>")
     * @return true if started successfully
     */
    bool startTrackingReceiver(int port, const juce::String& pathPattern);

    /**
     * Stop the tracking OSC receiver.
     */
    void stopTrackingReceiver();

    /**
     * Check if tracking OSC receiver is running.
     */
    bool isTrackingReceiverRunning() const;

    /**
     * Update tracking transformations (offset, scale, flip).
     */
    void updateTrackingTransformations(float offsetX, float offsetY, float offsetZ,
                                        float scaleX, float scaleY, float scaleZ,
                                        bool flipX, bool flipY, bool flipZ);

    /**
     * Update tracking path pattern while receiver is running.
     * @return true if pattern is valid
     */
    bool updateTrackingPathPattern(const juce::String& pathPattern);

    //==========================================================================
    // PSN Tracking
    //==========================================================================

    /**
     * Start the PSN tracking receiver.
     * @param port UDP port to listen on (default 56565)
     * @param networkInterface Network interface for multicast (empty = default)
     * @param multicastAddress PSN multicast group (default 236.10.10.10)
     * @return true if started successfully
     */
    bool startPSNReceiver(int port = 56565,
                          const juce::String& networkInterface = "",
                          const juce::String& multicastAddress = "236.10.10.10");

    /**
     * Stop the PSN tracking receiver.
     */
    void stopPSNReceiver();

    /**
     * Check if PSN tracking receiver is running.
     */
    bool isPSNReceiverRunning() const;

    /**
     * Update PSN tracking transformations (offset, scale, flip).
     */
    void updatePSNTransformations(float offsetX, float offsetY, float offsetZ,
                                   float scaleX, float scaleY, float scaleZ,
                                   bool flipX, bool flipY, bool flipZ);

    //==========================================================================
    // RTTrP Tracking
    //==========================================================================

    /**
     * Start the RTTrP tracking receiver.
     * @param port UDP port to listen on (default 24220)
     * @return true if started successfully
     */
    bool startRTTrPReceiver(int port = RTTrP::DEFAULT_PORT);

    /**
     * Stop the RTTrP tracking receiver.
     */
    void stopRTTrPReceiver();

    /**
     * Check if RTTrP tracking receiver is running.
     */
    bool isRTTrPReceiverRunning() const;

    /**
     * Update RTTrP tracking transformations (offset, scale, flip).
     */
    void updateRTTrPTransformations(float offsetX, float offsetY, float offsetZ,
                                     float scaleX, float scaleY, float scaleZ,
                                     bool flipX, bool flipY, bool flipZ);

    //==========================================================================
    // Tracking MQTT
    //==========================================================================

    /** Start the MQTT tracking receiver. */
    bool startMQTTReceiver(const juce::String& host, int port, const juce::String& topic);

    /** Hand the running MQTT receiver the show's tag table and JSON field names. */
    void loadMQTTMapping();

    /** Stop the MQTT tracking receiver. */
    void stopMQTTReceiver();

    /** Check if MQTT tracking receiver is running. */
    bool isMQTTReceiverRunning() const;

    /** Update MQTT tracking transformations. */
    void updateMQTTTransformations(float offsetX, float offsetY, float offsetZ,
                                    float scaleX, float scaleY, float scaleZ,
                                    bool flipX, bool flipY, bool flipZ);

    /** Get the MQTT receiver (for tag ID table access from UI). */
    TrackingMQTTReceiver* getMQTTReceiver() { return mqttReceiver.get(); }

    //==========================================================================
    // Logging
    //==========================================================================

    /**
     * Get the OSC logger for UI display.
     */
    OSCLogger& getLogger() { return logger; }

    /**
     * Enable/disable logging.
     */
    void setLoggingEnabled(bool enabled);

    //==========================================================================
    // Statistics
    //==========================================================================

    struct Statistics
    {
        int messagesSent = 0;
        int messagesReceived = 0;
        int messagesCoalesced = 0;
        int parseErrors = 0;
    };

    Statistics getStatistics() const;
    void resetStatistics();

    //==========================================================================
    // Callbacks
    //==========================================================================

    /**
     * Callback when a REMOTE inputNumber message is received.
     * UI can register to switch channel selection.
     */
    std::function<void(int channelId)> onRemoteChannelSelect;

    /**
     * Callback when connection status changes for any target.
     */
    std::function<void(int targetIndex, ConnectionStatus status)> onConnectionStatusChanged;

    /**
     * Callback when a Remote client has connected and initial data (positions, names, etc.) has been sent.
     * UI can use this to send additional data like composite deltas.
     * @param targetIndex The target index that just connected
     */
    std::function<void(int targetIndex)> onRemoteConnectionReady;

    /** Callback when a Remote client reports a protocol version different from ours
     *  (kRemoteProtocolVersion). The connection proceeds anyway; the UI should show a
     *  persistent warning telling the operator to update the tablet app (or this app).
     *  Fired on the message thread. */
    std::function<void(int targetIndex, int remoteVersion, int expectedVersion)> onRemoteProtocolMismatch;

    /** Callback when a Remote target has been pinged repeatedly with no pong (~10 s).
     *  Likely causes: no tablet at that IP, or a pre-v2 tablet app that silently
     *  ignores versioned pings. sendsFailing is true when the OS refused nearly
     *  every one of those pings rather than sending it unanswered: the fault is
     *  then on this machine, typically macOS's Local Network permission. Fired
     *  once per connection attempt, on the message thread, and again after
     *  connectTarget (any Network-tab edit) re-arms it, or with sendsFailing
     *  false once a ping gets out after a sendsFailing stall; cleared when a
     *  pong finally arrives. */
    std::function<void(int targetIndex, bool sendsFailing)> onRemoteHandshakeStalled;

    /** Callback when a remote pad touch event is received.
     *  Args: zoneId, touchState (0=UP, 1=DOWN, 2=MOVE), dx, dy, pressure */
    std::function<void (int, int, float, float, float)> onRemotePadTouch;

    /** Callback when a tablet pins a visualisation channel via /remote/vis/pin
     *  (1-based channelId; not fired for unpin). MainComponent answers with that
     *  channel's rows sent to that target only. Fired async on the message thread.
     *  Must NOT alter the tablet's selection or trigger a channel dump. */
    std::function<void(int targetIndex, int channelId)> onRemoteVisPinRequested;

    /** Callback when a tablet asks for the whole visualisation state via
     *  /remote/vis/request, and again once a full state dump to a tablet has
     *  gone out (the dump carries the vis config but no selection or rows).
     *  MainComponent answers with config + outputArrays + selection + rows,
     *  plus that tablet's pinned rows, sent to that target only. restatedPin
     *  is the pin the request restated (0 = none, > 0 = the tablet named a
     *  channel by number), or -1 when nothing was restated (a request with
     *  no argument, or the post-dump refresh). Fired async on the message
     *  thread. Must NOT alter the tablet's selection or trigger a channel dump. */
    std::function<void(int targetIndex, int restatedPin)> onRemoteVisRefreshRequested;

    /** Check if any remote target is connected */
    bool hasConnectedRemote() const
    {
        for (auto& rs : remoteStates)
            if (rs.phase == RemoteConnectionState::Phase::Connected)
                return true;
        return false;
    }

    /** Send pad configuration to all connected remotes */
    void sendRemotePadConfig (bool enabled, int gridCols, int gridRows,
                              float sensitivity, const std::map<int, int>& zoneToInput);

    /**
     * Callback when position data is received from REMOTE protocol.
     * UI can register to trigger map repaint.
     */
    std::function<void()> onRemotePositionReceived;

    /**
     * Callback when position data is received via OSC or REMOTE protocol.
     * Used for path mode waypoint capture when max speed + path mode are enabled.
     * @param channelIndex 0-based channel index
     * @param x, y, z The new position coordinates (after constraints applied)
     */
    std::function<void(int channelIndex, float x, float y, float z)> onRemoteWaypointCapture;

    /**
     * Callback when combined XY position is received via REMOTE protocol.
     * Used to update composite delta tracking to prevent false "back" movement.
     * Called AFTER the position is set in the state, so composite delta can be computed.
     * @param channelIndex 0-based channel index
     * @param targetX The new target X position
     * @param targetY The new target Y position
     */
    std::function<void(int channelIndex, float targetX, float targetY)> onRemotePositionXYUpdated;

    //==========================================================================
    // Snapshot OSC Commands
    //==========================================================================

    /** Callback when a snapshot load is requested via OSC: /wfs/input/snapshot/load <name> */
    std::function<void(const juce::String& snapshotName)> onSnapshotLoadRequested;

    /** Callback when a snapshot store is requested via OSC: /wfs/input/snapshot/store <name> */
    std::function<void(const juce::String& snapshotName)> onSnapshotStoreRequested;

    /** Fired after an ACCEPTED channel-count write from OSC (today only
        /wfs/config/effectChannels, the one count any protocol can address).
        The host reconfigures exactly as it does for the System Config editor
        and for the MCP lifecycle tools, which own the same callback shape -
        without it the count moves and the render-source budget, the routing
        matrices and the patch rows stay as they were until something else
        happens to reconfigure. Runs on the message thread. */
    std::function<void()> onChannelTopologyChanged;

    //==========================================================================
    // Effects tab verbs: /wfs/effect/selected <ID>, /wfs/effect/editOnMap
    // <0|1>, /wfs/effect/clear <ID>, /wfs/effect/clearAll. Actions, not
    // parameters: nothing is stored, so nothing coalesces and nothing echoes.
    // Each accepted one is logged to the session log by address.
    //==========================================================================

    /** The tab shows this channel (1-based). */
    std::function<void (int effectId)> onEffectSelected;

    /** The Effects tab's Edit-on-Map toggle, and the Map's effect edit mode with it. */
    std::function<void (bool enabled)> onEffectEditOnMap;

    /** Emergency clear of one chain (1-based id) or of every chain (-1). */
    std::function<void (int effectIdOrMinusOne)> onEffectClear;

    //==========================================================================
    // AutomOtion transport, the same five under /wfs/input/ and /wfs/effect/:
    //   otomoStart <ID>, otomoStop <ID>, otomoPause <ID> [0|1],
    //   otomoStopAll, otomoPauseResumeAll [0|1]
    // plus the stored latch's own address, otomoPauseResume <ID> [0|1], which
    // takes the same road: a pause is an act on the processor, and a latch
    // written without one would show "paused" over a source still moving.
    // Pause values follow the latch: 0 = pause, 1 = resume, absent = toggle.
    //==========================================================================

    enum class OtomoTransport { Start, Stop, Pause, StopAll, PauseResumeAll };

    /** Runs on the message thread. slot is the 0-based input slot or effect
        index (-1 for the two global verbs); value is 0, 1 or -1 (toggle). */
    std::function<void (bool effects, OtomoTransport action, int slot, int value)> onOtomoTransport;

    //==========================================================================
    // QLab Integration
    //==========================================================================

    /**
     * Check if any target is configured with QLab protocol.
     */
    bool hasQLabTarget() const;

    /**
     * Get the QLab patch number for the first QLab target found.
     */
    int getQLabPatchNumber() const;

    /**
     * Send a QLab cue sequence with query-response flow.
     * Creates group cue, queries its unique ID from QLab, then creates
     * each network cue, queries its unique ID, and moves it into the group.
     * Runs on a background thread to avoid blocking the UI.
     * @param sequence The structured cue sequence from QLabCueBuilder
     * @param onComplete Callback when every target has the cues (called on message thread).
     * @param onFailed   Called instead when one has not, with the QLab targets that
     *                   did not get a whole export, by their address.
     */
    void sendToQLab (const QLabCueSequence& sequence,
                     std::function<void(int sentCount)> onComplete = nullptr,
                     std::function<void (const juce::String& targets)> onFailed = nullptr);

    //==========================================================================
    // Go.dot Integration (Go.dot's docs/godot-authoring-protocol-0.1.md)
    //==========================================================================

    /** True when a target is configured with the Go.dot protocol. */
    bool hasGoDotTarget() const;

    /** Declare WFS-DIY to every Go.dot target with Tx on: the root /wfs, the
        UDP receive port (where Go.dot's cues and answers arrive) and the
        OSCQuery port, 0 when OSCQuery is off. Go.dot fetches the OSCQuery
        description and offers it as menus, so this is sent on connect, when
        OSCQuery starts, and whenever the list of snapshots changes. */
    void declareToGoDot();
    juce::int64 goDotChannelsChangedMs = 0;   // 0 = nothing to tell

    /** Write one cue into every Go.dot target (one datagram, or chunks under
        1200 bytes): after the standby, or, when its id names a cue Go.dot
        already has, in place. No thread, no reply port, no pacing - Go.dot
        answers each datagram on the receive port. onDone runs on the message
        thread exactly once: with the first refusal, else the first chunk's
        answer; with an Answer whose outcome is empty when nothing answered
        within two seconds. */
    void sendToGoDot (const GoDot::Cue& cue, std::function<void (const GoDot::Answer&)> onDone);

    /** Go.dot's answers to a declare (/godot/declared, /godot/described),
        for the status line. Message thread. */
    std::function<void (const GoDot::Answer&)> onGoDotAnswer;

    /** The snapshot names the OSCQuery tree offers at /wfs/input/snapshot/load
        (Go.dot's menu). Set by the host. Message thread. */
    std::function<juce::StringArray()> snapshotNamesProvider;

    /** A snapshot was stored, deleted or renamed: the tree's names change, so
        LISTENing clients hear PATH_CHANGED and Go.dot is declared to again,
        which makes it read the description afresh. */
    void notifySnapshotsChanged();

    /**
     * Step all active input-parameter ramps. Call at ~50 Hz from the main
     * timer; progress uses wall-clock elapsed time so late timer ticks do not
     * stretch ramp durations. Ramps are started when an incoming OSC message
     * carries a non-zero "transition time in seconds" third argument on a
     * ramp-capable input parameter (see OSCMessageRouter::isInputParamRampCapable).
     */
    void processParameterRamps() { parameterRamper.process(); }

    /** Cancel all in-flight input parameter ramps. */
    void cancelAllParameterRamps() { parameterRamper.cancelAll(); }

    /**
     * Send "sampler playing" state to all connected Remote targets for a single input.
     * Used to drive the orange playing-ring around the compound marker on the remote.
     * @param channelId 1-based channel ID
     * @param playing   true while a sampler cell is actively playing on this channel
     */
    void sendInputSamplerPlayingState(int channelId, bool playing);

    /** SELF-TEST ONLY. Feeds a burst of messages through the real receive
        path, as if from one UDP client, then drains the coalesce map at once
        instead of on the next message-loop turn - so what a burst leaves
        behind (the order its writes landed in) can be asserted synchronously.
        The drain the receive path schedules still runs later, on an empty
        map. Message thread only. */
    void receiveBurstForSelfTest (const std::vector<juce::OSCMessage>& burst);

private:
    /** Send an OSC message directly to a target, bypassing the rate limiter.
     *  Used for QLab command sequences that must not be coalesced. */
    void sendMessageDirect (int targetIndex, const juce::OSCMessage& message);

    /** One Go.dot answer, arriving on the receive port. Message thread. */
    void handleGoDotAnswer (const juce::OSCMessage& message, const juce::String& senderIP);

    /** Report the captures Go.dot has not answered in time. From the timer. */
    void expireGoDotCaptures();

    /** A capture waiting for its answers, keyed by cue id: one per datagram per
        Go.dot target. The first refusal decides; else the first answer does. */
    struct PendingGoDotCapture
    {
        int expected = 0;
        int answered = 0;
        bool reported = false;
        GoDot::Answer first;
        juce::int64 deadline = 0;
        std::function<void (const GoDot::Answer&)> onDone;
    };
    std::map<juce::String, PendingGoDotCapture> pendingGoDotCaptures;

    /** A declare nobody answered - Go.dot started after WFS-DIY - is sent
        again every ten seconds until one is answered. Message thread. */
    juce::int64 goDotLastDeclareMs = 0;
    bool goDotDeclareAnswered = true;

    /** Whether the next declare says WFS-DIY reads bundles (Go.dot namespace
        draft 88). Turned over when a declare goes unanswered, since a Go.dot
        older than that refuses the form in silence; kept once answered. */
    bool goDotDeclareSaysBundles = true;

    /** Whether the long form has been tried again since a short one was
        answered (Go.dot namespace draft 88, AVE). A WFS-DIY started before
        Go.dot turns the form over at every unanswered declare, so the short
        form can be the one Go.dot happens to hear first; one more long
        declare then tells an older Go.dot from a newer one. Cleared when a
        Go.dot target connects. */
    bool goDotDeclareProbed = false;

    //==========================================================================
    // ValueTree::Listener
    //==========================================================================

    void valueTreePropertyChanged(juce::ValueTree& tree, const juce::Identifier& property) override;
    // Structural edits matter only to the tablet map (/remote/map/*): an output
    // added or removed, a drawn shape added or deleted.
    void valueTreeChildAdded(juce::ValueTree& parent, juce::ValueTree& child) override;
    void valueTreeChildRemoved(juce::ValueTree& parent, juce::ValueTree& child, int) override;
    void valueTreeChildOrderChanged(juce::ValueTree& parent, int, int newIndex) override
    {
        auto moved = parent.getChild(newIndex);
        valueTreeChildAdded(parent, moved);
    }
    void valueTreeParentChanged(juce::ValueTree&) override {}

    //==========================================================================
    // OSC Receiver Listeners (nested classes to track transport type)
    //==========================================================================

    /** Internal listener for UDP receiver */
    class UDPListener : public OSCReceiverWithSenderIP::Listener
    {
    public:
        explicit UDPListener(OSCManager& owner) : owner(owner) {}
        void oscMessageReceived(const juce::OSCMessage& message, const juce::String& senderIP) override;
        void oscBundleReceived(const juce::OSCBundle& bundle, const juce::String& senderIP) override;
    private:
        OSCManager& owner;
    };

    /** Internal listener for TCP receiver */
    class TCPListener : public OSCReceiverWithSenderIP::Listener
    {
    public:
        explicit TCPListener(OSCManager& owner) : owner(owner) {}
        void oscMessageReceived(const juce::OSCMessage& message, const juce::String& senderIP) override;
        void oscBundleReceived(const juce::OSCBundle& bundle, const juce::String& senderIP) override;
    private:
        OSCManager& owner;
    };

    friend class UDPListener;
    friend class TCPListener;

    //==========================================================================
    // Timer
    //==========================================================================

    void timerCallback() override;

    /** ArrayMuteState::Listener: coalesce a burst of changes into one send. */
    void arrayMuteChanged (int arrayId, bool muted) override;

    /** AsyncUpdater: the coalesced /remote/array/mute broadcast. */
    void handleAsyncUpdate() override;

    //==========================================================================
    // Internal Methods
    //==========================================================================

    void handleIncomingMessage(const juce::OSCMessage& message,
                               const juce::String& senderIP,
                               int port,
                               ConnectionMode transport);
    void handleIncomingBundle(const juce::OSCBundle& bundle,
                              const juce::String& senderIP,
                              int port,
                              ConnectionMode transport);

    /** Drain shim: parses one item out of OSCIngestQueue (raw bytes
     *  off the wire) and dispatches via the same path the legacy
     *  parseOSCData → notifyMessage → handleIncomingMessage flow used.
     *  Called on the MM thread only. */
    void dispatchIngestedItem(const juce::MemoryBlock& data,
                              const juce::String& senderIP,
                              int port,
                              ConnectionMode transport,
                              bool fromPair = false,
                              int senderPortIfKnown = -1);

    // AN ITEM OF THE PAIR'S QUEUE, IN ITS TURN. A record of the stream is
    // dispatched as it comes, and its handler may put its write off (a queued
    // update, a callAsync). One of the mirror's frames (the other machine's
    // edits, a command, the whole show) must be applied after every write the
    // records before it have put off, and before the records after it are
    // even looked at: a show taken whole moves the channels, and a record
    // works out which channel it means when it is dispatched. So a mirror
    // frame is applied a turn of the message loop later, and what comes out
    // of the queue meanwhile waits behind it.
    struct PairItem
    {
        juce::MemoryBlock data;
        juce::String senderIP;
        int port = 0;
        int senderPort = 0;
        ConnectionMode transport = ConnectionMode::UDP;
    };
    void dispatchPairItem (PairItem item);
    void runPairMirrorFrame (const PairItem& item);
    void resumePairItems();
    std::deque<PairItem> pairItemsWaiting;      // behind a mirror frame that is being applied
    bool pairMirrorFramePending = false;

    // The item being dispatched (message thread): its bytes for the stream,
    // the port it was sent from, and whether the leader's stream brought it
    const juce::MemoryBlock* dispatchingBytes = nullptr;
    int dispatchingSenderPort = 0;
    bool dispatchingFromPair = false;
    bool dispatchingStreamed = false;
    void streamDispatchingItem (const juce::String& senderIP, int port, ConnectionMode transport);
    static bool holdsAStreamedMessage (const juce::OSCBundle& bundle);
    void handleStandardOSCMessage(const juce::OSCMessage& message,
                                  const juce::String& senderIP = juce::String(),
                                  int port = 0,
                                  ConnectionMode transport = ConnectionMode::UDP);
    void handleRemoteInputMessage(const juce::OSCMessage& message,
                                  const juce::String& senderIP = juce::String(),
                                  int port = 0,
                                  ConnectionMode transport = ConnectionMode::UDP);
    void handleRemotePositionDelta(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet);
    void handleRemoteParameterSet(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet);
    void handleRemoteParameterDelta(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet);
    void handleRemotePositionXY(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet);
    void handleArrayAdjustMessage(const juce::OSCMessage& message);
    void handleClusterMoveMessage(const juce::OSCMessage& message);
    void handleClusterScaleRotationMessage(const juce::OSCMessage& message);
    void handleClusterCumulativeScaleRotationMessage(const juce::OSCMessage& message, const juce::String& senderIP);
    void applyClusterGesture(int clusterId);
    void forgetClusterGesturesOf(int targetIndex);
    void handleClusterLFOMessage(const juce::OSCMessage& message);
    void handleADMOSCMessage(const juce::OSCMessage& message);
    /** The position half of the above; message thread only. */
    void applyADMOSCPosition (int channelIndex, const OSCMessageRouter::ParsedADMOSCMessage& parsed);

    /** What ADM last sent to an object on a polar mapping, and the position it
        put the input at, for the axis that comes alone. Message thread. */
    struct AdmPolarHeld
    {
        int mapping = -1;
        float azimuth = 0.0f, elevation = 0.0f, distance = 0.0f;
        float x = 0.0f, y = 0.0f, z = 0.0f;
    };
    std::map<int, AdmPolarHeld> admPolarHeld;   // object id -> held

    // What handleAsyncUpdate() has to do
    std::atomic<bool> arrayMutesChanged { false }, mqttTagsChanged { false };

    /** The direction /wfs/input/offsetR and its kin were last given, for the
        radius that comes after it: a radius of 0 has none, and a negative one
        turns it. Only while the value is still where they put it. */
    struct PolarHeld
    {
        float theta = 0.0f, phi = 0.0f;
        float radius = 0.0f, flat = 0.0f;           // in space and in the XY plane, with their sign
        float x = 0.0f, y = 0.0f, z = 0.0f;         // where that put it
    };
    std::map<std::pair<int, juce::String>, PolarHeld> polarHeld;   // channel number, "position" or "offset"

    /** Resolve an input channel NUMBER that arrived from outside the app to its slot.
     *  Inbound resolution only: the transmit side must keep calling
     *  getSlotForChannelNumber directly — see the implementation.
     *  Message thread only; the ownership latch writes the ValueTree. */
    int resolveExternalInputSlot(int channelNumber);

    /** `slot` as it is; when it is none, the number nobody has is said in the
        session log, once for each. */
    int notedSlot(int slot, const char* family, int number);
    std::set<std::pair<juce::String, int>> unknownChannelsSaid;

    /** A message of the tablets', the clusters', the arrays' or ADM's form that
        does not hold what it needs. In the log once for each address: these are
        sent many times a second, by programs that go on doing it. */
    void refuseIncomplete (const juce::OSCMessage& message, const juce::String& needs);
    /** In the session log the first time this is said of this address. */
    void sayOnceOf (const juce::String& address, const juce::String& what);
    std::set<juce::String> incompleteSaid;
    /** The same for an output and an effect: their numbers are permanent too. */
    int resolveExternalOutputSlot(int outputNumber);
    int resolveExternalEffectSlot(int effectNumber);

    /** Send ADM-OSC position for an input to all ADM-OSC targets (transmit). */
    void sendADMOSCPosition(int channelIndex);

    /** Send ADM-OSC gain for an input to all ADM-OSC targets (transmit). */
    void sendADMOSCGain(int channelIndex);

    /** Send ADM-OSC name for an input to all ADM-OSC targets (transmit). */
    void sendADMOSCName(int channelIndex);

    /** Rebuild cached ADM-OSC mapping configs from ValueTree. */
    void rebuildADMOSCMappingCache();

    // Stage bounds for constraint application
    float getStageMinX() const;
    float getStageMaxX() const;
    float getStageMinY() const;
    float getStageMaxY() const;
    float getStageMaxZ() const;

    // Apply constraints to position values (returns constrained value)
    float applyConstraintX(int channelIndex, float value) const;
    float applyConstraintY(int channelIndex, float value) const;
    float applyConstraintZ(int channelIndex, float value) const;
    // Apply distance constraint for Cylindrical/Spherical modes (modifies position in place)
    void applyConstraintDistance(int channelIndex, float& x, float& y, float& z) const;

    void sendRemoteChannelDump(int channelId, int selectedOnTarget);

    /** Build the ~80-message detailed parameter dump for one channel (1-based).
     *  Shared by sendRemoteChannelDump and collectStateDumpMessages so the full
     *  dump and the channel-select dump can't drift apart.
     *  Must be called on the message thread (reads ValueTree state). */
    std::vector<juce::OSCMessage> collectRemoteChannelDumpMessages(int channelId);

    /**
     * Check if tracking is fully active for an input.
     * Requires global tracking enabled, protocol not disabled, AND per-input tracking active.
     * @param channelIndex 0-based channel index
     */
    bool isInputFullyTracked(int channelIndex) const;

    /**
     * Send the computed "fully tracked" state to all connected Remote targets.
     * @param channelId 1-based channel ID
     */
    void sendInputFullyTrackedState(int channelId);

    /**
     * Send tracking state for all inputs to all connected Remote targets.
     * Called when global tracking settings change.
     */
    void sendAllTrackingStatesToRemote();

    /**
     * Send cluster configurations (referenceMode, trackedInput) to a Remote target.
     * Called during handshake and on config resend.
     */
    void sendAllClusterConfigsToRemote(int targetIndex);

    /**
     * Send stage configuration to all connected Remote targets.
     * Sends origin, dimensions, and shape. Input count (/inputs) is sent separately.
     */
    void sendStageConfigToRemote();

    void sendParameterUpdate(int targetIndex, const juce::Identifier& paramId,
                             int channelId, float value, bool isOutput);

    bool isAllowedIP(const juce::String& senderIP) const;

    /** The sender of the message being dispatched, for the OSCQuery server: its
        address, and the port it was sent from. Deferred work takes this along. */
    juce::String originOf(const juce::String& senderIP) const;

    void updateTargetStatus(int targetIndex, ConnectionStatus newStatus);
    /** What came of an export: the cues QLab answered for, and whether it
        answered to the end. */
    struct QLabExport { int cues = 0; bool answered = false; };
    QLabExport exportToQLab(const QLabCueSequence& sequence, int target, bool checkSender);
    void udpTargetOpen(int targetIndex);
    void refuseUnknownAddress (const juce::String& address, const juce::String& senderIP, int port, ConnectionMode transport);
    void portUnavailable(const juce::String& what, int port, const juce::String& transport);
    // A target that takes the connection and closes it at once would fill the log
    struct TCPDrops { juce::uint32 connectedMs = 0; int shortOnes = 0; };
    std::array<TCPDrops, MAX_TARGETS> tcpDrops;
    void logTCPStatus(int targetIndex, ConnectionStatus newStatus);

    // Remote handshake/heartbeat methods
    void sendRemotePing(int targetIndex);
    void sendRemoteHeartbeat(int targetIndex);
    void handleRemotePong(int targetIndex, int sequenceNumber, int remoteVersion);
    void handleRemoteHeartbeatAck(int targetIndex, int sequenceNumber);
    void onRemoteConnected(int targetIndex, bool isReconnection);
    void onRemoteDisconnected(int targetIndex);
    void sendAllInputPositionsToRemote(int targetIndex);
    void sendAllInputParametersToRemote(int targetIndex);

    /** Collect all state dump messages for a Remote target into a vector.
     *  Must be called on the message thread (reads ValueTree state). */
    std::vector<juce::OSCMessage> collectStateDumpMessages(int targetIndex);

    /** Append all per-input OSC messages (name, positions, offsets, cluster, tracking,
     *  and every other remote-mapped parameter) for one 0-based channel. Shared by the
     *  full dump and the per-channel resync so the two paths never drift.
     *  Must be called on the message thread (reads ValueTree state). */
    void appendInputMessages(std::vector<juce::OSCMessage>& messages, int ch);

    /** Collect per-input messages for a specific set of 1-based channel IDs (used to
     *  answer a tablet re-request for channels lost in transit).
     *  Must be called on the message thread (reads ValueTree state). */
    std::vector<juce::OSCMessage> collectChannelDumpMessages(const std::vector<int>& channelIds);

    /** Resend state to one connected Remote target: the given 1-based channel IDs, or
     *  the full state when the list is empty. Collects on the caller thread, sends on a
     *  background thread as paced bundles. */
    void resendChannelsToRemote(int targetIndex, std::vector<int> channelIds);

    /** Post onRemoteVisRefreshRequested(targetIndex, -1) to the message thread.
     *  Called from the detached dump-sender threads once a full dump has gone
     *  out, so the vis selection and rows land after the dump instead of
     *  racing it. */
    void notifyRemoteVisRefreshAsync(int targetIndex);

    int findRemoteTargetByIP(const juce::String& senderIP) const;

    //==========================================================================
    // Members
    //==========================================================================

    WFSValueTreeState& state;

    // Receivers (custom implementations that expose sender IP)
    std::unique_ptr<OSCReceiverWithSenderIP> udpReceiver;
    std::unique_ptr<OSCTCPReceiver> tcpReceiver;
    UDPListener udpListener { *this };
    TCPListener tcpListener { *this };
    bool listening = false;

    // Inbound coalesce + bounded FIFO. UDP and TCP receivers push raw
    // bytes here; the queue posts a single drain callAsync per tick.
    std::unique_ptr<OSCIngestQueue> ingestQueue;

    // What the leader's stream brings while this machine follows: a queue of
    // its own, with the same rules, drained on the message thread as the other
    std::unique_ptr<OSCIngestQueue> pairIngestQueue;
    std::map<juce::String, juce::var> pairValuesPushed;     // /wfs/pair/<name> as OSCQuery's listeners last had them

    struct PairForRemotes
    {
        juce::String role, state, alarm;
        bool linked = false;
        int inStep = -1;
        bool operator== (const PairForRemotes& o) const
        {
            return role == o.role && state == o.state && alarm == o.alarm && linked == o.linked && inStep == o.inStep;
        }
    };
    PairForRemotes pairForRemotes;
    void sendRemotePair (int targetIndex);

    juce::String goDotPairRole, goDotPairHost;
    int goDotPairPort = 0, goDotPairQueryPort = 0;
    juce::int64 goDotPairSentMs = 0;        // when the pair was last told to Go.dot; 0: not yet
    bool goDotPairAnswered = false;         // Go.dot answered /godot/paired at least once
    bool goDotPairUnknownSaid = false;      // that it never did, said once
    juce::String goDotPairToldAs;           // what Go.dot was last told of the pair, so the log says it once
    std::array<int, MAX_TARGETS> sendFailureSaid {};    // the reason last said for each target's failed sends, 0 for none
    juce::int64 goDotPairSentRepeatMs = 0;
    juce::String goDotPairOutcome;              // Go.dot's last answer about the pair
    juce::int64 goDotPairWaitingSinceMs = 0;    // the first telling Go.dot could have answered (it answers declares) and has not
    void sendGoDotPair();
    std::atomic<juce::uint64> pairStreamPushed { 0 };
    int pairStreamWaitingInQueue() const;

    // A main and a backup processor: the gate in front of that queue, and the
    // hold on the way out (setPairSeat)
    Pair::Gate pairGate;
    std::atomic<bool> pairHolding { false };
    juce::uint32 pairTargetsStartMs = 0;        // when the tablets get the whole state after a hold; 0: not waiting
    void startTargetsAfterHold();

    // What the gate held goes by as fast as the ingest queue takes it, never
    // faster: its FIFO drops what arrives when it is full, the newest first
    static constexpr int pairReplayMostWaiting = 2048;      // of the queue's 4096
    juce::uint64 pairReplayPumped = 0;          // handed to the queue since the gate began to open
    juce::uint64 pairReplayBaseline = 0;        // what the queue had dealt with by then
    juce::uint64 ingestDealtWith() const;
    int pairReplayWaitingInQueue() const;
    void pumpPairReplay();

    class PairReplayTimer : public juce::Timer
    {
    public:
        explicit PairReplayTimer (OSCManager& o) : owner (o) {}
        void timerCallback() override { owner.pumpPairReplay(); }
    private:
        OSCManager& owner;
    };
    PairReplayTimer pairReplayTimer { *this };
    void dumpToRemote (int targetIndex);
    bool refuseExportWhileHolding (const char* what);
    bool heldBack (const juce::OSCMessage& message) const
    {
        return pairHolding.load() && ! Pair::sendsWhileHolding (message.getAddressPattern().toString());
    }

    // Connections (one per target)
    std::array<std::unique_ptr<OSCConnection>, MAX_TARGETS> connections;
    std::array<TargetConfig, MAX_TARGETS> targetConfigs;
    std::array<ConnectionStatus, MAX_TARGETS> targetStatuses;

    // Global config
    GlobalConfig globalConfig;

    // Everything sent to the tablets as paced bundles, one after the other
    juce::ThreadPool remoteDumpThread { juce::ThreadPoolOptions {}.withThreadName ("Remote dump").withNumberOfThreads (1) };
    std::array<std::atomic<int>, MAX_TARGETS> remoteResendsWaiting {};
    juce::ThreadPool qlabExportThread { juce::ThreadPoolOptions {}.withThreadName ("QLab export").withNumberOfThreads (1) };
    juce::ThreadPool goDotExportThread { juce::ThreadPoolOptions {}.withThreadName ("Go.dot export").withNumberOfThreads (1) };
    std::array<std::atomic<int>, MAX_TARGETS + 1> remoteChannelDumpCount {};   // each tablet's newest channel selection; the last, of none known

    // Rate limiting
    OSCRateLimiter rateLimiter;

    // Logging
    OSCLogger logger;

    // IP filtering
    bool ipFilteringEnabled = false;

    // OSC Query server
    std::unique_ptr<OSCQueryServer> oscQueryServer;

    // Coalescing: pending incoming standard OSC updates (latest value per param+channel wins)
    /** One coalesced parameter write waiting for the message thread.

        `effectKind` and the two sub-indices are what an EFFECTS write needs and
        no other family has: an effect parameter can name an EQ instance, a
        band, a delay tap or one cell of a send row, and the generic parameter
        path refuses every one of those by design (it would resolve them to
        instance 1 while reporting success). The drain reads the kind and calls
        the typed accessor that takes the extra index.

        Kind::Unknown means "not an effects write" and leaves every other family
        exactly as it was. */
    struct PendingParamUpdate
    {
        juce::Identifier paramId;
        int channelId;
        juce::var value;
        juce::String origin;        // originOf the sender
        OSCMessageRouter::ParsedEffectMessage::Kind effectKind
            = OSCMessageRouter::ParsedEffectMessage::Kind::Unknown;
        int subA = 0;   // EQ/Dyn instance, delay tap, or send column (1-based, as sent);
                        // with Kind::Unknown, the band of an output EQ write
        int subB = 0;   // EQ band (1-based, as sent)
        // The address exactly as it arrived. Kept because a refusal raised
        // during the drain has to name what the sender typed: rebuilding a path
        // from the paramId prints "/wfs/effect/effectDelayTapTime", which is not
        // an address anybody can send.
        juce::String address;
    };

    /** The coalescing key. paramId + channel for every family that has only
        those two, plus the sub-indices when the write carries any.

        THE SUB-INDEX IS LOAD-BEARING. Without it, 64 cell writes to one effect
        share one key and 63 of them are discarded on the message thread - after
        the ingest queue's bypass list has gone to the trouble of delivering all
        64. The suffix is appended only when a sub-index is present, so the key
        of every pre-existing family is byte-identical to what it was. */
    static juce::String coalesceKey (const juce::Identifier& paramId, int channelIndex,
                                     int subA = 0, int subB = 0)
    {
        juce::String key = paramId.toString() + ":" + juce::String (channelIndex);
        if (subA != 0 || subB != 0)
            key += ":" + juce::String (subA) + ":" + juce::String (subB);
        return key;
    }

    /** Coalesced writes that land together, in one message-loop callback. Key =
        coalesceKey(), latest value + sender win.

        A command that READS parameters (an AutomOtion start) closes the batch:
        what arrived before it is applied before it runs, what arrives after it
        goes into the next batch and cannot reach it. Guarded by
        pendingParamLock. */
    struct ParamBatch
    {
        std::map<juce::String, PendingParamUpdate> updates;

        /** The axes received for each input. Applied together, after the
            parameters: the distance limit takes all three, and axis by axis it
            moved the one that was already right. */
        struct Position
        {
            std::array<std::optional<float>, 3> axes;
            std::array<juce::String, 3> origins;    // of each axis: two senders can share an input
        };
        std::map<int, Position> positions;

        bool scheduled = false;
    };
    std::shared_ptr<ParamBatch> openParamBatch { std::make_shared<ParamBatch>() };
    juce::CriticalSection pendingParamLock;

    void queueParamUpdate (const juce::String& key, PendingParamUpdate update);
    std::shared_ptr<ParamBatch> closeParamBatch();
    void applyParamBatch (ParamBatch& batch);

    // When OSC last put each effect's delay on a pattern (message thread)
    std::map<int, juce::int64> delayPatternCameMs;
    static constexpr juce::int64 delayPatternHoldsMs = 500;
    void queuePosition (int channelIndex, int axis, float value, const juce::String& senderIP);
    void applyPosition (int channelIndex, const ParamBatch::Position& position);

    /** Run a command that reads or replaces parameters (a start, a snapshot, a
        fade) in the order it was received: after what came before it, and before
        what comes after. */
    void runInArrivalOrder (std::function<void()> command);

    /** /wfs/input|reverb|effect/muteMacro: applied to the mute row, not stored. */
    void queueMuteMacro (const juce::Identifier& macroId, int channelIndex, const juce::var& value, const juce::String& senderIP);

    // Smooth ramps for input parameters that accept an optional 3rd OSC float
    // argument ("transition time in seconds"). Stepped at 50 Hz by MainComponent.
    OSCParameterRamper parameterRamper { state };
    void drainPendingParamUpdates();

    /** Apply one drained EFFECTS write through the typed accessor its kind
        names. Split out of the drain because the six per-channel shapes each
        resolve a different node, and because the generic parameter path refuses
        four of them on purpose. */
    void applyEffectUpdate (const PendingParamUpdate& upd);

    /** Report a refused inbound message to the SESSION log as well as the
        in-app Network table.

        OSCLogger starts disabled and the only thing that enables it is a human
        ticking the switch in the Network Log window, so logRejected on its own
        means "refused in a place nobody is looking" - the effects family's
        promise that a bad message is refused with a reason and never silently
        dropped is not kept by logRejected alone. Same conclusion, and the same
        remedy, as the ingest-queue drop counter already applies.

        Rate-limited because this is driven from the wire: a client stuck in a
        retry loop must not be able to fill the session log. The limit is a token
        bucket rather than a fixed interval, so an operator making a handful of
        mistakes while building a show sees every one of them and only a
        sustained flood is capped. Whatever it drops is counted and carried into
        the next line that gets through, so the log never claims fewer refusals
        than there were. */
    void logRefusalToSession (const juce::String& address, const juce::String& reason);

    /** The four received effect verbs (see the callbacks above). */
    void handleEffectVerb (const juce::String& verb, const juce::OSCMessage& message,
                           const juce::String& address, const juce::String& senderIP,
                           int port, spatcore::control::osc::ConnectionMode transport);

    /** The AutomOtion transport verbs (see onOtomoTransport). Returns false
        when the address is none of them, so routing carries on. */
    bool handleOtomoTransport (const juce::OSCMessage& message, const juce::String& address,
                               const juce::String& senderIP, int port,
                               spatcore::control::osc::ConnectionMode transport);

    // Token bucket for the above: 20 lines of burst, refilled at 5 a second.
    // Sized for the difference between an operator and a loop - a person
    // building a show makes mistakes in ones and twos and must see every one of
    // them, while a client stuck retrying cannot use more than 5 lines a second
    // of the session log no matter how fast it sends.
    juce::CriticalSection refusalLogLock;
    double refusalLogTokens = 20.0;
    juce::uint32 refusalLogLastRefillMs = 0;
    int suppressedRefusalCount = 0;


    // Tracking position filter (shared by all tracking receivers)
    TrackingPositionFilter trackingFilter;

    // Tracking OSC receiver
    std::unique_ptr<TrackingOSCReceiver> trackingReceiver;

    // Tracking PSN receiver
    std::unique_ptr<TrackingPSNReceiver> psnReceiver;

    // Tracking RTTrP receiver
    std::unique_ptr<TrackingRTTrPReceiver> rttrpReceiver;

    // Tracking MQTT receiver
    std::unique_ptr<TrackingMQTTReceiver> mqttReceiver;

    // ADM-OSC mapping cache
    ADMOSCMapping::CartesianMappingConfig admCartConfigs[4];
    ADMOSCMapping::PolarMappingConfig     admPolarConfigs[4];
    bool admMappingCacheDirty = true;
    bool admReceiving = false;  // Guard against echo loops during receive

    // ADM-OSC secondary UDP listeners (for target-port reception)
    struct ADMExtraListener
    {
        int port = 0;
        std::unique_ptr<OSCReceiverWithSenderIP> receiver;
        std::unique_ptr<UDPListener> listener;
    };
    std::vector<ADMExtraListener> admExtraListeners;
    void updateADMOSCListeners();

    // REMOTE protocol state
    /** The input whose parameters this tablet is sent: the one it has selected,
        whatever the desktop or another tablet has. Below 0: all the tablets. */
    void setTabletSelection(int tablet, int channelId);

    // Monotonic id stamped on each full state dump (/remote/dumpBegin and
    // /remote/stateComplete carry it) so the tablet can pair the markers and detect
    // a lost dumpBegin. Only touched on the message thread (collectStateDumpMessages).
    int nextDumpSequence = 1;

    // Last /remote/channelList payload the remotes were given, kept only to skip
    // an identical repeat: setInputChannelCounts is a loop over single add/remove
    // ops, so one 8 -> 64 count change funnels 56 structural edits through the
    // push. Every path that hands the remotes an inventory must write it —
    // sendRemoteChannelList and collectStateDumpMessages both do — or the guard
    // suppresses an edit the remotes never heard about. Only touched on the
    // message thread (both writers run there).
    std::vector<int> lastChannelListPayload;

    // Full state dumps collected per target (collectStateDumpMessages).
    // sendRemoteChannelList pushes new or retyped channels one message-loop turn
    // later and skips a target that got a full dump in between, which already
    // carries them: a snapshot recall that renumbers runs the structural funnel
    // right before its own re-dump. Message thread only.
    std::array<int, MAX_TARGETS> fullDumpsCollected {};

    // Cached pad config for state dump replay
    struct CachedPadConfig
    {
        bool enabled = false;
        int gridCols = 3, gridRows = 2;
        float sensitivity = 0.05f;
        std::map<int, int> zoneToInput;
    } cachedPadConfig;

    // Remote handshake/heartbeat state
    struct RemoteConnectionState
    {
        enum class Phase { Disconnected, Connecting, Connected };
        // Atomic: written on the message thread, read by detached dump-sender threads.
        std::atomic<Phase> phase { Phase::Disconnected };
        juce::int64 lastPingSentTime = 0;
        juce::int64 lastPongReceivedTime = 0;
        int pendingSequenceNumber = 0;
        int nextSequenceNumber = 1;
        bool wasConnectedBefore = false;
        // Protocol version the tablet reported in its pong (0 = unknown, 1 = legacy
        // tablet that sent a version-less ",i" pong).
        int reportedProtocolVersion = 0;
        // Handshake-stall detection: counts pings sent without a pong so the UI can
        // hint at what is wrong (no tablet at that address, or a v1 tablet that
        // silently ignores v2 ",ii" pings and will never answer).
        int pingAttemptsWhileConnecting = 0;
        bool noAddressSaid = false;
        // Inputs that moved in an edit of this tablet, for when it rests
        std::set<int> placesToTell;
        juce::int64 placesChangedMs = 0;
        bool stallNotified = false;
        // What the last stall notification of this attempt said (sendsFailing).
        bool stallSendsFailing = false;
        // Pings in a row the OS refused to send, counted by the rate limiter's
        // send callback as each ping goes out; a ping that gets out resets it.
        // It lets the stall tell pings that went out unanswered from pings that
        // never left: on macOS a denied Local Network permission makes every send
        // to the LAN fail (EHOSTUNREACH), which otherwise looks like any other
        // silent tablet. Pings only: echoes and dumps still going to a target
        // that has not answered would otherwise count too. Message thread only
        // (the rate limiter is a message-thread Timer).
        int consecutiveRefusedPings = 0;
        // Visualisation channel pinned by this tablet via /remote/vis/pin
        // (0 = follow mode). Reset on connect/disconnect; the tablet is the
        // pin authority and restates it — after reconnecting, and in the
        // optional argument of every /remote/vis/request — which also repairs
        // a pin cleared by a re-handshake the tablet never saw as a disconnect.
        int pinnedVisChannel = 0;
        // The input whose parameters it is sent. A tablet starts on 1, and says
        // so only when somebody picks another one.
        int selectedChannel = 1;
        // Since the last handshake it has not said which input it shows: one that
        // was started again shows input 1, one that only lost the link the last
        bool maybeOnInputOne = false;
        // When a /remote/vis/request from this tablet was last answered
        // (Time::getMillisecondCounter; see VIS_REQUEST_MIN_INTERVAL_MS).
        juce::uint32 lastVisRequestServedMs = 0;
        // When a /remote/map/request from this tablet was last answered
        // (same clock and limit as lastVisRequestServedMs).
        juce::uint32 lastMapRequestServedMs = 0;
    };
    std::array<RemoteConnectionState, MAX_TARGETS> remoteStates;

    static constexpr int HEARTBEAT_INTERVAL_MS = 2000;
    static constexpr int CONNECTION_TIMEOUT_MS = 6000;
    // Unanswered pings while Connecting before onRemoteHandshakeStalled fires (~10 s).
    static constexpr int STALL_PING_ATTEMPTS = 5;
    // At most one answered /remote/vis/request per tablet per interval. Each
    // answer is an unpaced burst (~110 KB for a 64-channel selection at 128
    // outputs + 32 reverbs), so a looping peer must not turn requests into a
    // flood; extras are dropped rather than queued, and the tablet retries.
    static constexpr int VIS_REQUEST_MIN_INTERVAL_MS = 250;

    // Loop prevention: tracks the protocol type of incoming message being processed
    // Set to Protocol::Disabled when not processing an incoming message
    // When set, only blocks re-sending to targets of the SAME protocol type.
    // Atomic: written on the message thread, read from detached dump-sender threads.
    std::atomic<Protocol> incomingProtocol { Protocol::Disabled };
    std::atomic<int> incomingTablet { -1 };     // which one, while that is Remote; -1 when not known

    /** Whether what is being applied came from this target. */
    bool isWhereItCameFrom (int targetIndex) const;

    // RAII guard for incomingProtocol. Set on construction, cleared to
    // Protocol::Disabled on scope exit (unless release() was called first).
    // Use release() before an outbound send that must run with the flag cleared.
    struct ScopedIncomingProtocol
    {
        ScopedIncomingProtocol (OSCManager& owner, Protocol proto, int fromTablet = -1) noexcept
            : manager (owner)
        {
            manager.incomingTablet = fromTablet;
            manager.incomingProtocol = proto;
        }

        ~ScopedIncomingProtocol() noexcept
        {
            if (! released)
                manager.incomingProtocol = Protocol::Disabled;
        }

        // What is written under this guard comes from a message of the
        // network: the other machine of a pair makes the same write from the
        // same message, and the mirror of local edits leaves it alone
        // (Pair/PairWriteScopes.h). To the end of the guard, released or not.
        const Pair::NetworkWriteScope fromNetwork;

        void release() noexcept
        {
            manager.incomingProtocol = Protocol::Disabled;
            released = true;
        }

        ScopedIncomingProtocol (const ScopedIncomingProtocol&) = delete;
        ScopedIncomingProtocol& operator= (const ScopedIncomingProtocol&) = delete;

    private:
        OSCManager& manager;
        bool released = false;
    };

    // Snapshot-scope dirty tracker (owned by WfsParameters, wired in by MainComponent)
    ParameterDirtyTracker* dirtyTracker = nullptr;

    // Send combined XY position to all connected Remote targets
    void sendInputPositionXYToRemote(int channelId, float x, float y);

    // Send all members of a cluster as a single OSC bundle of /remoteInput/positionXY
    // messages to all connected Remote targets, bypassing the rate limiter.
    // Used to deliver cluster-wide position updates atomically (lockstep on the
    // tablet) and to flush pending member echoes coalesced from valueTreePropertyChanged.
    void sendClusterMembersBundle(int clusterId);

    // Send a /remote/vis/* bundle to one connected Remote target (or all when
    // targetIndex == -1), bypassing the rate limiter.
    void sendRemoteVisBundle(const juce::OSCBundle& bundle, int targetIndex);

    // Set by ScopedQuietRemoteVisLog around a keepalive repeat: sendRemoteVisBundle
    // then logs only the config/outputArrays pair. Message thread only.
    bool remoteVisLogQuiet = false;

    // /remote/array/mute repeat (see sendRemoteArrayMutes). Monotonic ms counter,
    // compared with unsigned subtraction (wrap-safe). Message thread only.
    static constexpr juce::uint32 arrayMuteRepeatIntervalMs = 2000;
    juce::uint32 lastArrayMuteSendMs = 0;

    // /remote/channelList repeat (repeatRemoteChannelList): the inventory the
    // tablets should hold, re-sent once this long passes without a push. Same
    // clock rules as the array mute repeat. Message thread only.
    static constexpr juce::uint32 channelListRepeatIntervalMs = 2000;
    juce::uint32 lastChannelListSendMs = 0;
    void repeatRemoteChannelList();

    // Build the /remote/vis/config + /remote/vis/outputArrays pair (reads the
    // ValueTree only — safe wherever state reads are). Shared by the direct
    // send and the state dump so the two can't drift.
    void buildRemoteVisConfigMessages(std::vector<juce::OSCMessage>& out,
                                      int numOutputs, int numReverbs);

    // Build /remote/channelList from an already-collected payload (1 + 2N ints).
    // Takes the payload rather than reading the tree so the push can compare it
    // against the last one sent before deciding to build anything, and so the
    // direct push and the state dump can't drift into two different encodings.
    static void buildRemoteChannelListMessages(std::vector<juce::OSCMessage>& out,
                                               const std::vector<int>& payload);

    // Send a list of OSC messages to a single Remote target, packed into juce::OSCBundles
    // sized to stay under typical Ethernet MTU (single UDP datagram, no IP fragmentation).
    // Bypasses the rate limiter and the per-4-msg pacing in sendBatchedMessages — intended
    // for one-shot bursts (initial state dump, per-input refresh) where we want the whole
    // payload to arrive as fast as possible without flooding the receiver as N tiny packets.
    void sendMessagesAsBundles(int targetIndex, const std::vector<juce::OSCMessage>& messages);

    //==========================================================================
    // Tablet map: speakers + drawn shapes (/remote/map/*, additive, still v4)
    //==========================================================================
    // Change detection only raises the dirty flags (any thread); the flush
    // timer rebuilds the payloads on the message thread, bumps a set's
    // revision only when its content really changed, and pushes the changed
    // sets to every connected tablet. /remote/map/rev repeats every 2 s
    // (quietly) so a tablet that lost a piece asks again (/remote/map/request).
    std::atomic<bool> remoteMapSpeakersDirty { true };
    std::atomic<bool> remoteMapShapesDirty { true };
    int remoteMapPendingBroadcast = 0;      // mask of sets changed but not yet pushed
    std::vector<RemoteMapGeometry::Speaker> remoteMapSpeakers;
    std::vector<RemoteMapGeometry::ShapeOut> remoteMapShapes;
    int remoteMapSpeakersRev = 0;
    int remoteMapShapesRev = 0;
    static constexpr juce::uint32 remoteMapRevRepeatIntervalMs = 2000;
    juce::uint32 lastRemoteMapRevSendMs = 0;

    /** Rebuild dirty payloads; returns the mask of sets whose revision moved. Message thread. */
    int refreshRemoteMapPayload();
    /** The messages for the sets in `mask`, then /remote/map/rev. */
    void buildRemoteMapMessages(std::vector<juce::OSCMessage>& out, int mask) const;
    /** Push the sets in `mask` to one connected tablet (-1 = all), paced on a thread. */
    void sendRemoteMapTo(int targetIndex, int mask);
    void sendRemoteMapRevRepeat();
    void flushRemoteMap();

    class RemoteMapFlushTimer : public juce::Timer
    {
    public:
        explicit RemoteMapFlushTimer (OSCManager& o) : owner (o) {}
        void timerCallback() override { owner.flushRemoteMap(); }
    private:
        OSCManager& owner;
    };
    RemoteMapFlushTimer remoteMapFlushTimer { *this };

    // Statistics
    std::atomic<int> messagesSent { 0 };
    std::atomic<int> messagesReceived { 0 };
    std::atomic<int> parseErrors { 0 };

    // Coalesced cluster position drag: store latest absolute position, one callAsync in flight
    // By cluster: two tablets can each drag one. A relative move is added to what
    // is still waiting, a position takes its place. Message thread.
    struct PendingClusterMove
    {
        OSCMessageRouter::ParsedClusterMoveMessage::Type type;
        float x = 0.0f, y = 0.0f;
    };
    std::map<int, PendingClusterMove> pendingClusterMoves;
    bool clusterMoveAsyncPending = false;
    struct PendingClusterMove;
    void applyClusterMove(int clusterId, const PendingClusterMove& move);

    // Coalescing for cluster-member position echoes from valueTreePropertyChanged.
    // When an input that belongs to a cluster has its position changed, instead of
    // sending one /remoteInput/positionXY per member individually (which arrives jittered
    // on the tablet through the per-channel rate limiter), updates are accumulated here
    // and flushed by clusterMemberFlushTimer at ~60 Hz as a single OSC bundle per cluster.
    // Indexed by clusterId 1..10 (slot 0 unused).
    std::array<std::map<int, std::pair<float, float>>, 11> clusterPendingMemberUpdates;
    juce::CriticalSection clusterPendingMutex;

    class ClusterMemberFlushTimer : public juce::Timer
    {
    public:
        explicit ClusterMemberFlushTimer (OSCManager& o) : owner (o) {}
        void timerCallback() override;
    private:
        OSCManager& owner;
    };
    ClusterMemberFlushTimer clusterMemberFlushTimer { *this };

    /** A tablet's pinch on a cluster: scale and rotation since it began, applied
        to where the members were then. Message thread. */
    struct ClusterGesture
    {
        float scale = 1.0f;
        float rotation = 0.0f;
        bool toApply = false;
        juce::uint32 lastMessageMs = 0;
        int fromTarget = -1;        // the tablet it comes from: ends with that one's connection

        // By channel number: relative to the pivot, or, in a Shared Position
        // cluster, the offset
        bool onOffsets = false;
        std::map<int, std::pair<float, float>> members;
    };
    std::map<int, ClusterGesture> clusterGestures;   // by cluster
    bool clusterGestureAsyncPending = false;

    // Thread safety
    juce::CriticalSection configLock;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OSCManager)
};

} // namespace WFSNetwork
