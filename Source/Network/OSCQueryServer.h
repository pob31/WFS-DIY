#pragma once

#include <JuceHeader.h>
#include <juce_simpleweb/juce_simpleweb.h>
#include "../Parameters/WFSValueTreeState.h"
#include <set>

namespace WFSNetwork
{

/**
 * OSCQueryServer
 *
 * HTTP + WebSocket server implementing the OSC Query protocol.
 * Uses juce_simpleweb (Ben Kuper) for HTTP and WebSocket on the same port.
 *
 * Ref: https://github.com/Vidvox/OSCQueryProposal
 *
 * HTTP (query):
 * - GET / returns the full namespace tree
 * - GET /wfs/input/0/positionX returns a specific node
 * - GET /path?HOST_INFO returns server metadata
 * - GET /path?VALUE|TYPE|RANGE|ACCESS|DESCRIPTION|CLIPMODE returns a single attribute
 *
 * WebSocket (subscription):
 * - LISTEN: client subscribes to value changes on a path
 * - IGNORE: client unsubscribes
 * - Server pushes binary OSC packets for subscribed parameters
 * - Server sends PATH_CHANGED/PATH_ADDED/PATH_REMOVED notifications
 */
class OSCQueryServer : public SimpleWebSocketServerBase::RequestHandler,
                       public SimpleWebSocketServerBase::Listener,
                       private juce::ValueTree::Listener,
                       private juce::Timer
{
public:
    /** The port could not be opened; the server is stopped then. Message thread. */
    std::function<void()> onPortUnavailable;

    OSCQueryServer(WFSValueTreeState& state);
    ~OSCQueryServer() override;

    bool start(int oscPort, int httpPort);
    void stop();

    bool isRunning() const { return running.load(); }
    int getHttpPort() const { return httpPort; }
    int getOscPort() const { return oscPort; }

    /** The sender of an OSC message as beginIncomingOSC takes it: the address, and
        the port it was sent from when that is known. A sender that has been
        through here comes out as it went in. */
    static juce::String originOf(const juce::String& senderIP, int senderPort);

    /** Call before applying an incoming OSC write so push-back to the sender
        is suppressed: to the client that named that port as its own
        (OSC_SOURCE), and to those at that address that named none. Must bracket the ValueTree write itself (message thread):
        the origin is captured when the change is queued, not when it is flushed. */
    void beginIncomingOSC(const juce::String& origin);
    /** Call after applying the incoming OSC write */
    void endIncomingOSC();

    /** The snapshot names /wfs/input/snapshot/load and /store offer as VALS,
        which Go.dot turns into a menu. Set by the host; called on the
        message thread while the tree is built. */
    std::function<juce::StringArray()> snapshotNames;

    /** A main and a backup processor (Network/Pair/, stage R7): what this
        machine is in its pair, as (name, value) for the read-only nodes
        /wfs/pair/<name>; a value is a text or a whole number. Beside them the
        four commands, which take no argument. */
    std::function<std::vector<std::pair<juce::String, juce::var>>()> pairValues;

    /** The snapshot list changed: /wfs/input changed shape for a client that
        reads the VALS (PATH_CHANGED, coalesced on the 30 ms flush). */
    void snapshotsChanged() { queueStructureChange ("/wfs/input"); }

    /** One of the values `pairValues` gives is not what it was: told to the
        clients that listen to its node. Message thread. */
    void pairValueChanged (const juce::String& name, const juce::var& value)
    {
        pushValueChange ("/wfs/pair/" + name, value, {});
    }


private:
    // --- HTTP Request Handler (SimpleWebSocketServerBase::RequestHandler) ---
    bool handleHTTPRequest(std::shared_ptr<HttpServer::Response> response,
                           std::shared_ptr<HttpServer::Request> request) override;

    // --- WebSocket Listener (SimpleWebSocketServerBase::Listener) ---
    void serverInitError(const juce::String& reason) override;
    void connectionOpened(const juce::String& id) override;
    void messageReceived(const juce::String& id, const juce::String& message) override;
    void connectionClosed(const juce::String& id, int status, const juce::String& reason) override;
    void connectionError(const juce::String& id, int status, const juce::String& message) override;

    // --- HTTP replies, answered on the message thread ---
    struct HttpReply { int status = 503; juce::String body; };

    /** A request waiting for the message thread. Only this list holds the
        response: SimpleWeb sends it when the last reference goes, and a
        response must not outlive the server whose socket it writes to. */
    struct PendingReply
    {
        std::shared_ptr<HttpServer::Response> response;
        juce::String path, query;
    };
    std::vector<PendingReply> pendingReplies;   // guarded by pendingRepliesLock
    bool replyPassScheduled = false;            // guarded by pendingRepliesLock
    juce::CriticalSection pendingRepliesLock;

    /** Message thread: answers every request queued so far, the tree built once. */
    void answerPendingReplies();

    /** The reply to one request, from the tree `root` (built on first use). */
    /** The trees built for one batch of requests, by the family or channel asked for. */
    using RequestedTrees = std::map<juce::String, juce::DynamicObject::Ptr>;
    HttpReply buildHTTPReply(juce::String path, const juce::String& query,
                             RequestedTrees& trees);

    // False once stop() has run, so a pass still queued for the message thread
    // answers nothing and touches nothing. A new token for every start().
    std::shared_ptr<std::atomic<bool>> serving;

    // --- HTTP Response Helpers ---
    void sendJsonResponse(std::shared_ptr<HttpServer::Response> response,
                          int statusCode, const juce::String& body);

    // --- JSON Builders (reused from previous implementation) ---
    juce::String buildHostInfoJson();
    /** The whole tree, or only one family ("input", "config"...) or one channel of it. */
    juce::DynamicObject* buildTree(const juce::String& onlyFamily, const juce::String& onlyChannel);
    juce::DynamicObject* buildInputChannelJson(int channelIndex);
    juce::DynamicObject* buildOutputChannelJson(int channelIndex);
    juce::DynamicObject* buildReverbChannelJson(int channelIndex);
    juce::DynamicObject* buildConfigJson();

    // Nodes added for Go.dot's menus (its docs/godot-authoring-protocol-0.1.md
    // §7.1): what a Go.dot cue aimed at WFS-DIY may address.
    juce::DynamicObject* buildEffectChannelJson(int effectIndex);
    juce::DynamicObject* buildClusterJson(int clusterId);
    juce::DynamicObject* buildSnapshotJson();

    /** A command node: write only (ACCESS 2), no VALUE. `vals` become the
        first RANGE's VALS, the values a menu offers. */
    static juce::DynamicObject* makeEventNode(const juce::String& fullPath,
                                               const juce::String& type,
                                               const juce::Array<juce::var>& vals,
                                               const juce::String& description);

    static juce::DynamicObject* makeParamNode(const juce::String& fullPath,
                                               const juce::String& type,
                                               const juce::var& value,
                                               float rangeMin, float rangeMax,
                                               const juce::String& description);
    static juce::DynamicObject* makeContainerNode(const juce::String& fullPath,
                                                    const juce::String& description);
    static juce::String getOSCTypeTag(const juce::var& value,
                                      const juce::Identifier& paramId = {});

    struct ParamRange { float min; float max; bool hasRange; };
    static ParamRange getParamRange(const juce::Identifier& paramId);
    static juce::String extractAttribute(juce::DynamicObject* node, const juce::String& attr);
    static bool isEQParam(const juce::String& oscName);

    // --- LISTEN/IGNORE Subscription Tracking ---
    void handleListenCommand(const juce::String& connectionId, const juce::String& path);
    void handleIgnoreCommand(const juce::String& connectionId, const juce::String& path);
    void removeAllSubscriptions(const juce::String& connectionId);

    // subscriptions: OSC path -> set of connection IDs
    std::map<juce::String, juce::StringArray> subscriptions;
    juce::CriticalSection subscriptionLock;

    // connection ID -> the UDP port that client sends its OSC from, as it told us
    // with {"COMMAND":"OSC_SOURCE","DATA":"<port>"}. Under subscriptionLock.
    std::map<juce::String, int> oscSourcePorts;

    // The last OSC sender (originOf) — used to suppress WebSocket push-back to it
    juce::String lastOSCSenderIP;
    std::atomic<bool> suppressIP { false };
    juce::CriticalSection senderIPLock;

    // Origin IP of the write currently being applied (empty when none). Read at
    // queue time in valueTreePropertyChanged so the flush timer doesn't race the
    // begin/end window. A client that has not said which port it sends from is
    // known by its address alone, and suppressed when anything at that address
    // writes: older DAW plugins, and any other OSCQuery client.
    juce::String getCurrentOriginIP() const;

    // --- Throttled Push ---
    // Accumulate dirty paths, flush every ~30ms to avoid flooding the message queue
    // paramId rides along so the flush can type the OSC packet from the
    // PARAMETER rather than from the var, which after a load is always a string.
    struct PendingPush { juce::String oscPath; juce::var value; juce::String skipOrigin; juce::Identifier paramId; };
    std::map<juce::String, PendingPush> pendingPushes;  // key = oscPath, latest value + origin win
    juce::CriticalSection pendingPushLock;
    void timerCallback() override;

    // --- Structure notifications (PATH_CHANGED) ---
    // Set, not queue: N edits to the same container collapse to one notification.
    // Shares pendingPushLock with the value pushes — same flush, same 30 ms.
    std::set<juce::String> pendingStructurePaths;
    void queueStructureChange(const juce::String& oscPath);
    static juce::String structurePathForContainer(const juce::ValueTree& parent);

    // --- Value Change Push ---
    void pushValueChange(const juce::String& oscPath, const juce::var& value,
                         const juce::String& skipOrigin, const juce::Identifier& paramId = {});

    // Reverse lookup: paramId -> OSC address name (built lazily)
    struct ReverseEntry { juce::String oscName; juce::String category; /* "input","output","reverb" */ };
    static const std::map<juce::Identifier, ReverseEntry>& getReverseMap();

    // Resolve a ValueTree property change to an OSC path
    /** The parameter a changed property is published as. */
    static juce::Identifier addressedAs(const juce::ValueTree& tree, const juce::Identifier& property);

    juce::String resolveOSCPath(const juce::ValueTree& tree, const juce::Identifier& property) const;

    // --- ValueTree::Listener ---
    void valueTreePropertyChanged(juce::ValueTree& tree,
                                  const juce::Identifier& property) override;
    void valueTreeChildAdded(juce::ValueTree& parent, juce::ValueTree& child) override;
    void valueTreeChildRemoved(juce::ValueTree& parent, juce::ValueTree& child, int index) override;
    void valueTreeChildOrderChanged(juce::ValueTree& parent, int, int) override
    {
        // Drag-to-reorder moves an Input node — the namespace listing order
        // changed even though no node appeared or vanished.
        queueStructureChange(structurePathForContainer(parent));
    }
    void valueTreeParentChanged(juce::ValueTree&) override {}

    // --- State ---
    WFSValueTreeState& state;
    juce::ValueTree stateTree;  // stored to keep listener alive
    std::unique_ptr<SimpleWebSocketServer> wsServer;
    std::atomic<bool> running { false };
    int oscPort = 0;
    int httpPort = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OSCQueryServer)
};

} // namespace WFSNetwork
