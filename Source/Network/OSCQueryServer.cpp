#include "OSCQueryServer.h"
#include "ADMOSCMapping.h"
#include "OSCMessageBuilder.h"
#include "OSCMessageRouter.h"
#include "OSCProtocolTypes.h"
#include "../Parameters/WFSParameterIDs.h"
#include "../Parameters/WFSParameterDefaults.h"
#include "OSCParameterBounds.h"
#include "GoDotProtocol.h"
#include "../../spatcore/control/osc/NetworkJson.h"

namespace WFSNetwork
{

//==============================================================================
// Construction / Destruction
//==============================================================================

OSCQueryServer::OSCQueryServer(WFSValueTreeState& stateRef)
    : state(stateRef)
    , stateTree(stateRef.getState())
{
    stateTree.addListener(static_cast<juce::ValueTree::Listener*>(this));
}

OSCQueryServer::~OSCQueryServer()
{
    stop();
    stateTree.removeListener(static_cast<juce::ValueTree::Listener*>(this));
}

//==============================================================================
// Start / Stop
//==============================================================================

bool OSCQueryServer::start(int oscPortParam, int httpPortParam)
{
    if (running.load())
        stop();

    oscPort = oscPortParam;
    httpPort = httpPortParam;

    serving = std::make_shared<std::atomic<bool>>(true);

    wsServer = std::make_unique<SimpleWebSocketServer>();
    wsServer->addHTTPRequestHandler(this);
    wsServer->addWebSocketListener(this);
   #if JUCE_WINDOWS
    constexpr bool reuse = false;   // another program could take the same port
   #else
    constexpr bool reuse = true;    // the port of an app that just quit is held for a minute otherwise
   #endif
    wsServer->start(httpPort, "", "", reuse);

    running = true;
    startTimer(30);  // Flush pending WebSocket pushes every 30ms
    DBG("OSCQueryServer: Started on port " << httpPort << " (OSC port " << oscPort << ")");

    DBG("OSCQueryServer: ValueTree type='" << stateTree.getType().toString()
        << "' children=" << stateTree.getNumChildren());

    return true;
}

void OSCQueryServer::serverInitError(const juce::String& reason)
{
    // On the server's own thread, which opens the port after start() has returned
    juce::MessageManager::callAsync([this, reason, alive = serving]
    {
        if (alive == nullptr || ! alive->load())
            return;     // stopped meanwhile, or started again
        DBG("OSCQueryServer: " << reason);
        stop();
        if (onPortUnavailable)
            onPortUnavailable();
    });
}

juce::String OSCQueryServer::originOf(const juce::String& senderIP, int senderPort)
{
    return senderPort > 0 && senderIP.isNotEmpty() && ! senderIP.containsChar('|')
             ? senderIP + "|" + juce::String(senderPort) : senderIP;
}

void OSCQueryServer::beginIncomingOSC(const juce::String& origin)
{
    const juce::ScopedLock sl(senderIPLock);
    lastOSCSenderIP = origin;
    if (lastOSCSenderIP.startsWith("::ffff:"))
        lastOSCSenderIP = lastOSCSenderIP.substring(7);
    suppressIP = true;
}

void OSCQueryServer::endIncomingOSC()
{
    suppressIP = false;
}

juce::String OSCQueryServer::getCurrentOriginIP() const
{
    if (!suppressIP.load())
        return {};
    const juce::ScopedLock sl(senderIPLock);
    return lastOSCSenderIP;
}

void OSCQueryServer::stop()
{
    if (!running.load())
        return;

    running = false;
    if (serving != nullptr)
        serving->store(false);

    // Release the requests still waiting while the server, and the sockets
    // their responses write to, are alive.
    {
        const juce::ScopedLock sl(pendingRepliesLock);
        pendingReplies.clear();
        replyPassScheduled = false;
    }
    stopTimer();

    if (wsServer)
    {
        // Stopped first: its threads go through these lists, without a lock. What
        // they still call here waits for nothing that is held now.
        wsServer->stop();
        wsServer->removeWebSocketListener(this);
        wsServer->removeHTTPRequestHandler(this);
        wsServer.reset();
    }

    // Clear subscriptions
    {
        const juce::ScopedLock sl(subscriptionLock);
        subscriptions.clear();
        oscSourcePorts.clear();
    }

    DBG("OSCQueryServer: Stopped");
}

//==============================================================================
// HTTP Request Handler
//==============================================================================

bool OSCQueryServer::handleHTTPRequest(std::shared_ptr<HttpServer::Response> response,
                                        std::shared_ptr<HttpServer::Request> request)
{
    // Answered on the message thread. The reply is built from the ValueTree,
    // which only the message thread may read, and this runs on the HTTP
    // server's own threads: every GET raced the writes the show was making
    // (re-audit 2026-09-29, N4).
    //
    // Nothing here waits for the answer. These four threads also carry every
    // socket's I/O, and blocking them on the message thread starved a large
    // reply of the thread that sends it; the MCP auditor, stuck reading that
    // reply, was then killed inside WinINet by a 3 s stopThread and the app
    // crashed. So the request is queued, one pass on the message thread
    // answers all that are waiting, and the response goes out when that
    // pass lets go of it.
    bool schedulePass = false;
    {
        const juce::ScopedLock sl(pendingRepliesLock);
        if (! running.load())
            return true;    // stop() has let go of the others, and nobody would answer it
        pendingReplies.push_back({ std::move(response),
                                   juce::String(request->path),
                                   juce::String(request->query_string) });
        schedulePass = ! replyPassScheduled;
        replyPassScheduled = true;
    }

    if (schedulePass)
    {
        auto token = serving;
        juce::MessageManager::callAsync([this, token]
        {
            if (token != nullptr && token->load())
                answerPendingReplies();
        });
    }
    return true;
}

void OSCQueryServer::answerPendingReplies()
{
    JUCE_ASSERT_MESSAGE_THREAD

    std::vector<PendingReply> batch;
    {
        const juce::ScopedLock sl(pendingRepliesLock);
        batch.swap(pendingReplies);
        replyPassScheduled = false;
    }

    // The whole tree is tens of milliseconds of this thread on a large rig: it
    // is built once for the batch, and only for a request that needs it all.
    RequestedTrees trees;
    for (auto& pending : batch)
    {
        const auto reply = buildHTTPReply(pending.path, pending.query, trees);
        sendJsonResponse(pending.response, reply.status, reply.body);
    }
}

OSCQueryServer::HttpReply OSCQueryServer::buildHTTPReply(juce::String path, const juce::String& query,
                                                         RequestedTrees& trees)
{
    // Normalize path
    if (path.isEmpty())
        path = "/";
    if (path.length() > 1 && path.endsWithChar('/'))
        path = path.dropLastCharacters(1);

    // HOST_INFO query
    if (query == "HOST_INFO")
        return { 200, buildHostInfoJson() };

    // "/wfs/input/3/..." takes that channel and nothing else
    const auto segments = juce::StringArray::fromTokens(path.substring(1), "/", "");
    const auto family = segments[1], channel = segments[2];
    auto& root = trees[channel.isNotEmpty() && family != "config" ? family + "/" + channel : family];
    if (root == nullptr)
        root = buildTree(family, channel);
    juce::DynamicObject::Ptr targetPtr = root;

    if (path != "/" && path.isNotEmpty())
    {
        for (const auto& seg : segments)
        {
            const auto& contentsVar = targetPtr->getProperty("CONTENTS");
            auto* contentsObj = contentsVar.getDynamicObject();
            if (contentsObj == nullptr)
                return { 404, "{\"ERROR\": \"Path not found: " + path + "\"}" };

            const auto& childVar = contentsObj->getProperty(juce::Identifier(seg));
            auto* childObj = childVar.getDynamicObject();
            if (childObj == nullptr)
                return { 404, "{\"ERROR\": \"Path not found: " + path + "\"}" };

            targetPtr = childObj;
        }
    }

    // Attribute query (?VALUE, ?RANGE, ?TYPE, ?ACCESS, ?DESCRIPTION, ?CLIPMODE)
    if (query.isNotEmpty())
    {
        juce::String attr = query.toUpperCase();

        if (attr == "VALUE" || attr == "TYPE" || attr == "RANGE" ||
            attr == "ACCESS" || attr == "DESCRIPTION" || attr == "CLIPMODE")
        {
            juce::String result = extractAttribute(targetPtr.get(), attr);
            if (result.isNotEmpty())
                return { 200, result };
            return { 204, {} };
        }

        return { 400, "{\"ERROR\": \"Unrecognized attribute: " + query + "\"}" };
    }

    // Full node response
    juce::var targetVar(targetPtr.get());
    return { 200, juce::JSON::toString(targetVar, false) };
}

void OSCQueryServer::sendJsonResponse(std::shared_ptr<HttpServer::Response> response,
                                       int statusCode, const juce::String& body)
{
    SimpleWeb::StatusCode code;
    switch (statusCode)
    {
        case 200: code = SimpleWeb::StatusCode::success_ok; break;
        case 204: code = SimpleWeb::StatusCode::success_no_content; break;
        case 400: code = SimpleWeb::StatusCode::client_error_bad_request; break;
        case 404: code = SimpleWeb::StatusCode::client_error_not_found; break;
        default:  code = SimpleWeb::StatusCode::server_error_internal_server_error; break;
    }

    SimpleWeb::CaseInsensitiveMultimap header;
    header.emplace("Content-Type", "application/json");
    header.emplace("Access-Control-Allow-Origin", "*");

    response->write(code, body.toStdString(), header);
}

//==============================================================================
// WebSocket Listener — LISTEN/IGNORE
//==============================================================================

void OSCQueryServer::connectionOpened(const juce::String& id)
{
    DBG("OSCQueryServer: WebSocket connection opened: " << id);
}

void OSCQueryServer::messageReceived(const juce::String& id, const juce::String& message)
{
    // Parse JSON command: {"COMMAND":"LISTEN","DATA":"/wfs/input/1/positionX"}
    // Any web page can open this WebSocket, so the nesting is capped before
    // juce::JSON recurses into it.
    auto json = spatcore::control::osc::parseNetworkJson(message);

    if (auto* obj = json.getDynamicObject())
    {
        juce::String command = obj->getProperty("COMMAND").toString();
        juce::String data = obj->getProperty("DATA").toString();

        if (command == "LISTEN" && data.isNotEmpty())
            handleListenCommand(id, data);
        else if (command == "IGNORE" && data.isNotEmpty())
            handleIgnoreCommand(id, data);
        else if (command == "OSC_SOURCE" && data.getIntValue() > 0 && data.getIntValue() < 65536)
        {
            const juce::ScopedLock sl(subscriptionLock);
            oscSourcePorts[id] = data.getIntValue();
        }
        else
            DBG("OSCQueryServer: Unknown WS command: " << command);
    }
    else
    {
        DBG("OSCQueryServer: Failed to parse WS message as JSON");
    }
}

void OSCQueryServer::connectionClosed(const juce::String& id, int /*status*/, const juce::String& /*reason*/)
{
    DBG("OSCQueryServer: WebSocket connection closed: " << id);
    removeAllSubscriptions(id);
}

void OSCQueryServer::connectionError(const juce::String& id, int status, const juce::String& errorMsg)
{
    // The status is the transport error code the connection failed with. Logged
    // rather than acted on: every error on a WebSocket connection ends the same
    // way here - the client is gone, so its subscriptions go with it - but the
    // number is what tells "they closed the tab" apart from "something on the
    // network ate the connection" when reading a log after a show.
    DBG("OSCQueryServer: WebSocket error for " << id << " (status " << status << "): " << errorMsg);
    removeAllSubscriptions(id);
}

//==============================================================================
// Subscription Management
//==============================================================================

void OSCQueryServer::handleListenCommand(const juce::String& connectionId, const juce::String& path)
{
    const juce::ScopedLock sl(subscriptionLock);

    auto& listeners = subscriptions[path];
    if (!listeners.contains(connectionId))
    {
        listeners.add(connectionId);
        DBG("OSCQueryServer: LISTEN " << path << " from " << connectionId);
    }
}

void OSCQueryServer::handleIgnoreCommand(const juce::String& connectionId, const juce::String& path)
{
    const juce::ScopedLock sl(subscriptionLock);

    auto it = subscriptions.find(path);
    if (it != subscriptions.end())
    {
        it->second.removeString(connectionId);
        if (it->second.isEmpty())
            subscriptions.erase(it);
        DBG("OSCQueryServer: IGNORE " << path << " from " << connectionId);
    }
}

void OSCQueryServer::removeAllSubscriptions(const juce::String& connectionId)
{
    const juce::ScopedLock sl(subscriptionLock);
    oscSourcePorts.erase(connectionId);

    for (auto it = subscriptions.begin(); it != subscriptions.end(); )
    {
        it->second.removeString(connectionId);
        if (it->second.isEmpty())
            it = subscriptions.erase(it);
        else
            ++it;
    }
}

//==============================================================================
// Value Change Push (binary OSC via WebSocket)
//==============================================================================

void OSCQueryServer::pushValueChange(const juce::String& oscPath, const juce::var& value,
                                     const juce::String& skipOrigin, const juce::Identifier& paramId)
{
    if (!wsServer || !running.load())
        return;

    // Build raw OSC packet manually (address + type tag + argument, all 4-byte aligned)
    juce::MemoryOutputStream stream;

    // Address
    auto addressStr = oscPath.toStdString();
    stream.write(addressStr.c_str(), addressStr.size() + 1);
    // Pad to 4-byte boundary
    while (stream.getDataSize() % 4 != 0)
        stream.writeByte(0);

    // Type tag. Same hazard as the descriptor above: a recalled or freshly loaded
    // value is a string var, so without the parameter-derived check the WS push
    // emits ",s" for a numeric parameter and clients reject or mis-read it.
    const auto bounds = paramId.isValid() ? WFSNetwork::getBounds (paramId) : std::nullopt;
    const bool paramIsInt   = bounds && bounds->isInt;
    const bool paramIsFloat = bounds && ! bounds->isInt;
    if (paramIsInt || ((! paramId.isValid()) && (value.isInt() || value.isInt64())))
    {
        stream.write(",i\0\0", 4);
        // Write int32 big-endian
        int32_t v = (int32_t)(int)value;
        uint8_t bytes[4] = {
            (uint8_t)((v >> 24) & 0xFF), (uint8_t)((v >> 16) & 0xFF),
            (uint8_t)((v >> 8) & 0xFF),  (uint8_t)(v & 0xFF)
        };
        stream.write(bytes, 4);
    }
    else if (value.isString() && ! paramIsFloat)
    {
        stream.write(",s\0\0", 4);
        auto str = value.toString().toStdString();
        stream.write(str.c_str(), str.size() + 1);
        while (stream.getDataSize() % 4 != 0)
            stream.writeByte(0);
    }
    else
    {
        // Float
        stream.write(",f\0\0", 4);
        float fv = (float)value;
        uint32_t bits;
        std::memcpy(&bits, &fv, 4);
        uint8_t bytes[4] = {
            (uint8_t)((bits >> 24) & 0xFF), (uint8_t)((bits >> 16) & 0xFF),
            (uint8_t)((bits >> 8) & 0xFF),  (uint8_t)(bits & 0xFF)
        };
        stream.write(bytes, 4);
    }

    juce::MemoryBlock oscData(stream.getData(), stream.getDataSize());

    // Send to all subscribed connections, skipping the one that sent the OSC.
    // Its address does not say which that is: QLab and a DAW share one, and the
    // DAW's plugins never heard of what QLab changed (audit 2026-12-26, plugin-R8).
    // One that has told us its port is known by both.
    const juce::String skipIP = skipOrigin.upToFirstOccurrenceOf("|", false, false);
    const int skipPort = skipOrigin.fromFirstOccurrenceOf("|", false, false).getIntValue();
    juce::StringArray listeners;
    std::map<juce::String, int> sourcePorts;
    {
        const juce::ScopedLock sl(subscriptionLock);
        auto it = subscriptions.find(oscPath);
        if (it != subscriptions.end())
            listeners = it->second;
        sourcePorts = oscSourcePorts;
    }

    for (const auto& connId : listeners)
    {
        // connId is "IP:port" — extract IP part and compare
        if (skipIP.isNotEmpty())
        {
            juce::String connIP = connId.upToLastOccurrenceOf(":", false, true);
            if (connIP.startsWith("::ffff:"))
                connIP = connIP.substring(7);
            const auto named = sourcePorts.find(connId);
            if (connIP == skipIP && (named == sourcePorts.end() || named->second == skipPort))
                continue;  // Skip — this client sent the OSC that caused this change
        }
        wsServer->sendTo(oscData, connId);
    }
}

//==============================================================================
// Reverse Lookup: paramId -> OSC address name
//==============================================================================

const std::map<juce::Identifier, OSCQueryServer::ReverseEntry>& OSCQueryServer::getReverseMap()
{
    static std::map<juce::Identifier, ReverseEntry> reverseMap;
    static bool built = false;

    if (!built)
    {
        for (const auto& [name, id] : OSCMessageRouter::getInputAddressMap())
            reverseMap[id] = { name, "input" };
        for (const auto& [name, id] : OSCMessageRouter::getOutputAddressMap())
            reverseMap[id] = { name, "output" };
        for (const auto& [name, id] : OSCMessageRouter::getReverbAddressMap())
            reverseMap[id] = { name, "reverb" };
        // Config params use full paths — store differently
        for (const auto& [fullPath, id] : OSCMessageRouter::getConfigAddressMap())
            reverseMap[id] = { fullPath, "config" };
        built = true;
    }

    return reverseMap;
}

juce::Identifier OSCQueryServer::addressedAs(const juce::ValueTree& tree, const juce::Identifier& property)
{
    using namespace WFSParameterIDs;
    if (property != gmLayerEnabled)
        return property;

    // One property on each layer, one address for each of them
    const int layer = static_cast<int>(tree.getProperty(id, -1));
    return layer == 0 ? gmLayer0Enabled : layer == 1 ? gmLayer1Enabled : layer == 2 ? gmLayer2Enabled : property;
}

juce::String OSCQueryServer::resolveOSCPath(const juce::ValueTree& tree,
                                             const juce::Identifier& property) const
{
    const auto& reverseMap = getReverseMap();
    auto it = reverseMap.find(addressedAs(tree, property));
    if (it == reverseMap.end())
        return {};

    const auto& entry = it->second;

    if (entry.category == "config")
    {
        // Config params use the full OSC path directly
        return entry.oscName;
    }

    // The tree hierarchy is: Root > Inputs/Outputs/Reverbs > Channel_N > SubSection > property
    // The `tree` parameter is the SubSection where the property lives.
    // Walk up to find the category container and channel index.
    auto current = tree;


    while (current.isValid())
    {
        auto parent = current.getParent();
        if (!parent.isValid())
            break;

        juce::String parentType = parent.getType().toString();
        if (parentType == "Inputs" || parentType == "Outputs" || parentType == "Reverbs")
        {
            // Inputs and outputs are addressed by their PERMANENT number (the
            // node's id; the list may have gaps). Reverbs stay dense positional.
            const int channelNumber = parentType == "Reverbs"
                ? parent.indexOf(current) + 1
                : static_cast<int>(current.getProperty(WFSParameterIDs::id));
            return "/wfs/" + entry.category + "/" + juce::String(channelNumber) + "/" + entry.oscName;
        }

        current = parent;
    }

    return {};
}

//==============================================================================
// ValueTree::Listener — Push Changes
//==============================================================================

void OSCQueryServer::timerCallback()
{
    if (!running.load() || !wsServer)
        return;

    // Structure first, and before the pendingPushes early-return: a client that
    // learns the namespace changed wants that news before the values that follow.
    std::set<juce::String> structureToDrain;
    {
        const juce::ScopedLock sl(pendingPushLock);
        structureToDrain.swap(pendingStructurePaths);
    }
    for (const auto& path : structureToDrain)
    {
        auto* cmd = new juce::DynamicObject();
        cmd->setProperty("COMMAND", "PATH_CHANGED");
        cmd->setProperty("DATA", path);
        wsServer->send(juce::JSON::toString(juce::var(cmd), false));
    }

    // Drain all pending pushes
    std::map<juce::String, PendingPush> toDrain;
    {
        const juce::ScopedLock sl(pendingPushLock);
        if (pendingPushes.empty())
            return;
        toDrain.swap(pendingPushes);
    }

    for (const auto& [path, pending] : toDrain)
        pushValueChange(pending.oscPath, pending.value, pending.skipOrigin, pending.paramId);
}

void OSCQueryServer::valueTreePropertyChanged(juce::ValueTree& tree,
                                              const juce::Identifier& property)
{
    if (!running.load() || !wsServer)
        return;

    // A mono<->stereo flip changes no node's existence and no mapped parameter, so
    // it would fall out at the reverse-map lookup below and reach nobody. It is a
    // structural change all the same — /wfs/input/<n>/channelType is republished
    // and the stereo image parameters start or stop applying to that channel — so
    // it rides the same notification as an add, a remove or a drag-reorder. This is
    // the network-side twin of the onChannelTypeChanged refresh the Stream Deck got.
    // Deliberately ahead of the subscription check: channelType is read-only and so
    // is never in `subscriptions`, and structure notifications are broadcast anyway.
    if (property == WFSParameterIDs::inputChannelType)
    {
        queueStructureChange("/wfs/input");
        return;
    }

    // Quick check: any subscriptions at all?
    {
        const juce::ScopedLock sl(subscriptionLock);
        if (subscriptions.empty())
            return;
    }

    // Resolve to OSC path
    juce::String oscPath = resolveOSCPath(tree, property);
    if (oscPath.isEmpty())
        return;

    // Check if anyone is subscribed to this path
    {
        const juce::ScopedLock sl(subscriptionLock);
        if (subscriptions.find(oscPath) == subscriptions.end())
            return;
    }

    // Accumulate for throttled push — latest value per path wins. Capture the
    // origin IP NOW (the write happens inside the sender's begin/endIncomingOSC
    // window on the message thread); reading it at flush time would race the
    // window closing and echo the value back to its sender.
    juce::var value = OSCMessageBuilder::valueOnTheWire(property, tree.getProperty(property));
    {
        const juce::ScopedLock sl(pendingPushLock);
        pendingPushes[oscPath] = { oscPath, value, getCurrentOriginIP(), addressedAs(tree, property) };
    }
}

void OSCQueryServer::queueStructureChange(const juce::String& oscPath)
{
    if (!running.load() || !wsServer || oscPath.isEmpty())
        return;

    // Coalesced onto the 30 ms flush rather than sent here, because every
    // structural edit arrives one channel at a time: setInputChannelCounts is a
    // loop over add/remove, and inputChannelType is written per channel by
    // applyStereoSplit and by the inventory apply path. A client that refetches
    // the namespace on this notification — which is the point of it — would
    // otherwise pay one full fetch per channel on a count change or a config load.
    const juce::ScopedLock sl(pendingPushLock);
    pendingStructurePaths.insert(oscPath);
}

juce::String OSCQueryServer::structurePathForContainer(const juce::ValueTree& parent)
{
    const juce::String parentType = parent.getType().toString();
    if (parentType == "Inputs")  return "/wfs/input";
    if (parentType == "Outputs") return "/wfs/output";
    if (parentType == "Reverbs") return "/wfs/reverb";
    if (parentType == "Effects") return "/wfs/effect";
    return {};
}

void OSCQueryServer::valueTreeChildAdded(juce::ValueTree& parent, juce::ValueTree& /*child*/)
{
    queueStructureChange(structurePathForContainer(parent));
}

void OSCQueryServer::valueTreeChildRemoved(juce::ValueTree& parent, juce::ValueTree& /*child*/, int /*index*/)
{
    queueStructureChange(structurePathForContainer(parent));
}

//==============================================================================
// HOST_INFO
//==============================================================================

juce::String OSCQueryServer::buildHostInfoJson()
{
    auto* obj = new juce::DynamicObject();
    obj->setProperty("NAME", "WFS-DIY");
    obj->setProperty("OSC_PORT", oscPort);
    obj->setProperty("OSC_TRANSPORT", "UDP");
    obj->setProperty("WS_PORT", httpPort);  // Same port for HTTP and WS

    auto* ext = new juce::DynamicObject();
    ext->setProperty("ACCESS", true);
    ext->setProperty("VALUE", true);
    ext->setProperty("RANGE", true);
    ext->setProperty("DESCRIPTION", true);
    ext->setProperty("OSC_SOURCE", true);   // ours: a client names the port it sends from
    ext->setProperty("TYPE", true);
    ext->setProperty("CLIPMODE", true);
    ext->setProperty("LISTEN", true);
    obj->setProperty("EXTENSIONS", juce::var(ext));

    return juce::JSON::toString(juce::var(obj), false);
}

//==============================================================================
// Helpers
//==============================================================================

juce::DynamicObject* OSCQueryServer::makeContainerNode(const juce::String& fullPath,
                                                         const juce::String& description)
{
    auto* node = new juce::DynamicObject();
    node->setProperty("FULL_PATH", fullPath);
    node->setProperty("ACCESS", 0);
    node->setProperty("DESCRIPTION", description);
    node->setProperty("CONTENTS", juce::var(new juce::DynamicObject()));
    return node;
}

juce::DynamicObject* OSCQueryServer::makeParamNode(const juce::String& fullPath,
                                                     const juce::String& type,
                                                     const juce::var& value,
                                                     float rangeMin, float rangeMax,
                                                     const juce::String& description)
{
    auto* node = new juce::DynamicObject();
    node->setProperty("FULL_PATH", fullPath);
    node->setProperty("TYPE", type);
    node->setProperty("ACCESS", 3);

    // As the type says. A loaded project holds its numbers as text, and a
    // client that trusted TYPE could not read them.
    juce::Array<juce::var> valueArr;
    if (value.isString() && type == "f")
        valueArr.add(static_cast<double>(value));
    else if (value.isString() && type == "i")
        valueArr.add(static_cast<int>(value));
    else
        valueArr.add(value);
    node->setProperty("VALUE", valueArr);

    if (rangeMin != rangeMax) // sentinel: equal means no range
    {
        auto* rangeObj = new juce::DynamicObject();
        rangeObj->setProperty("MIN", rangeMin);
        rangeObj->setProperty("MAX", rangeMax);
        juce::Array<juce::var> rangeArr;
        rangeArr.add(juce::var(rangeObj));
        node->setProperty("RANGE", rangeArr);

        juce::Array<juce::var> clipArr;
        clipArr.add("both");
        node->setProperty("CLIPMODE", clipArr);
    }

    node->setProperty("DESCRIPTION", description);
    return node;
}

juce::String OSCQueryServer::getOSCTypeTag(const juce::var& value, const juce::Identifier& paramId)
{
    // The PARAMETER decides the type, not the var. ValueTree::fromXml types every
    // property as a string, so on any loaded project the var-only test below
    // reported "s" for every numeric parameter in the whole descriptor — clients
    // that trust TYPE then send strings to a float parameter.
    if (paramId.isValid())
        if (const auto bounds = WFSNetwork::getBounds (paramId))
            return bounds->isInt ? "i" : "f";

    // No bounds entry: genuinely free-form (names, mute lists, file paths) or a
    // parameter the table does not cover yet. Fall back to the var's own type,
    // which is right for a freshly-built tree and no worse than before for a
    // loaded one.
    if (value.isInt() || value.isInt64())
        return "i";
    if (value.isString())
        return "s";
    return "f";
}

bool OSCQueryServer::isEQParam(const juce::String& oscName)
{
    return oscName.startsWith("EQ") && oscName != "EQenable"
        && oscName != "EQenabled";
}

//==============================================================================
// Parameter Range Lookup
//==============================================================================

OSCQueryServer::ParamRange OSCQueryServer::getParamRange(const juce::Identifier& paramId)
{
    using namespace WFSParameterIDs;
    using namespace WFSParameterDefaults;

    // --- Input Channel ---
    if (paramId == inputAttenuation)         return { inputAttenuationMin, inputAttenuationMax, true };
    if (paramId == inputDelayLatency)        return { inputDelayLatencyMin, inputDelayLatencyMax, true };
    if (paramId == inputMinimalLatency)      return { 0, 1, true };
    if (paramId == inputStereoWidth)         return { inputStereoWidthMin, inputStereoWidthMax, true };
    if (paramId == inputStereoAxisOffset)    return { (float)inputStereoAxisOffsetMin, (float)inputStereoAxisOffsetMax, true };
    if (paramId == inputStereoAxisLock)      return { 0, 1, true };
    if (paramId == inputColour)              return { (float)inputColourMin, (float)inputColourMax, true };
    if (paramId == inputPositionX || paramId == inputPositionY || paramId == inputPositionZ)
        return { inputPositionMin, inputPositionMax, true };
    if (paramId == inputOffsetX || paramId == inputOffsetY || paramId == inputOffsetZ)
        return { inputOffsetMin, inputOffsetMax, true };
    if (paramId == inputConstraintX || paramId == inputConstraintY || paramId == inputConstraintZ)
        return { 0, 1, true };
    if (paramId == inputConstraintDistance)   return { 0, 1, true };
    if (paramId == inputConstraintDistanceMin) return { 0.0f, 50.0f, true };
    if (paramId == inputConstraintDistanceMax) return { 0.0f, 50.0f, true };
    if (paramId == inputFlipX || paramId == inputFlipY || paramId == inputFlipZ)
        return { 0, 1, true };
    if (paramId == inputCluster)             return { (float)inputClusterMin, (float)inputClusterMax, true };
    if (paramId == inputTrackingActive)      return { 0, 1, true };
    if (paramId == inputTrackingID)          return { (float)inputTrackingIDMin, (float)inputTrackingIDMax, true };
    if (paramId == inputTrackingSmooth)      return { (float)inputTrackingSmoothMin, (float)inputTrackingSmoothMax, true };
    if (paramId == inputMaxSpeedActive)      return { 0, 1, true };
    if (paramId == inputMaxSpeed)            return { inputMaxSpeedMin, inputMaxSpeedMax, true };
    if (paramId == inputPathModeActive)      return { 0, 1, true };
    if (paramId == inputHeightFactor)        return { (float)inputHeightFactorMin, (float)inputHeightFactorMax, true };

    if (paramId == inputAttenuationLaw)      return { 0, 1, true };
    if (paramId == inputDistanceAttenuation) return { inputDistanceAttenuationMin, inputDistanceAttenuationMax, true };
    if (paramId == inputDistanceRatio)       return { inputDistanceRatioMin, inputDistanceRatioMax, true };
    if (paramId == inputCommonAtten)         return { (float)inputCommonAttenMin, (float)inputCommonAttenMax, true };

    if (paramId == inputDirectivity)         return { (float)inputDirectivityMin, (float)inputDirectivityMax, true };
    if (paramId == inputRotation)            return { (float)inputRotationMin, (float)inputRotationMax, true };
    if (paramId == inputTilt)                return { (float)inputTiltMin, (float)inputTiltMax, true };
    if (paramId == inputHFshelf)             return { inputHFshelfMin, inputHFshelfMax, true };

    if (paramId == inputLSactive)            return { 0, 1, true };
    if (paramId == inputLSradius)            return { inputLSradiusMin, inputLSradiusMax, true };
    if (paramId == inputLSshape)             return { (float)inputLSshapeMin, (float)inputLSshapeMax, true };
    if (paramId == inputLSattenuation)       return { inputLSattenuationMin, inputLSattenuationMax, true };
    if (paramId == inputLSpeakThreshold)     return { inputLSpeakThresholdMin, inputLSpeakThresholdMax, true };
    if (paramId == inputLSpeakRatio)         return { inputLSpeakRatioMin, inputLSpeakRatioMax, true };
    if (paramId == inputLSslowThreshold)     return { inputLSslowThresholdMin, inputLSslowThresholdMax, true };
    if (paramId == inputLSslowRatio)         return { inputLSslowRatioMin, inputLSslowRatioMax, true };

    if (paramId == inputFRactive)            return { 0, 1, true };
    if (paramId == inputFRattenuation)       return { inputFRattenuationMin, inputFRattenuationMax, true };
    if (paramId == inputFRlowCutActive)      return { 0, 1, true };
    if (paramId == inputFRlowCutFreq)        return { (float)inputFRfreqMin, (float)inputFRfreqMax, true };
    if (paramId == inputFRhighShelfActive)   return { 0, 1, true };
    if (paramId == inputFRhighShelfFreq)     return { (float)inputFRfreqMin, (float)inputFRfreqMax, true };
    if (paramId == inputFRhighShelfGain)     return { inputFRhighShelfGainMin, inputFRhighShelfGainMax, true };
    if (paramId == inputFRhighShelfSlope)    return { inputFRhighShelfSlopeMin, inputFRhighShelfSlopeMax, true };
    if (paramId == inputFRdiffusion)         return { (float)inputFRdiffusionMin, (float)inputFRdiffusionMax, true };
    if (paramId == inputMuteReverbSends)     return { 0, 1, true };

    if (paramId == inputJitter)              return { inputJitterMin, inputJitterMax, true };

    if (paramId == inputLFOactive)           return { 0, 1, true };
    if (paramId == inputLFOperiod)           return { inputLFOperiodMin, inputLFOperiodMax, true };
    if (paramId == inputLFOphase)            return { (float)inputLFOphaseMin, (float)inputLFOphaseMax, true };
    if (paramId == inputLFOshapeX || paramId == inputLFOshapeY || paramId == inputLFOshapeZ)
        return { (float)inputLFOshapeMin, (float)inputLFOshapeMax, true };
    if (paramId == inputLFOrateX || paramId == inputLFOrateY || paramId == inputLFOrateZ)
        return { inputLFOrateMin, inputLFOrateMax, true };
    if (paramId == inputLFOamplitudeX || paramId == inputLFOamplitudeY || paramId == inputLFOamplitudeZ)
        return { inputLFOamplitudeMin, inputLFOamplitudeMax, true };
    if (paramId == inputLFOphaseX || paramId == inputLFOphaseY || paramId == inputLFOphaseZ)
        return { (float)inputLFOphaseMin, (float)inputLFOphaseMax, true };
    if (paramId == inputLFOgyrophone)        return { (float)inputLFOgyrophoneMin, (float)inputLFOgyrophoneMax, true };

    if (paramId == inputOtomoX || paramId == inputOtomoY || paramId == inputOtomoZ)
        return { inputOtomoMin, inputOtomoMax, true };
    if (paramId == inputOtomoAbsoluteRelative) return { 0, 1, true };
    if (paramId == inputOtomoStayReturn)     return { 0, 1, true };
    if (paramId == inputOtomoDuration)       return { inputOtomoDurationMin, inputOtomoDurationMax, true };
    if (paramId == inputOtomoCurve)          return { (float)inputOtomoCurveMin, (float)inputOtomoCurveMax, true };
    if (paramId == inputOtomoSpeedProfile)   return { (float)inputOtomoSpeedProfileMin, (float)inputOtomoSpeedProfileMax, true };
    if (paramId == inputOtomoTrigger)        return { 0, 1, true };
    if (paramId == inputOtomoThreshold)      return { inputOtomoThresholdMin, inputOtomoThresholdMax, true };
    if (paramId == inputOtomoReset)          return { inputOtomoResetMin, inputOtomoResetMax, true };
    if (paramId == inputOtomoPauseResume)    return { 0, 1, true };
    if (paramId == inputOtomoCoordinateMode) return { 0, 2, true };
    if (paramId == inputOtomoR)              return { inputOtomoRMin, inputOtomoRMax, true };
    if (paramId == inputOtomoTheta)          return { inputOtomoThetaMin, inputOtomoThetaMax, true };
    if (paramId == inputOtomoRsph)           return { inputOtomoRsphMin, inputOtomoRsphMax, true };
    if (paramId == inputOtomoPhi)            return { inputOtomoPhiMin, inputOtomoPhiMax, true };

    if (paramId == inputMuteMacro)           return { inputMuteMacroMin, inputMuteMacroMax, true };
    if (paramId == inputArrayAtten1 || paramId == inputArrayAtten2 || paramId == inputArrayAtten3
        || paramId == inputArrayAtten4 || paramId == inputArrayAtten5 || paramId == inputArrayAtten6
        || paramId == inputArrayAtten7 || paramId == inputArrayAtten8 || paramId == inputArrayAtten9
        || paramId == inputArrayAtten10)
        return { inputArrayAttenMin, inputArrayAttenMax, true };
    if (paramId == inputSidelinesActive)     return { 0, 1, true };
    if (paramId == inputSidelinesFringe)     return { inputSidelinesFringeMin, inputSidelinesFringeMax, true };
    if (paramId == inputSamplerActive)       return { 0, 1, true };
    if (paramId == inputSamplerActiveSet)    return { 1, 16, true };
    if (paramId == gmLayer0Enabled || paramId == gmLayer1Enabled || paramId == gmLayer2Enabled)
        return { 0, 1, true };

    // --- Output Channel ---
    if (paramId == outputArray)              return { (float)outputArrayMin, (float)outputArrayMax, true };
    if (paramId == outputApplyToArray)       return { 0, 2, true };
    if (paramId == outputAttenuation)        return { outputAttenuationMin, outputAttenuationMax, true };
    if (paramId == outputDelayLatency)       return { outputDelayLatencyMin, outputDelayLatencyMax, true };
    if (paramId == outputEnabled)            return { 0, 1, true };
    if (paramId == outputPositionX || paramId == outputPositionY || paramId == outputPositionZ)
        return { outputPositionMin, outputPositionMax, true };
    if (paramId == outputOrientation)        return { (float)outputOrientationMin, (float)outputOrientationMax, true };
    if (paramId == outputAngleOn)            return { (float)outputAngleOnMin, (float)outputAngleOnMax, true };
    if (paramId == outputAngleOff)           return { (float)outputAngleOffMin, (float)outputAngleOffMax, true };
    if (paramId == outputPitch)              return { (float)outputPitchMin, (float)outputPitchMax, true };
    if (paramId == outputHFdamping)          return { outputHFdampingMin, outputHFdampingMax, true };
    if (paramId == outputMiniLatencyEnable)  return { 0, 1, true };
    if (paramId == outputLSattenEnable)      return { 0, 1, true };
    if (paramId == outputFRenable)           return { 0, 1, true };
    if (paramId == outputDistanceAttenPercent) return { (float)outputDistanceAttenPercentMin, (float)outputDistanceAttenPercentMax, true };
    if (paramId == outputHparallax)
        return { outputHparallaxMin, outputHparallaxMax, true };
    if (paramId == outputVparallax)
        return { outputVparallaxMin, outputVparallaxMax, true };
    if (paramId == outputEQenabled)          return { 0, 1, true };
    if (paramId == eqShape)                  return { (float)eqShapeMin, (float)eqShapeMax, true };
    if (paramId == eqFrequency)              return { eqFrequencyMin, eqFrequencyMax, true };
    if (paramId == eqGain)                   return { eqGainMin, eqGainMax, true };
    if (paramId == eqQ)                      return { eqQMin, eqQMax, true };
    if (paramId == eqSlope)                  return { eqSlopeMin, eqSlopeMax, true };

    // --- Reverb Channel ---
    if (paramId == reverbAttenuation)        return { reverbAttenuationMin, reverbAttenuationMax, true };
    if (paramId == reverbDelayLatency)       return { reverbDelayLatencyMin, reverbDelayLatencyMax, true };
    if (paramId == reverbPositionX || paramId == reverbPositionY || paramId == reverbPositionZ)
        return { reverbPositionMin, reverbPositionMax, true };
    if (paramId == reverbReturnOffsetX || paramId == reverbReturnOffsetY || paramId == reverbReturnOffsetZ)
        return { reverbReturnOffsetMin, reverbReturnOffsetMax, true };
    if (paramId == reverbOrientation)        return { (float)reverbOrientationMin, (float)reverbOrientationMax, true };
    if (paramId == reverbAngleOn)            return { (float)reverbAngleOnMin, (float)reverbAngleOnMax, true };
    if (paramId == reverbAngleOff)           return { (float)reverbAngleOffMin, (float)reverbAngleOffMax, true };
    if (paramId == reverbPitch)              return { (float)reverbPitchMin, (float)reverbPitchMax, true };
    if (paramId == reverbHFdamping)          return { reverbHFdampingMin, reverbHFdampingMax, true };
    if (paramId == reverbMiniLatencyEnable)  return { 0, 1, true };
    if (paramId == reverbDistanceAttenEnable) return { (float)reverbDistanceAttenEnableMin, (float)reverbDistanceAttenEnableMax, true };
    if (paramId == reverbPreEQenable)        return { 0, 1, true };
    if (paramId == reverbPreEQshape)         return { (float)reverbPreEQshapeMin, (float)reverbPreEQshapeMax, true };
    if (paramId == reverbPreEQfreq)          return { (float)reverbPreEQfreqMin, (float)reverbPreEQfreqMax, true };
    if (paramId == reverbPreEQgain)          return { reverbPreEQgainMin, reverbPreEQgainMax, true };
    if (paramId == reverbPreEQq)             return { reverbPreEQqMin, reverbPreEQqMax, true };
    if (paramId == reverbPreEQslope)         return { reverbPreEQslopeMin, reverbPreEQslopeMax, true };
    if (paramId == reverbDistanceAttenuation) return { reverbDistanceAttenuationMin, reverbDistanceAttenuationMax, true };
    if (paramId == reverbCommonAtten)        return { (float)reverbCommonAttenMin, (float)reverbCommonAttenMax, true };
    if (paramId == reverbMuteMacro)          return { reverbMuteMacroMin, reverbMuteMacroMax, true };

    // --- Config: Stage ---
    if (paramId == stageShape)               return { (float)stageShapeMin, (float)stageShapeMax, true };
    if (paramId == stageWidth)               return { stageWidthMin, stageWidthMax, true };
    if (paramId == stageDepth)               return { stageDepthMin, stageDepthMax, true };
    if (paramId == stageHeight)              return { stageHeightMin, stageHeightMax, true };
    if (paramId == stageDiameter)            return { stageDiameterMin, stageDiameterMax, true };
    if (paramId == domeElevation)            return { domeElevationMin, domeElevationMax, true };
    if (paramId == originWidth)              return { originWidthMin, originWidthMax, true };
    if (paramId == originDepth)              return { originDepthMin, originDepthMax, true };
    if (paramId == originHeight)             return { originHeightMin, originHeightMax, true };

    // --- Config: Reverb Algorithm ---
    if (paramId == reverbAlgoType)           return { (float)reverbAlgoTypeMin, (float)reverbAlgoTypeMax, true };
    if (paramId == reverbRT60)               return { reverbRT60Min, reverbRT60Max, true };
    if (paramId == reverbRT60LowMult)        return { reverbRT60LowMultMin, reverbRT60LowMultMax, true };
    if (paramId == reverbRT60HighMult)       return { reverbRT60HighMultMin, reverbRT60HighMultMax, true };
    if (paramId == reverbCrossoverLow)       return { reverbCrossoverLowMin, reverbCrossoverLowMax, true };
    if (paramId == reverbCrossoverHigh)      return { reverbCrossoverHighMin, reverbCrossoverHighMax, true };
    if (paramId == reverbDiffusion)          return { reverbDiffusionMin, reverbDiffusionMax, true };
    if (paramId == reverbSDNscale)           return { reverbSDNscaleMin, reverbSDNscaleMax, true };
    if (paramId == reverbFDNsize)            return { reverbFDNsizeMin, reverbFDNsizeMax, true };
    if (paramId == reverbIRtrim)             return { reverbIRtrimMin, reverbIRtrimMax, true };
    if (paramId == reverbIRlength)           return { reverbIRlengthMin, reverbIRlengthMax, true };
    if (paramId == reverbPerNodeIR)          return { 0, 1, true };
    if (paramId == reverbWetLevel)           return { reverbWetLevelMin, reverbWetLevelMax, true };
    if (paramId == reverbPreCompBypass)      return { 0, 1, true };
    if (paramId == reverbPreCompThreshold)   return { reverbPreCompThresholdMin, reverbPreCompThresholdMax, true };
    if (paramId == reverbPreCompRatio)       return { reverbPreCompRatioMin, reverbPreCompRatioMax, true };
    if (paramId == reverbPreCompAttack)      return { reverbPreCompAttackMin, reverbPreCompAttackMax, true };
    if (paramId == reverbPreCompRelease)     return { reverbPreCompReleaseMin, reverbPreCompReleaseMax, true };
    if (paramId == reverbPostEQenable)       return { 0, 1, true };
    if (paramId == reverbPostEQshape)        return { (float)reverbPostEQshapeMin, (float)reverbPostEQshapeMax, true };
    if (paramId == reverbPostEQfreq)         return { (float)reverbPostEQfreqMin, (float)reverbPostEQfreqMax, true };
    if (paramId == reverbPostEQgain)         return { reverbPostEQgainMin, reverbPostEQgainMax, true };
    if (paramId == reverbPostEQq)            return { reverbPostEQqMin, reverbPostEQqMax, true };
    if (paramId == reverbPostEQslope)        return { reverbPostEQslopeMin, reverbPostEQslopeMax, true };
    if (paramId == reverbPostExpBypass)      return { 0, 1, true };
    if (paramId == reverbPostExpThreshold)   return { reverbPostExpThresholdMin, reverbPostExpThresholdMax, true };
    if (paramId == reverbPostExpRatio)       return { reverbPostExpRatioMin, reverbPostExpRatioMax, true };
    if (paramId == reverbPostExpAttack)      return { reverbPostExpAttackMin, reverbPostExpAttackMax, true };
    if (paramId == reverbPostExpRelease)     return { reverbPostExpReleaseMin, reverbPostExpReleaseMax, true };

    return { 0.0f, 0.0f, false };
}

//==============================================================================
// Attribute Extraction (?VALUE, ?TYPE, etc.)
//==============================================================================

juce::String OSCQueryServer::extractAttribute(juce::DynamicObject* node, const juce::String& attr)
{
    if (node == nullptr)
        return {};

    auto* result = new juce::DynamicObject();

    if (node->hasProperty("FULL_PATH"))
        result->setProperty("FULL_PATH", node->getProperty("FULL_PATH"));

    if (attr == "VALUE" && node->hasProperty("VALUE"))
        result->setProperty("VALUE", node->getProperty("VALUE"));
    else if (attr == "TYPE" && node->hasProperty("TYPE"))
        result->setProperty("TYPE", node->getProperty("TYPE"));
    else if (attr == "RANGE" && node->hasProperty("RANGE"))
        result->setProperty("RANGE", node->getProperty("RANGE"));
    else if (attr == "ACCESS" && node->hasProperty("ACCESS"))
        result->setProperty("ACCESS", node->getProperty("ACCESS"));
    else if (attr == "DESCRIPTION" && node->hasProperty("DESCRIPTION"))
        result->setProperty("DESCRIPTION", node->getProperty("DESCRIPTION"));
    else if (attr == "CLIPMODE" && node->hasProperty("CLIPMODE"))
        result->setProperty("CLIPMODE", node->getProperty("CLIPMODE"));
    else
    {
        delete result;
        return {};
    }

    return juce::JSON::toString(juce::var(result), false);
}

//==============================================================================
// Namespace Tree Building
//==============================================================================

juce::DynamicObject* OSCQueryServer::buildTree(const juce::String& onlyFamily, const juce::String& onlyChannel)
{
    const auto wanted = [&onlyFamily](const char* family) { return onlyFamily.isEmpty() || onlyFamily == family; };
    const auto wantedChannel = [&onlyChannel](const juce::String& name) { return onlyChannel.isEmpty() || onlyChannel == name; };

    auto* root = new juce::DynamicObject();
    root->setProperty("FULL_PATH", "/");
    root->setProperty("ACCESS", 0);
    root->setProperty("DESCRIPTION", "WFS-DIY Wave Field Synthesis");
    root->setProperty("OSC_PORT", oscPort);

    auto* wfs = new juce::DynamicObject();
    wfs->setProperty("FULL_PATH", "/wfs");
    wfs->setProperty("ACCESS", 0);
    wfs->setProperty("DESCRIPTION", "WFS Parameters");

    auto* wfsContents = new juce::DynamicObject();

    // /wfs/input — nodes are named by the PERMANENT channel number (the list
    // may have gaps after deletions)
    if (wanted("input"))
    {
        auto* container = makeContainerNode("/wfs/input", "Input Channels");
        auto* contents = container->getProperties()["CONTENTS"].getDynamicObject();
        int count = state.getNumInputChannels();
        for (int i = 0; i < count; ++i)
            if (const juce::String name(state.getInputChannelNumber(i)); wantedChannel(name))
                contents->setProperty(name, juce::var(buildInputChannelJson(i)));

        // /wfs/input/snapshot/load|store, beside the numbered channels: the
        // address the router has always intercepted, published for Go.dot.
        if (wantedChannel("snapshot"))
            contents->setProperty("snapshot", juce::var(buildSnapshotJson()));
        wfsContents->setProperty("input", juce::var(container));
    }

    // /wfs/effect/<ID>/<name>: the OSCQuery short form the router reads
    // (OSCMessageRouter::parseEffectMessage), one node per parameter.
    if (wanted("effect"))
    {
        auto* container = makeContainerNode("/wfs/effect", "Effect Channels");
        auto* contents = container->getProperties()["CONTENTS"].getDynamicObject();
        int count = state.getNumEffectChannels();
        for (int i = 0; i < count; ++i)
            if (const juce::String name(state.getEffectChannelNumber(i)); wantedChannel(name))
                contents->setProperty(name, juce::var(buildEffectChannelJson(i)));
        wfsContents->setProperty("effect", juce::var(container));
    }

    // /wfs/cluster/<n>/lfoPresetRecall: one node per cluster.
    if (wanted("cluster"))
    {
        auto* container = makeContainerNode("/wfs/cluster", "Clusters");
        auto* contents = container->getProperties()["CONTENTS"].getDynamicObject();
        for (int c = 1; c <= 10; ++c)
            if (wantedChannel(juce::String(c)))
                contents->setProperty(juce::String(c), juce::var(buildClusterJson(c)));
        wfsContents->setProperty("cluster", juce::var(container));
    }

    // /wfs/output
    if (wanted("output"))
    {
        auto* container = makeContainerNode("/wfs/output", "Output Channels");
        auto* contents = container->getProperties()["CONTENTS"].getDynamicObject();
        int count = state.getNumOutputChannels();
        for (int i = 0; i < count; ++i)
            if (const juce::String name(state.getOutputChannelNumber(i)); wantedChannel(name))
                contents->setProperty(name, juce::var(buildOutputChannelJson(i)));
        wfsContents->setProperty("output", juce::var(container));
    }

    // /wfs/reverb
    if (wanted("reverb"))
    {
        auto* container = makeContainerNode("/wfs/reverb", "Reverb Channels");
        auto* contents = container->getProperties()["CONTENTS"].getDynamicObject();
        int count = state.getNumReverbChannels();
        for (int i = 0; i < count; ++i)
            if (wantedChannel(juce::String(i + 1)))
                contents->setProperty(juce::String(i + 1), juce::var(buildReverbChannelJson(i)));
        wfsContents->setProperty("reverb", juce::var(container));
    }

    // /wfs/config
    if (wanted("config"))
        wfsContents->setProperty("config", juce::var(buildConfigJson()));

    // /wfs/pair: this machine's seat in a pair of processors, read-only, and
    // the four commands. Go.dot's names and values for its own pair.
    if (wanted("pair") && pairValues)
    {
        static const std::map<juce::String, const char*> descriptions {
            { "role",            "This computer's part in a pair of processors: none, main or backup" },
            { "state",           "alone, leading, following, waiting or bothSending" },
            { "linked",          "1 while the link to the other computer is up" },
            { "sending",         "1 while this computer is the one that sends: the one to listen to" },
            { "peer",            "The other computer's address on the link, empty when there is none" },
            { "inStep",          "On the computer that follows: 1 once it holds the same live state as the one it follows" },
            { "differs",         "On the computer that follows: the parts of the show that differ, empty when none" },
            { "showMatch",       "On the computer that follows: 1 while its show folder and media files are the other's" },
            { "showDiffers",     "On the computer that follows: what differs between the two shows, in one sentence" },
            { "peerInStep",      "On the computer that leads: yes, no or unknown, as the one that follows says" },
            { "peerDiffers",     "On the computer that leads: what the one that follows says differs" },
            { "peerShowMatch",   "On the computer that leads: yes, no or unknown, as the one that follows says of its show" },
            { "peerShowDiffers", "On the computer that leads: what the one that follows says differs between the two shows" },
            { "alarm",           "What the operator should know, in one sentence; empty when nothing" },
            { "processing",      "1 while this computer's audio engine runs" },
            { "peerProcessing",  "yes, no or unknown: whether the other computer's audio processing runs" }
        };

        auto* container = makeContainerNode("/wfs/pair", "Main and backup processor");
        auto* contents = container->getProperties()["CONTENTS"].getDynamicObject();

        for (const auto& [name, value] : pairValues())
        {
            auto* node = new juce::DynamicObject();
            node->setProperty("FULL_PATH", "/wfs/pair/" + name);
            node->setProperty("TYPE", value.isString() ? "s" : "i");
            node->setProperty("ACCESS", 1);
            juce::Array<juce::var> valueArr;
            valueArr.add(value);
            node->setProperty("VALUE", valueArr);
            const auto found = descriptions.find(name);
            node->setProperty("DESCRIPTION", found != descriptions.end() ? found->second : "");
            contents->setProperty(juce::Identifier(name), juce::var(node));
        }

        contents->setProperty("takeOver", juce::var(makeEventNode("/wfs/pair/takeOver", "I", {},
            "This computer sends from now on, and the other one follows it. Refused on a computer that sends already")));
        contents->setProperty("handOver", juce::var(makeEventNode("/wfs/pair/handOver", "I", {},
            "The other computer sends from now on, and this one follows it. Refused on a computer that does not send")));
        contents->setProperty("keep", juce::var(makeEventNode("/wfs/pair/keep", "I", {},
            "When both send: this computer keeps the show, and the other one follows it")));
        contents->setProperty("realign", juce::var(makeEventNode("/wfs/pair/realign", "I", {},
            "The show of the computer that leads goes whole to the one that follows")));
        wfsContents->setProperty("pair", juce::var(container));
    }

    wfs->setProperty("CONTENTS", juce::var(wfsContents));

    auto* rootContents = new juce::DynamicObject();
    rootContents->setProperty("wfs", juce::var(wfs));
    root->setProperty("CONTENTS", juce::var(rootContents));

    return root;
}

juce::DynamicObject* OSCQueryServer::buildInputChannelJson(int channelIndex)
{
    const int number = state.getInputChannelNumber(channelIndex);
    juce::String basePath = "/wfs/input/" + juce::String(number);
    auto* channel = makeContainerNode(basePath, "Input " + juce::String(number));
    auto* contents = channel->getProperties()["CONTENTS"].getDynamicObject();

    const auto& addrMap = OSCMessageRouter::getInputAddressMap();

    for (const auto& [oscName, paramId] : addrMap)
    {
        juce::String fullPath = basePath + "/" + oscName;
        juce::var value = OSCMessageBuilder::valueOnTheWire(paramId, state.getParameter(paramId, channelIndex));
        for (int layer = 0; layer < 3; ++layer)
            if (const auto node = state.getInputGradientLayer(channelIndex, layer); addressedAs(node, WFSParameterIDs::gmLayerEnabled) == paramId)
                value = node.getProperty(WFSParameterIDs::gmLayerEnabled, 0);

        // Typed by the PARAMETER (GoDot::valueTypeTag), never by the var: a
        // parameter with no bounds entry is "s" whether this session typed its
        // var or the project load left it a string, so the description Go.dot
        // fetches agrees with the cues WFS-DIY writes into it.
        juce::String typeTag = GoDot::valueTypeTag(paramId);
        if (typeTag == "s")
            value = value.toString();
        auto range = getParamRange(paramId);

        if (range.hasRange)
            contents->setProperty(oscName, juce::var(makeParamNode(fullPath, typeTag, value, range.min, range.max, oscName)));
        else
            contents->setProperty(oscName, juce::var(makeParamNode(fullPath, typeTag, value, 0, 0, oscName)));
    }

    // channelType is NOT in getInputAddressMap and must not be: inputChannelType
    // lives on the <Input> node itself, not in a subsection, so getParameter would
    // return an empty var (getTreeForParameter's Input case only searches children),
    // and a map entry would advertise a structural property as writable. Changing a
    // channel's type resizes patch rows and render sources; it belongs to
    // setInputChannelType, never to a parameter write. So it is published by hand,
    // read-only, for surfaces that need to know whether the stereo image parameters
    // apply to this channel at all.
    {
        auto* typeNode = makeParamNode(basePath + "/channelType", "s",
                                       juce::var(state.isInputChannelStereo(channelIndex)
                                                     ? "stereo" : "mono"),
                                       0, 0, "channelType");
        typeNode->setProperty("ACCESS", 1);   // read-only
        contents->setProperty("channelType", juce::var(typeNode));
    }

    // Where the input is in ADM units, through the mapping assigned to it: what
    // an ADM Track in the DAW starts from, because ADM-OSC itself is only sent
    // when something moves. Absent when no mapping is assigned. Read-only.
    {
        const auto number = [this, channelIndex](const juce::Identifier& id)
        {
            return static_cast<float>(state.getInputParameter(channelIndex, id));
        };
        if (const auto adm = ADMOSCMapping::toAdm(state.getADMOSCState(),
                                                  static_cast<int>(state.getInputParameter(channelIndex, WFSParameterIDs::inputAdmMapping)),
                                                  number(WFSParameterIDs::inputPositionX),
                                                  number(WFSParameterIDs::inputPositionY),
                                                  number(WFSParameterIDs::inputPositionZ)))
        {
            auto* node = makeParamNode(basePath + "/admPosition", "sfff", adm->polar ? "aed" : "xyz", 0, 0, "admPosition");
            node->setProperty("VALUE", juce::Array<juce::var> { adm->polar ? "aed" : "xyz", adm->v1, adm->v2, adm->v3 });
            node->setProperty("ACCESS", 1);
            contents->setProperty("admPosition", juce::var(node));
        }
    }

    return channel;
}

juce::DynamicObject* OSCQueryServer::buildEffectChannelJson(int effectIndex)
{
    const int effectId = state.getEffectChannelNumber(effectIndex);
    const juce::String basePath = "/wfs/effect/" + juce::String(effectId);
    auto* channel = makeContainerNode(basePath, "Effect " + juce::String(effectId));
    auto* contents = channel->getProperties()["CONTENTS"].getDynamicObject();

    // Write-only: an effect's sub-indexed shapes (instance, band, tap) have no
    // single VALUE to publish, and none of these is pushed on LISTEN. What they
    // describe is what a cue may send, which is all a menu needs.
    for (const auto& [oscName, paramId] : OSCMessageRouter::getEffectAddressMap())
    {
        const auto tags = GoDot::effectTypeTags(paramId);
        if (tags.isEmpty())
            continue;

        contents->setProperty(oscName, juce::var(makeEventNode(basePath + "/" + oscName, tags, {}, oscName)));
    }

    return channel;
}

juce::DynamicObject* OSCQueryServer::buildClusterJson(int clusterId)
{
    const juce::String basePath = "/wfs/cluster/" + juce::String(clusterId);
    auto* cluster = makeContainerNode(basePath, "Cluster " + juce::String(clusterId));
    auto* contents = cluster->getProperties()["CONTENTS"].getDynamicObject();

    // The stored presets, 1-based, and their names in the description: VALS
    // carry values, not labels.
    juce::Array<juce::var> vals;
    juce::StringArray names;
    auto presets = state.getClusterLFOPresetsSection();
    for (int p = 0; p < presets.getNumChildren(); ++p)
    {
        const auto name = presets.getChild(p).getProperty(WFSParameterIDs::clusterLFOPresetName, "").toString();
        vals.add(p + 1);
        names.add(juce::String(p + 1) + (name.isNotEmpty() ? " " + name : juce::String()));
    }

    auto* node = makeEventNode(basePath + "/lfoPresetRecall", "i", vals,
                               "Recall an LFO preset on this cluster"
                               + (names.isEmpty() ? juce::String() : ": " + names.joinIntoString(", ")));
    auto range = node->getProperty("RANGE");
    if (auto* first = range.isArray() && range.size() > 0 ? range[0].getDynamicObject() : nullptr)
    {
        first->setProperty("MIN", 1);
        first->setProperty("MAX", 16);
    }
    else
    {
        auto* rangeObj = new juce::DynamicObject();
        rangeObj->setProperty("MIN", 1);
        rangeObj->setProperty("MAX", 16);
        juce::Array<juce::var> rangeArr;
        rangeArr.add(juce::var(rangeObj));
        node->setProperty("RANGE", rangeArr);
    }
    contents->setProperty("lfoPresetRecall", juce::var(node));

    return cluster;
}

juce::DynamicObject* OSCQueryServer::buildSnapshotJson()
{
    auto* snapshot = makeContainerNode("/wfs/input/snapshot", "Snapshots");
    auto* contents = snapshot->getProperties()["CONTENTS"].getDynamicObject();

    juce::Array<juce::var> vals;
    if (snapshotNames)
    {
        auto names = snapshotNames();
        names.sortNatural();
        for (const auto& name : names)
            vals.add(name);
    }

    contents->setProperty("load", juce::var(makeEventNode("/wfs/input/snapshot/load", "s", vals,
                                                          "Load a snapshot from its file, by name")));
    contents->setProperty("store", juce::var(makeEventNode("/wfs/input/snapshot/store", "s", vals,
                                                           "Store a snapshot again with its own scope, by name")));
    return snapshot;
}

juce::DynamicObject* OSCQueryServer::makeEventNode(const juce::String& fullPath,
                                                     const juce::String& type,
                                                     const juce::Array<juce::var>& vals,
                                                     const juce::String& description)
{
    auto* node = new juce::DynamicObject();
    node->setProperty("FULL_PATH", fullPath);
    if (type.isNotEmpty())
        node->setProperty("TYPE", type);
    node->setProperty("ACCESS", 2);

    if (! vals.isEmpty())
    {
        auto* rangeObj = new juce::DynamicObject();
        rangeObj->setProperty("VALS", vals);
        juce::Array<juce::var> rangeArr;
        rangeArr.add(juce::var(rangeObj));
        node->setProperty("RANGE", rangeArr);
    }

    node->setProperty("DESCRIPTION", description);
    return node;
}

juce::DynamicObject* OSCQueryServer::buildOutputChannelJson(int channelIndex)
{
    const juce::String number(state.getOutputChannelNumber(channelIndex));
    juce::String basePath = "/wfs/output/" + number;
    auto* channel = makeContainerNode(basePath, "Output " + number);
    auto* contents = channel->getProperties()["CONTENTS"].getDynamicObject();

    const auto& addrMap = OSCMessageRouter::getOutputAddressMap();

    for (const auto& [oscName, paramId] : addrMap)
    {
        juce::String fullPath = basePath + "/" + oscName;

        if (isEQParam(oscName))
        {
            auto range = getParamRange(paramId);
            auto* node = new juce::DynamicObject();
            node->setProperty("FULL_PATH", fullPath);
            node->setProperty("TYPE", "if");
            node->setProperty("ACCESS", 3);
            node->setProperty("DESCRIPTION", oscName + " (first arg: band index 1-"
                                  + juce::String(WFSParameterDefaults::numEQBands) + ")");
            if (range.hasRange)
            {
                auto* rangeObj0 = new juce::DynamicObject();
                rangeObj0->setProperty("MIN", 1);
                rangeObj0->setProperty("MAX", WFSParameterDefaults::numEQBands);
                auto* rangeObj1 = new juce::DynamicObject();
                rangeObj1->setProperty("MIN", range.min);
                rangeObj1->setProperty("MAX", range.max);
                juce::Array<juce::var> rangeArr;
                rangeArr.add(juce::var(rangeObj0));
                rangeArr.add(juce::var(rangeObj1));
                node->setProperty("RANGE", rangeArr);
            }
            contents->setProperty(oscName, juce::var(node));
        }
        else
        {
            juce::var value = state.getParameter(paramId, channelIndex);
            juce::String typeTag = getOSCTypeTag(value, paramId);
            auto range = getParamRange(paramId);

            if (range.hasRange)
                contents->setProperty(oscName, juce::var(makeParamNode(fullPath, typeTag, value, range.min, range.max, oscName)));
            else
                contents->setProperty(oscName, juce::var(makeParamNode(fullPath, typeTag, value, 0, 0, oscName)));
        }
    }

    return channel;
}

juce::DynamicObject* OSCQueryServer::buildReverbChannelJson(int channelIndex)
{
    juce::String basePath = juce::String (OSCPaths::REVERB_PREFIX) + juce::String(channelIndex + 1);
    auto* channel = makeContainerNode(basePath, "Reverb " + juce::String(channelIndex + 1));
    auto* contents = channel->getProperties()["CONTENTS"].getDynamicObject();

    const auto& addrMap = OSCMessageRouter::getReverbAddressMap();

    for (const auto& [oscName, paramId] : addrMap)
    {
        juce::String fullPath = basePath + "/" + oscName;

        if (oscName.startsWith("preEQ") && oscName != "preEQenable")
        {
            auto range = getParamRange(paramId);
            auto* node = new juce::DynamicObject();
            node->setProperty("FULL_PATH", fullPath);
            node->setProperty("TYPE", "if");
            node->setProperty("ACCESS", 3);
            // 1-based, like the channel number in the path, like the band
            // argument of the equivalent MCP tool, and like the range the
            // dispatcher has always enforced. This descriptor used to publish
            // 0-3, so a client that believed it was rejected on band 0 and a
            // client that guessed 1-4 was not.
            node->setProperty("DESCRIPTION",
                              oscName + " (first arg: band index 1-"
                                  + juce::String(WFSParameterDefaults::numReverbPreEQBands) + ")");
            if (range.hasRange)
            {
                auto* rangeObj0 = new juce::DynamicObject();
                rangeObj0->setProperty("MIN", 1);
                rangeObj0->setProperty("MAX", WFSParameterDefaults::numReverbPreEQBands);
                auto* rangeObj1 = new juce::DynamicObject();
                rangeObj1->setProperty("MIN", range.min);
                rangeObj1->setProperty("MAX", range.max);
                juce::Array<juce::var> rangeArr;
                rangeArr.add(juce::var(rangeObj0));
                rangeArr.add(juce::var(rangeObj1));
                node->setProperty("RANGE", rangeArr);
            }
            contents->setProperty(oscName, juce::var(node));
        }
        else
        {
            juce::var value = state.getParameter(paramId, channelIndex);
            juce::String typeTag = getOSCTypeTag(value, paramId);
            auto range = getParamRange(paramId);

            if (range.hasRange)
                contents->setProperty(oscName, juce::var(makeParamNode(fullPath, typeTag, value, range.min, range.max, oscName)));
            else
                contents->setProperty(oscName, juce::var(makeParamNode(fullPath, typeTag, value, 0, 0, oscName)));
        }
    }

    return channel;
}

juce::DynamicObject* OSCQueryServer::buildConfigJson()
{
    auto* configContainer = makeContainerNode("/wfs/config", "System Configuration");
    auto* configContents = configContainer->getProperties()["CONTENTS"].getDynamicObject();

    const auto& addrMap = OSCMessageRouter::getConfigAddressMap();

    std::map<juce::String, juce::var> subContainers;

    for (const auto& [fullOscPath, paramId] : addrMap)
    {
        juce::String subPath = fullOscPath.fromFirstOccurrenceOf("/wfs/config/", false, true);
        if (subPath.isEmpty())
            continue;

        int slashIdx = subPath.indexOf("/");
        if (slashIdx < 0)
            continue;

        juce::String group = subPath.substring(0, slashIdx);
        juce::String paramName = subPath.substring(slashIdx + 1);

        if (subContainers.find(group) == subContainers.end())
            subContainers[group] = juce::var(makeContainerNode("/wfs/config/" + group, group + " parameters"));

        auto* subObj = subContainers[group].getDynamicObject();
        auto* subContents = subObj->getProperties()["CONTENTS"].getDynamicObject();

        juce::var value = state.getParameter(paramId, -1);
        juce::String typeTag = getOSCTypeTag(value, paramId);
        auto range = getParamRange(paramId);

        bool isBandParam = paramName.startsWith("postEQ") && paramName != "postEQenable";
        if (isBandParam)
        {
            auto* node = new juce::DynamicObject();
            node->setProperty("FULL_PATH", fullOscPath);
            node->setProperty("TYPE", "if");
            node->setProperty("ACCESS", 3);
            node->setProperty("DESCRIPTION", paramName + " (first arg: band index 1-"
                                  + juce::String(WFSParameterDefaults::numReverbPostEQBands) + ")");
            if (range.hasRange)
            {
                auto* rangeObj0 = new juce::DynamicObject();
                rangeObj0->setProperty("MIN", 1);
                rangeObj0->setProperty("MAX", WFSParameterDefaults::numReverbPostEQBands);
                auto* rangeObj1 = new juce::DynamicObject();
                rangeObj1->setProperty("MIN", range.min);
                rangeObj1->setProperty("MAX", range.max);
                juce::Array<juce::var> rangeArr;
                rangeArr.add(juce::var(rangeObj0));
                rangeArr.add(juce::var(rangeObj1));
                node->setProperty("RANGE", rangeArr);
            }
            subContents->setProperty(paramName, juce::var(node));
        }
        else
        {
            if (range.hasRange)
                subContents->setProperty(paramName, juce::var(makeParamNode(fullOscPath, typeTag, value, range.min, range.max, paramName)));
            else
                subContents->setProperty(paramName, juce::var(makeParamNode(fullOscPath, typeTag, value, 0, 0, paramName)));
        }
    }

    for (auto& [group, subVar] : subContainers)
        configContents->setProperty(group, subVar);

    return configContainer;
}

} // namespace WFSNetwork
