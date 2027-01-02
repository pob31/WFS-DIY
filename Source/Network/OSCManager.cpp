#include "OSCManager.h"
#include "../../spatcore/control/osc/OSCIngestQueue.h"
#include "../../spatcore/control/osc/OSCParser.h"
#include "../../spatcore/control/osc/NetworkJson.h"
#include "QLabCueBuilder.h"
#include "../Helpers/CoordinateConverter.h"
#include "../../spatcore/dsp/NumericGuards.h"
#include "../Parameters/WFSConstraints.h"
#include "../WFSLogger.h"
#include "../Parameters/VarCoercion.h"
#include "OSCParameterBounds.h"
#include <thread>
#include <chrono>
#include <cerrno>
#include <cstring>

namespace WFSNetwork
{

// These were local to this file until the same trap turned up in six more
// places (the reverb array-mute macros, remote waypoint capture, the OSCQuery
// type tags). They now live in Source/Parameters/VarCoercion.h. Thin forwarders
// rather than aliases, so this file's existing call sites are unchanged and the
// default arguments survive (a function POINTER cannot carry them).
/** Milliseconds that only go forward, for how long ago something was: the
    computer's clock can be set back, and the tablets then lost their heartbeat. */
static juce::int64 sinceStartMs() { return static_cast<juce::int64> (juce::Time::getMillisecondCounterHiRes()); }

static float varToFloat (const juce::var& v, float defaultVal = 0.0f) { return WFSVar::toFloat (v, defaultVal); }
static int   varToInt   (const juce::var& v, int   defaultVal = 0)    { return WFSVar::toInt   (v, defaultVal); }

// clusterInputOrder is slot-keyed in the tree, but SLOTS ARE NOT AN ADDRESS on
// the wire: every other per-channel id this app emits is the permanent channel
// number, /cluster/trackedInput in these very loops included. Shipping raw slots
// meant a client matching this list against the /remoteInput/* ids it already
// holds found nothing, and one that did not notice would draw the wrong channels
// after any reorder. Nothing consumes it today, which is why it was free to be
// wrong -- and why it is worth fixing before something starts to.
static juce::String clusterOrderAsChannelNumbers (WFSValueTreeState& state, const juce::String& slotCsv)
{
    if (slotCsv.isEmpty())
        return {};

    juce::StringArray tokens;
    tokens.addTokens (slotCsv, ",", "");
    juce::StringArray numbers;
    for (const auto& tok : tokens)
    {
        const int number = state.getInputChannelNumber (tok.trim().getIntValue());
        if (number > 0)                      // 0 == no such slot; never emit it
            numbers.add (juce::String (number));
    }
    return numbers.joinIntoString (",");
}

//==============================================================================
// Construction / Destruction
//==============================================================================

OSCManager::OSCManager(WFSValueTreeState& valueTreeState)
    : state(valueTreeState)
    , rateLimiter(MAX_RATE_HZ)
    , logger(1000)
{
    // Initialize target statuses
    targetStatuses.fill(ConnectionStatus::Disconnected);

    // Register as ValueTree listener
    state.addListener(this);

    // Tablet map revisions start from the clock: a tablet only compares them
    // for equality, so a restarted desktop never matches what it still holds.
    remoteMapSpeakersRev = static_cast<int>(juce::Time::currentTimeMillis() & 0x3fffffff);
    remoteMapShapesRev = (remoteMapSpeakersRev + 0x100000) & 0x3fffffff;   // apart, so logs never show equal revs
    remoteMapFlushTimer.startTimer(150);

    // Set up rate limiter callback
    rateLimiter.setSendCallback([this](int targetIndex, const juce::OSCMessage& message)
    {
        if (targetIndex >= 0 && targetIndex < MAX_TARGETS)
        {
            if (auto& conn = connections[static_cast<size_t>(targetIndex)])
            {
                // Queued before this machine began to hold: not sent, not a failure
                if (heldBack(message))
                    return;

                const auto refusalsBefore = conn->getSendErrors();
                const bool sent = conn->send(message);

                // The handshake stall's evidence (see
                // RemoteConnectionState::consecutiveRefusedPings): pings only,
                // and only sends the OS refused, not ones dropped because the
                // connection is down.
                if (message.getAddressPattern().toString() == "/remote/ping")
                {
                    auto& refusedPings = remoteStates[static_cast<size_t>(targetIndex)].consecutiveRefusedPings;
                    if (sent)
                        refusedPings = 0;
                    else if (conn->getSendErrors() != refusalsBefore)
                        ++refusedPings;
                }

                if (sent)
                {
                    ++messagesSent;
                    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
                    logger.logSentWithDetails(targetIndex, message, config.protocol,
                                              config.ipAddress, config.port, config.mode);
                }
                else
                {
                    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
                    logger.logText("Send failed: target " + juce::String(targetIndex + 1)
                        + " (" + config.ipAddress + ":" + juce::String(config.port)
                        + ") " + message.getAddressPattern().toString());
                }
            }
        }
    });

    // Create connections
    for (size_t i = 0; i < MAX_TARGETS; ++i)
    {
        connections[i] = std::make_unique<OSCConnection>(static_cast<int>(i));
    }

    // Tag each ramp-step write with the sender that started the ramp so the
    // OSCQuery server doesn't push the trajectory back to that client.
    parameterRamper.setOriginWriteHooks(
        [this](const juce::String& ip) { if (oscQueryServer) oscQueryServer->beginIncomingOSC(ip); },
        [this]()                       { if (oscQueryServer) oscQueryServer->endIncomingOSC(); });

    // Inbound ingest queue: receiver threads push raw datagram bytes
    // here, the queue coalesces hot per-(address, channel) updates and
    // bounds the FIFO for everything else, then drains on the MM thread.
    // The queue machinery lives in spatcore; the WFS dialect knowledge —
    // which address families coalesce and the "first int32 arg is the
    // channel id" keying convention — is injected here by the app.
    OSCIngestQueue::Classifier ingestClassifier;
    ingestClassifier.rules = {
        { OSCPaths::INPUT_PREFIX,        true  },   // "/wfs/input/"    key: addr|channel
        { OSCPaths::OUTPUT_PREFIX,       true  },   // "/wfs/output/"   key: addr|channel
        { OSCPaths::REVERB_PREFIX,       true  },   // "/wfs/reverb/"   key: addr|channel
        { OSCPaths::EFFECT_PREFIX,       true  },   // "/wfs/effect/"   key: addr|effect id
        { OSCPaths::REMOTE_INPUT_PREFIX, true  },   // "/remoteInput/"  key: addr|channel
        { OSCPaths::CONFIG_PREFIX,       false }    // "/wfs/config/"   global: key on address
    };
    // THE BYPASS LIST: addresses whose messages are EDITS, not newer values of
    // one thing, and must therefore all arrive, in order.
    //
    // One output of an input's mute list per message: two quick mutes on one
    // input (a QLab group firing its cues at once) are two edits, not a newer
    // value of one, so they must all arrive, in order. They share the ingest
    // FIFO (4096 pending since Go.dot's namespace draft 88 - a Go.dot snapshot
    // cue is thousands of messages - and 256 before) with bundles and
    // handshakes: a burst beyond that drops the excess, and says so at once.
    // QLab snapshot cues send one whole list per input, far below it; a surface
    // changing many outputs at once should send the whole list too.
    //
    // The four effects send CELLS are here for exactly that reason, restated
    // because the numbers are bigger. The ingest key is `address | first int32`
    // (spatcore/control/osc/OSCIngestQueue.cpp), and the first int32 of a cell
    // message is the EFFECT, not the cell - so a cue setting 64 sends of one
    // effect would collapse to ONE surviving message per 16 ms drain tick. Same
    // FIFO, same slot cost: a burst beyond it drops the excess, and a
    // surface changing many cells at once should send the whole ROW
    // (/wfs/effect/sendLevels and its three siblings), which is one message
    // whatever the width.
    //
    // KNOWN AND LEFT: the effects' instanced, band and tap addresses have the same
    // first-stage collapse (every band of one effect keys on the effect), so a
    // burst of band writes inside one tick keeps only the last. They are not in
    // this list because there are 31 of them and the FIFO is shared; the
    // OSCQuery short form /wfs/effect/<id>/<param> already bypasses coalescing
    // wholesale (digitAfterPrefixBypasses), which is the route a surface
    // rewriting a whole EQ should take.
    //
    // /wfs/effect/mapVisible is a GLOBAL under a channel prefix, so the "first
    // int32 is the channel" rule would key it on its own VALUE - two keys, two
    // survivors. One entry here is cheaper than a second classifier rule.
    ingestClassifier.bypassAddresses = {
        "/wfs/input/mutes",
        "/wfs/input/muteMacro",      // two inverts are two edits
        "/wfs/reverb/muteMacro",
        "/wfs/effect/muteMacro",
        "/remoteInput/muteMacro",
        "/remoteInput/inputNumber",  // two tablets can pick the same one
        "/wfs/effect/sendLevel",
        "/wfs/effect/sendOn",
        "/wfs/effect/fxSendLevel",
        "/wfs/effect/fxSendOn",
        "/wfs/effect/mapVisible",

        // Config addresses are keyed on the address alone, and these name a band
        OSCPaths::CONFIG_REVERB_POST_EQ_SHAPE,
        OSCPaths::CONFIG_REVERB_POST_EQ_FREQ,
        OSCPaths::CONFIG_REVERB_POST_EQ_GAIN,
        OSCPaths::CONFIG_REVERB_POST_EQ_Q,
        OSCPaths::CONFIG_REVERB_POST_EQ_SLOPE
    };

    // One EQ band per message: the band is the second int32, and without it in
    // the key a cue setting six bands of one output kept only the last.
    ingestClassifier.subIndexedAddresses = {
        "/wfs/output/EQshape",
        "/wfs/output/EQfreq",
        "/wfs/output/EQgain",
        "/wfs/output/EQq",
        "/wfs/output/EQslope",
        "/wfs/reverb/preEQshape",
        "/wfs/reverb/preEQfreq",
        "/wfs/reverb/preEQgain",
        "/wfs/reverb/preEQq",
        "/wfs/reverb/preEQslope"
    };

    // A start reads its destination from the tree: the next cue's, sent right
    // behind it, must not take the place of the one sent ahead of it. A snapshot
    // is read from the tree, or replaces it, the same way.
    ingestClassifier.barrierAddresses = {
        "/wfs/input/otomoStart",
        "/wfs/effect/otomoStart",
        "/wfs/input/snapshot/load",
        "/wfs/input/snapshot/store"
    };
    // /remoteInput/<param> <ch> inc|dec <step>, the tablet's nudges
    ingestClassifier.stepWords = { "inc", "dec" };
    {
        // The same rules, for the stream. And the mirror's frames stand in
        // the way as a start does: a value that came before one is acted on
        // before it, never merged into one that came after.
        auto pairClassifier = ingestClassifier;
        for (const char* address : { "/pair/tree", "/pair/cmd", "/pair/file" })
            pairClassifier.barrierAddresses.push_back (address);
        pairIngestQueue = std::make_unique<OSCIngestQueue>(std::move (pairClassifier));
    }
    ingestQueue = std::make_unique<OSCIngestQueue>(std::move(ingestClassifier));

    // A WHOLE SNAPSHOT AT ONCE (Go.dot namespace draft 88): a cue Go.dot fires
    // is up to thousands of messages, paced at twenty datagrams a tick and
    // bundled a few dozen to one - a few hundred FIFO items arriving within a
    // second. Room for them, and a drain that takes more a tick but never
    // longer than 6 ms of the message thread's 16. The tracking queue keeps
    // its own bound (TrackingOSCReceiver).
    ingestQueue->setFifoCap(4096);
    ingestQueue->setMaxItemsPerTick(512);
    ingestQueue->setDrainBudgetMs(6.0);
    ingestQueue->setDispatch([this] (const juce::MemoryBlock& data,
                                     const juce::String& senderIP,
                                     int port,
                                     ConnectionMode transport)
    {
        dispatchIngestedItem(data, senderIP, port, transport);
    });
    // What the leader's stream brings to a machine that follows. Twice the
    // room: a leader under a flood sends what it dispatched, already merged,
    // and a record lost here is this machine out of step.
    pairIngestQueue->setFifoCap(16384);
    pairIngestQueue->setMaxItemsPerTick(512);
    pairIngestQueue->setDrainBudgetMs(6.0);
    pairIngestQueue->setDispatch([this] (const juce::MemoryBlock& data,
                                         const juce::String& senderIP,
                                         int port,
                                         ConnectionMode transport)
    {
        PairItem item;
        item.data = data;
        item.senderIP = senderIP;
        item.port = port;
        item.senderPort = pairIngestQueue->getDispatchingSenderPort();
        item.transport = transport;
        dispatchPairItem(std::move(item));
    });
    pairIngestQueue->setDropReport([this] (uint64_t totalDropped, ConnectionMode)
    {
        const juce::String text = "Pair: the other computer's stream overran this one, "
                                + juce::String(totalDropped) + " message(s) dropped in total";
        WFSLogger::getInstance().logWarning (text);
        logger.logText (text);
    });

    // In front of the queue, the gate of a processor that follows the other
    // one: open, it is this one call.
    pairGate.setPass([queuePtr = ingestQueue.get()] (juce::MemoryBlock data, juce::String senderIP, int port,
                                                     ConnectionMode transport, int senderPort)
    {
        queuePtr->push(std::move(data), std::move(senderIP), port, transport, senderPort);
    });

    ingestQueue->setDropReport([this] (uint64_t totalDropped,
                                       ConnectionMode transport)
    {
        // Also to the session log. logRejected reaches the in-app Network table
        // and nothing else, so a queue overflow was invisible to anything that
        // is not a human looking at that tab - including the control replay,
        // whose burst case exists to prove this counter stays at zero.
        WFSLogger::getInstance().logWarning ("OSC ingest queue full, dropped "
                                             + juce::String(totalDropped) + " message(s) in total");
        logger.logRejected("[ingest queue]", "(internal)", 0, transport,
            "queue full, dropped " + juce::String(totalDropped)
            + " messages total");
    });

    // Array mutes are session state beside the tree, so they reach the tablets
    // through their own listener rather than valueTreePropertyChanged.
    state.getArrayMutes().addListener(this);

    // Start status polling timer
    startTimer(500);  // Check connection status every 500ms
}

OSCManager::~OSCManager()
{
    state.getArrayMutes().removeListener(this);
    cancelPendingUpdate();
    stopTimer();
    clusterMemberFlushTimer.stopTimer();
    remoteMapFlushTimer.stopTimer();
    pairReplayTimer.stopTimer();
    stopListening();
    for (auto* pool : { &remoteDumpThread, &qlabExportThread, &goDotExportThread })
        pool->removeAllJobs(true, 5000);
    disconnectAll();
    state.removeListener(this);
}

//==============================================================================
// Configuration
//==============================================================================

void OSCManager::applyGlobalConfig(const GlobalConfig& config)
{
    const juce::ScopedLock sl(configLock);

    bool portChanged = (config.udpReceivePort != globalConfig.udpReceivePort ||
                        config.tcpReceivePort != globalConfig.tcpReceivePort);

    globalConfig = config;
    ipFilteringEnabled = config.ipFilteringEnabled;

    if (portChanged && listening)
    {
        stopListening();
        startListening();
    }
}

void OSCManager::applyTargetConfig(int targetIndex, const TargetConfig& config)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    const juce::ScopedLock sl(configLock);

    auto& oldConfig = targetConfigs[static_cast<size_t>(targetIndex)];

    // Determine if we should be connected
    bool shouldBeConnected = (config.protocol != Protocol::Disabled && config.txEnabled);
    bool wasConnected = (oldConfig.protocol != Protocol::Disabled && oldConfig.txEnabled);

    // Check if connection parameters changed
    bool connectionParamsChanged = (config.ipAddress != oldConfig.ipAddress ||
                                    config.port != oldConfig.port ||
                                    config.mode != oldConfig.mode);

    oldConfig = config;

    // Handle disconnection cases
    if (!shouldBeConnected && wasConnected)
    {
        // Tx turned off or protocol disabled - disconnect
        disconnectTarget(targetIndex);
    }
    else if (shouldBeConnected)
    {
        if (connectionParamsChanged || !wasConnected)
        {
            // Need to (re)connect
            if (wasConnected)
            {
                disconnectTarget(targetIndex);
            }

            // A Remote target pointed at a new address starts a fresh handshake:
            // the tablet there has had no ping and no dump, and the stall counts
            // so far describe the old address. No onRemoteDisconnected: its
            // /remote/disconnect would go to the new address. The timer pings
            // from Disconnected on its next tick.
            if (config.protocol == Protocol::Remote && connectionParamsChanged)
            {
                auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];
                remoteState.phase = RemoteConnectionState::Phase::Disconnected;
                remoteState.pinnedVisChannel = 0;
                remoteState.selectedChannel = 1;    // another tablet, as it starts
            }
            connectTarget(targetIndex);
        }
    }

    // Update ADM-OSC secondary listeners when any target config changes
    updateADMOSCListeners();
}

TargetConfig OSCManager::getTargetConfig(int targetIndex) const
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return {};

    const juce::ScopedLock sl(configLock);
    return targetConfigs[static_cast<size_t>(targetIndex)];
}

GlobalConfig OSCManager::getGlobalConfig() const
{
    const juce::ScopedLock sl(configLock);
    return globalConfig;
}

//==============================================================================
// Connection Control
//==============================================================================

void OSCManager::portUnavailable(const juce::String& what, int port, const juce::String& transport)
{
    const auto text = what + ": " + transport + " port " + juce::String(port)
                    + " could not be opened, another program may be using it";
    logger.logText(text);
    WFSLogger::getInstance().logWarning(text);
    if (onPortUnavailable)
        onPortUnavailable(what, port);
}

bool OSCManager::startListening()
{
    const juce::ScopedLock sl(configLock);

    if (listening)
        return true;

    // Create and configure UDP receiver (custom implementation with sender IP)
    udpReceiver = std::make_unique<OSCReceiverWithSenderIP>();
    // Route raw bytes through the ingest queue so we coalesce per-
    // (address, channel) under flood and bound the MM-thread queue.
    // Set BEFORE connect: the receiving thread reads the callback with no
    // lock, and a datagram that finds none takes the receiver's callAsync
    // path, which holds a raw pointer to it.
    {
        auto* gatePtr = &pairGate;
        const int udpPort = globalConfig.udpReceivePort;
        udpReceiver->setRawDataCallback([gatePtr, udpPort]
            (juce::MemoryBlock data, juce::String senderIP, int senderPort)
        {
            gatePtr->receive(std::move(data), std::move(senderIP),
                             udpPort, ConnectionMode::UDP, senderPort);
        });
    }
    udpReceiver->addListener(&udpListener);
    if (!udpReceiver->connect(globalConfig.udpReceivePort))
    {
        portUnavailable("OSC", globalConfig.udpReceivePort, "UDP");
        udpReceiver.reset();
        return false;
    }

    // Create and configure TCP receiver
    tcpReceiver = std::make_unique<OSCTCPReceiver>();
    {
        // Before connect, as for UDP above.
        auto* gatePtr = &pairGate;
        const int tcpPort = globalConfig.tcpReceivePort;
        tcpReceiver->setRawDataCallback([gatePtr, tcpPort]
            (juce::MemoryBlock data, juce::String senderIP, int /*senderPort*/)
        {
            gatePtr->receive(std::move(data), std::move(senderIP),
                             tcpPort, ConnectionMode::TCP);
        });
        tcpReceiver->addListener(&tcpListener);
    }
    // TCP failure is not fatal - UDP is the primary protocol
    const bool tcpOpen = tcpReceiver->connect(globalConfig.tcpReceivePort);
    if (!tcpOpen)
        portUnavailable("OSC", globalConfig.tcpReceivePort, "TCP");

    listening = true;
    logger.logText("Started listening on UDP port " + juce::String(globalConfig.udpReceivePort)
                   + (tcpOpen ? " and TCP port " + juce::String(globalConfig.tcpReceivePort) : juce::String()));
    WFSLogger::getInstance().logInfo ("OSC listening: UDP " + juce::String(globalConfig.udpReceivePort)
                                      + (tcpOpen ? ", TCP " + juce::String(globalConfig.tcpReceivePort) : juce::String()));

    // The targets are applied before listening starts, when these cannot open yet
    updateADMOSCListeners();

    return true;
}

void OSCManager::stopListening()
{
    const juce::ScopedLock sl(configLock);

    if (!listening)
        return;

    // Disconnect first: it joins the receiving threads. Clearing the raw
    // callback while they still ran sent a datagram arriving in between down
    // the receiver's callAsync path, which ran after the receiver was freed.
    if (udpReceiver)
    {
        udpReceiver->disconnect();
        udpReceiver->setRawDataCallback (nullptr);
        udpReceiver->removeListener(&udpListener);
        udpReceiver.reset();
    }

    if (tcpReceiver)
    {
        tcpReceiver->disconnect();
        tcpReceiver->setRawDataCallback (nullptr);
        tcpReceiver->removeListener(&tcpListener);
        tcpReceiver.reset();
    }

    // Close ADM-OSC secondary listeners
    admExtraListeners.clear();

    listening = false;
    logger.logText("Stopped listening on UDP and TCP");
    WFSLogger::getInstance().logInfo ("OSC stopped listening");
}

bool OSCManager::connectTarget(int targetIndex)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
    {
        DBG("OSCManager::connectTarget - invalid target index: " << targetIndex);
        return false;
    }

    const juce::ScopedLock sl(configLock);

    auto& conn = connections[static_cast<size_t>(targetIndex)];
    auto& config = targetConfigs[static_cast<size_t>(targetIndex)];

    if (!conn)
    {
        DBG("OSCManager::connectTarget - no connection object for target " << targetIndex);
        return false;
    }

    conn->configure (config);

    // Whatever status this pushes, the Network tab drops a Remote row's stall
    // hint on it, and every Network-tab edit reconnects every enabled target.
    // Re-arm the stall so the next unanswered ping brings the hint back, rather
    // than leaving it gone until a pong or a Tx off/on.
    if (config.protocol == Protocol::Remote)
        remoteStates[static_cast<size_t>(targetIndex)].stallNotified = false;

    // For TCP, connect() returns at once and timerCallback follows the status
    // For UDP, connect() is synchronous, unless the target is given by name
    if (conn->connect())
    {
        // For UDP, we're connected immediately (except Remote which uses handshake)
        if (config.mode == ConnectionMode::UDP)
        {
            // For Remote protocol, start in Connecting state - handshake will set Connected
            if (config.protocol == Protocol::Remote)
            {
                updateTargetStatus(targetIndex, ConnectionStatus::Connecting);
                logger.logText("Connecting to Remote target " + juce::String(targetIndex + 1) +
                               " (" + config.ipAddress + ":" + juce::String(config.port) + ")");
            }
            else if (conn->getStatus() == ConnectionStatus::Connected)
                udpTargetOpen(targetIndex);
            else
                updateTargetStatus(targetIndex, conn->getStatus());     // its name is being looked up
        }
        else
        {
            updateTargetStatus(targetIndex, conn->getStatus());   // connected already, or on its way
        }
        return true;
    }
    else
    {
        updateTargetStatus(targetIndex, ConnectionStatus::Error);
        DBG("OSCManager::connectTarget - target " << targetIndex << " connection FAILED");
        return false;
    }
}

void OSCManager::udpTargetOpen(int targetIndex)
{
    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
    updateTargetStatus(targetIndex, ConnectionStatus::Connected);
    logger.logText("Connected to target " + juce::String(targetIndex + 1) +
                   " (" + config.ipAddress + ":" + juce::String(config.port) + ")");

    // A Go.dot target learns who WFS-DIY is the moment it is reachable,
    // in the long form first: the Go.dot now reachable may be another one.
    if (config.protocol == Protocol::GoDot)
    {
        goDotDeclareSaysBundles = true;
        goDotDeclareProbed = false;
        declareToGoDot();
    }
}

void OSCManager::disconnectTarget(int targetIndex)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    const juce::ScopedLock sl(configLock);

    if (connections[static_cast<size_t>(targetIndex)])
    {
        connections[static_cast<size_t>(targetIndex)]->disconnect();
        updateTargetStatus(targetIndex, ConnectionStatus::Disconnected);
    }
}

void OSCManager::disconnectAll()
{
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        disconnectTarget(i);
    }
}

ConnectionStatus OSCManager::getTargetStatus(int targetIndex) const
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return ConnectionStatus::Disconnected;

    return targetStatuses[static_cast<size_t>(targetIndex)];
}

//==============================================================================
// Message Sending
//==============================================================================

void OSCManager::sendMessage(int targetIndex, const juce::OSCMessage& message)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
    {
        DBG("OSCManager::sendMessage - invalid target index: " << targetIndex);
        return;
    }

    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
    if (config.protocol == Protocol::Disabled)
        return;
    if (!config.txEnabled)
        return;
    if (heldBack(message))
        return;

    rateLimiter.queueMessage(targetIndex, message);
}

void OSCManager::sendMessageDirect (int targetIndex, const juce::OSCMessage& message)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
    {
        DBG ("OSCManager::sendMessageDirect - invalid target index: " << targetIndex);
        return;
    }

    if (heldBack (message))
        return;     // this machine holds: not sent, and not a failure to log

    if (connections[static_cast<size_t> (targetIndex)])
    {
        if (connections[static_cast<size_t> (targetIndex)]->send (message))
        {
            ++messagesSent;
            sendFailureSaid[static_cast<size_t> (targetIndex)] = 0;
            const auto& config = targetConfigs[static_cast<size_t> (targetIndex)];
            logger.logSentWithDetails (targetIndex, message, config.protocol,
                                       config.ipAddress, config.port, config.mode);
        }
        else
        {
            DBG ("OSCManager::sendMessageDirect - send() failed for target " << targetIndex
                 << " address: " << message.getAddressPattern().toString());
            const auto& config = targetConfigs[static_cast<size_t> (targetIndex)];
            logger.logText ("Send failed: target " + juce::String (targetIndex + 1)
                + " (" + config.ipAddress + ":" + juce::String (config.port)
                + ") " + message.getAddressPattern().toString());

            // IN THE SESSION LOG TOO, once for each reason the system gives.
            // The line above is in the network log, which nobody has open
            // when a target has been silent all evening. Found with a main on
            // a Mac whose every send to Go.dot failed "No route to host" while
            // the two computers were talking: macOS had not been told to let
            // the app on the local network.
            const int reason = connections[static_cast<size_t> (targetIndex)]->getLastSendError();

            if (reason != 0 && sendFailureSaid[static_cast<size_t> (targetIndex)] != reason)
            {
                sendFailureSaid[static_cast<size_t> (targetIndex)] = reason;
                juce::String text = "Network: target " + juce::String (targetIndex + 1) + " (" + config.ipAddress + ":"
                                    + juce::String (config.port) + ") cannot be sent to: " + juce::String (std::strerror (reason));
               #if JUCE_MAC
                if (reason == EHOSTUNREACH)
                    text += ". On macOS, a computer that is there and cannot be sent to is WFS-DIY not allowed on the local network:"
                            " System Settings > Privacy & Security > Local Network";
               #endif
                WFSLogger::getInstance().logWarning (text);
            }
        }
    }
    else
    {
        DBG ("OSCManager::sendMessageDirect - no connection for target " << targetIndex);
        const auto& config = targetConfigs[static_cast<size_t> (targetIndex)];
        logger.logText ("No connection: target " + juce::String (targetIndex + 1)
            + " (" + config.ipAddress + ":" + juce::String (config.port)
            + ") " + message.getAddressPattern().toString());
    }
}

void OSCManager::broadcastMessage(const juce::OSCMessage& message)
{
    if (heldBack(message))
        return;

    rateLimiter.queueBroadcast(message);
}

//==============================================================================
// A main and a backup processor: the gate and the hold
//==============================================================================

void OSCManager::setPairSeat (bool holds, bool follows, juce::uint32 replaySinceMs)
{
    const bool held = pairHolding.exchange (holds);

    for (auto& connection : connections)
        if (connection)
            connection->setHeld (holds);

    if (holds != held)
    {
        const juce::String text = holds ? "Pair: this computer holds, nothing goes to its targets but the tablets' handshake"
                                        : "Pair: this computer sends to its targets";
        logger.logText (text);
        WFSLogger::getInstance().logInfo (text);
    }

    if (follows && (! pairGate.isClosed() || pairGate.isDraining()))
    {
        // A controller on this computer is one sender, whichever of its
        // addresses it is seen under here and on the other machine
        juce::StringArray own;
        for (const auto& address : juce::IPAddress::getAllAddresses (false))
            own.add (address.toString());
        pairGate.setLocalAddresses (own);

        pairReplayTimer.stopTimer();
        pairGate.close();       // what still waited to go by stays held
        WFSLogger::getInstance().logInfo ("Pair: gate closed, what the controllers send here is held back");
    }
    else if (! follows && pairGate.isClosed() && ! pairGate.isDraining())
    {
        const int inTheRing = pairGate.getNumHeld();
        bool lostSome = false;
        // Closed until the stream's records still in their queue have been
        // acted on, even with nothing held back: they are older than whatever
        // arrives from now on
        const int waiting = pairGate.open (replaySinceMs - pairReplayAllowanceMs, &lostSome,
                                           pairStreamWaitingInQueue() > 0);
        const juce::String text = "Pair: gate open, " + juce::String (waiting) + " held message(s) acted on, "
                                + juce::String (juce::jmax (0, inTheRing - waiting)) + " older left out";
        logger.logText (text);
        WFSLogger::getInstance().logInfo (text);

        if (lostSome)
            WFSLogger::getInstance().logWarning ("Pair: some of what arrived since the other computer was last heard is lost:"
                                                 " more than the hold-back ring takes, or this computer was held up");

        // The first of it at once, the rest as the queue drains
        pairReplayPumped = 0;
        pairReplayBaseline = ingestDealtWith();
        pumpPairReplay();
        if (pairGate.isDraining())
            pairReplayTimer.startTimer (16);
    }

    if (held && ! holds)
        startTargetsAfterHold();
    else if (holds)
        pairTargetsStartMs = 0;
}

juce::uint64 OSCManager::ingestDealtWith() const
{
    // Dispatched, merged into a newer value, or dropped: no longer waiting
    return ingestQueue->getDispatchedTotal() + ingestQueue->getCoalescedTotal() + ingestQueue->getDroppedTotal();
}

int OSCManager::pairReplayWaitingInQueue() const
{
    const auto dealtWith = ingestDealtWith() - pairReplayBaseline;
    return pairReplayPumped > dealtWith ? static_cast<int> (pairReplayPumped - dealtWith) : 0;
}

int OSCManager::pairStreamWaitingInQueue() const
{
    const auto dealtWith = pairIngestQueue->getDispatchedTotal() + pairIngestQueue->getCoalescedTotal()
                         + pairIngestQueue->getDroppedTotal();
    const auto pushed = pairStreamPushed.load();

    // In the queue, or out of it and waiting behind a mirror frame
    return (pushed > dealtWith ? static_cast<int> (pushed - dealtWith) : 0)
         + static_cast<int> (pairItemsWaiting.size()) + (pairMirrorFramePending ? 1 : 0);
}

void OSCManager::dispatchPairItem (PairItem item)
{
    if (pairMirrorFramePending)
    {
        pairItemsWaiting.push_back (std::move (item));
        return;
    }

    if (item.senderIP != pairMirrorSender())
    {
        dispatchIngestedItem (item.data, item.senderIP, item.port, item.transport, true, item.senderPort);
        return;
    }

    // A turn of the message loop later: after what the records before it put off
    pairMirrorFramePending = true;
    juce::MessageManager::callAsync ([this, frame = std::move (item)]
    {
        runPairMirrorFrame (frame);
        resumePairItems();
    });
}

void OSCManager::runPairMirrorFrame (const PairItem& item)
{
    // What was queued before it lands first (applyParamBatch is under the network's mark)
    drainPendingParamUpdates();
    dispatchIngestedItem (item.data, item.senderIP, item.port, item.transport, true, item.senderPort);
}

void OSCManager::resumePairItems()
{
    pairMirrorFramePending = false;

    while (! pairItemsWaiting.empty())
    {
        auto item = std::move (pairItemsWaiting.front());
        pairItemsWaiting.pop_front();
        dispatchPairItem (std::move (item));

        if (pairMirrorFramePending)
            return;     // another mirror frame: the rest waits behind that one
    }
}

bool OSCManager::pushPairStreamItem (const juce::MemoryBlock& bytes, const juce::String& senderIP, int senderPort,
                                     int port, ConnectionMode transport)
{
    // A record is a message a controller sent, never one of the link's own
    // frames: those come by pushPairTreeItem and nothing else
    if (senderIP == pairMirrorSender()
        || (bytes.getSize() >= 6 && std::memcmp (bytes.getData(), "/pair/", 6) == 0))
        return false;

    // Under the gate's lock: the record is taken and queued, or the gate has
    // begun to open and it is not. Never half of each.
    return pairGate.stream (bytes.getData(), bytes.getSize(), senderIP, juce::Time::getMillisecondCounter(),
                            [&]
                            {
                                ++pairStreamPushed;
                                pairIngestQueue->push (bytes, senderIP, port, transport, senderPort);
                            });
}

void OSCManager::pushPairTreeItem (const juce::MemoryBlock& frame)
{
    // No rule of the queue knows this address: it waits its turn among the
    // stream's records, and nothing is merged into it
    ++pairStreamPushed;
    pairIngestQueue->push (frame, pairMirrorSender(), 0, ConnectionMode::TCP, 0);
}

void OSCManager::pumpPairReplay()
{
    // What the stream brought goes first: it is older than anything the gate
    // held back, and the two queues drain side by side
    const int room = pairStreamWaitingInQueue() > 0 ? 0 : pairReplayMostWaiting - pairReplayWaitingInQueue();
    if (room > 0)
        pairReplayPumped += static_cast<juce::uint64> (pairGate.pump (room));

    if (! pairGate.isDraining())
    {
        pairReplayTimer.stopTimer();

        // The tablets' dump counts from the last of the replay, not its first
        if (pairTargetsStartMs != 0)
            pairTargetsStartMs = juce::jmax (juce::uint32 (1), juce::Time::getMillisecondCounter());
    }
}

void OSCManager::startTargetsAfterHold()
{
    // Go.dot learns who answers now, in the long form first as on a connect
    if (hasGoDotTarget())
    {
        goDotDeclareSaysBundles = true;
        goDotDeclareProbed = false;
        declareToGoDot();
    }

    // The tablets get the whole state, a moment later (timerCallback): what
    // the gate has just let by is applied first, so the dump is not older
    // than the changes that follow it.
    pairTargetsStartMs = juce::Time::getMillisecondCounter();
    if (pairTargetsStartMs == 0)
        pairTargetsStartMs = 1;
}

bool OSCManager::refuseExportWhileHolding (const char* what)
{
    if (! pairHolding.load())
        return false;

    const juce::String text = juce::String (what) + " send skipped: this computer holds, the other one sends";
    logger.logText (text);
    WFSLogger::getInstance().logWarning (text);

    // After the caller's own "started" text, which follows this call
    if (onExportHeld)
        juce::MessageManager::callAsync ([said = onExportHeld] { said(); });
    return true;
}

void OSCManager::flushMessages()
{
    rateLimiter.flushAll();
}

//==============================================================================
// REMOTE Protocol
//==============================================================================

void OSCManager::setTabletSelection(int tablet, int channelId)
{
    for (int i = 0; i < MAX_TARGETS; ++i)
        if (i == tablet || tablet < 0)
        {
            remoteStates[static_cast<size_t>(i)].selectedChannel = channelId;
            remoteStates[static_cast<size_t>(i)].maybeOnInputOne = false;
        }
}

bool OSCManager::isWhereItCameFrom(int targetIndex) const
{
    const auto incoming = incomingProtocol.load();
    if (incoming == Protocol::Disabled || targetConfigs[static_cast<size_t>(targetIndex)].protocol != incoming)
        return false;

    // Of the tablets, the one that sent it; all of them when that is not known
    return incoming != Protocol::Remote || incomingTablet < 0 || incomingTablet == targetIndex;
}

//==============================================================================
// IP Filtering
//==============================================================================

void OSCManager::setIPFilteringEnabled(bool enabled)
{
    ipFilteringEnabled = enabled;
}

//==============================================================================
// OSC Query
//==============================================================================

bool OSCManager::startOSCQuery(int oscPort, int httpPort)
{
    if (!oscQueryServer)
    {
        oscQueryServer = std::make_unique<OSCQueryServer>(state);
        oscQueryServer->pairValues = [this]()
        {
            return pairValuesProvider ? pairValuesProvider() : std::vector<std::pair<juce::String, juce::var>>();
        };
        oscQueryServer->snapshotNames = [this]()
        {
            return snapshotNamesProvider ? snapshotNamesProvider() : juce::StringArray();
        };
    }

    oscQueryServer->onPortUnavailable = [this, httpPort] { portUnavailable("OSC Query", httpPort, "TCP"); };

    if (oscQueryServer->start(oscPort, httpPort))
    {
        logger.logText("OSC Query server started on HTTP port " + juce::String(httpPort));

        // Go.dot reads the description from this port: tell it the port now
        // exists, so its menus follow (a declare sent before had port 0).
        if (hasGoDotTarget())
            declareToGoDot();
        return true;
    }

    return false;
}

void OSCManager::stopOSCQuery()
{
    if (oscQueryServer)
    {
        oscQueryServer->stop();
        logger.logText("OSC Query server stopped");
    }
}

bool OSCManager::isOSCQueryRunning() const
{
    return oscQueryServer && oscQueryServer->isRunning();
}

void OSCManager::pairCommandArrived (const juce::OSCMessage& message, const juce::String& senderIP, int port, ConnectionMode transport)
{
    logger.logReceivedWithDetails (message, Protocol::OSC, senderIP, port, transport);

    // What the leader's stream brought is never a command for this machine
    if (dispatchingFromPair || ! onPairCommandAsked)
        return;

    // The release of a button that said 1 when it was pressed
    if (message.size() > 0 && ((message[0].isInt32() && message[0].getInt32() == 0)
                               || (message[0].isFloat32() && message[0].getFloat32() == 0.0f)))
        return;

    onPairCommandAsked (message.getAddressPattern().toString().substring (10).substring (0, 32), senderIP);
}

void OSCManager::pairValuesChanged()
{
    if (! pairValuesProvider)
        return;

    for (const auto& [name, value] : pairValuesProvider())
    {
        auto& had = pairValuesPushed[name];
        if (had.isVoid() || ! had.equalsWithSameType (value))
        {
            had = value;
            if (oscQueryServer != nullptr)
                oscQueryServer->pairValueChanged (name, value);
        }
    }
}

int OSCManager::getOSCQueryHttpPort() const
{
    return (oscQueryServer && oscQueryServer->isRunning())
             ? oscQueryServer->getHttpPort() : 0;
}

//==============================================================================
// Tracking OSC
//==============================================================================

bool OSCManager::startTrackingReceiver(int port, const juce::String& pathPattern)
{
    stopTrackingReceiver();

    trackingReceiver = std::make_unique<TrackingOSCReceiver>(state);
    trackingFilter.resize(state.getNumInputChannels());
    trackingReceiver->setPositionFilter(&trackingFilter);
    trackingReceiver->setLogger(&logger);
    trackingReceiver->setDirtyTracker(dirtyTracker);

    if (!trackingReceiver->start(port, pathPattern))
    {
        portUnavailable("Tracking (OSC)", port, "UDP");
        trackingReceiver.reset();
        return false;
    }

    logger.logText("Tracking OSC receiver started on port " + juce::String(port));
    return true;
}

void OSCManager::stopTrackingReceiver()
{
    if (trackingReceiver)
    {
        trackingReceiver->stop();
        trackingReceiver.reset();
        logger.logText("Tracking OSC receiver stopped");
    }
}

bool OSCManager::isTrackingReceiverRunning() const
{
    return trackingReceiver && trackingReceiver->isActive();
}

void OSCManager::updateTrackingTransformations(float offsetX, float offsetY, float offsetZ,
                                                float scaleX, float scaleY, float scaleZ,
                                                bool flipX, bool flipY, bool flipZ)
{
    if (trackingReceiver)
    {
        trackingReceiver->setTransformations(offsetX, offsetY, offsetZ,
                                              scaleX, scaleY, scaleZ,
                                              flipX, flipY, flipZ);
    }
}

bool OSCManager::updateTrackingPathPattern(const juce::String& pathPattern)
{
    if (trackingReceiver)
    {
        return trackingReceiver->setPathPattern(pathPattern);
    }
    return false;
}

//==============================================================================
// PSN Tracking
//==============================================================================

bool OSCManager::startPSNReceiver(int port,
                                   const juce::String& networkInterface,
                                   const juce::String& multicastAddress)
{
    stopPSNReceiver();

    psnReceiver = std::make_unique<TrackingPSNReceiver>(state);
    trackingFilter.resize(state.getNumInputChannels());
    psnReceiver->setPositionFilter(&trackingFilter);
    psnReceiver->setLogger(&logger);
    psnReceiver->setDirtyTracker(dirtyTracker);

    if (!psnReceiver->start(port, networkInterface, multicastAddress))
    {
        portUnavailable("Tracking (PSN)", port, "UDP");
        psnReceiver.reset();
        return false;
    }

    logger.logText("PSN tracking receiver started on port " + juce::String(port)
                   + " multicast " + multicastAddress
                   + (networkInterface.isNotEmpty() ? " interface " + networkInterface : ""));
    return true;
}

void OSCManager::stopPSNReceiver()
{
    if (psnReceiver)
    {
        psnReceiver->stop();
        psnReceiver.reset();
        logger.logText("PSN tracking receiver stopped");
    }
}

bool OSCManager::isPSNReceiverRunning() const
{
    return psnReceiver && psnReceiver->isActive();
}

void OSCManager::updatePSNTransformations(float offsetX, float offsetY, float offsetZ,
                                           float scaleX, float scaleY, float scaleZ,
                                           bool flipX, bool flipY, bool flipZ)
{
    if (psnReceiver)
    {
        psnReceiver->setTransformations(offsetX, offsetY, offsetZ,
                                         scaleX, scaleY, scaleZ,
                                         flipX, flipY, flipZ);
    }
}

//==============================================================================
// RTTrP Tracking
//==============================================================================

bool OSCManager::startRTTrPReceiver(int port)
{
    stopRTTrPReceiver();

    rttrpReceiver = std::make_unique<TrackingRTTrPReceiver>(state);
    trackingFilter.resize(state.getNumInputChannels());
    rttrpReceiver->setPositionFilter(&trackingFilter);
    rttrpReceiver->setLogger(&logger);
    rttrpReceiver->setDirtyTracker(dirtyTracker);

    if (!rttrpReceiver->start(port))
    {
        portUnavailable("Tracking (RTTrP)", port, "UDP");
        rttrpReceiver.reset();
        return false;
    }

    logger.logText("RTTrP tracking receiver started on port " + juce::String(port));
    return true;
}

void OSCManager::stopRTTrPReceiver()
{
    if (rttrpReceiver)
    {
        rttrpReceiver->stop();
        rttrpReceiver.reset();
        logger.logText("RTTrP tracking receiver stopped");
    }
}

bool OSCManager::isRTTrPReceiverRunning() const
{
    return rttrpReceiver && rttrpReceiver->isActive();
}

void OSCManager::updateRTTrPTransformations(float offsetX, float offsetY, float offsetZ,
                                             float scaleX, float scaleY, float scaleZ,
                                             bool flipX, bool flipY, bool flipZ)
{
    if (rttrpReceiver)
    {
        rttrpReceiver->setTransformations(offsetX, offsetY, offsetZ,
                                           scaleX, scaleY, scaleZ,
                                           flipX, flipY, flipZ);
    }
}

//==============================================================================
// MQTT Tracking
//==============================================================================

bool OSCManager::startMQTTReceiver(const juce::String& host, int port, const juce::String& topic)
{
    stopMQTTReceiver();

    mqttReceiver = std::make_unique<TrackingMQTTReceiver>(state);
    trackingFilter.resize(state.getNumInputChannels());
    mqttReceiver->setPositionFilter(&trackingFilter);
    mqttReceiver->setLogger(&logger);
    mqttReceiver->setDirtyTracker(dirtyTracker);

    loadMQTTMapping();

    if (!mqttReceiver->start(host, port, topic))
    {
        logger.logText("MQTT tracking receiver failed to start for " + host + ":" + juce::String(port));
        mqttReceiver.reset();
        return false;
    }

    logger.logText("MQTT tracking receiver started: " + host + ":" + juce::String(port) + " topic=" + topic);
    return true;
}

void OSCManager::loadMQTTMapping()
{
    if (!mqttReceiver)
        return;

    const auto tracking = state.getTrackingState();
    const auto stored = [&tracking](const juce::Identifier& id, const char* fallback)
    {
        const auto text = tracking.getProperty(id).toString();
        return text.isNotEmpty() ? text : juce::String(fallback);
    };

    mqttReceiver->setTagIds(state.getMqttTagsByNumber());
    mqttReceiver->setJsonFieldNames(stored(WFSParameterIDs::trackingMqttJsonX, "x"),
                                    stored(WFSParameterIDs::trackingMqttJsonY, "y"),
                                    stored(WFSParameterIDs::trackingMqttJsonZ, "z"),
                                    stored(WFSParameterIDs::trackingMqttJsonQ, "quality"));
}

void OSCManager::stopMQTTReceiver()
{
    if (mqttReceiver)
    {
        mqttReceiver->stop();
        mqttReceiver.reset();
        logger.logText("MQTT tracking receiver stopped");
    }
}

bool OSCManager::isMQTTReceiverRunning() const
{
    return mqttReceiver && mqttReceiver->isActive();
}

void OSCManager::updateMQTTTransformations(float offsetX, float offsetY, float offsetZ,
                                            float scaleX, float scaleY, float scaleZ,
                                            bool flipX, bool flipY, bool flipZ)
{
    if (mqttReceiver)
    {
        mqttReceiver->setTransformations(offsetX, offsetY, offsetZ,
                                          scaleX, scaleY, scaleZ,
                                          flipX, flipY, flipZ);
    }
}

//==============================================================================
// Logging
//==============================================================================

void OSCManager::setLoggingEnabled(bool enabled)
{
    logger.setEnabled(enabled);
}

//==============================================================================
// Statistics
//==============================================================================

OSCManager::Statistics OSCManager::getStatistics() const
{
    Statistics stats;
    stats.messagesSent = messagesSent.load();
    stats.messagesReceived = messagesReceived.load();
    stats.messagesCoalesced = static_cast<int>(rateLimiter.getTotalCoalesced());
    stats.parseErrors = parseErrors.load();
    return stats;
}

void OSCManager::resetStatistics()
{
    messagesSent = 0;
    messagesReceived = 0;
    parseErrors = 0;
    rateLimiter.resetStats();
}

//==============================================================================
// ValueTree::Listener
//==============================================================================

void OSCManager::valueTreePropertyChanged(juce::ValueTree& tree, const juce::Identifier& property)
{
    // A relabel or an assistant changed the table, and the receiver has a copy.
    // Not from in here: in the middle of a load the channels are not in place yet.
    if (property == WFSParameterIDs::trackingMqttTagIds)
    {
        mqttTagsChanged = true;
        triggerAsyncUpdate();
    }

    // Invalidate ADM-OSC mapping cache if any mapping parameter changes
    if (tree.getType() == WFSParameterIDs::ADMCartAxis ||
        tree.getType() == WFSParameterIDs::ADMCartMapping ||
        tree.getType() == WFSParameterIDs::ADMPolarMapping)
    {
        admMappingCacheDirty = true;
    }

    // Tablet map: a drawn shape changed (nothing else listens to these), or
    // one of the output properties the tablet draws a speaker from. The
    // output change carries on below for the plain OSC targets.
    if (tree.getType() == WFSParameterIDs::MapShape || tree.getType() == WFSParameterIDs::MapShapes)
    {
        remoteMapShapesDirty = true;
        return;
    }
    if (property == WFSParameterIDs::outputPositionX ||
        property == WFSParameterIDs::outputPositionY ||
        property == WFSParameterIDs::outputOrientation ||
        property == WFSParameterIDs::outputArray ||
        property == WFSParameterIDs::outputMapVisible ||
        property == WFSParameterIDs::outputArrayMapVisible ||
        property == WFSParameterIDs::outputEnabled)
    {
        remoteMapSpeakersDirty = true;
    }

    // Check if this is a stage/config parameter that needs broadcasting to Remote
    if (property == WFSParameterIDs::stageWidth ||
        property == WFSParameterIDs::stageDepth ||
        property == WFSParameterIDs::stageHeight ||
        property == WFSParameterIDs::stageDiameter ||
        property == WFSParameterIDs::stageShape ||
        property == WFSParameterIDs::domeElevation ||
        property == WFSParameterIDs::originWidth ||
        property == WFSParameterIDs::originDepth ||
        property == WFSParameterIDs::originHeight)
    {
        sendStageConfigToRemote();
        return;  // Don't process as channel parameter
    }

    // Handle global tracking settings change - broadcast computed tracking state to all inputs
    if (property == WFSParameterIDs::trackingEnabled ||
        property == WFSParameterIDs::trackingProtocol)
    {
        sendAllTrackingStatesToRemote();
        return;  // Don't process as channel parameter
    }

    // Handle input channel count change separately - send /inputs to all connected Remote targets
    if (property == WFSParameterIDs::inputChannels)
    {
        int inputs = static_cast<int>(tree.getProperty(property));
        juce::OSCMessage inputsMsg = OSCMessageBuilder::buildConfigIntMessage("/inputs", inputs);
        for (int i = 0; i < MAX_TARGETS; ++i)
        {
            if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
                remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
            {
                sendMessage(i, inputsMsg);
                // Push per-input names/positions/offsets/clusters so newly-added
                // inputs match JUCE's stage-grid defaults instead of the remote's
                // (0,0,0) fallback.
                sendAllInputPositionsToRemote(i);
            }
        }
        return;  // Don't process as channel parameter
    }

    // Handle clusterReferenceMode change - broadcast to all connected Remote targets
    if (property == WFSParameterIDs::clusterReferenceMode)
    {
        // Get cluster index from the parent Cluster tree node's id property
        int clusterId = static_cast<int>(tree.getProperty(WFSParameterIDs::id));
        int refMode = static_cast<int>(tree.getProperty(property));

        juce::OSCMessage msg("/cluster/referenceMode");
        msg.addInt32(clusterId);
        msg.addInt32(refMode);

        for (int i = 0; i < MAX_TARGETS; ++i)
        {
            if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
                remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
            {
                sendMessage(i, msg);
            }
        }
        return;  // Don't process as channel parameter
    }

    // Handle clusterInputOrder change - broadcast to all connected Remote targets
    if (property == WFSParameterIDs::clusterInputOrder)
    {
        int clusterId = static_cast<int>(tree.getProperty(WFSParameterIDs::id));
        juce::String order = clusterOrderAsChannelNumbers (
            state, tree.getProperty(property).toString());

        juce::OSCMessage msg("/cluster/inputOrder");
        msg.addInt32(clusterId);
        msg.addString(order);

        for (int i = 0; i < MAX_TARGETS; ++i)
        {
            if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
                remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
            {
                sendMessage(i, msg);
            }
        }
        return;  // Don't process as channel parameter
    }

    // Handle clusterLFOactive change - broadcast to all connected Remote targets
    if (property == WFSParameterIDs::clusterLFOactive &&
        tree.getType() == WFSParameterIDs::ClusterLFO)
    {
        // ClusterLFO is child of Cluster node; get cluster ID from parent
        auto clusterNode = tree.getParent();
        if (clusterNode.isValid())
        {
            int clusterId = static_cast<int> (clusterNode.getProperty (WFSParameterIDs::id));
            int active = static_cast<int> (tree.getProperty (property));

            juce::OSCMessage msg ("/remote/cluster/lfoActive");
            msg.addInt32 (clusterId);
            msg.addInt32 (active);

            for (int i = 0; i < MAX_TARGETS; ++i)
            {
                if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
                    remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
                {
                    sendMessage (i, msg);
                }
            }
        }
        return;
    }

    // Handle cluster LFO preset changes - broadcast name/populated to all connected Remote targets
    if (tree.getType() == WFSParameterIDs::ClusterLFOPreset)
    {
        auto presetsNode = tree.getParent();
        if (presetsNode.isValid())
        {
            int presetIndex = presetsNode.indexOf (tree);
            int presetNumber = presetIndex + 1;

            if (property == WFSParameterIDs::clusterLFOPresetName)
            {
                juce::OSCMessage msg ("/remote/cluster/presetName");
                msg.addInt32 (presetNumber);
                msg.addString (tree.getProperty (property).toString());

                for (int i = 0; i < MAX_TARGETS; ++i)
                {
                    if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
                        remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
                    {
                        sendMessage (i, msg);
                    }
                }
            }

            // Recompute populated state when any shape property changes
            if (property == WFSParameterIDs::clusterLFOshapeX ||
                property == WFSParameterIDs::clusterLFOshapeY ||
                property == WFSParameterIDs::clusterLFOshapeZ ||
                property == WFSParameterIDs::clusterLFOshapeRot ||
                property == WFSParameterIDs::clusterLFOshapeScale)
            {
                const juce::Identifier shapeIds[] = {
                    WFSParameterIDs::clusterLFOshapeX, WFSParameterIDs::clusterLFOshapeY,
                    WFSParameterIDs::clusterLFOshapeZ, WFSParameterIDs::clusterLFOshapeRot,
                    WFSParameterIDs::clusterLFOshapeScale
                };
                bool populated = false;
                int axesBitmask = 0;
                for (int axis = 0; axis < 5; ++axis)
                {
                    if (static_cast<int> (tree.getProperty (shapeIds[axis], 0)) != 0)
                    {
                        populated = true;
                        axesBitmask |= (1 << axis);
                    }
                }

                juce::OSCMessage msg ("/remote/cluster/presetPopulated");
                msg.addInt32 (presetNumber);
                msg.addInt32 (populated ? 1 : 0);

                juce::OSCMessage axesMsg ("/remote/cluster/presetAxes");
                axesMsg.addInt32 (presetNumber);
                axesMsg.addInt32 (axesBitmask);

                for (int i = 0; i < MAX_TARGETS; ++i)
                {
                    if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
                        remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
                    {
                        sendMessage (i, msg);
                        sendMessage (i, axesMsg);
                    }
                }
            }
        }
        return;
    }

    // Handle reverb algorithm parameter changes (global, no channel ID)
    if (tree.getType() == WFSParameterIDs::ReverbAlgorithm)
    {
        auto msg = OSCMessageBuilder::buildConfigMessage(property,
                       static_cast<float>(static_cast<double>(tree.getProperty(property))));
        if (msg.has_value())
        {
            for (int i = 0; i < MAX_TARGETS; ++i)
            {
                const auto& config = targetConfigs[static_cast<size_t>(i)];
                if (config.protocol == Protocol::OSC && config.txEnabled)
                {
                    if (incomingProtocol == Protocol::Disabled || config.protocol != incomingProtocol)
                        sendMessage(i, *msg);
                }
            }
        }
        return;
    }

    // Handle reverb pre-compressor / post-EQ / post-expander parameter changes (global, no channel ID)
    if (tree.getType() == WFSParameterIDs::ReverbPreComp ||
        tree.getType() == WFSParameterIDs::ReverbPostEQ ||
        tree.getType() == WFSParameterIDs::PostEQBand ||
        tree.getType() == WFSParameterIDs::ReverbPostExp)
    {
        const auto value = static_cast<float>(static_cast<double>(tree.getProperty(property)));
        auto msg = OSCMessageBuilder::buildConfigMessage(property, value);
        if (msg.has_value() && tree.getType() == WFSParameterIDs::PostEQBand)
        {
            msg->clear();
            msg->addInt32(static_cast<int>(tree.getProperty(WFSParameterIDs::id)));
            msg->addFloat32(value);
        }
        if (msg.has_value())
        {
            for (int i = 0; i < MAX_TARGETS; ++i)
            {
                const auto& config = targetConfigs[static_cast<size_t>(i)];
                if (config.protocol == Protocol::OSC && config.txEnabled)
                {
                    if (incomingProtocol == Protocol::Disabled || config.protocol != incomingProtocol)
                        sendMessage(i, *msg);
                }
            }
        }
        return;
    }

    // Determine if this is an input, output, or reverb parameter change
    juce::String typeName = tree.getType().toString();
    juce::var value = tree.getProperty(property);

    // Find channel index by traversing up to Input, Output, or Reverb parent
    int channelId = -1;
    bool isInput = false;
    bool isOutput = false;
    bool isReverb = false;

    // The property that changed may sit on a <Band id="n"> grandchild rather
    // than on the channel's own section. Capture that before climbing, because
    // the climb throws the node away and the band is the one thing the
    // two-argument wire form could never express.
    int bandId = -1;
    if (tree.getType() == WFSParameterIDs::Band)
        bandId = tree.getProperty (WFSParameterIDs::id, -1);

    juce::ValueTree parent = tree;
    while (parent.isValid())
    {
        if (parent.getType() == WFSParameterIDs::Input)
        {
            channelId = parent.getProperty(WFSParameterIDs::id);
            isInput = true;
            break;
        }
        else if (parent.getType() == WFSParameterIDs::Output)
        {
            channelId = parent.getProperty(WFSParameterIDs::id);
            isOutput = true;
            break;
        }
        else if (parent.getType() == WFSParameterIDs::Reverb)
        {
            channelId = parent.getProperty(WFSParameterIDs::id);
            isReverb = true;
            break;
        }
        parent = parent.getParent();
    }

    if (channelId < 0)
        return;

    // Send to appropriate targets based on protocol
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];

        if (config.protocol == Protocol::Disabled || !config.txEnabled)
            continue;

        // Loop prevention: skip targets with same protocol as incoming message
        // This prevents echo loops while still allowing cross-protocol forwarding.
        // An edit made on one tablet still goes to the others.
        if (isWhereItCameFrom (i))
        {
            // The tablet that made an edit is not told of it, but it has to be
            // told where an input really went: into its cluster's place, with
            // the other members, or no further than the stage
            if (config.protocol == Protocol::Remote && isInput
                && (property == WFSParameterIDs::inputPositionX || property == WFSParameterIDs::inputPositionY || property == WFSParameterIDs::inputPositionZ))
            {
                auto& remote = remoteStates[static_cast<size_t>(i)];
                remote.placesToTell.insert (channelId);
                remote.placesChangedMs = sinceStartMs();
            }
            continue;
        }

        if (config.protocol == Protocol::OSC)
        {
            // Standard OSC protocol
            std::optional<juce::OSCMessage> msg;

            // Numeric INCLUDING a numeric string. Snapshot recall writes the
            // snapshot's string-typed vars straight into the tree, so a strict
            // type test made every recalled parameter fail this check and the
            // plain-OSC branch emitted nothing at all for a recalled cue. (The
            // Remote branch below already had a string fallback, which is why
            // only OSC targets showed it.)
            bool isNumeric = WFSVar::isNumeric (value);

            if (isInput && isNumeric)
            {
                msg = OSCMessageBuilder::buildInputMessage(property, channelId,
                                                           static_cast<float>(static_cast<double>(OSCMessageBuilder::valueOnTheWire(property, value))));
            }
            else if (isOutput && isNumeric)
            {
                // An EQ band names itself, as the reverb pre-EQ does below: the
                // app's own parser refuses an EQ write without a band.
                if (bandId > 0)
                    msg = OSCMessageBuilder::buildOutputBandMessage(property, channelId, bandId,
                                                                    static_cast<float>(static_cast<double>(value)));
                else
                    msg = OSCMessageBuilder::buildOutputMessage(property, channelId,
                                                                static_cast<float>(static_cast<double>(value)));
            }
            else if (isReverb && isNumeric)
            {
                // A pre-EQ property on a <Band> goes out in the three-argument
                // form. The two-argument one collapsed all four bands onto one
                // message with no way to tell them apart, and since the inbound
                // parser was fixed the app would no longer accept what it sent.
                if (bandId > 0)
                    msg = OSCMessageBuilder::buildReverbBandMessage(property, channelId, bandId,
                                                                    static_cast<float>(static_cast<double>(value)));
                else
                    msg = OSCMessageBuilder::buildReverbMessage(property, channelId,
                                                                 static_cast<float>(static_cast<double>(value)));
            }

            if (msg.has_value())
                sendMessage(i, *msg);
        }
        else if (config.protocol == Protocol::Remote)
        {
            // REMOTE protocol - send position changes and the map state below for any input,
            // other params only for the channel this tablet has selected
            if (isInput)
            {
                // Position X/Y parameters are buffered and sent as combined XY messages for smooth movement
                bool isPositionXY = (property == WFSParameterIDs::inputPositionX ||
                                     property == WFSParameterIDs::inputPositionY);
                bool isPositionZ = (property == WFSParameterIDs::inputPositionZ);
                bool isCluster = (property == WFSParameterIDs::inputCluster);
                // On its map as well, for every input: the label, and the angle a twist
                // of the second finger starts from
                bool isLabelOrAngle = (property == WFSParameterIDs::inputName ||
                                       property == WFSParameterIDs::inputRotation);
                // Per-channel state the tablet draws for EVERY channel on its map (the
                // stereo spread bar, the marker colour), not only for the one it has
                // selected: gated on the selection, a desktop edit of any other channel
                // left that channel's bar or marker stale until the next full dump
                bool isMapChannelState = (property == WFSParameterIDs::inputStereoWidth ||
                                          property == WFSParameterIDs::inputStereoAxisOffset ||
                                          property == WFSParameterIDs::inputStereoAxisLock ||
                                          property == WFSParameterIDs::inputColour);

                if (isPositionXY)
                {
                    // Buffered and sent as one XY message, below the target loop.
                    // Only this target is done with: a plain OSC target further
                    // down the table still has to get its own message.
                    continue;
                }
                else if (isMapChannelState)
                {
                    // Type tag from the PARAMETER, not the var, as appendInputMessages
                    // does: after a load or a snapshot recall the var is a string, which
                    // went out as ",is" and the tablet stored as 0 - a 0 m width, a
                    // black marker
                    if (WFSVar::isNumeric (value))
                    {
                        const auto bounds = WFSNetwork::getBounds (property);
                        auto msg = (bounds && bounds->isInt)
                            ? OSCMessageBuilder::buildRemoteOutputIntMessage (property, channelId, varToInt (value))
                            : OSCMessageBuilder::buildRemoteOutputMessage (property, channelId, varToFloat (value));

                        if (msg.has_value())
                            sendMessage(i, *msg);
                    }
                }
                else if (isPositionZ || isCluster || isLabelOrAngle || channelId == remoteStates[static_cast<size_t>(i)].selectedChannel
                         || (channelId == 1 && remoteStates[static_cast<size_t>(i)].maybeOnInputOne))
                {
                    // Z position or selected channel params: send immediately. Typed by
                    // the var, except that a number held as text (after a load, a
                    // snapshot recall or an undo) is typed by the parameter: as ",is"
                    // the tablet stored it as 0, and after an undo no dump follows to
                    // put it right
                    if (auto msg = OSCMessageBuilder::buildRemoteEchoMessage (property, channelId, value))
                        sendMessage(i, *msg);
                }
            }
        }
    }

    // Send combined XY position to Remote targets whenever X or Y changes
    // This ensures atomic position updates for smooth movement on Android
    if (isInput && (property == WFSParameterIDs::inputPositionX ||
                    property == WFSParameterIDs::inputPositionY))
    {
        // Check if any Remote target is connected, other than the one this came from
        bool hasConnectedRemote = false;
        for (int i = 0; i < MAX_TARGETS; ++i)
        {
            if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
                targetConfigs[static_cast<size_t>(i)].txEnabled &&
                remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected &&
                ! isWhereItCameFrom (i))
            {
                hasConnectedRemote = true;
                break;
            }
        }

        if (hasConnectedRemote)
        {
            // channelId is the node's permanent number — resolve to the slot
            int channelIndex = state.getSlotForChannelNumber(channelId);
            if (channelIndex < 0)
                return;

            // Read BOTH current position values from state
            juce::var posXVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionX);
            juce::var posYVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionY);

            float posX = varToFloat(posXVar);
            float posY = varToFloat(posYVar);

            // If this input belongs to a cluster, coalesce per-member echoes into a
            // single OSC bundle per cluster flushed at ~60 Hz. This keeps cluster
            // members visually in lockstep on the tablet (no per-channel jitter from
            // independent rate-limited streams). Non-cluster inputs send immediately.
            juce::var clusterVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCluster);
            int memberCluster = varToInt(clusterVar);

            // The bundle goes to every tablet: one that is moving the input itself is
            // left out, and the others are told at once.
            if (memberCluster >= 1 && memberCluster <= 10 && incomingProtocol != Protocol::Remote)
            {
                {
                    const juce::ScopedLock lock(clusterPendingMutex);
                    clusterPendingMemberUpdates[static_cast<size_t>(memberCluster)][channelId] = { posX, posY };
                }
                if (! clusterMemberFlushTimer.isTimerRunning())
                    clusterMemberFlushTimer.startTimerHz(60);
            }
            else
            {
                // Send combined XY immediately - no buffering needed since we read both values
                sendInputPositionXYToRemote(channelId, posX, posY);
            }
        }
    }

    // ADM-OSC transmit: when an input position changes, send to ADM-OSC targets
    if (isInput && (property == WFSParameterIDs::inputPositionX ||
                    property == WFSParameterIDs::inputPositionY ||
                    property == WFSParameterIDs::inputPositionZ))
    {
        int channelIndex = state.getSlotForChannelNumber(channelId);
        sendADMOSCPosition (channelIndex);

        // MapTab deliberately doesn't auto-repaint on ValueTree property
        // changes to avoid CPU load with many channels. When the change came
        // from an external protocol (OSC, ADM-OSC, Remote, etc.) tickle the
        // already-wired map-repaint callback so the map reflects inbound
        // position moves without needing a tab-switch refresh.
        if (incomingProtocol != Protocol::Disabled && onRemotePositionReceived)
            onRemotePositionReceived();
    }

    // ADM-OSC transmit: gain and name
    if (isInput && property == WFSParameterIDs::inputAttenuation)
        sendADMOSCGain (state.getSlotForChannelNumber(channelId));

    if (isInput && property == WFSParameterIDs::inputName)
        sendADMOSCName (state.getSlotForChannelNumber(channelId));

    // If inputTrackingActive changed, also send the computed fully tracked state
    if (isInput && property == WFSParameterIDs::inputTrackingActive)
    {
        sendInputFullyTrackedState(channelId);
    }
}

//==============================================================================
// Nested Listener Implementations
//==============================================================================

void OSCManager::UDPListener::oscMessageReceived(const juce::OSCMessage& message,
                                                  const juce::String& senderIP)
{
    owner.handleIncomingMessage(message, senderIP,
                                 owner.globalConfig.udpReceivePort,
                                 ConnectionMode::UDP);
}

void OSCManager::UDPListener::oscBundleReceived(const juce::OSCBundle& bundle,
                                                 const juce::String& senderIP)
{
    owner.handleIncomingBundle(bundle, senderIP,
                                owner.globalConfig.udpReceivePort,
                                ConnectionMode::UDP);
}

void OSCManager::TCPListener::oscMessageReceived(const juce::OSCMessage& message,
                                                  const juce::String& senderIP)
{
    owner.handleIncomingMessage(message, senderIP,
                                 owner.globalConfig.tcpReceivePort,
                                 ConnectionMode::TCP);
}

void OSCManager::TCPListener::oscBundleReceived(const juce::OSCBundle& bundle,
                                                 const juce::String& senderIP)
{
    owner.handleIncomingBundle(bundle, senderIP,
                                owner.globalConfig.tcpReceivePort,
                                ConnectionMode::TCP);
}

juce::String OSCManager::originOf(const juce::String& senderIP) const
{
    return OSCQueryServer::originOf(senderIP, dispatchingSenderPort);
}

bool OSCManager::isAllowedIP(const juce::String& senderIP) const
{
    const juce::ScopedLock sl(configLock);
    if (globalConfig.allowedIPs.contains(senderIP))
        return true;

    // A target given by name is in that list by its name
    for (int i = 0; i < MAX_TARGETS; ++i)
        if (const auto& name = targetConfigs[static_cast<size_t>(i)].ipAddress;
            connections[static_cast<size_t>(i)] != nullptr && globalConfig.allowedIPs.contains(name)
            && connections[static_cast<size_t>(i)]->isAddressOf(name, senderIP))
            return true;
    return false;
}

//==============================================================================
// Timer
//==============================================================================

void OSCManager::timerCallback()
{
    expireGoDotCaptures();

    // A machine that holds says nothing here but the tablets' handshake below
    const bool holding = pairHolding.load();

    // Go.dot started after WFS-DIY did not hear the declare sent on connect:
    // say it again, every ten seconds, until it answers.
    if (! holding && ! goDotDeclareAnswered && sinceStartMs() - goDotLastDeclareMs > 10000 && hasGoDotTarget())
        declareToGoDot();

    auto now = sinceStartMs();

    // W4: where the other processor of the pair is, every ten seconds (a Go.dot
    // started after this one, or one that lost it, has it again by then)
    if (! holding && goDotPairRole.isNotEmpty() && goDotPairHost.isNotEmpty() && hasGoDotTarget()
        && now - goDotPairSentRepeatMs > 10000)
    {
        goDotPairSentRepeatMs = now;
        sendGoDotPair();
    }

    // Once per change of the channel list, which arrives a channel at a time
    if (! holding && goDotChannelsChangedMs > 0 && now - goDotChannelsChangedMs > 300)
    {
        goDotChannelsChangedMs = 0;
        if (hasGoDotTarget())
            declareToGoDot();
    }

    // The hold has just ended: every tablet that answers gets the whole state,
    // once what the gate let by has been applied (or three seconds on, under a
    // flood that never lets the queue empty)
    if (const auto waitedMs = juce::Time::getMillisecondCounter() - pairTargetsStartMs;
        ! holding && pairTargetsStartMs != 0 && ! pairGate.isDraining()
        && waitedMs >= 200
        && ((pairReplayWaitingInQueue() == 0 && pairStreamWaitingInQueue() == 0) || waitedMs >= 3000))
    {
        pairTargetsStartMs = 0;
        for (int i = 0; i < MAX_TARGETS; ++i)
            if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote
                && remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
                dumpToRemote (i);
    }

    // Poll connection statuses and handle Remote handshake/heartbeat
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        auto& remoteState = remoteStates[static_cast<size_t>(i)];

        // For non-Remote protocols, poll OSCConnection status
        if (config.protocol != Protocol::Remote)
        {
            if (connections[static_cast<size_t>(i)])
            {
                auto newStatus = connections[static_cast<size_t>(i)]->getStatus();
                if (newStatus != targetStatuses[static_cast<size_t>(i)])
                {
                    if (config.mode == ConnectionMode::TCP)
                        logTCPStatus(i, newStatus);
                    else if (newStatus == ConnectionStatus::Error)
                        WFSLogger::getInstance().logWarning ("OSC target " + juce::String (i + 1) + ": no address found for \""
                                                             + config.ipAddress + "\", still trying");
                    if (config.mode == ConnectionMode::UDP && newStatus == ConnectionStatus::Connected)
                        udpTargetOpen(i);
                    else
                        updateTargetStatus(i, newStatus);
                }
                else if (auto& drops = tcpDrops[static_cast<size_t>(i)];
                         newStatus == ConnectionStatus::Connected && drops.shortOnes > 0 && drops.connectedMs != 0
                         && juce::Time::getMillisecondCounter() - drops.connectedMs > OSCConnection::lastingMs)
                {
                    drops.shortOnes = 0;
                    logTCPStatus(i, newStatus);     // it lasts after all
                }
            }
        }
        // For Remote protocol, use handshake state machine for connection status
        else if (config.protocol == Protocol::Remote && config.txEnabled)
        {
            switch (remoteState.phase)
            {
                case RemoteConnectionState::Phase::Disconnected:
                    // Start connection attempt. The refused-ping count restarts
                    // with it, so the stall judges this attempt's pings alone;
                    // stallNotified is re-armed so a retry after Tx off/on can
                    // warn again (the UI clears its flag on the status change).
                    remoteState.consecutiveRefusedPings = 0;
                    remoteState.stallNotified = false;
                    sendRemotePing(i);
                    remoteState.phase = RemoteConnectionState::Phase::Connecting;
                    remoteState.lastPingSentTime = now;
                    remoteState.pingAttemptsWhileConnecting = 1;
                    // Update UI to show connecting
                    if (targetStatuses[static_cast<size_t>(i)] != ConnectionStatus::Connecting)
                        updateTargetStatus(i, ConnectionStatus::Connecting);
                    break;

                case RemoteConnectionState::Phase::Connecting:
                    // Retry ping every HEARTBEAT_INTERVAL_MS while connecting
                    if (now - remoteState.lastPingSentTime >= HEARTBEAT_INTERVAL_MS)
                    {
                        sendRemotePing(i);
                        remoteState.lastPingSentTime = now;

                        // One given by name may have come back with another address;
                        // and a name nobody knows is said here, not by the polling
                        // above, which leaves the tablets out
                        if (auto* connection = connections[static_cast<size_t>(i)].get())
                        {
                            if (remoteState.pingAttemptsWhileConnecting % 5 == 4)
                                connection->lookUpAgain();
                            const bool unknown = connection->getStatus() == ConnectionStatus::Error;
                            if (unknown && ! remoteState.noAddressSaid)
                                WFSLogger::getInstance().logWarning ("Tablet " + juce::String (i + 1) + ": no address found for \""
                                                                     + config.ipAddress + "\", still trying");
                            remoteState.noAddressSaid = unknown;
                        }

                        // After ~10s of unanswered pings, hint at the likely causes: no
                        // tablet at that address, WFS Control not running, or a pre-v2
                        // app that silently ignores versioned pings. None of them can
                        // be told apart from here, so the UI must word this as a
                        // possibility, not a diagnosis.
                        if (++remoteState.pingAttemptsWhileConnecting >= STALL_PING_ATTEMPTS)
                        {
                            // What can be told apart is pings the OS refused to send:
                            // then the fault is on this machine (on macOS, typically a
                            // denied Local Network permission). The rate limiter sends
                            // on its next tick, so the ping just queued is not counted
                            // yet, hence the -1.
                            const bool sendsFailing =
                                remoteState.consecutiveRefusedPings >= STALL_PING_ATTEMPTS - 1;

                            // Once per attempt, then only to take a sendsFailing verdict
                            // back: a ping that got out disproves it (Local Network
                            // re-allowed while the tablet is still unreachable). Never
                            // the other way round: refusals that begin mid-attempt are
                            // more likely macOS refusing a host that stopped answering
                            // ARP (EHOSTDOWN, for a while) than a permission revoked.
                            if (! remoteState.stallNotified
                                || (remoteState.stallSendsFailing && ! sendsFailing))
                            {
                                remoteState.stallNotified = true;
                                remoteState.stallSendsFailing = sendsFailing;

                                if (onRemoteHandshakeStalled)
                                    onRemoteHandshakeStalled(i, sendsFailing);
                            }
                        }
                    }
                    // Ensure UI shows connecting
                    if (targetStatuses[static_cast<size_t>(i)] != ConnectionStatus::Connecting)
                        updateTargetStatus(i, ConnectionStatus::Connecting);
                    break;

                case RemoteConnectionState::Phase::Connected:
                    // Check for timeout (no pong received in CONNECTION_TIMEOUT_MS)
                    if (now - remoteState.lastPongReceivedTime >= CONNECTION_TIMEOUT_MS)
                    {
                        // Timeout - disconnect and try to reconnect. A new attempt,
                        // so its refused-ping count starts afresh too.
                        onRemoteDisconnected(i);
                        remoteState.consecutiveRefusedPings = 0;
                        sendRemotePing(i);
                        remoteState.phase = RemoteConnectionState::Phase::Connecting;
                        remoteState.lastPingSentTime = now;
                    }
                    // Send heartbeat every HEARTBEAT_INTERVAL_MS
                    else if (now - remoteState.lastPingSentTime >= HEARTBEAT_INTERVAL_MS)
                    {
                        sendRemoteHeartbeat(i);
                        remoteState.lastPingSentTime = now;
                    }
                    // The tablet has let go: where its inputs are now
                    if (! remoteState.placesToTell.empty() && now - remoteState.placesChangedMs > 250)
                    {
                        for (const int number : std::exchange (remoteState.placesToTell, {}))
                        {
                            const int slot = state.getSlotForChannelNumber (number);
                            if (slot < 0)
                                continue;
                            sendMessage (i, juce::OSCMessage ("/remoteInput/positionXY", number,
                                                              varToFloat (state.getInputParameter (slot, WFSParameterIDs::inputPositionX)),
                                                              varToFloat (state.getInputParameter (slot, WFSParameterIDs::inputPositionY))));
                            if (const auto z = OSCMessageBuilder::buildRemoteOutputMessage (WFSParameterIDs::inputPositionZ, number,
                                                                                            varToFloat (state.getInputParameter (slot, WFSParameterIDs::inputPositionZ))))
                                sendMessage (i, *z);
                        }
                    }
                    // Ensure UI shows connected
                    if (targetStatuses[static_cast<size_t>(i)] != ConnectionStatus::Connected)
                        updateTargetStatus(i, ConnectionStatus::Connected);
                    break;
            }
        }
        else if (config.protocol == Protocol::Remote && !config.txEnabled)
        {
            // TX disabled - if we were connected, disconnect
            if (remoteState.phase != RemoteConnectionState::Phase::Disconnected)
            {
                onRemoteDisconnected(i);
            }
            // Ensure UI shows disconnected
            if (targetStatuses[static_cast<size_t>(i)] != ConnectionStatus::Disconnected)
                updateTargetStatus(i, ConnectionStatus::Disconnected);
        }
    }

    if (holding)
        return;     // no repeats: they are the sending machine's

    // Array mute repeat: the change broadcast is one UDP datagram and the tablet
    // shows only what the desktop echoes, so a lost one would leave its Array
    // Adjust mute column wrong until the next dump. Kept out of the Network Log.
    if (juce::Time::getMillisecondCounter() - lastArrayMuteSendMs >= arrayMuteRepeatIntervalMs)
        sendRemoteArrayMutes (true);

    // Channel inventory repeat, for the same reason: the push after a structural
    // edit is one datagram, and a tablet that lost it kept its old inventory —
    // a channel added meanwhile never appeared on it until a reconnect.
    if (juce::Time::getMillisecondCounter() - lastChannelListSendMs >= channelListRepeatIntervalMs)
        repeatRemoteChannelList();

    // Tablet map revisions: the sets themselves go out on change and in the
    // dump; this repeat is how a tablet that lost a piece finds out.
    if (juce::Time::getMillisecondCounter() - lastRemoteMapRevSendMs >= remoteMapRevRepeatIntervalMs)
        sendRemoteMapRevRepeat();
}

//==============================================================================
// Tablet map (/remote/map/*)
//==============================================================================

void OSCManager::valueTreeChildAdded(juce::ValueTree& parent, juce::ValueTree& child)
{
    if (parent.hasType(WFSParameterIDs::MapShapes) || child.hasType(WFSParameterIDs::MapShapes)
        || child.hasType(WFSParameterIDs::MapShape))
        remoteMapShapesDirty = true;
    if (parent.hasType(WFSParameterIDs::Outputs) || child.hasType(WFSParameterIDs::Output)
        || child.hasType(WFSParameterIDs::Outputs))
        remoteMapSpeakersDirty = true;

    // Go.dot reads which channels exist when it is declared to
    if (parent.hasType(WFSParameterIDs::Inputs) || parent.hasType(WFSParameterIDs::Outputs)
        || parent.hasType(WFSParameterIDs::Reverbs) || parent.hasType(WFSParameterIDs::Effects))
        goDotChannelsChangedMs = sinceStartMs();
}

void OSCManager::valueTreeChildRemoved(juce::ValueTree& parent, juce::ValueTree& child, int)
{
    valueTreeChildAdded(parent, child);
}

int OSCManager::refreshRemoteMapPayload()
{
    int changed = 0;
    if (remoteMapSpeakersDirty.exchange(false))
    {
        auto speakers = RemoteMapGeometry::collectSpeakers(state);
        if (speakers != remoteMapSpeakers)
        {
            remoteMapSpeakers = std::move(speakers);
            remoteMapSpeakersRev = (remoteMapSpeakersRev + 1) & 0x3fffffff;
            changed |= RemoteMapGeometry::maskSpeakers;
        }
    }
    if (remoteMapShapesDirty.exchange(false))
    {
        auto shapes = RemoteMapGeometry::collectShapes(state.getConfigState());
        if (shapes != remoteMapShapes)
        {
            remoteMapShapes = std::move(shapes);
            remoteMapShapesRev = (remoteMapShapesRev + 1) & 0x3fffffff;
            changed |= RemoteMapGeometry::maskShapes;
        }
    }
    return changed;
}

void OSCManager::buildRemoteMapMessages(std::vector<juce::OSCMessage>& out, int mask) const
{
    if ((mask & RemoteMapGeometry::maskSpeakers) != 0)
        RemoteMapGeometry::buildSpeakerMessages(out, remoteMapSpeakersRev, remoteMapSpeakers);
    if ((mask & RemoteMapGeometry::maskShapes) != 0)
        RemoteMapGeometry::buildShapeMessages(out, remoteMapShapesRev, remoteMapShapes);
    out.push_back(RemoteMapGeometry::buildRevMessage(remoteMapSpeakersRev, remoteMapShapesRev));
}

void OSCManager::sendRemoteMapTo(int targetIndex, int mask)
{
    if (mask == 0)
        return;

    std::vector<juce::OSCMessage> messages;
    buildRemoteMapMessages(messages, mask);

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetIndex >= 0 && i != targetIndex)
            continue;
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol != Protocol::Remote || ! config.txEnabled
            || remoteStates[static_cast<size_t>(i)].phase != RemoteConnectionState::Phase::Connected)
            continue;

        remoteDumpThread.addJob([this, i, msgs = messages]() { sendMessagesAsBundles(i, msgs); });
    }
    lastRemoteMapRevSendMs = juce::Time::getMillisecondCounter();
}

void OSCManager::flushRemoteMap()
{
    remoteMapPendingBroadcast |= refreshRemoteMapPayload();
    if (remoteMapPendingBroadcast == 0)
        return;
    if (pairHolding.load())
    {
        remoteMapPendingBroadcast = 0;      // the dump after the hold carries the sets whole
        return;
    }
    const int mask = remoteMapPendingBroadcast;
    remoteMapPendingBroadcast = 0;
    sendRemoteMapTo(-1, mask);
}

void OSCManager::sendRemoteMapRevRepeat()
{
    lastRemoteMapRevSendMs = juce::Time::getMillisecondCounter();
    const auto msg = RemoteMapGeometry::buildRevMessage(remoteMapSpeakersRev, remoteMapShapesRev);

    // Quiet, like the array-mute repeat: straight to the connection, no log.
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol != Protocol::Remote || ! config.txEnabled
            || remoteStates[static_cast<size_t>(i)].phase != RemoteConnectionState::Phase::Connected)
            continue;
        if (connections[static_cast<size_t>(i)] && connections[static_cast<size_t>(i)]->send(msg))
            ++messagesSent;
    }
}

void OSCManager::repeatRemoteChannelList()
{
    lastChannelListSendMs = juce::Time::getMillisecondCounter();

    // The de-spam cache is exactly the inventory the tablets should hold (every
    // path that gives them one writes it). Empty until the first dump or push,
    // when no tablet has been given anything to repeat. A full-replacement
    // snapshot, so a repeat is a no-op on a tablet that already has it; kept out
    // of the Network Log like the array mute repeat.
    if (lastChannelListPayload.empty())
        return;

    std::vector<juce::OSCMessage> messages;
    buildRemoteChannelListMessages(messages, lastChannelListPayload);

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol != Protocol::Remote || ! config.txEnabled
            || remoteStates[static_cast<size_t>(i)].phase != RemoteConnectionState::Phase::Connected
            || ! connections[static_cast<size_t>(i)])
            continue;

        for (const auto& msg : messages)
            if (connections[static_cast<size_t>(i)]->send(msg))
                ++messagesSent;
    }
}

void OSCManager::arrayMuteChanged (int, bool)
{
    arrayMutesChanged = true;
    triggerAsyncUpdate();
}

void OSCManager::handleAsyncUpdate()
{
    if (arrayMutesChanged.exchange (false))
        sendRemoteArrayMutes (false);
    if (mqttTagsChanged.exchange (false))
        loadMQTTMapping();
}

juce::OSCMessage OSCManager::buildRemoteArrayMuteMessage() const
{
    const auto& mutes = state.getArrayMutes();
    juce::OSCMessage msg ("/remote/array/mute");
    msg.addInt32 (ArrayMuteState::numArrays);
    for (int a = 1; a <= ArrayMuteState::numArrays; ++a)
        msg.addInt32 (mutes.isMuted (a) ? 1 : 0);
    return msg;
}

void OSCManager::sendRemoteArrayMutes (bool quietRepeat)
{
    lastArrayMuteSendMs = juce::Time::getMillisecondCounter();
    const auto msg = buildRemoteArrayMuteMessage();

    // Direct, not through the rate limiter: every tablet gets it, the one whose
    // /arrayAdjust/mute caused it included (that echo is its confirmation, and
    // this runs after the Remote ScopedIncomingProtocol has gone out of scope).
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol != Protocol::Remote || ! config.txEnabled
            || remoteStates[static_cast<size_t>(i)].phase != RemoteConnectionState::Phase::Connected)
            continue;

        if (! quietRepeat)
            sendMessageDirect (i, msg);
        else if (connections[static_cast<size_t>(i)] && connections[static_cast<size_t>(i)]->send (msg))
            ++messagesSent;
    }
}

//==============================================================================
// Internal Methods
//==============================================================================

void OSCManager::streamDispatchingItem (const juce::String& senderIP, int port, ConnectionMode transport)
{
    // Once for the item, however many messages a bundle holds; never what the
    // stream itself brought
    if (dispatchingStreamed || dispatchingFromPair || dispatchingBytes == nullptr || ! onPairStream)
        return;

    dispatchingStreamed = true;
    onPairStream (*dispatchingBytes, senderIP, dispatchingSenderPort, port, transport);
}

bool OSCManager::holdsAStreamedMessage (const juce::OSCBundle& bundle)
{
    for (const auto& element : bundle)
    {
        if (element.isMessage() ? isStreamedAddress (element.getMessage().getAddressPattern().toString())
                                : holdsAStreamedMessage (element.getBundle()))
            return true;
    }
    return false;
}

void OSCManager::dispatchIngestedItem(const juce::MemoryBlock& data,
                                      const juce::String& senderIP,
                                      int port,
                                      ConnectionMode transport,
                                      bool fromPair,
                                      int senderPortIfKnown)
{
    // What the handlers below ask about the item in hand. A handler never
    // comes back here, so the previous values are the idle ones.
    // This machine began to follow while the item waited in its queue: it is
    // the leader's to act on now, and comes back in its stream (Gate::takeBack)
    if (! fromPair && pairGate.isClosed()
        && pairGate.takeBack (data, senderIP, port, transport, ingestQueue->getDispatchingSenderPort()))
        return;

    // The mirror's frames are known by where they came from, not by their
    // address alone
    const bool ofTheMirror = fromPair && senderIP == pairMirrorSender();

    // A batch of the other machine's local edits, in its turn
    if (ofTheMirror && Pair::TreeCodec::isRecord (static_cast<const char*> (data.getData()), static_cast<int> (data.getSize())))
    {
        juce::int32 counter = 0;
        const char* batch = nullptr;
        int batchSize = 0;
        if (onPairTreeBatch && Pair::TreeCodec::decode (static_cast<const char*> (data.getData()),
                                                        static_cast<int> (data.getSize()), counter, batch, batchSize))
            onPairTreeBatch (batch, batchSize);
        return;
    }

    // A command or a file of the other machine's, in its turn
    if (ofTheMirror)
    {
        try
        {
            int pos = 0;
            const auto message = OSCParser::parseMessage (static_cast<const char*> (data.getData()),
                                                          static_cast<int> (data.getSize()), pos);
            if (onPairCommand)
                onPairCommand (message);
        }
        catch (const juce::OSCFormatError&)
        {
            ++parseErrors;
        }
        return;
    }

    // Everything the handlers below write, now, comes from the network: the
    // other machine of a pair makes the same writes from the same message
    const Pair::NetworkWriteScope fromNetwork;

    dispatchingBytes = &data;
    dispatchingFromPair = fromPair;
    dispatchingStreamed = false;
    dispatchingSenderPort = senderPortIfKnown >= 0 ? senderPortIfKnown
                          : fromPair ? pairIngestQueue->getDispatchingSenderPort()
                                     : ingestQueue->getDispatchingSenderPort();
    const juce::ScopeGuard idle { [this]
    {
        dispatchingBytes = nullptr;
        dispatchingFromPair = false;
        dispatchingSenderPort = 0;
    } };

    // Mirrors the legacy parseOSCData -> notifyMessage flow but routes
    // straight into handleIncomingMessage/Bundle so we keep IP filter,
    // NaN gate, range gate, OriginTagScope, and the existing
    // queueParamUpdate coalesce behaviour intact.
    try
    {
        const char* dataPtr = static_cast<const char*>(data.getData());
        const int dataSize = static_cast<int>(data.getSize());
        int pos = 0;

        if (dataSize >= 8 && std::memcmp(dataPtr, "#bundle", 7) == 0)
        {
            juce::StringArray unread;
            auto bundle = OSCParser::parseBundle(dataPtr, dataSize, pos, 0, &unread);
            for (const auto& address : unread)
            {
                ++parseErrors;
                sayOnceOf(address, "in a bundle from " + senderIP + ", does not read as OSC: left out, the rest of the bundle is taken");
            }
            handleIncomingBundle(bundle, senderIP, port, transport);
        }
        else
        {
            auto message = OSCParser::parseMessage(dataPtr, dataSize, pos);
            handleIncomingMessage(message, senderIP, port, transport);
        }
    }
    catch (const juce::OSCFormatError&)
    {
        ++parseErrors;
        const auto* bytes = static_cast<const char*>(data.getData());
        juce::String address;
        for (size_t i = 0; i < data.getSize() && i < 80 && bytes[i] >= 32 && bytes[i] < 127; ++i)
            address << juce::String::charToString(static_cast<juce::juce_wchar>(bytes[i]));
        logRefusalToSession(address.isNotEmpty() ? address : juce::String("a message"),
                            "from " + senderIP + ", does not read as OSC (its values must be i, f, s or b)");
    }
}

void OSCManager::handleIncomingMessage(const juce::OSCMessage& message,
                                       const juce::String& senderIP,
                                       int port,
                                       ConnectionMode transport)
{
    // Tag every action that fires synchronously below — log entries, OSCQuery
    // suppress flags, and any direct ValueTree writes — as originating from an
    // external OSC client. The Remote (/remoteInput/*) and ADM (/adm/*) handlers
    // share this tag per the design (no separate Remote tag in the value set).
    OriginTagScope originScope { OriginTag::OSC };

    // Check IP filtering before processing. Not for what the leader's stream
    // brings: it passed the leader's, and this machine acts on what the
    // leader acted on.
    if (! dispatchingFromPair && ipFilteringEnabled && !isAllowedIP(senderIP))
    {
        DBG("OSCManager: Blocked message from " << senderIP << " (not in allowed list)");
        logger.logRejected(message.getAddressPattern().toString(),
                          senderIP, port, transport, "IP not in allowed list");
        return;
    }

    // Reject messages carrying NaN/Inf floats before they reach the handlers.
    // A non-finite value would propagate into the ValueTree and later trip
    // jlimit asserts (e.g. NaN stageWidth -> NaN constraint bounds).
    {
        juce::String rejectReason;
        if (! OSCMessageRouter::hasOnlyUsableValues(message, rejectReason))
        {
            logger.logRejected(message.getAddressPattern().toString(),
                              senderIP, port, transport, rejectReason);
            sayOnceOf(message.getAddressPattern().toString(), rejectReason);
            return;
        }
    }

    ++messagesReceived;

    juce::String address = message.getAddressPattern().toString();

    // A command for this machine's seat in a pair (W2): not a parameter, not
    // something this machine "acted on" for its show, never streamed
    if (address.startsWith ("/wfs/pair/"))
    {
        pairCommandArrived (message, senderIP, port, transport);
        return;
    }

    // Past the filters, and something that controls the show: not the tablets'
    // handshake and requests, nor Go.dot's answers
    if (onControlMessageDispatched && ! dispatchingFromPair && isControlAddress (address))
        onControlMessageDispatched();

    // And for the machine that follows this one, before it is acted on here
    if (isStreamedAddress (address))
        streamDispatchingItem (senderIP, port, transport);

    // Go.dot's answers to a declare or a capture. Taken here, before the
    // address decides the protocol: they are not parameters, and the router
    // would otherwise log them as OSC and drop them as unknown.
    if (GoDot::isAnswer (address))
    {
        logger.logReceivedWithDetails (message, Protocol::GoDot, senderIP, port, transport);
        handleGoDotAnswer (message, senderIP);
        return;
    }

    // Determine protocol from address
    Protocol protocol = Protocol::OSC;
    if (address.startsWith("/remoteInput/") || address.startsWith("/remote/"))
        protocol = Protocol::Remote;
    else if (address.startsWith("/adm/"))
        protocol = Protocol::ADMOSC;

    // Log incoming message with full details
    logger.logReceivedWithDetails(message, protocol, senderIP, port, transport);

    // Route to appropriate handler
    // EVERY family whose writes must not be echoed back to their own sender has
    // to be named here. /wfs/effect/ is in the list because it is not optional:
    // a handler that runs outside this window pushes every edit straight back to
    // the client that made it, which is the feedback loop that punched Ableton
    // automation out of playback and the reason oscquery_echo_check exists.
    if (OSCMessageRouter::isInputAddress(address) || OSCMessageRouter::isOutputAddress(address)
        || OSCMessageRouter::isReverbAddress(address) || OSCMessageRouter::isEffectAddress(address)
        || OSCMessageRouter::isConfigAddress(address))
    {
        // Bracket only the synchronous part of the handler: every deferred
        // write (callAsync lambdas, coalesced drain, ramp steps) re-establishes
        // its own origin window, and the OSCQuery server captures the origin at
        // queue time — so no deferred endIncomingOSC is needed (the old
        // deferred clear raced the 30ms push flush and broke suppression).
        if (oscQueryServer)
            oscQueryServer->beginIncomingOSC(originOf(senderIP));
        handleStandardOSCMessage(message, senderIP, port, transport);
        if (oscQueryServer)
            oscQueryServer->endIncomingOSC();
    }
    else if (OSCMessageRouter::isRemoteInputAddress(address))
    {
        handleRemoteInputMessage(message, senderIP, port, transport);
    }
    else if (OSCMessageRouter::isArrayAdjustAddress(address))
    {
        handleArrayAdjustMessage(message);
    }
    else if (OSCMessageRouter::isClusterMoveAddress(address))
    {
        handleClusterMoveMessage(message);
    }
    else if (OSCMessageRouter::isClusterScaleRotationAddress(address))
    {
        DBG("CLUSTER_GESTURE: OLD handler hit for address: " + address);
        handleClusterScaleRotationMessage(message);
    }
    else if (OSCMessageRouter::isClusterCumulativeScaleRotationAddress(address))
    {
        handleClusterCumulativeScaleRotationMessage(message, senderIP);
    }
    else if (OSCMessageRouter::isClusterLFOAddress(address))
    {
        handleClusterLFOMessage(message);
    }
    else if (OSCMessageRouter::isADMOSCAddress(address))
    {
        handleADMOSCMessage(message);
    }
    // Handle Remote handshake/heartbeat responses
    else if (address == "/remote/pong")
    {
        int targetIndex = findRemoteTargetByIP(senderIP);
        if (targetIndex >= 0 && message.size() >= 1 && message[0].isInt32())
        {
            int seqNum = message[0].getInt32();
            // v2 tablets append their protocol version; v1 pongs are just ",i".
            int remoteVersion = (message.size() >= 2 && message[1].isInt32())
                                    ? message[1].getInt32() : 1;
            handleRemotePong(targetIndex, seqNum, remoteVersion);
        }
    }
    else if (address == "/remote/heartbeatAck")
    {
        int targetIndex = findRemoteTargetByIP(senderIP);
        if (targetIndex >= 0 && message.size() >= 1 && message[0].isInt32())
        {
            int seqNum = message[0].getInt32();
            handleRemoteHeartbeatAck(targetIndex, seqNum);
        }
    }
    else if (address == "/remote/disconnect")
    {
        // Remote client is notifying us it's disconnecting (e.g. app restart)
        int targetIndex = findRemoteTargetByIP(senderIP);
        if (targetIndex >= 0)
        {
            auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];
            remoteState.phase = RemoteConnectionState::Phase::Disconnected;
            forgetClusterGesturesOf(targetIndex);
            updateTargetStatus(targetIndex, ConnectionStatus::Connecting);
        }
    }
    else if (address == "/remote/requestResync")
    {
        // Tablet detected missing channels after the initial dump and is asking us to
        // resend. Any int32 args are the 1-based channel IDs to resend; no args means
        // "resend the full state".
        int targetIndex = findRemoteTargetByIP(senderIP);
        if (targetIndex >= 0)
        {
            std::vector<int> channelIds;
            for (int i = 0; i < message.size(); ++i)
                if (message[i].isInt32())
                    channelIds.push_back(message[i].getInt32());

            resendChannelsToRemote(targetIndex, std::move(channelIds));
        }
    }
    else if (address == "/remote/vis/pin")
    {
        // Tablet pins (1-based channel) or unpins (0) a visualisation channel.
        // View-only: must not touch the tablet's selection, fire onRemoteChannelSelect,
        // or trigger a channel dump. On pin, MainComponent replies with that
        // channel's rows addressed to this target only.
        int targetIndex = findRemoteTargetByIP(senderIP);
        if (targetIndex >= 0 && message.size() >= 1 && message[0].isInt32())
        {
            int channelId = juce::jmax(0, message[0].getInt32());
            remoteStates[static_cast<size_t>(targetIndex)].pinnedVisChannel = channelId;
            if (channelId > 0 && onRemoteVisPinRequested)
                juce::MessageManager::callAsync([this, targetIndex, channelId]()
                {
                    if (onRemoteVisPinRequested)
                        onRemoteVisPinRequested(targetIndex, channelId);
                });
        }
    }
    else if (address == "/remote/vis/request")
    {
        // Tablet asks for the whole visualisation state (additive, still v4):
        // tab shown, reconnected while shown, or still waiting. Vis only goes
        // out on change, so a tablet that lost the connect-time burst could
        // not recover on a static scene. The optional int32 restates the
        // TABLET's pin (0 = none): the tablet is the pin authority, and a
        // re-handshake it never saw as a disconnect clears ours
        // (onRemoteConnected). Answered to this target only; like the pin, it
        // must not touch the tablet's selection or trigger a channel dump.
        int targetIndex = findRemoteTargetByIP(senderIP);
        if (targetIndex >= 0)
        {
            auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];

            // Rate limit per tablet. Unsigned subtraction on the monotonic
            // counter stays correct across its ~49.7-day wrap.
            const juce::uint32 nowMs = juce::Time::getMillisecondCounter();
            if (nowMs - remoteState.lastVisRequestServedMs
                    >= static_cast<juce::uint32>(VIS_REQUEST_MIN_INTERVAL_MS))
            {
                remoteState.lastVisRequestServedMs = nowMs;

                int restatedPin = -1;  // -1 = not restated: keep the current pin
                if (message.size() >= 1 && message[0].isInt32())
                {
                    restatedPin = juce::jmax(0, message[0].getInt32());
                    remoteState.pinnedVisChannel = restatedPin;
                }

                if (onRemoteVisRefreshRequested)
                    juce::MessageManager::callAsync([this, targetIndex, restatedPin]()
                    {
                        if (onRemoteVisRefreshRequested)
                            onRemoteVisRefreshRequested(targetIndex, restatedPin);
                    });
            }
        }
    }
    else if (address == "/remote/map/request")
    {
        // Tablet map (additive, still v4): the tablet saw a /remote/map/rev
        // it does not hold. ,i mask (1 speakers, 2 shapes; 0 = both).
        // Answered to this tablet only, no dump, rate-limited like vis.
        int targetIndex = findRemoteTargetByIP(senderIP);
        if (targetIndex >= 0)
        {
            auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];
            const juce::uint32 nowMs = juce::Time::getMillisecondCounter();
            if (nowMs - remoteState.lastMapRequestServedMs
                    >= static_cast<juce::uint32>(VIS_REQUEST_MIN_INTERVAL_MS))
            {
                remoteState.lastMapRequestServedMs = nowMs;
                int mask = (message.size() >= 1 && message[0].isInt32()) ? message[0].getInt32() : 0;
                mask &= (RemoteMapGeometry::maskSpeakers | RemoteMapGeometry::maskShapes);
                if (mask == 0)
                    mask = RemoteMapGeometry::maskSpeakers | RemoteMapGeometry::maskShapes;

                juce::MessageManager::callAsync([this, targetIndex, mask]()
                {
                    // Fresh first, so the answer is never an older revision
                    // than one the timer is about to push.
                    remoteMapPendingBroadcast |= refreshRemoteMapPayload();
                    sendRemoteMapTo(targetIndex, mask);
                });
            }
        }
    }
    else if (address == "/remote/pad/touch")
    {
        // Android remote pad touch: ,iifff zoneId touchState dx dy pressure
        if (message.size() >= 5 && onRemotePadTouch)
        {
            onRemotePadTouch (message[0].getInt32(),
                              message[1].getInt32(),
                              message[2].getFloat32(),
                              message[3].getFloat32(),
                              message[4].getFloat32());
        }
    }
    else
        refuseUnknownAddress (address, senderIP, port, transport);
}

void OSCManager::refuseUnknownAddress (const juce::String& address, const juce::String& senderIP,
                                       int port, ConnectionMode transport)
{
    // Only what is meant for this app: a port can carry others' messages too
    if (! address.startsWith ("/wfs/") && ! address.startsWith ("/cluster/"))
        return;

    const juce::String why = address + " is not an address of this app";
    logger.logRejected (address, senderIP, port, transport, why);
    logRefusalToSession (address, why);
    ++parseErrors;
}

void OSCManager::handleIncomingBundle(const juce::OSCBundle& bundle,
                                      const juce::String& senderIP,
                                      int port,
                                      ConnectionMode transport)
{
    // Check IP filtering before processing (not for the leader's stream: see
    // handleIncomingMessage)
    if (! dispatchingFromPair && ipFilteringEnabled && !isAllowedIP(senderIP))
    {
        DBG("OSCManager: Blocked bundle from " << senderIP << " (not in allowed list)");
        logger.logRejected("[bundle]", senderIP, port, transport, "IP not in allowed list");
        return;
    }

    // The bundle whole for the machine that follows, when anything in it
    // controls the show
    if (holdsAStreamedMessage (bundle))
        streamDispatchingItem (senderIP, port, transport);

    for (const auto& element : bundle)
    {
        if (element.isMessage())
        {
            const auto& message = element.getMessage();
            juce::String address = message.getAddressPattern().toString();

            // Reject NaN/Inf floats before dispatch (matches handleIncomingMessage).
            {
                juce::String rejectReason;
                if (! OSCMessageRouter::hasOnlyUsableValues(message, rejectReason))
                {
                    logger.logRejected(address, senderIP, port, transport, rejectReason);
                    sayOnceOf(address, rejectReason);
                    continue;
                }
            }

            // A command for this machine's seat in a pair, as outside a bundle
            // (Go.dot sends its cues' messages in bundles)
            if (address.startsWith ("/wfs/pair/"))
            {
                ++messagesReceived;
                pairCommandArrived (message, senderIP, port, transport);
                continue;
            }

            if (onControlMessageDispatched && ! dispatchingFromPair && isControlAddress (address))
                onControlMessageDispatched();

            // For messages within a bundle, IP already validated
            ++messagesReceived;

            Protocol protocol = Protocol::OSC;
            if (address.startsWith("/remoteInput/"))
                protocol = Protocol::Remote;

            logger.logReceivedWithDetails(message, protocol, senderIP, port, transport);

            if (OSCMessageRouter::isInputAddress(address) || OSCMessageRouter::isOutputAddress(address)
                || OSCMessageRouter::isReverbAddress(address) || OSCMessageRouter::isEffectAddress(address)
                || OSCMessageRouter::isConfigAddress(address))
            {
                // Same OSCQuery echo suppression as the non-bundled path: any
                // synchronous ValueTree write records this sender as its origin
                // (deferred writes capture senderIP themselves).
                if (oscQueryServer)
                    oscQueryServer->beginIncomingOSC(originOf(senderIP));
                handleStandardOSCMessage(message, senderIP, port, transport);
                if (oscQueryServer)
                    oscQueryServer->endIncomingOSC();
            }
            else if (OSCMessageRouter::isRemoteInputAddress(address))
            {
                handleRemoteInputMessage(message, senderIP, port, transport);
            }
            else if (OSCMessageRouter::isArrayAdjustAddress(address))
            {
                handleArrayAdjustMessage(message);
            }
            else if (OSCMessageRouter::isClusterMoveAddress(address))
            {
                handleClusterMoveMessage(message);
            }
            else if (OSCMessageRouter::isClusterScaleRotationAddress(address))
            {
                handleClusterScaleRotationMessage(message);
            }
            else if (OSCMessageRouter::isClusterCumulativeScaleRotationAddress(address))
            {
                handleClusterCumulativeScaleRotationMessage(message, senderIP);
            }
            else if (OSCMessageRouter::isClusterLFOAddress(address))
            {
                handleClusterLFOMessage(message);
            }
            else if (OSCMessageRouter::isADMOSCAddress(address))
            {
                handleADMOSCMessage(message);
            }
            else
                refuseUnknownAddress (address, senderIP, port, transport);
        }
        else if (element.isBundle())
        {
            // Recursive call for nested bundles - IP already validated
            handleIncomingBundle(element.getBundle(), senderIP, port, transport);
        }
    }
}

void OSCManager::handleEffectVerb (const juce::String& verb, const juce::OSCMessage& message,
                                   const juce::String& address, const juce::String& senderIP,
                                   int port, spatcore::control::osc::ConnectionMode transport)
{
    // The one integer these verbs carry, in either wire type; -1 when absent
    // or unreadable so the refusal below can say so.
    auto intArg = [&message] (int index) -> int
    {
        if (message.size() <= index) return -1;
        const auto& a = message[index];
        if (a.isInt32())   return a.getInt32();
        if (a.isFloat32()) return juce::roundToInt (a.getFloat32());
        if (a.isString())  return a.getString().trim().getIntValue();
        return -1;
    };

    auto refuse = [&] (const juce::String& why)
    {
        logger.logRejected (address, senderIP, port, transport, why);
        logRefusalToSession (address, why);
    };

    auto accept = [&] (const juce::String& what)
    {
        logger.logText ("Effect verb " + address + ": " + what);
        WFSLogger::getInstance().logInfo ("OSC accepted " + address + " - " + what);
    };

    const int numEffects = state.getNumEffectChannels();

    if (verb == "selected")
    {
        const int id = intArg (0);
        if (resolveExternalEffectSlot (id) < 0)
        {
            refuse ("effect " + juce::String (id) + " does not exist (" + juce::String (numEffects) + " effects channel(s))");
            return;
        }
        if (onEffectSelected) onEffectSelected (id);
        accept ("effect " + juce::String (id) + " selected");
        return;
    }

    if (verb == "editOnMap")
    {
        const int v = intArg (0);
        if (v != 0 && v != 1)
        {
            refuse ("editOnMap takes 0 or 1");
            return;
        }
        if (onEffectEditOnMap) onEffectEditOnMap (v != 0);
        accept (v != 0 ? "edit on map ON" : "edit on map OFF");
        return;
    }

    if (verb == "clear")
    {
        const int id = intArg (0);
        if (resolveExternalEffectSlot (id) < 0)
        {
            refuse ("effect " + juce::String (id) + " does not exist (" + juce::String (numEffects) + " effects channel(s))");
            return;
        }
        if (onEffectClear) onEffectClear (id);
        accept ("effect " + juce::String (id) + " cleared");
        return;
    }

    if (verb == "clearAll")
    {
        if (onEffectClear) onEffectClear (-1);
        accept ("every effect cleared");
        return;
    }

    refuse ("unknown effect verb");
}

bool OSCManager::handleOtomoTransport (const juce::OSCMessage& message, const juce::String& address,
                                       const juce::String& senderIP, int port,
                                       spatcore::control::osc::ConnectionMode transport)
{
    const bool effects = address.startsWith (OSCPaths::EFFECT_PREFIX);
    if (! effects && ! address.startsWith (OSCPaths::INPUT_PREFIX))
        return false;

    const juce::String verb = address.fromFirstOccurrenceOf (effects ? OSCPaths::EFFECT_PREFIX
                                                                     : OSCPaths::INPUT_PREFIX, false, false);
    OtomoTransport action;
    if      (verb == "otomoStart")          action = OtomoTransport::Start;
    else if (verb == "otomoStop")           action = OtomoTransport::Stop;
    else if (verb == "otomoPause"
          || verb == "otomoPauseResume")    action = OtomoTransport::Pause;
    else if (verb == "otomoStopAll")        action = OtomoTransport::StopAll;
    else if (verb == "otomoPauseResumeAll") action = OtomoTransport::PauseResumeAll;
    else
        return false;

    // Same reading as handleEffectVerb: either wire type, -1 when absent.
    auto intArg = [&message] (int index) -> int
    {
        if (message.size() <= index) return -1;
        const auto& a = message[index];
        if (a.isInt32())   return a.getInt32();
        if (a.isFloat32()) return juce::roundToInt (a.getFloat32());
        if (a.isString())  return a.getString().trim().getIntValue();
        return -1;
    };

    auto refuse = [&] (const juce::String& why)
    {
        logger.logRejected (address, senderIP, port, transport, why);
        logRefusalToSession (address, why);
        ++parseErrors;
    };

    const bool global = action == OtomoTransport::StopAll || action == OtomoTransport::PauseResumeAll;
    int slot = -1;
    int valueIndex = 0;

    if (! global)
    {
        const int id = intArg (0);
        valueIndex = 1;

        if (effects)
        {
            const int numEffects = state.getNumEffectChannels();
            slot = resolveExternalEffectSlot (id);
            if (slot < 0)
            {
                refuse ("effect " + juce::String (id) + " does not exist (" + juce::String (numEffects) + " effects channel(s))");
                return true;
            }
        }
        else
        {
            slot = id > 0 ? resolveExternalInputSlot (id) : -1;
            if (slot < 0)
            {
                refuse ("input " + juce::String (id) + " does not exist");
                return true;
            }
        }
    }

    int value = -1;
    if (action == OtomoTransport::Pause || action == OtomoTransport::PauseResumeAll)
    {
        if (message.size() > valueIndex)
        {
            value = intArg (valueIndex);
            if (value != 0 && value != 1)
            {
                refuse (verb + " takes 0 (pause) or 1 (resume), or nothing to toggle");
                return true;
            }
        }
    }

    const juce::String what = (global ? juce::String ("all channels")
                                      : (effects ? "effect " : "input ") + juce::String (intArg (0)))
                            + (value < 0 ? juce::String() : value == 0 ? " pause" : " resume");
    logger.logText ("AutomOtion " + address + ": " + what);
    WFSLogger::getInstance().logInfo ("OSC accepted " + address + " - " + what);

    // The start reads its destination, duration and mode from the tree, so the
    // ones sent just ahead of it have to be there - and those of the next cue,
    // sent just behind it, must not be. The other verbs read nothing.
    runInArrivalOrder ([this, effects, action, slot, value, origin = originOf (senderIP)]
    {
        // The callback re-syncs the pause latches; like any OSC write they are
        // not echoed back to the client that caused them.
        ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
        if (oscQueryServer) oscQueryServer->beginIncomingOSC (origin);
        if (onOtomoTransport) onOtomoTransport (effects, action, slot, value);
        if (oscQueryServer) oscQueryServer->endIncomingOSC();
    });
    return true;
}

void OSCManager::logRefusalToSession (const juce::String& address, const juce::String& reason)
{
    // See the declaration. A burst passes untouched and only a sustained flood
    // is capped; whatever the bucket does drop is counted into the next line
    // that gets through, so the log never claims fewer refusals than there were.
    constexpr double capacity   = 20.0;
    constexpr double perSecond  = 5.0;

    int skipped = 0;
    {
        const juce::ScopedLock sl (refusalLogLock);

        const auto now = juce::Time::getMillisecondCounter();
        if (refusalLogLastRefillMs != 0)
        {
            const double elapsedSec = static_cast<double> (now - refusalLogLastRefillMs) / 1000.0;
            refusalLogTokens = juce::jmin (capacity, refusalLogTokens + elapsedSec * perSecond);
        }
        refusalLogLastRefillMs = now;

        if (refusalLogTokens < 1.0)
        {
            ++suppressedRefusalCount;
            return;
        }

        refusalLogTokens -= 1.0;
        skipped = suppressedRefusalCount;
        suppressedRefusalCount = 0;
    }

    WFSLogger::getInstance().logWarning (
        "OSC refused " + address + ": " + reason
        + (skipped > 0 ? " (and " + juce::String (skipped)
                         + " further refusal(s) in the last second, not listed)"
                       : juce::String()));
}

static juce::String noSuchEffect (const WFSValueTreeState& state, int number)
{
    return "effect " + juce::String (number) + " does not exist (this show has "
         + juce::String (state.getNumEffectChannels()) + "). Set the count with"
           " /wfs/config/effectChannels while processing is stopped. Nothing was written.";
}

void OSCManager::applyEffectUpdate (const PendingParamUpdate& upd)
{
    using Kind = OSCMessageRouter::ParsedEffectMessage::Kind;

    // THE CHANNEL HAS TO EXIST.
    //
    // parseEffectMessage bounds the effect id against maxEffectChannels, which
    // is the CEILING (32) and not the LIVE count: the parser is static and has
    // no session to ask. Without a check, `/wfs/effect/attenuation 9 -9.5` sent to a show with
    // two effects parses as perfectly valid and then evaporates - setEffectParameter
    // returns void on an invalid tree, and the Instanced, Band and Tap arms below
    // are all `if (node.isValid())` with nothing on the other side. Five of the
    // six per-channel shapes said nothing at all; only the two cell kinds spoke,
    // and only because their accessors happen to return bool.
    //
    // One check covers all six: where the message arrives, and here again for
    // an effect that has gone meanwhile.
    if (! state.getEffectState (upd.channelId).isValid())
    {
        // Gone since it was queued: one that was never there is refused on arrival
        const auto reason = noSuchEffect (state, upd.channelId + 1);
        logger.logText (upd.paramId.toString() + ": " + reason);
        logRefusalToSession (upd.address, reason);
        return;
    }

    // THE TYPED ACCESSORS, AND NOTHING ELSE. The generic parameter path
    // (state.setParameter) resolves an effect property by walking the channel's
    // children for the first node that already carries the name - which is
    // right for the six flat sections and the seven single-instance modules,
    // and DELIBERATELY IMPOSSIBLE for everything below: the instanced module
    // types are skipped, <Band> and <Tap> are never descended into, and no node
    // carries a cell pseudo-identifier at all. That refusal is the feature. A
    // dispatch that reached for the generic path here would be handed instance
    // 1, band 1 or nothing, and would report success either way.
    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Effects);

    switch (upd.effectKind)
    {
        case Kind::Scalar:
            // applyExternalEffectEdit: setEffectParameter (the resolution walk
            // plus the position-ownership latch), except that a reverb TYPE
            // expands into its preset and a real edit to a value a preset owns
            // makes the reverb Custom first - the same as the GUI, without the
            // link-group propagation OSC never does.
            state.applyExternalEffectEdit (upd.channelId, upd.paramId, upd.value);
            break;

        case Kind::Row:
            // setEffectParameter, not setParameter: a packed row reaches the
            // write interceptor through it (which is where a row that is not a
            // row is refused and the stored one kept).
            state.setEffectParameter (upd.channelId, upd.paramId, upd.value);
            break;

        case Kind::Instanced:
        {
            // subA is the 1-based instance as sent. effectEQBypass lives on the
            // EQ node itself; every effectDyn* lives on the dynamics node.
            auto node = (upd.paramId == WFSParameterIDs::effectEQBypass)
                            ? state.getEffectEQSection  (upd.channelId, upd.subA - 1)
                            : state.getEffectDynSection (upd.channelId, upd.subA - 1);
            if (node.isValid())
                node.setProperty (upd.paramId, upd.value, state.getActiveUndoManager());
            break;
        }

        case Kind::Band:
        {
            auto band = state.getEffectEQBand (upd.channelId, upd.subA - 1, upd.subB - 1);
            if (band.isValid())
                band.setProperty (upd.paramId, upd.value, state.getActiveUndoManager());
            break;
        }

        case Kind::Tap:
        {
            auto tap = state.getEffectDelayTap (upd.channelId, upd.subA - 1);
            if (tap.isValid())
            {
                // A tap time edited in Pattern mode takes over from the pattern
                state.prepareEffectSectionWrite (tap, upd.paramId, upd.value);
                tap.setProperty (upd.paramId, upd.value, state.getActiveUndoManager());
            }
            break;
        }

        case Kind::InputCell:
        {
            // The column is the input's PERMANENT number, 1-based, exactly as
            // the accessor's parameter name says - never a slot, or every send
            // would re-point the first time a channel was dragged.
            const bool ok = (upd.paramId == WFSParameterIDs::effectSendLevel)
                ? state.setEffectSendLevelFromInput (upd.channelId, upd.subA,
                                                     static_cast<float> (static_cast<double> (upd.value)))
                : state.setEffectSendOnFromInput    (upd.channelId, upd.subA,
                                                     static_cast<double> (upd.value) != 0.0);
            if (! ok)
            {
                const juce::String why = "input " + juce::String (upd.subA)
                                       + " is not a column of this row - nothing was written";
                logger.logText ("Effect " + juce::String (state.getEffectChannelNumber (upd.channelId)) + " "
                                + upd.paramId.toString() + ": " + why);
                logRefusalToSession (upd.address, why);
            }
            break;
        }

        case Kind::FxCell:
        {
            // The accessors take the source's slot, and refuse one that is not
            // there and the diagonal (an effect may not feed itself) by
            // returning false.
            const int sourceIndex = resolveExternalEffectSlot (upd.subA);
            const bool ok = (upd.paramId == WFSParameterIDs::effectFxSendLevel)
                ? state.setEffectFxSendLevelFromEffect (upd.channelId, sourceIndex,
                                                        static_cast<float> (static_cast<double> (upd.value)))
                : state.setEffectFxSendOnFromEffect    (upd.channelId, sourceIndex,
                                                        static_cast<double> (upd.value) != 0.0);
            if (! ok)
            {
                const juce::String why = "source effect " + juce::String (upd.subA)
                                       + " was refused (an effect may not feed itself, and the column"
                                         " must exist) - nothing was written";
                logger.logText ("Effect " + juce::String (state.getEffectChannelNumber (upd.channelId)) + " "
                                + upd.paramId.toString() + ": " + why);
                logRefusalToSession (upd.address, why);
            }
            break;
        }

        case Kind::Global:
        case Kind::Verb:
        case Kind::Unknown:
        default:
            jassertfalse;   // globals and verbs never enter the coalesce map
            break;
    }
}

void OSCManager::receiveBurstForSelfTest (const std::vector<juce::OSCMessage>& burst)
{
    for (const auto& message : burst)
        handleIncomingMessage (message, "127.0.0.1", 0, ConnectionMode::UDP);

    drainPendingParamUpdates();
}

void OSCManager::queueParamUpdate (const juce::String& key, PendingParamUpdate update)
{
    update.origin = originOf (update.origin);
    const juce::ScopedLock sl (pendingParamLock);
    openParamBatch->updates[key] = std::move (update);

    if (! openParamBatch->scheduled)
    {
        openParamBatch->scheduled = true;
        juce::MessageManager::callAsync ([this, batch = openParamBatch] { applyParamBatch (*batch); });
    }
}

std::shared_ptr<OSCManager::ParamBatch> OSCManager::closeParamBatch()
{
    const juce::ScopedLock sl (pendingParamLock);
    return std::exchange (openParamBatch, std::make_shared<ParamBatch>());
}

void OSCManager::queuePosition (int channelIndex, int axis, float value, const juce::String& senderIP)
{
    const juce::ScopedLock sl (pendingParamLock);
    auto& position = openParamBatch->positions[channelIndex];
    position.axes[static_cast<size_t> (axis)] = value;
    position.origins[static_cast<size_t> (axis)] = originOf (senderIP);

    if (! openParamBatch->scheduled)
    {
        openParamBatch->scheduled = true;
        juce::MessageManager::callAsync ([this, batch = openParamBatch] { applyParamBatch (*batch); });
    }
}

void OSCManager::runInArrivalOrder (std::function<void()> command)
{
    juce::MessageManager::callAsync ([this, before = closeParamBatch(), command = std::move (command)]
    { const Pair::NetworkWriteScope fromNetwork;
        applyParamBatch (*before);
        command();
    });
}

void OSCManager::queueMuteMacro (const juce::Identifier& macroId, int channelIndex, const juce::var& value, const juce::String& senderIP)
{
    if (channelIndex < 0)
        return;

    // A macro edits the mute row as it stands, so it takes its place in the
    // order: after a row or a mute sent just before it.
    runInArrivalOrder ([this, macroId, channelIndex, macro = varToInt (value), origin = originOf (senderIP)]
    {
        ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
        if (oscQueryServer) oscQueryServer->beginIncomingOSC (origin);
        const bool input = macroId == WFSParameterIDs::inputMuteMacro;
        WFSValueTreeState::ScopedUndoDomain scope (state, input ? UndoDomain::Input
                                                         : macroId == WFSParameterIDs::effectMuteMacro ? UndoDomain::Effects
                                                                                                       : UndoDomain::Reverb);
        if (input)
            state.beginUndoTransaction ("OSC Input");
        state.applyMuteMacro (macroId, channelIndex, macro);
        incomingGuard.release();
        if (oscQueryServer) oscQueryServer->endIncomingOSC();
    });
}

void OSCManager::applyPosition (int channelIndex, const ParamBatch::Position& position)
{
    const juce::Identifier ids[] { WFSParameterIDs::inputPositionX, WFSParameterIDs::inputPositionY, WFSParameterIDs::inputPositionZ };
    float v[3];
    for (size_t a = 0; a < 3; ++a)
        v[a] = position.axes[a].value_or (varToFloat (state.getInputParameter (channelIndex, ids[a])));

    if (position.axes[0]) v[0] = applyConstraintX (channelIndex, v[0]);
    if (position.axes[1]) v[1] = applyConstraintY (channelIndex, v[1]);
    if (position.axes[2]) v[2] = applyConstraintZ (channelIndex, v[2]);
    applyConstraintDistance (channelIndex, v[0], v[1], v[2]);

    // An axis nobody sent can still move, for the distance limit: everyone is told
    size_t lastSent = 0;
    for (size_t a = 0; a < 3; ++a)
    {
        const bool sent = position.axes[a].has_value();
        if (sent)
            lastSent = a;
        if (sent && oscQueryServer) oscQueryServer->beginIncomingOSC (position.origins[a]);
        state.setInputParameter (channelIndex, ids[a], v[a]);
        if (sent && oscQueryServer) oscQueryServer->endIncomingOSC();
    }

    if (onRemoteWaypointCapture)
    {
        if (oscQueryServer) oscQueryServer->beginIncomingOSC (position.origins[lastSent]);
        onRemoteWaypointCapture (channelIndex, v[0], v[1], v[2]);
        if (oscQueryServer) oscQueryServer->endIncomingOSC();
    }
}

void OSCManager::drainPendingParamUpdates()
{
    applyParamBatch (*closeParamBatch());
}

void OSCManager::applyParamBatch (ParamBatch& batch)
{
    // Every update in a batch came with a message of the network: the other
    // machine of a pair makes the same writes from the same messages
    const Pair::NetworkWriteScope fromNetwork;

    std::map<juce::String, PendingParamUpdate> updates;
    std::map<int, ParamBatch::Position> positions;
    {
        const juce::ScopedLock sl(pendingParamLock);
        updates.swap(batch.updates);
        positions.swap(batch.positions);
        batch.scheduled = false;
    }

    if (updates.empty() && positions.empty())
        return;

    ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);

    // Apply all updates — use setParameter which auto-routes to the correct scope.
    // Suppression must be per-update: coalesced updates can come from different
    // senders, and each write must record its own origin so the OSCQuery push
    // skips exactly the client that sent it.
    //
    // THE ACTIONS IN THEIR PLACE. A reverb type is an ACTION that
    // rewrites fifteen values (applyExternalEffectEdit), and the map is
    // ordered by key, not by arrival - so a burst holding a preset and a tweak
    // (a QLab cue replaying a state, a controller sending both at once) would
    // otherwise land in whatever order the keys sort, and the tweak could be
    // erased by the preset it was meant to follow. Preset, then tweaks: the
    // result reads as the operator meant it in either arrival order. (Within
    // one batch: a start between the two keeps them in the order they came.)
    // Chorus / flanger rewrites the modulation delay, so it goes first as well.
    // The delay's pattern goes LAST: a tap time written while the pattern rules
    // is an edit that switches the delay to its manual taps.
    // Sent as two datagrams they can fall into two batches: for a moment after a
    // pattern has come, a tap time is one of its cue and not an edit.
    const auto nowMs = sinceStartMs();
    auto apply = [this, nowMs] (const PendingParamUpdate& upd)
    {
        if (upd.paramId == WFSParameterIDs::effectDelayTapMode)
            delayPatternCameMs[upd.channelId] = varToInt (upd.value) != 0 ? nowMs : 0;
        const auto pattern = upd.paramId == WFSParameterIDs::effectDelayTapTime ? delayPatternCameMs.find (upd.channelId) : delayPatternCameMs.end();
        const WFSValueTreeState::ScopedDelayPatternStays sentTogether (state, pattern != delayPatternCameMs.end() && pattern->second != 0
                                                                                  && nowMs - pattern->second < delayPatternHoldsMs);

        if (oscQueryServer) oscQueryServer->beginIncomingOSC(upd.origin);
        if (upd.effectKind != OSCMessageRouter::ParsedEffectMessage::Kind::Unknown)
            applyEffectUpdate (upd);
        else if (upd.subA > 0)
            // The generic path below stops at the first <Band> that carries the
            // name, which is band 1 whatever was asked for. No array
            // propagation, like every other output parameter that comes by OSC.
            state.setOutputEQBandParameterWithArrayPropagation (upd.channelId, upd.subA - 1,
                                                                upd.paramId, upd.value, false);
        else
            state.setParameter(upd.paramId, upd.value, upd.channelId);
        if (oscQueryServer) oscQueryServer->endIncomingOSC();
    };

    const auto passOf = [] (const PendingParamUpdate& upd)
    {
        if (upd.paramId == WFSParameterIDs::effectReverbType || upd.paramId == WFSParameterIDs::effectModMode)
            return 0;
        if (upd.paramId == WFSParameterIDs::effectDelayTapMode)
            return varToInt (upd.value) == 0 ? 0 : 2;
        return 1;
    };
    for (const int pass : { 0, 1, 2 })
        for (const auto& [key, upd] : updates)
            if (passOf (upd) == pass)
                apply (upd);

    if (! positions.empty())
    {
        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
        state.beginUndoTransaction ("OSC Input");
        for (const auto& [channelIndex, position] : positions)
            applyPosition (channelIndex, position);
    }

    incomingGuard.release();
}

int OSCManager::resolveExternalInputSlot(int channelNumber)
{
    // Something outside this app has now named a channel by its number, so the
    // numbering can never be re-flowed again: renumbering would silently re-point
    // every cue, macro and control surface that already holds this number, with no
    // message on any protocol to tell the far end its references moved.
    // Only INBOUND resolution latches. The transmit side resolves the same way on
    // every property echo, several hundred times a second on a busy show, so
    // latching there would burn the latch within milliseconds of any OSC-enabled
    // session starting — before the operator has addressed anything at all.
    state.markChannelNumbersUserOwned("inbound network message naming an input by number");
    return notedSlot(state.getSlotForChannelNumber(channelNumber), "input", channelNumber);
}

int OSCManager::notedSlot(int slot, const char* family, int number)
{
    // Once for each number: a controller made for 64 channels goes on sending to
    // those a show has not got for the whole evening
    if (slot < 0 && unknownChannelsSaid.size() < 256 && unknownChannelsSaid.insert({ family, number }).second)
        WFSLogger::getInstance().logWarning("OSC: " + juce::String(family) + " " + juce::String(number)
                                            + " is addressed, and this show has none with that number: nothing is done (said once)");
    return slot;
}

void OSCManager::refuseIncomplete(const juce::OSCMessage& message, const juce::String& needs)
{
    ++parseErrors;
    const auto address = message.getAddressPattern().toString();
    sayOnceOf(address, address + " needs " + needs + ": nothing is done");
}

void OSCManager::sayOnceOf(const juce::String& address, const juce::String& what)
{
    if (incompleteSaid.size() < 256 && incompleteSaid.insert(address + "|" + what).second)
        logRefusalToSession(address, what + " (said once)");
}

int OSCManager::resolveExternalEffectSlot(int effectNumber)
{
    state.markChannelNumbersUserOwned("inbound network message naming an effect by number");
    return notedSlot(state.getSlotForEffectNumber(effectNumber), "effect", effectNumber);
}

int OSCManager::resolveExternalOutputSlot(int outputNumber)
{
    state.markChannelNumbersUserOwned("inbound network message naming an output by number");
    return notedSlot(state.getSlotForOutputNumber(outputNumber), "output", outputNumber);
}

void OSCManager::handleStandardOSCMessage(const juce::OSCMessage& message,
                                          const juce::String& senderIP,
                                          int port,
                                          ConnectionMode transport)
{
    juce::String address = message.getAddressPattern().toString();

    //==========================================================================
    // Handle Snapshot commands
    // Must be intercepted before isInputAddress() routing
    //==========================================================================
    if (address.startsWith ("/wfs/input/snapshot/"))
    {
        // A snapshot name containing spaces may arrive split into several
        // string args (QLab tokenises unquoted custom-message arguments).
        // Join all leading string/number args back into one name so legacy
        // unquoted cues keep working; quoted names arrive as a single arg.
        juce::String snapshotName;
        for (int i = 0; i < message.size(); ++i)
        {
            juce::String part;
            if (message[i].isString())
                part = message[i].getString();
            else if (message[i].isInt32())
                part = juce::String (message[i].getInt32());
            else if (message[i].isFloat32())
                part = juce::String (message[i].getFloat32());

            if (part.isEmpty())
                break;
            snapshotName = snapshotName.isEmpty() ? part : snapshotName + " " + part;
        }

        // As it was sent where there is such a one: names used to be stored with
        // the spaces typed around them
        if (snapshotName.trim() != snapshotName
            && ! (snapshotNamesProvider && snapshotNamesProvider().contains (snapshotName)))
            snapshotName = snapshotName.trim();
        if (snapshotName.trim().isEmpty())
            snapshotName.clear();

        if (snapshotName.isNotEmpty())
        {
            if (address == "/wfs/input/snapshot/load")
                runInArrivalOrder ([this, snapshotName]() {
                    if (onSnapshotLoadRequested)
                        onSnapshotLoadRequested (snapshotName);
                });
            else if (address == "/wfs/input/snapshot/store")
                runInArrivalOrder ([this, snapshotName]() {
                    if (onSnapshotStoreRequested)
                        onSnapshotStoreRequested (snapshotName);
                });
        }

        const bool known = address == "/wfs/input/snapshot/load" || address == "/wfs/input/snapshot/store";
        if (! known || snapshotName.isEmpty())
        {
            const juce::String why = known ? address + " needs the name of a snapshot" : address + " is not an address of this app";
            logger.logRejected (address, senderIP, port, transport, why);
            logRefusalToSession (address, why);
            ++parseErrors;
        }
        return;
    }

    // AutomOtion transport (inputs and effects). Before the parameter routing:
    // all but otomoPauseResume are unknown to it, and that one must act too.
    if (handleOtomoTransport (message, address, senderIP, port, transport))
        return;

    //==========================================================================
    // Handle Cylindrical/Spherical coordinate addresses
    // These convert to Cartesian internally before storage
    //==========================================================================
    if (address.startsWith("/wfs/input/position") || address.startsWith("/wfs/input/offset"))
    {
        juce::String paramName = OSCMessageRouter::extractParamName(address);
        bool isPolarCoord = (paramName == "positionR" || paramName == "positionTheta" ||
                             paramName == "positionRsph" || paramName == "positionPhi" ||
                             paramName == "offsetR" || paramName == "offsetTheta" ||
                             paramName == "offsetRsph" || paramName == "offsetPhi");

        if (isPolarCoord && message.size() >= 2)
        {
            const int channelId = static_cast<int>(OSCMessageRouter::extractFloatLenient(message[0]));
            if (message[1].isString() && ! OSCMessageRouter::isNumericString(message[1].getString()))
            {
                const juce::String why = paramName + " takes a number, not \"" + message[1].getString() + "\"";
                logger.logRejected (address, senderIP, port, transport, why);
                logRefusalToSession (address, why);
                return;
            }
            const float newValue = OSCMessageRouter::extractFloatLenient(message[1]);
            if (message.size() >= 3)
                sayOnceOf(address, paramName + " has no fade: it goes there at once, and the fade time is ignored");
            // channelId is a permanent channel NUMBER; the list may have gaps
            // after deletions, so resolve through the state (never id - 1).
            int channelIndex = resolveExternalInputSlot(channelId);

            if (channelIndex >= 0)
            {
                runInArrivalOrder([this, paramName, channelIndex, newValue, origin = originOf (senderIP)]()
                {
                    ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
                    if (oscQueryServer) oscQueryServer->beginIncomingOSC(origin);
                    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
                    state.beginUndoTransaction ("OSC Input");

                    bool isOffset = paramName.startsWith("offset");

                    // Get current Cartesian position or offset
                    auto xId = isOffset ? WFSParameterIDs::inputOffsetX : WFSParameterIDs::inputPositionX;
                    auto yId = isOffset ? WFSParameterIDs::inputOffsetY : WFSParameterIDs::inputPositionY;
                    auto zId = isOffset ? WFSParameterIDs::inputOffsetZ : WFSParameterIDs::inputPositionZ;

                    juce::var xVar = state.getInputParameter(channelIndex, xId);
                    juce::var yVar = state.getInputParameter(channelIndex, yId);
                    juce::var zVar = state.getInputParameter(channelIndex, zId);

                    float x = varToFloat(xVar);
                    float y = varToFloat(yVar);
                    float z = varToFloat(zVar);

                    // The direction asked for: from the value itself, or, while it is
                    // still where these addresses put it, the one they were given.
                    // The height says nothing about theta: it can move meanwhile.
                    const auto along = [&] (float azimuth)      // from the origin in the XY plane, with the sign that goes with it
                    {
                        const auto way = WFSCoordinates::cylindricalToCartesian ({ 1.0f, azimuth, 0.0f });
                        return x * way.x + y * way.y;
                    };
                    PolarHeld asked;
                    const auto elevate = [&]        // the spherical pair for where it is, seen along theta
                    {
                        const float flatNow = along (asked.theta);
                        const bool behind = flatNow < -1.0e-4f;     // not straight above, rounded
                        const auto up = WFSCoordinates::cartesianToSpherical ({ std::abs (flatNow), 0.0f, behind ? -z : z });
                        asked.radius = behind ? -up.r : up.r;
                        if (up.r > 1.0e-4f)         // a radius of 0 has no elevation, and keeps the last
                            asked.phi = up.phi;
                    };

                    const auto key = std::make_pair (state.getInputChannelNumber (channelIndex), juce::String (isOffset ? "offset" : "position"));
                    if (const auto held = polarHeld.find (key); held != polarHeld.end() && held->second.x == x && held->second.y == y)
                    {
                        asked = held->second;
                        if (asked.z != z)
                            elevate();
                    }
                    else
                    {
                        asked.theta = WFSCoordinates::cartesianToSpherical ({ x, y, z }).theta;
                        asked.flat = along (asked.theta);
                        elevate();
                    }

                    const bool spherical = paramName.endsWith ("Rsph") || paramName.endsWith ("Phi");
                    if (paramName.endsWith ("Theta"))
                        asked.theta = WFSCoordinates::normalizeAngle (newValue);
                    else if (paramName.endsWith ("Phi"))
                        asked.phi = WFSCoordinates::clampElevation (newValue);
                    else if (spherical)
                        asked.radius = newValue;
                    else
                        asked.flat = newValue;

                    if (spherical)
                    {
                        const auto cart = WFSCoordinates::sphericalToCartesian ({ std::abs (asked.radius), asked.theta, asked.phi });
                        const float side = asked.radius < 0.0f ? -1.0f : 1.0f;          // a negative radius is the opposite way
                        x = cart.x * side; y = cart.y * side; z = cart.z * side;
                        // Straight up or down there is none left: a cosine of 90 degrees
                        // comes out a hair below 0, which is the other side
                        const float level = std::cos (juce::degreesToRadians (asked.phi));
                        asked.flat = level > 1.0e-5f ? asked.radius * level : 0.0f;
                    }
                    else                                                                // cylindrical: Z stays
                    {
                        const auto cart = WFSCoordinates::cylindricalToCartesian ({ 1.0f, asked.theta, 0.0f });
                        x = cart.x * asked.flat;
                        y = cart.y * asked.flat;
                    }

                    // Apply constraints (only for position, not offset)
                    if (!isOffset)
                    {
                        x = applyConstraintX(channelIndex, x);
                        y = applyConstraintY(channelIndex, y);
                        z = applyConstraintZ(channelIndex, z);
                        applyConstraintDistance(channelIndex, x, y, z);
                    }

                    // Save all three values
                    state.setInputParameter(channelIndex, xId, x);
                    state.setInputParameter(channelIndex, yId, y);
                    state.setInputParameter(channelIndex, zId, z);

                    // What was asked for stays, not what the edge of the stage left of
                    // it: turned along the edge, the radius would shrink at every step
                    x = varToFloat (state.getInputParameter (channelIndex, xId));
                    y = varToFloat (state.getInputParameter (channelIndex, yId));
                    z = varToFloat (state.getInputParameter (channelIndex, zId));
                    if (paramName.endsWith ("R"))
                        elevate();
                    asked.x = x;
                    asked.y = y;
                    asked.z = z;
                    polarHeld[key] = asked;

                    // Notify for waypoint capture (path mode)
                    if (!isOffset && onRemoteWaypointCapture)
                        onRemoteWaypointCapture(channelIndex, x, y, z);

                    if (oscQueryServer) oscQueryServer->endIncomingOSC();
                });
            }
            return;  // Handled - don't fall through to normal processing
        }
    }

    // /wfs/input/otomoR, otomoTheta, otomoRsph and otomoPhi are stored as they
    // are, by the router below, as the Inputs tab, MCP and the effect returns
    // store them. They were converted here into the Cartesian destination,
    // which AutomOtion's polar modes never read: a polar movement - a whole
    // turn above all - could not be programmed over OSC (re-audit F7c).

    if (OSCMessageRouter::isInputAddress(address))
    {
        auto parsed = OSCMessageRouter::parseInputMessage(message);
        if (parsed.valid)
        {
            // Permanent channel number → slot (gaps possible after deletions)
            int channelIndex = resolveExternalInputSlot(parsed.channelId);

            // Ramp path: parsed.rampTimeSec is only non-zero when the param is in
            // OSCMessageRouter::isInputParamRampCapable() and the caller sent a 3rd
            // float argument. Interpolates current -> target over the duration at 50 Hz.
            if (parsed.rampTimeSec > 0.0f
                && channelIndex >= 0
                && parsed.value.isDouble())
            {
                // In its place among the rest: it starts from the value the
                // message before it set, and holds to the limits set there
                runInArrivalOrder ([this, parsed, channelIndex, origin = originOf (senderIP)]
                {
                    double targetValue = static_cast<double> (parsed.value);

                    // Positions: clamp the ramp target through the same constraints the
                    // instant-set path applies, so the ramp ends where an instant set
                    // would have landed.
                    if (parsed.paramId == WFSParameterIDs::inputPositionX ||
                        parsed.paramId == WFSParameterIDs::inputPositionY ||
                        parsed.paramId == WFSParameterIDs::inputPositionZ)
                    {
                        float v = static_cast<float> (targetValue);
                        if (parsed.paramId == WFSParameterIDs::inputPositionX)
                            v = applyConstraintX (channelIndex, v);
                        else if (parsed.paramId == WFSParameterIDs::inputPositionY)
                            v = applyConstraintY (channelIndex, v);
                        else
                            v = applyConstraintZ (channelIndex, v);

                        float x = varToFloat (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionX));
                        float y = varToFloat (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionY));
                        float z = varToFloat (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionZ));
                        if (parsed.paramId == WFSParameterIDs::inputPositionX)      x = v;
                        else if (parsed.paramId == WFSParameterIDs::inputPositionY) y = v;
                        else                                                        z = v;
                        applyConstraintDistance (channelIndex, x, y, z);

                        targetValue = (parsed.paramId == WFSParameterIDs::inputPositionX) ? x
                                    : (parsed.paramId == WFSParameterIDs::inputPositionY) ? y : z;
                    }

                    const juce::var currentVar = state.getInputParameter (channelIndex, parsed.paramId);
                    const double startValue = currentVar.isVoid() ? targetValue
                                                                  : static_cast<double> (currentVar);
                    juce::String clampNote;
                    if (parsed.rampTimeSecRequested > parsed.rampTimeSec)
                        clampNote = " (requested " + juce::String (parsed.rampTimeSecRequested, 1)
                                  + " s, clamped to 600 s max)";
                    logger.logText ("Ramp started: " + parsed.paramId.toString()
                                    + " ch " + juce::String (parsed.channelId)
                                    + ": " + juce::String (startValue, 3)
                                    + " -> " + juce::String (targetValue, 3)
                                    + " over " + juce::String (parsed.rampTimeSec, 2) + " s" + clampNote);

                    parameterRamper.startRamp (channelIndex, parsed.paramId,
                                               targetValue,
                                               parsed.rampTimeSec,
                                               origin);
                });
                return;
            }

            // A trailing numeric arg was sent for a parameter that is not
            // fade-capable — tell the user instead of silently jumping.
            if (parsed.rampArgIgnored)
            {
                logger.logText ("Fade time ignored: " + parsed.paramId.toString()
                                + " is not fade-capable (see WFS-UI_input.csv)");
                sayOnceOf (address, parsed.paramId.toString() + " has no fade: it goes there at once, and the fade time is ignored");
            }

            // The per-output mute list: every message applies, in order. The
            // coalescer below keeps only the newest value per param+channel,
            // which would merge "mute output 3" and "mute output 5" on one
            // input into whichever came last.
            if (parsed.paramId == WFSParameterIDs::inputMutes)
            {
                if (channelIndex >= 0)
                {
                    juce::MessageManager::callAsync ([this, parsed, channelIndex, origin = originOf (senderIP), senderIP, address, port, transport]()
                    {
                        ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
                        if (oscQueryServer) oscQueryServer->beginIncomingOSC (origin);
                        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
                        state.beginUndoTransaction ("OSC Input");

                        if (parsed.muteOutput > 0)
                        {
                            if (! state.setInputOutputMute (channelIndex, resolveExternalOutputSlot (parsed.muteOutput),
                                                            static_cast<int> (parsed.value) != 0))
                                logger.logRejected (address, senderIP, port, transport,
                                                    "inputMutes: output " + juce::String (parsed.muteOutput)
                                                        + " does not exist (" + juce::String (state.getNumOutputChannels())
                                                        + " outputs)");
                        }
                        else
                        {
                            // A whole list, one entry per output number
                            state.setInputParameter (channelIndex, WFSParameterIDs::inputMutes, parsed.value);
                        }

                        incomingGuard.release();
                        if (oscQueryServer) oscQueryServer->endIncomingOSC();
                    });
                }
                return;
            }

            if (parsed.paramId == WFSParameterIDs::inputMuteMacro)
            {
                queueMuteMacro (parsed.paramId, channelIndex, parsed.value, senderIP);
                return;
            }

            const int positionAxis = parsed.paramId == WFSParameterIDs::inputPositionX ? 0
                                   : parsed.paramId == WFSParameterIDs::inputPositionY ? 1
                                   : parsed.paramId == WFSParameterIDs::inputPositionZ ? 2 : -1;
            if (positionAxis >= 0)
            {
                if (channelIndex >= 0)
                    queuePosition (channelIndex, positionAxis, varToFloat (parsed.value), senderIP);
                return;
            }

            // Special cases that need immediate processing
            bool needsSpecialHandling =
                (parsed.paramId == WFSParameterIDs::gmLayer0Enabled ||
                 parsed.paramId == WFSParameterIDs::gmLayer1Enabled ||
                 parsed.paramId == WFSParameterIDs::gmLayer2Enabled ||
                 parsed.paramId == WFSParameterIDs::inputSamplerActiveSet);

            if (needsSpecialHandling)
            {
                juce::MessageManager::callAsync([this, parsed, channelIndex, origin = originOf (senderIP)]()
                {
                    ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
                    if (oscQueryServer) oscQueryServer->beginIncomingOSC(origin);
                    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
                    state.beginUndoTransaction ("OSC Input");

                    if (channelIndex >= 0)
                    {
                        if (parsed.paramId == WFSParameterIDs::gmLayer0Enabled ||
                                 parsed.paramId == WFSParameterIDs::gmLayer1Enabled ||
                                 parsed.paramId == WFSParameterIDs::gmLayer2Enabled)
                        {
                            int layerIdx = (parsed.paramId == WFSParameterIDs::gmLayer0Enabled) ? 0
                                         : (parsed.paramId == WFSParameterIDs::gmLayer1Enabled) ? 1 : 2;
                            auto layerTree = state.getInputGradientLayer(channelIndex, layerIdx);
                            if (layerTree.isValid())
                            {
                                int enabled = (parsed.value.isDouble() && static_cast<double>(parsed.value) >= 0.5) ? 1 : 0;
                                layerTree.setProperty(WFSParameterIDs::gmLayerEnabled, enabled, nullptr);
                            }
                        }
                        else if (parsed.paramId == WFSParameterIDs::inputSamplerActiveSet)
                        {
                            // Sets are numbered from 1 here and stored from 0, so this
                            // parameter has no bounds entry to gate it on the way in.
                            const double setNumber = static_cast<double> (parsed.value);
                            const int sets = state.getNumInputSamplerSets (channelIndex);
                            if (std::isfinite (setNumber) && setNumber >= 1.0 && setNumber < sets + 1.0)
                                state.setInputParameter(channelIndex, parsed.paramId,
                                                        static_cast<int> (setNumber) - 1);
                            else        // stored, it played the last set there is
                                logRefusalToSession ("/wfs/input/samplerSet", "input " + juce::String (state.getInputChannelNumber (channelIndex))
                                                         + " has " + juce::String (sets) + " sampler set(s), and no number " + juce::String (setNumber));
                        }
                    }
                    incomingGuard.release();
                    if (oscQueryServer) oscQueryServer->endIncomingOSC();
                });
            }
            else if (channelIndex >= 0 && (parsed.value.isDouble() || parsed.value.isString()))
            {
                // Generic parameters: coalesce — only the latest value per param+channel is applied
                juce::String key = parsed.paramId.toString() + ":" + juce::String(channelIndex);
                queueParamUpdate (key, { parsed.paramId, channelIndex, parsed.value, senderIP });
            }
        }
        else
        {
            if (parsed.invalidReason.isNotEmpty())
            {
                logger.logRejected (address, senderIP, port, transport, parsed.invalidReason);
                logRefusalToSession (address, parsed.invalidReason);
            }
            ++parseErrors;
        }
    }
    else if (OSCMessageRouter::isOutputAddress(address))
    {
        auto parsed = OSCMessageRouter::parseOutputMessage(message);
        if (parsed.valid)
        {
            const int channelIndex = resolveExternalOutputSlot(parsed.channelId);
            if (channelIndex >= 0 && (parsed.value.isDouble() || parsed.value.isString()))
            {
                PendingParamUpdate upd { parsed.paramId, channelIndex, parsed.value, senderIP };
                if (parsed.isEQparam)
                    upd.subA = parsed.bandIndex;

                queueParamUpdate (coalesceKey (parsed.paramId, channelIndex, upd.subA), upd);
            }
        }
        else
        {
            if (parsed.invalidReason.isNotEmpty())
            {
                logger.logRejected (address, senderIP, port, transport, parsed.invalidReason);
                logRefusalToSession (address, parsed.invalidReason);
            }
            ++parseErrors;
        }
    }
    else if (OSCMessageRouter::isReverbAddress(address))
    {
        auto parsed = OSCMessageRouter::parseReverbMessage(message);
        if (parsed.valid)
        {
            int channelIndex = parsed.channelId - 1;
            notedSlot (juce::isPositiveAndBelow (channelIndex, state.getNumReverbChannels()) ? channelIndex : -1, "reverb", parsed.channelId);
            if (parsed.paramId == WFSParameterIDs::reverbMuteMacro)
            {
                queueMuteMacro (parsed.paramId, channelIndex, parsed.value, senderIP);
            }
            else if (channelIndex >= 0 && !parsed.isEQparam)
            {
                // Coalesce generic reverb params
                juce::String key = parsed.paramId.toString() + ":" + juce::String(channelIndex);
                queueParamUpdate (key, { parsed.paramId, channelIndex, parsed.value, senderIP });
            }
            else if (parsed.isEQparam)
            {
                // EQ params need special handling — keep direct callAsync
                juce::MessageManager::callAsync([this, parsed, channelIndex, origin = originOf (senderIP)]()
                {
                    ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
                    if (oscQueryServer) oscQueryServer->beginIncomingOSC(origin);
                    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Reverb);
                    if (channelIndex >= 0
                        && parsed.bandIndex >= 1
                        && parsed.bandIndex <= WFSParameterDefaults::numReverbPreEQBands)
                    {
                        // Bands are <Band id="n"> children of <EQ>, so they are
                        // reached by position, not by a synthesised type name:
                        // this used to ask for a child of TYPE "Band2" and so
                        // silently dropped every write. getReverbEQBand is the
                        // accessor MCP already uses, and the band argument is
                        // 1-based on the wire there too.
                        auto bandSection = state.getReverbEQBand (channelIndex, parsed.bandIndex - 1);
                        if (bandSection.isValid())
                            bandSection.setProperty(parsed.paramId, parsed.value, state.getActiveUndoManager());
                    }
                    if (oscQueryServer) oscQueryServer->endIncomingOSC();
                });
            }
        }
        else
        {
            if (parsed.invalidReason.isNotEmpty())
            {
                logger.logRejected (address, senderIP, port, transport, parsed.invalidReason);
                logRefusalToSession (address, parsed.invalidReason);
            }
            ++parseErrors;
        }
    }
    else if (OSCMessageRouter::isEffectAddress(address))
    {
        auto parsed = OSCMessageRouter::parseEffectMessage(message);

        // A verb is an action with no parameter behind it. Four are received
        // here; the two snapshot verbs are refused - retired, since the input
        // snapshot verbs carry the effects too - with a reason that reaches the
        // session log as every refusal does ("nothing happened and here is
        // why" is a different message from "I have never heard of that").
        if (parsed.kind == OSCMessageRouter::ParsedEffectMessage::Kind::Verb)
        {
            if (parsed.invalidReason.isNotEmpty())
            {
                logger.logRejected (address, senderIP, port, transport, parsed.invalidReason);
                logRefusalToSession (address, parsed.invalidReason);
                return;
            }

            handleEffectVerb (parsed.verb, message, address, senderIP, port, transport);
            return;
        }

        if (parsed.valid)
        {
            // A ramp argument was accepted by the parser and NOT run: the ramper
            // is still input-only. Said out loud every time, because a client
            // that asked for a 10 s fade and got a jump has to be able to find
            // out from the log rather than from the show.
            if (parsed.rampArgIgnored)
                logger.logText ((parsed.channelId > 0 ? "Effect " + juce::String (parsed.channelId) + " "
                                                      : juce::String())
                                + parsed.paramId.toString() + ": transition time "
                                + juce::String (parsed.rampTimeSec, 2)
                                + " s ignored, value applied immediately "
                                + (OSCMessageRouter::isEffectParamRampCapable (parsed.paramId)
                                       ? "(the effects family cannot ramp yet)"
                                       : "(this parameter is not fade-capable)"));

            const bool isGlobal =
                parsed.kind == OSCMessageRouter::ParsedEffectMessage::Kind::Global;
            const int channelIndex = isGlobal ? -1 : resolveExternalEffectSlot (parsed.channelId);

            if (! isGlobal && channelIndex < 0)
            {
                const auto why = noSuchEffect (state, parsed.channelId);
                logger.logRejected (address, senderIP, port, transport, why);
                logRefusalToSession (address, why);
                return;
            }

            if (isGlobal)
            {
                // /wfs/effect/mapVisible: a Config property addressed under the
                // channel prefix because that is what the published contract
                // says. It goes through the effects undo domain, not the reverb
                // one the /wfs/config/ branch is hard-wired to.
                const auto paramId = parsed.paramId;
                const auto value   = parsed.value;
                juce::MessageManager::callAsync ([this, paramId, value, origin = originOf (senderIP)]()
                {
                    ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
                    if (oscQueryServer) oscQueryServer->beginIncomingOSC(origin);
                    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Effects);
                    state.setParameter (paramId, value);
                    if (oscQueryServer) oscQueryServer->endIncomingOSC();
                });
            }
            else if (parsed.paramId == WFSParameterIDs::effectMuteMacro)
            {
                queueMuteMacro (parsed.paramId, channelIndex, parsed.value, senderIP);
            }
            // isInt as well as isDouble: the parser stores an int-typed
            // parameter as an int (the bounds table says which are), and a guard
            // testing only isDouble would drop every bypass, enum and switch in
            // the family without a word.
            else if (channelIndex >= 0 && (parsed.value.isDouble() || parsed.value.isInt()
                                           || parsed.value.isString()))
            {
                // EVERY per-channel shape takes the same road: into the coalesce
                // map under a key that carries the sub-indices, out again in
                // drainPendingParamUpdates through the typed accessor its kind
                // names. One path, one undo domain, one origin window - and the
                // sub-index in the key is what keeps 64 cells of one effect from
                // collapsing into one surviving write.
                PendingParamUpdate upd;
                upd.paramId    = parsed.paramId;
                upd.channelId  = channelIndex;
                upd.value      = parsed.value;
                upd.origin     = originOf (senderIP);
                upd.effectKind = parsed.kind;
                upd.address    = address;
                upd.subA = parsed.instanceIndex != 0 ? parsed.instanceIndex
                         : parsed.tapIndex      != 0 ? parsed.tapIndex
                         : parsed.cellIndex;
                upd.subB = parsed.bandIndex;

                const juce::String key = coalesceKey (parsed.paramId, channelIndex,
                                                      upd.subA, upd.subB);
                queueParamUpdate (key, upd);
            }
        }
        else
        {
            // BOTH LOGS, not just the in-app table. OSCLogger is disabled until
            // a human opens the Network Log window and ticks the switch, so a
            // reason that only reaches logRejected is a reason nobody reads -
            // and "refused with a reason, never silently dropped" is the whole
            // contract of this family's parser. Throttled inside the helper.
            if (parsed.invalidReason.isNotEmpty())
            {
                logger.logRejected (address, senderIP, port, transport, parsed.invalidReason);
                logRefusalToSession (address, parsed.invalidReason);
            }
            ++parseErrors;
        }
    }
    else if (OSCMessageRouter::isConfigAddress(address))
    {
        auto parsed = OSCMessageRouter::parseConfigMessage(message);
        if (parsed.valid)
        {
            //------------------------------------------------------------------
            // THE CHANNEL COUNT IS STOPPED-ONLY, AND THE REFUSAL IS THE POINT.
            //
            // /wfs/config/effectChannels is the first and only channel count any
            // protocol can address: getConfigAddressMap carried no count at all
            // before it. An accepted count write reaches handleChannelCountChange,
            // which stops processing to rebuild the shared rings - rebuilding
            // them under a live audio callback is undefined behaviour and the
            // effects engine holds raw pointers into them. That teardown is
            // correct in itself and completely wrong as something a remote cue
            // can trigger: one mistyped address would stop a running show.
            //
            // So: accepted while STOPPED, refused while RUNNING, with the count
            // left exactly as it was and a reason an operator can read. Same
            // rule, same words and the same reason as the MCP generated-tool
            // layer already applies to every channel count
            // (MCPGeneratedToolLoader.cpp), and the same convention
            // setNumEffectChannels states in its own header.
            //------------------------------------------------------------------
            if (parsed.paramId == WFSParameterIDs::effectChannels && state.isProcessingEnabled())
            {
                const juce::String why =
                    "effectChannels is stopped-only: changing the effect count "
                    "rebuilds the shared audio rings, so it is refused while the "
                    "engine is running. Stop processing (System Config > Run DSP), "
                    "then send it again. The count was not changed.";
                logger.logRejected (address, senderIP, port, transport, why);
                logRefusalToSession (address, why);
                return;
            }

            // THE UNDO DOMAIN IS PER PARAMETER, not per branch. This branch was
            // hard-wired to UndoDomain::Reverb with a transaction literally
            // named "OSC Reverb Config", so an effects global written here would
            // have filed under the reverb tab's history and been undone by a
            // reverb undo.
            const bool isEffectsConfig =
                   parsed.paramId == WFSParameterIDs::effectChannels
                || parsed.paramId.toString().startsWith ("effectsGlobal");
            const auto domain = isEffectsConfig ? UndoDomain::Effects : UndoDomain::Reverb;
            const juce::String transactionName = isEffectsConfig ? "OSC Effects Config"
                                                                 : "OSC Reverb Config";
            const bool isCountWrite = (parsed.paramId == WFSParameterIDs::effectChannels);

            juce::MessageManager::callAsync([this, parsed, origin = originOf (senderIP), domain,
                                             transactionName, isCountWrite]()
            { const Pair::NetworkWriteScope fromNetwork;
                // THE GUARD IS RE-READ HERE, WHERE THE WRITE ACTUALLY HAPPENS.
                // The test above runs on the ingest thread and this lambda runs
                // later on the message thread, so an operator who pressed Start
                // in between would have had a count write land on a RUNNING
                // engine - which is the one thing the stopped-only rule exists
                // to make impossible. Checking once, at the point of the write,
                // closes that window instead of narrowing it.
                if (isCountWrite && state.isProcessingEnabled())
                {
                    logRefusalToSession ("/wfs/config/effectChannels",
                        "processing started while the count write was in flight, so it was"
                        " refused at the last moment. The count was not changed.");
                    return;
                }

                // A COUNT THAT DOES NOT MOVE IS NOT A TOPOLOGY CHANGE. isCountWrite
                // is set from the parameter name alone, so sending the count a
                // session already has used to fire a full handleChannelCountChange
                // refit - rebuilding the render-source budget, the routing matrices
                // and the patch rows to arrive back where they started.
                const bool countActuallyMoves =
                    isCountWrite && state.getNumEffectChannels() != static_cast<int> (parsed.value);

                ScopedIncomingProtocol incomingGuard (*this, Protocol::OSC);
                if (oscQueryServer) oscQueryServer->beginIncomingOSC(origin);
                WFSValueTreeState::ScopedUndoDomain scope (state, domain);
                state.beginUndoTransaction (transactionName);

                // Check if this is a reverb algorithm parameter (stored in ReverbAlgorithm section)
                auto algoSection = state.ensureReverbAlgorithmSection();
                if (algoSection.isValid() && algoSection.hasProperty(parsed.paramId))
                {
                    algoSection.setProperty(parsed.paramId, parsed.value, state.getActiveUndoManager());
                }
                // Check if this is a reverb pre-compressor parameter (stored in ReverbPreComp section)
                else if (parsed.paramId == WFSParameterIDs::reverbPreCompBypass ||
                         parsed.paramId == WFSParameterIDs::reverbPreCompThreshold ||
                         parsed.paramId == WFSParameterIDs::reverbPreCompRatio ||
                         parsed.paramId == WFSParameterIDs::reverbPreCompAttack ||
                         parsed.paramId == WFSParameterIDs::reverbPreCompRelease)
                {
                    auto preComp = state.ensureReverbPreCompSection();
                    if (preComp.isValid())
                        preComp.setProperty(parsed.paramId, parsed.value, state.getActiveUndoManager());
                }
                // Check if this is a reverb post-EQ parameter (stored in ReverbPostEQ section)
                else if (parsed.paramId == WFSParameterIDs::reverbPostEQenable)
                {
                    auto postEQ = state.ensureReverbPostEQSection();
                    if (postEQ.isValid())
                        postEQ.setProperty(parsed.paramId, parsed.value, state.getActiveUndoManager());
                }
                else if (parsed.paramId == WFSParameterIDs::reverbPostEQshape ||
                         parsed.paramId == WFSParameterIDs::reverbPostEQfreq ||
                         parsed.paramId == WFSParameterIDs::reverbPostEQgain ||
                         parsed.paramId == WFSParameterIDs::reverbPostEQq ||
                         parsed.paramId == WFSParameterIDs::reverbPostEQslope)
                {
                    state.ensureReverbPostEQSection();
                    auto band = state.getReverbPostEQBand(parsed.bandIndex - 1);
                    if (band.isValid())
                        band.setProperty(parsed.paramId, parsed.value, state.getActiveUndoManager());
                }
                // Check if this is a reverb post-expander parameter (stored in ReverbPostExp section)
                else if (parsed.paramId == WFSParameterIDs::reverbPostExpBypass ||
                         parsed.paramId == WFSParameterIDs::reverbPostExpThreshold ||
                         parsed.paramId == WFSParameterIDs::reverbPostExpRatio ||
                         parsed.paramId == WFSParameterIDs::reverbPostExpAttack ||
                         parsed.paramId == WFSParameterIDs::reverbPostExpRelease)
                {
                    auto postExp = state.ensureReverbPostExpSection();
                    if (postExp.isValid())
                        postExp.setProperty(parsed.paramId, parsed.value, state.getActiveUndoManager());
                }
                else
                {
                    // Standard config parameter. setParameter re-routes the four
                    // channel counts to their setNumXChannels helper, so an
                    // accepted effectChannels write really does build or drop
                    // channel subtrees rather than moving a number.
                    state.setParameter(parsed.paramId, parsed.value);
                }
                if (oscQueryServer) oscQueryServer->endIncomingOSC();

                // The host reconfigures on an accepted count exactly as it does
                // for the System Config editor and the MCP lifecycle tools.
                // Without this the count moves and the render-source budget, the
                // routing matrices and the patch rows stay as they were.
                if (countActuallyMoves && onChannelTopologyChanged)
                    onChannelTopologyChanged();
            });
        }
        else
        {
            // BOTH LOGS, not just the in-app table. OSCLogger is disabled until
            // a human opens the Network Log window and ticks the switch, so a
            // reason that only reaches logRejected is a reason nobody reads -
            // and "refused with a reason, never silently dropped" is the whole
            // contract of this family's parser. Throttled inside the helper.
            if (parsed.invalidReason.isNotEmpty())
            {
                logger.logRejected (address, senderIP, port, transport, parsed.invalidReason);
                logRefusalToSession (address, parsed.invalidReason);
            }
            ++parseErrors;
        }
    }
}

void OSCManager::handleRemoteInputMessage(const juce::OSCMessage& message,
                                          const juce::String& senderIP,
                                          int port,
                                          ConnectionMode transport)
{
    // Phase 7: the Android Remote tablet (the WFS Control app) speaks
    // a /remoteInput/* dialect that lands here via the generic OSC
    // dispatcher. The outer scope at processIncomingOSCMessage() set
    // OriginTag::OSC; shadow it with OriginTag::Remote so change records
    // and cross-actor notifications can distinguish "the operator's
    // tablet" from arbitrary external OSC clients.
    WFSNetwork::OriginTagScope originScope { WFSNetwork::OriginTag::Remote };

    auto parsed = OSCMessageRouter::parseRemoteInputMessage(message);

    if (!parsed.valid)
    {
        if (parsed.invalidReason.isNotEmpty())
        {
            logger.logRejected (message.getAddressPattern().toString(),
                                senderIP, port, transport, parsed.invalidReason);
            logRefusalToSession (message.getAddressPattern().toString(), parsed.invalidReason);
            ++parseErrors;
        }
        else
            refuseIncomplete (message, "an input number and its value");
        return;
    }

    using Type = OSCMessageRouter::ParsedRemoteInput::Type;

    const int fromTablet = findRemoteTargetByIP(senderIP);

    switch (parsed.type)
    {
        case Type::ChannelSelect:
        {
            // Channel selection from Android app - send all params back
            juce::MessageManager::callAsync([this, channelId = parsed.channelId, tablet = fromTablet]()
            { const Pair::NetworkWriteScope fromNetwork;
                // The tablet addressed this channel by number and the dump we send
                // back is keyed by it, so the numbering is now externally observed.
                state.markChannelNumbersUserOwned("Remote channel select");

                setTabletSelection(tablet, channelId);

                if (onRemoteChannelSelect)
                    onRemoteChannelSelect(channelId);

                // Send all parameters for this channel to REMOTE targets
                sendRemoteChannelDump(channelId, tablet);
            });
            break;
        }

        case Type::PositionDelta:
            // Legacy handler for position inc/dec (kept for backward compatibility)
            handleRemotePositionDelta(parsed, fromTablet);
            break;

        case Type::ParameterSet:
            // Absolute value setting
            handleRemoteParameterSet(parsed, fromTablet);
            break;

        case Type::ParameterDelta:
            // Incremental value change
            handleRemoteParameterDelta(parsed, fromTablet);
            break;

        case Type::PositionXY:
            // Combined XY position (atomic update)
            handleRemotePositionXY(parsed, fromTablet);
            break;
    }
}

void OSCManager::handleRemotePositionDelta(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet)
{
    // Apply delta to position or offset based on tracking state
    juce::MessageManager::callAsync([this, parsed, fromTablet]()
    {
        ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote, fromTablet);
        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
        state.beginUndoTransaction ("OSC Input");

        // Remote sends permanent channel NUMBERS; resolve to the slot (the
        // list may have gaps after deletions — never number - 1).
        const int channelIndex = resolveExternalInputSlot(parsed.channelId);
        if (channelIndex < 0)
            return;

        // Check if tracking is active for this channel
        bool trackingActive = state.getInputParameter(channelIndex,
                                                       WFSParameterIDs::inputTrackingActive);

        // Determine which parameter to modify
        juce::Identifier paramId;
        if (trackingActive)
        {
            // Tracking active: modify offset
            switch (parsed.axis)
            {
                case Axis::X: paramId = WFSParameterIDs::inputOffsetX; break;
                case Axis::Y: paramId = WFSParameterIDs::inputOffsetY; break;
                case Axis::Z: paramId = WFSParameterIDs::inputOffsetZ; break;
            }
        }
        else
        {
            // Tracking not active: modify position
            switch (parsed.axis)
            {
                case Axis::X: paramId = WFSParameterIDs::inputPositionX; break;
                case Axis::Y: paramId = WFSParameterIDs::inputPositionY; break;
                case Axis::Z: paramId = WFSParameterIDs::inputPositionZ; break;
            }
        }

        // Get current value and apply delta
        float currentValue = static_cast<float>(state.getInputParameter(channelIndex, paramId));

        float delta = parsed.deltaValue;
        if (parsed.direction == DeltaDirection::Decrement)
            delta = -delta;

        float newValue = currentValue + delta;

        // Set the new value
        state.setInputParameter(channelIndex, paramId, newValue);
    });
}

void OSCManager::handleRemoteParameterSet(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet)
{
    // Set parameter to absolute value
    juce::MessageManager::callAsync([this, parsed, fromTablet]()
    {
        ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote, fromTablet);
        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
        state.beginUndoTransaction ("OSC Input");

        // Remote sends permanent channel NUMBERS; resolve to the slot (the
        // list may have gaps after deletions — never number - 1).
        int channelIndex = resolveExternalInputSlot(parsed.channelId);
        if (channelIndex >= 0 && parsed.paramId == WFSParameterIDs::inputMuteMacro)
        {
            state.applyMuteMacro (parsed.paramId, channelIndex, varToInt (parsed.value));
        }
        else if (channelIndex >= 0)
        {
            juce::var valueToSet = parsed.value;

            // Apply constraints to position parameters
            if (parsed.paramId == WFSParameterIDs::inputPositionX ||
                parsed.paramId == WFSParameterIDs::inputPositionY ||
                parsed.paramId == WFSParameterIDs::inputPositionZ)
            {
                float floatValue = varToFloat(parsed.value);

                // Apply single-axis constraint
                if (parsed.paramId == WFSParameterIDs::inputPositionX)
                    floatValue = applyConstraintX(channelIndex, floatValue);
                else if (parsed.paramId == WFSParameterIDs::inputPositionY)
                    floatValue = applyConstraintY(channelIndex, floatValue);
                else if (parsed.paramId == WFSParameterIDs::inputPositionZ)
                    floatValue = applyConstraintZ(channelIndex, floatValue);

                // Check if distance constraint is enabled for this channel
                juce::var coordModeVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCoordinateMode);
                int coordMode = varToInt(coordModeVar);
                juce::var constraintDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistance);
                int constraintDist = varToInt(constraintDistVar);
                bool distanceConstraintActive = (coordMode == 1 || coordMode == 2) && constraintDist != 0;

                if (distanceConstraintActive)
                {
                    // Distance constraint is active - read all axes and check if constraint applies
                    juce::var xVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionX);
                    juce::var yVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionY);
                    juce::var zVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionZ);
                    float x = varToFloat(xVar);
                    float y = varToFloat(yVar);
                    float z = varToFloat(zVar);

                    // Update with new value being set
                    if (parsed.paramId == WFSParameterIDs::inputPositionX)
                        x = floatValue;
                    else if (parsed.paramId == WFSParameterIDs::inputPositionY)
                        y = floatValue;
                    else if (parsed.paramId == WFSParameterIDs::inputPositionZ)
                        z = floatValue;

                    // Store unconstrained values
                    float origX = x, origY = y, origZ = z;

                    // Apply distance constraint (modifies x, y, z in place)
                    applyConstraintDistance(channelIndex, x, y, z);

                    // Only set all 3 values if constraint actually modified position
                    bool wasConstrained = !juce::approximatelyEqual(x, origX) ||
                                          !juce::approximatelyEqual(y, origY) ||
                                          !juce::approximatelyEqual(z, origZ);

                    if (wasConstrained)
                    {
                        // Constraint modified position - set all axes
                        state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionX, x);
                        state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionY, y);
                        state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionZ, z);
                    }
                    else
                    {
                        // No constraint modification - just set single axis (faster)
                        state.setInputParameter(channelIndex, parsed.paramId, floatValue);
                    }

                    // Notify for waypoint capture (path mode)
                    if (onRemoteWaypointCapture)
                        onRemoteWaypointCapture(channelIndex, x, y, z);
                }
                else
                {
                    // No distance constraint - just set the single axis
                    state.setInputParameter(channelIndex, parsed.paramId, floatValue);

                    // Notify for waypoint capture (path mode)
                    if (onRemoteWaypointCapture)
                    {
                        juce::var xVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionX);
                        juce::var yVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionY);
                        juce::var zVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionZ);
                        float x = varToFloat(xVar);
                        float y = varToFloat(yVar);
                        float z = varToFloat(zVar);
                        onRemoteWaypointCapture(channelIndex, x, y, z);
                    }
                }

                // Notify UI to repaint map
                if (onRemotePositionReceived)
                    onRemotePositionReceived();
            }
            else
            {
                state.setInputParameter(channelIndex, parsed.paramId, valueToSet);
            }
        }
    });
}

void OSCManager::handleRemoteParameterDelta(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet)
{
    // Apply delta to current parameter value
    juce::MessageManager::callAsync([this, parsed, fromTablet]()
    {
        ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote, fromTablet);
        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
        state.beginUndoTransaction ("OSC Input");

        // Remote sends permanent channel NUMBERS; resolve to the slot (the
        // list may have gaps after deletions — never number - 1).
        int channelIndex = resolveExternalInputSlot(parsed.channelId);
        if (channelIndex >= 0)
        {
            // Get current value
            // The STORED value, so it must convert rather than type-check: after
            // a load it is a string var and both old guards missed, leaving
            // currentValue at 0 so an incremental nudge JUMPED the parameter to
            // the delta. (parsed.value below is a wire value carrying a real OSC
            // type tag — that one is correctly type-checked.)
            juce::var currentVar = state.getInputParameter(channelIndex, parsed.paramId);
            float currentValue = WFSVar::toFloat (currentVar);

            // Calculate delta
            float delta = 0.0f;
            if (parsed.value.isDouble())
                delta = static_cast<float>(static_cast<double>(parsed.value));
            else if (parsed.value.isInt())
                delta = static_cast<float>(static_cast<int>(parsed.value));

            if (parsed.direction == DeltaDirection::Decrement)
                delta = -delta;

            // Apply and set new value
            float newValue = currentValue + delta;

            // Apply constraints to position parameters
            if (parsed.paramId == WFSParameterIDs::inputPositionX ||
                parsed.paramId == WFSParameterIDs::inputPositionY ||
                parsed.paramId == WFSParameterIDs::inputPositionZ)
            {
                // Apply single-axis constraint
                if (parsed.paramId == WFSParameterIDs::inputPositionX)
                    newValue = applyConstraintX(channelIndex, newValue);
                else if (parsed.paramId == WFSParameterIDs::inputPositionY)
                    newValue = applyConstraintY(channelIndex, newValue);
                else if (parsed.paramId == WFSParameterIDs::inputPositionZ)
                    newValue = applyConstraintZ(channelIndex, newValue);

                // Check if distance constraint is enabled for this channel
                juce::var coordModeVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCoordinateMode);
                int coordMode = varToInt(coordModeVar);
                juce::var constraintDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistance);
                int constraintDist = varToInt(constraintDistVar);
                bool distanceConstraintActive = (coordMode == 1 || coordMode == 2) && constraintDist != 0;

                if (distanceConstraintActive)
                {
                    // Distance constraint is active - read all axes and check if constraint applies
                    juce::var xVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionX);
                    juce::var yVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionY);
                    juce::var zVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionZ);
                    float x = varToFloat(xVar);
                    float y = varToFloat(yVar);
                    float z = varToFloat(zVar);

                    // Update with new value being set
                    if (parsed.paramId == WFSParameterIDs::inputPositionX)
                        x = newValue;
                    else if (parsed.paramId == WFSParameterIDs::inputPositionY)
                        y = newValue;
                    else if (parsed.paramId == WFSParameterIDs::inputPositionZ)
                        z = newValue;

                    // Store unconstrained values
                    float origX = x, origY = y, origZ = z;

                    // Apply distance constraint (modifies x, y, z in place)
                    applyConstraintDistance(channelIndex, x, y, z);

                    // Only set all 3 values if constraint actually modified position
                    bool wasConstrained = !juce::approximatelyEqual(x, origX) ||
                                          !juce::approximatelyEqual(y, origY) ||
                                          !juce::approximatelyEqual(z, origZ);

                    if (wasConstrained)
                    {
                        // Constraint modified position - set all axes
                        state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionX, x);
                        state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionY, y);
                        state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionZ, z);
                    }
                    else
                    {
                        // No constraint modification - just set single axis (faster)
                        state.setInputParameter(channelIndex, parsed.paramId, newValue);
                    }

                    // Notify for waypoint capture (path mode)
                    if (onRemoteWaypointCapture)
                        onRemoteWaypointCapture(channelIndex, x, y, z);
                }
                else
                {
                    // No distance constraint - just set the single axis
                    state.setInputParameter(channelIndex, parsed.paramId, newValue);

                    // Notify for waypoint capture (path mode)
                    if (onRemoteWaypointCapture)
                    {
                        juce::var xVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionX);
                        juce::var yVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionY);
                        juce::var zVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionZ);
                        float x = varToFloat(xVar);
                        float y = varToFloat(yVar);
                        float z = varToFloat(zVar);
                        onRemoteWaypointCapture(channelIndex, x, y, z);
                    }
                }

                // Notify UI to repaint map
                if (onRemotePositionReceived)
                    onRemotePositionReceived();
            }
            else
            {
                state.setInputParameter(channelIndex, parsed.paramId, newValue);
            }
        }
    });
}

void OSCManager::handleRemotePositionXY(const OSCMessageRouter::ParsedRemoteInput& parsed, int fromTablet)
{
    // Set combined XY position atomically
    // This prevents jagged diagonal movements when speed limiting is enabled
    juce::MessageManager::callAsync([this, parsed, fromTablet]()
    {
        ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote, fromTablet);
        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
        state.beginUndoTransaction ("OSC Input");

        // Remote sends permanent channel NUMBERS; resolve to the slot (the
        // list may have gaps after deletions — never number - 1).
        int channelIndex = resolveExternalInputSlot(parsed.channelId);
        if (channelIndex >= 0)
        {
            float posX = parsed.posX;
            float posY = parsed.posY;

            // Apply single-axis constraints
            posX = applyConstraintX(channelIndex, posX);
            posY = applyConstraintY(channelIndex, posY);

            // Check if distance constraint is enabled for this channel
            juce::var coordModeVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCoordinateMode);
            int coordMode = varToInt(coordModeVar);
            juce::var constraintDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistance);
            int constraintDist = varToInt(constraintDistVar);
            bool distanceConstraintActive = (coordMode == 1 || coordMode == 2) && constraintDist != 0;

            // Get current Z value for constraint calculations and waypoint capture
            juce::var zVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionZ);
            float z = varToFloat(zVar);

            if (distanceConstraintActive)
            {
                // Apply distance constraint (modifies x, y, z in place)
                applyConstraintDistance(channelIndex, posX, posY, z);
            }

            // Set both X and Y atomically (and Z if modified by distance constraint).
            // setInputParameter handles Shared-Position cluster propagation
            // internally so a single-input write moves the whole cluster.
            state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionX, posX);
            state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionY, posY);
            if (distanceConstraintActive)
            {
                state.setInputParameter(channelIndex, WFSParameterIDs::inputPositionZ, z);
            }

            // Notify for waypoint capture (path mode)
            if (onRemoteWaypointCapture)
                onRemoteWaypointCapture(channelIndex, posX, posY, z);

            // Notify for composite delta tracking update
            // This must be called AFTER position is set so MainComponent can compute new delta
            if (onRemotePositionXYUpdated)
                onRemotePositionXYUpdated(channelIndex, posX, posY);

            // Notify UI to repaint map
            if (onRemotePositionReceived)
                onRemotePositionReceived();

            // For a Shared-Position cluster member this write propagated to every
            // member, but per-parameter echoes were suppressed by the incoming
            // guard. This handler fires for such a member essentially only at
            // gesture release (drag traffic uses /cluster/positionXY), so echo
            // the whole cluster once as authoritative confirmation of the final
            // positions — without it the tablet's post-gesture re-sync settles
            // on the last mid-drag echo. Mirrors applyPendingClusterMove.
            juce::var cv = state.getInputParameter(channelIndex, WFSParameterIDs::inputCluster);
            int cid = varToInt(cv);
            if (cid >= 1 && cid <= 10 &&
                static_cast<int>(state.getClusterParameter(cid, WFSParameterIDs::clusterReferenceMode)) == 2)
            {
                incomingGuard.release();
                sendClusterMembersBundle(cid);
            }
        }
    });
}

void OSCManager::handleArrayAdjustMessage(const juce::OSCMessage& message)
{
    // /arrayAdjust/mute is a state, not a delta: session array mute. The tablet
    // learns the result from the /remote/array/mute broadcast the change triggers.
    if (OSCMessageRouter::isArrayMuteAddress(message.getAddressPattern().toString()))
    {
        auto mute = OSCMessageRouter::parseArrayMuteMessage(message);
        if (! mute.valid)
        {
            refuseIncomplete(message, "an array, 1 to 10, then 0 or 1");
            return;
        }

        juce::MessageManager::callAsync([this, mute]()
        { const Pair::NetworkWriteScope fromNetwork;
            state.getArrayMutes().setMuted(mute.arrayId, mute.muted);
        });
        return;
    }

    auto parsed = OSCMessageRouter::parseArrayAdjustMessage(message);

    if (!parsed.valid)
    {
        refuseIncomplete(message, "an array, 1 to 10, then the change of a parameter the arrays have");
        return;
    }

    // Apply value change to all outputs in the specified array
    juce::MessageManager::callAsync([this, parsed]()
    {
        ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote);
        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Output);
        state.beginUndoTransaction ("OSC Output");

        // Get number of configured output channels
        int numOutputs = state.getIntParameter(WFSParameterIDs::outputChannels);

        // Iterate through all outputs and adjust those matching the array ID
        for (int outputIndex = 0; outputIndex < numOutputs; ++outputIndex)
        {
            // Get the array assignment for this output (0-based index).
            // The stored var may be int (GUI), double (OSC set) or string
            // (XML session load) — convert numerically rather than gating
            // on isInt(), which silently skipped non-int-typed outputs.
            juce::var arrayVar = state.getOutputParameter(outputIndex, WFSParameterIDs::outputArray);
            int outputArrayId = arrayVar.isVoid() ? 0
                                                  : static_cast<int>(static_cast<double>(arrayVar));

            // Check if this output belongs to the target array (1-based from remote)
            if (outputArrayId == parsed.arrayId)
            {
                // Get current parameter value (int/double/string-typed vars
                // all convert numerically; void reads as 0)
                juce::var currentVar = state.getOutputParameter(outputIndex, parsed.paramId);
                float currentValue = currentVar.isVoid()
                    ? 0.0f : static_cast<float>(static_cast<double>(currentVar));

                // Apply delta and set new value
                float newValue = currentValue + parsed.valueChange;
                state.setOutputParameter(outputIndex, parsed.paramId, newValue);
            }
        }
    });
}

void OSCManager::handleClusterMoveMessage(const juce::OSCMessage& message)
{
    auto parsed = OSCMessageRouter::parseClusterMoveMessage(message);

    if (!parsed.valid)
    {
        refuseIncomplete(message, "a cluster, 1 to 10, then its two values");
        return;
    }

    const auto [waiting, isNew] = pendingClusterMoves.try_emplace(parsed.clusterId,
                                                                  PendingClusterMove { parsed.type, parsed.deltaX, parsed.deltaY });
    if (! isNew)
    {
        if (parsed.type == OSCMessageRouter::ParsedClusterMoveMessage::Type::PositionXY)
            waiting->second = { parsed.type, parsed.deltaX, parsed.deltaY };
        else
        {
            waiting->second.x += parsed.deltaX;
            waiting->second.y += parsed.deltaY;
        }
    }

    // Coalesce: one callAsync in flight, for all the clusters
    if (! std::exchange(clusterMoveAsyncPending, true))
        juce::MessageManager::callAsync([this]()
        { const Pair::NetworkWriteScope fromNetwork;
            for (const auto& [clusterId, move] : std::exchange(pendingClusterMoves, {}))
                applyClusterMove(clusterId, move);

            // Release AFTER all work — prevents callAsync queue buildup
            clusterMoveAsyncPending = false;
        });
}

void OSCManager::applyClusterMove(int clusterId, const PendingClusterMove& move)
{
    const float targetX = move.x;
    const float targetY = move.y;
    const auto type = move.type;

    ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote);
    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
    state.beginUndoTransaction ("OSC Input");

    using namespace WFSParameterIDs;
    int numInputs = state.getIntParameter(inputChannels);

    // Shared Position clusters move via setInputParameter's position
    // propagation. Applying a per-member delta loop on top of that would
    // compound (target + N*delta) and make the cluster jump, so we handle
    // shared mode by writing a single member and letting propagation spread.
    const bool sharedMode =
        static_cast<int>(state.getClusterParameter(clusterId, clusterReferenceMode)) == 2;

    float dx = targetX;
    float dy = targetY;

    // For PositionXY: absolute stage coordinates — compute delta from reference (mode 0) or barycenter (mode 1)
    if (type == OSCMessageRouter::ParsedClusterMoveMessage::Type::PositionXY)
    {
        juce::var refModeVar = state.getClusterParameter (clusterId, clusterReferenceMode);
        int refMode = varToInt(refModeVar);

        std::vector<int> members;
        float sumX = 0.0f, sumY = 0.0f;
        int trackedMember = -1;

        for (int i = 0; i < numInputs; ++i)
        {
            juce::var cv = state.getInputParameter (i, inputCluster);
            if ((varToInt(cv)) != clusterId) continue;
            members.push_back (i);
            float px = varToFloat (state.getInputParameter (i, inputPositionX));
            float py = varToFloat (state.getInputParameter (i, inputPositionY));
            sumX += px;
            sumY += py;
            if (trackedMember < 0 && isInputFullyTracked (i))
                trackedMember = i;
        }

        if (members.empty()) return;

        if (refMode == 0)
        {
            const int refInput = trackedMember >= 0 ? trackedMember : state.getFirstClusterMember (clusterId);
            if (refInput < 0) return;
            float refX = varToFloat (state.getInputParameter (refInput, inputPositionX));
            float refY = varToFloat (state.getInputParameter (refInput, inputPositionY));
            dx = targetX - refX;
            dy = targetY - refY;
        }
        else
        {
            int memberCount = static_cast<int> (members.size());
            dx = targetX - sumX / static_cast<float> (memberCount);
            dy = targetY - sumY / static_cast<float> (memberCount);
        }
    }

    std::vector<std::tuple<int, float, float>> updatedPositions;

    if (sharedMode)
    {
        // Collect members; write the first one's position and let
        // propagation copy it to the rest. Record all members in the echo
        // at the same target so the Remote sees them move together.
        std::vector<int> members;
        for (int i = 0; i < numInputs; ++i)
        {
            juce::var cv = state.getInputParameter(i, inputCluster);
            if ((varToInt(cv)) == clusterId)
                members.push_back(i);
        }

        if (! members.empty())
        {
            int firstMember = members.front();
            float newX = varToFloat(state.getInputParameter(firstMember, inputPositionX)) + dx;
            float newY = varToFloat(state.getInputParameter(firstMember, inputPositionY)) + dy;

            state.setInputParameter(firstMember, inputPositionX, newX);  // propagates to all members
            state.setInputParameter(firstMember, inputPositionY, newY);

            for (int m : members)
                updatedPositions.emplace_back(state.getInputChannelNumber(m), newX, newY);
        }
    }
    else
    {
        for (int inputIndex = 0; inputIndex < numInputs; ++inputIndex)
        {
            juce::var clusterVar = state.getInputParameter(inputIndex, inputCluster);
            int inputClusterId = varToInt(clusterVar);

            if (inputClusterId == clusterId)
            {
                float newX = varToFloat(state.getInputParameter(inputIndex, inputPositionX)) + dx;
                float newY = varToFloat(state.getInputParameter(inputIndex, inputPositionY)) + dy;

                state.setInputParameter(inputIndex, inputPositionX, newX);
                state.setInputParameter(inputIndex, inputPositionY, newY);

                updatedPositions.emplace_back(state.getInputChannelNumber(inputIndex), newX, newY);
            }
        }
    }

    incomingGuard.release();

    // Echo updated positions back to Remote as a single OSC bundle (atomic apply on
    // the tablet, all members in one datagram). Bypasses rate limiter; not throttled.
    if (! updatedPositions.empty())
        sendClusterMembersBundle(clusterId);

    if (onRemotePositionReceived)
        onRemotePositionReceived();
}

void OSCManager::handleClusterScaleRotationMessage(const juce::OSCMessage& message)
{
    auto parsed = OSCMessageRouter::parseClusterScaleRotationMessage(message);

    if (!parsed.valid)
    {
        refuseIncomplete(message, "a cluster, 1 to 10, then its value");
        return;
    }

    juce::MessageManager::callAsync([this, parsed]()
    {
        ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote);
        WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
        state.beginUndoTransaction ("OSC Input");

        // Get number of configured input channels
        int numInputs = state.getIntParameter(WFSParameterIDs::inputChannels);

        // First, find all inputs in this cluster and calculate reference point
        std::vector<int> clusterInputs;
        float sumX = 0.0f, sumY = 0.0f;

        for (int inputIndex = 0; inputIndex < numInputs; ++inputIndex)
        {
            juce::var clusterVar = state.getInputParameter(inputIndex, WFSParameterIDs::inputCluster);
            int inputClusterId = varToInt(clusterVar);

            if (inputClusterId == parsed.clusterId)
            {
                clusterInputs.push_back(inputIndex);

                juce::var posXVar = state.getInputParameter(inputIndex, WFSParameterIDs::inputPositionX);
                juce::var posYVar = state.getInputParameter(inputIndex, WFSParameterIDs::inputPositionY);

                float x = varToFloat(posXVar);
                float y = varToFloat(posYVar);

                sumX += x;
                sumY += y;
            }
        }

        if (clusterInputs.empty())
            return;

        // Calculate barycenter as reference point
        float refX = sumX / static_cast<float>(clusterInputs.size());
        float refY = sumY / static_cast<float>(clusterInputs.size());

        // Collect updated positions to echo back to Remote after processing
        std::vector<std::tuple<int, float, float>> updatedPositions;

        // Shared Position mode: rotation and scale operate on per-input
        // inputOffsets around origin instead of on positions, because all
        // member positions are equal.
        int refMode = static_cast<int>(
            state.getClusterParameter(parsed.clusterId, WFSParameterIDs::clusterReferenceMode));

        if (refMode == 2)
        {
            incomingGuard.release();    // a tablet that shows these offsets is told; no bundle does
            if (parsed.type == OSCMessageRouter::ParsedClusterScaleRotationMessage::Type::Scale)
            {
                float scaleFactor = parsed.value;
                for (int inputIndex : clusterInputs)
                {
                    float ox = varToFloat(state.getInputParameter(inputIndex, WFSParameterIDs::inputOffsetX));
                    float oy = varToFloat(state.getInputParameter(inputIndex, WFSParameterIDs::inputOffsetY));
                    state.setInputParameter(inputIndex, WFSParameterIDs::inputOffsetX, ox * scaleFactor);
                    state.setInputParameter(inputIndex, WFSParameterIDs::inputOffsetY, oy * scaleFactor);
                }
            }
            else // Rotation
            {
                float angleDeg = parsed.value;
                float angleRad = angleDeg * (juce::MathConstants<float>::pi / 180.0f);
                float cosA = std::cos(angleRad);
                float sinA = std::sin(angleRad);
                for (int inputIndex : clusterInputs)
                {
                    float ox = varToFloat(state.getInputParameter(inputIndex, WFSParameterIDs::inputOffsetX));
                    float oy = varToFloat(state.getInputParameter(inputIndex, WFSParameterIDs::inputOffsetY));
                    float newOx = ox * cosA - oy * sinA;
                    float newOy = ox * sinA + oy * cosA;
                    state.setInputParameter(inputIndex, WFSParameterIDs::inputOffsetX, newOx);
                    state.setInputParameter(inputIndex, WFSParameterIDs::inputOffsetY, newOy);
                }
            }
            // Positions did not change in shared mode — skip the echo
            // updatedPositions stays empty so sendClusterMembersBundle is skipped.
        }
        else if (parsed.type == OSCMessageRouter::ParsedClusterScaleRotationMessage::Type::Scale)
        {
            // Apply uniform scale around reference point
            float scaleFactor = parsed.value;

            for (int inputIndex : clusterInputs)
            {
                juce::var posXVar = state.getInputParameter(inputIndex, WFSParameterIDs::inputPositionX);
                juce::var posYVar = state.getInputParameter(inputIndex, WFSParameterIDs::inputPositionY);

                float x = varToFloat(posXVar);
                float y = varToFloat(posYVar);

                // Scale offset from reference point
                float newX = refX + (x - refX) * scaleFactor;
                float newY = refY + (y - refY) * scaleFactor;

                state.setInputParameter(inputIndex, WFSParameterIDs::inputPositionX, newX);
                state.setInputParameter(inputIndex, WFSParameterIDs::inputPositionY, newY);

                updatedPositions.emplace_back(state.getInputChannelNumber(inputIndex), newX, newY);
            }
        }
        else // Rotation
        {
            // Apply rotation around reference point
            float angleDeg = parsed.value;
            float angleRad = angleDeg * (juce::MathConstants<float>::pi / 180.0f);
            float cosA = std::cos(angleRad);
            float sinA = std::sin(angleRad);

            for (int inputIndex : clusterInputs)
            {
                juce::var posXVar = state.getInputParameter(inputIndex, WFSParameterIDs::inputPositionX);
                juce::var posYVar = state.getInputParameter(inputIndex, WFSParameterIDs::inputPositionY);

                float x = varToFloat(posXVar);
                float y = varToFloat(posYVar);

                // Rotate around reference point (XY plane)
                float dx = x - refX;
                float dy = y - refY;
                float newX = refX + dx * cosA - dy * sinA;
                float newY = refY + dx * sinA + dy * cosA;

                state.setInputParameter(inputIndex, WFSParameterIDs::inputPositionX, newX);
                state.setInputParameter(inputIndex, WFSParameterIDs::inputPositionY, newY);

                updatedPositions.emplace_back(state.getInputChannelNumber(inputIndex), newX, newY);
            }
        }

        incomingGuard.release();

        // Echo updated positions back to Remote targets as a single OSC bundle so
        // Android sees all members move atomically.
        if (! updatedPositions.empty())
            sendClusterMembersBundle(parsed.clusterId);

        if (onRemotePositionReceived)
            onRemotePositionReceived();
    });
}

void OSCManager::handleClusterCumulativeScaleRotationMessage(const juce::OSCMessage& message, const juce::String& senderIP)
{
    auto parsed = OSCMessageRouter::parseClusterCumulativeScaleRotationMessage(message);
    if (!parsed.valid) { refuseIncomplete(message, "a cluster, 1 to 10, then the scale and the rotation"); return; }

    const int clusterId = parsed.clusterId;

    // Gesture end: scale 0. The fingers lift right after the last movement, so
    // that one may still be waiting to be applied.
    if (parsed.cumulativeScale == 0.0f)
    {
        applyClusterGesture(clusterId);
        clusterGestures.erase(clusterId);
        return;
    }

    auto& gesture = clusterGestures[clusterId];
    const auto now = juce::Time::getMillisecondCounter();

    // The end is one datagram, and can be lost: a gesture that starts from
    // nothing long after the last message is another one, with the members where
    // they are now. Fingers held still for as long go on from where they were.
    const bool fromNothing = std::abs(parsed.cumulativeScale - 1.0f) < 0.1f
                          && std::abs(parsed.cumulativeRotation) < 5.0f;
    if (gesture.lastMessageMs != 0 && now - gesture.lastMessageMs > 1000 && fromNothing)
        gesture = {};

    gesture.scale = parsed.cumulativeScale;
    gesture.rotation = parsed.cumulativeRotation;
    gesture.lastMessageMs = now;
    gesture.fromTarget = findRemoteTargetByIP(senderIP);
    gesture.toApply = true;

    // Coalesce: one callAsync in flight, for all the clusters
    if (! std::exchange(clusterGestureAsyncPending, true))
        juce::MessageManager::callAsync([this]()
        { const Pair::NetworkWriteScope fromNetwork;
            clusterGestureAsyncPending = false;
            for (int id = 1; id <= 10; ++id)
                applyClusterGesture(id);
        });
}

void OSCManager::forgetClusterGesturesOf(int targetIndex)
{
    // Another tablet's goes on: started afresh in the middle, what it has
    // reached so far would be applied a second time.
    for (auto it = clusterGestures.begin(); it != clusterGestures.end();)
        it = it->second.fromTarget == targetIndex ? clusterGestures.erase(it) : std::next(it);
}

void OSCManager::applyClusterGesture(int clusterId)
{
    const auto found = clusterGestures.find(clusterId);
    if (found == clusterGestures.end() || ! std::exchange(found->second.toApply, false))
        return;

    auto& gesture = found->second;

    ScopedIncomingProtocol incomingGuard (*this, Protocol::Remote);
    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
    state.beginUndoTransaction ("OSC Input");

    using namespace WFSParameterIDs;
    int numInputs = state.getIntParameter(inputChannels);

    // Find reference input — same logic as MapTab::getClusterReferenceInput()
    int refInput = -1;
    std::vector<int> members;
    for (int i = 0; i < numInputs; ++i)
    {
        juce::var cv = state.getInputParameter(i, inputCluster);
        if ((varToInt(cv)) != clusterId) continue;
        members.push_back(i);
        if (refInput < 0 && isInputFullyTracked(i))
            refInput = i;
    }
    if (members.empty())
        return;

    // Check reference mode
    juce::var refModeVar = state.getClusterParameter(clusterId, clusterReferenceMode);
    int refMode = varToInt(refModeVar);

    if (refInput < 0 && refMode == 0)
        refInput = state.getFirstClusterMember(clusterId);

    // Pivot point: reference input position (mode 0) or barycenter (mode 1)
    float pivotX, pivotY;
    if (refInput >= 0)
    {
        pivotX = varToFloat(state.getInputParameter(refInput, inputPositionX));
        pivotY = varToFloat(state.getInputParameter(refInput, inputPositionY));
    }
    else
    {
        pivotX = 0.0f; pivotY = 0.0f;
        for (int m : members)
        {
            pivotX += varToFloat(state.getInputParameter(m, inputPositionX));
            pivotY += varToFloat(state.getInputParameter(m, inputPositionY));
        }
        pivotX /= static_cast<float>(members.size());
        pivotY /= static_cast<float>(members.size());
    }

    // Shared Position: the members are at one point and the formation is in their
    // offsets, so the gesture turns and scales those, as the Map does
    const bool onOffsets = refMode == 2;

    // The members' places when the gesture began. By permanent number: the
    // channels may be reordered before it ends.
    if (gesture.members.empty() || gesture.onOffsets != onOffsets)
    {
        gesture.members.clear();
        gesture.onOffsets = onOffsets;
        for (int m : members)
        {
            const int number = state.getInputChannelNumber(m);
            if (onOffsets)
                gesture.members[number] = { varToFloat(state.getInputParameter(m, inputOffsetX)),
                                            varToFloat(state.getInputParameter(m, inputOffsetY)) };
            else if (m != refInput)   // Skip reference — matches local behavior
                gesture.members[number] = { varToFloat(state.getInputParameter(m, inputPositionX)) - pivotX,
                                            varToFloat(state.getInputParameter(m, inputPositionY)) - pivotY };
        }
    }

    // The bundle at the end has positions only: a tablet that shows the offsets of
    // a member is told of them as they are written
    if (onOffsets)
        incomingGuard.release();

    // Apply cumulative rotation + scale from initial offsets around pivot
    float angleRad = gesture.rotation * (juce::MathConstants<float>::pi / 180.0f);
    float cosA = std::cos(angleRad);
    float sinA = std::sin(angleRad);
    float s = juce::jlimit(0.1f, 10.0f, gesture.scale);

    for (int inputIndex : members)
    {
        const auto place = gesture.members.find(state.getInputChannelNumber(inputIndex));
        if (place == gesture.members.end())
            continue;   // the reference, or it joined since

        const auto [initDx, initDy] = place->second;
        if (onOffsets)
        {
            state.setInputParameter(inputIndex, inputOffsetX, (initDx * cosA - initDy * sinA) * s);
            state.setInputParameter(inputIndex, inputOffsetY, (initDx * sinA + initDy * cosA) * s);
            continue;
        }

        if (inputIndex == refInput)
            continue;

        // Within the member's own constraints, where they are on
        float newX = pivotX + (initDx * cosA - initDy * sinA) * s;
        float newY = pivotY + (initDx * sinA + initDy * cosA) * s;
        float itsZ = varToFloat(state.getInputParameter(inputIndex, inputPositionZ));
        WFSConstraints::constrainPosition(state, inputIndex, newX, newY, itsZ);
        state.setInputParameter(inputIndex, inputPositionX, newX);
        state.setInputParameter(inputIndex, inputPositionY, newY);
    }

    incomingGuard.release();

    // Echo updated positions back to Remote targets as a single OSC bundle so
    // other tablets (and the originating one for confirmation) see the gesture.
    sendClusterMembersBundle(clusterId);

    if (onRemotePositionReceived)
        onRemotePositionReceived();
}

void OSCManager::handleClusterLFOMessage(const juce::OSCMessage& message)
{
    // Parse /wfs/cluster/lfo<ParamName> <clusterID> <value>; LFO in capitals is
    // how the inputs and effects spell it, and how this list was documented
    juce::String address = message.getAddressPattern().toString();
    if (address.startsWithIgnoreCase("/wfs/cluster/lfo"))
        address = "/wfs/cluster/lfo" + address.substring(16, 17).toUpperCase() + address.substring(17);

    const auto refuse = [this, &address](const juce::String& why)
    {
        ++parseErrors;
        logRefusalToSession(address, why);
    };

    // Handle stop all first (no arguments required)
    if (address.endsWith ("lfoStopAll"))
    {
        juce::MessageManager::callAsync([this]()
        { const Pair::NetworkWriteScope fromNetwork;
            for (int c = 1; c <= 10; ++c)
            {
                auto lfoSection = state.getClusterLFOSection(c);
                if (lfoSection.isValid())
                    lfoSection.setProperty(WFSParameterIDs::clusterLFOactive, 0, nullptr);
            }
        });
        return;
    }

    // The OSCQuery shape, /wfs/cluster/<n>/lfoPresetRecall <preset>: what the
    // tree publishes and what a Go.dot cue sends (one node per cluster).
    if (const int shortFormCluster = OSCMessageRouter::clusterOfPresetRecallShortForm (address);
        shortFormCluster > 0)
    {
        int presetNumber = 0;
        if (message.size() >= 1 && message[0].isInt32())
            presetNumber = message[0].getInt32();
        else if (message.size() >= 1 && message[0].isFloat32())
            presetNumber = static_cast<int> (message[0].getFloat32());

        if (shortFormCluster > 10 || presetNumber < 1 || presetNumber > 16)
        {
            refuse ("clusters go from 1 to 10 and presets from 1 to 16");
            return;
        }

        juce::MessageManager::callAsync ([this, clusterId = shortFormCluster, presetIndex = presetNumber - 1]()
        { const Pair::NetworkWriteScope fromNetwork;
            state.recallClusterLFOPreset (clusterId, presetIndex);
        });
        return;
    }

    if (message.size() < 2)
    {
        refuse (address + " needs a cluster number, then its value");
        return;
    }

    int clusterId = 0;
    if (message[0].isInt32())
        clusterId = message[0].getInt32();
    else if (message[0].isFloat32())
        clusterId = static_cast<int>(message[0].getFloat32());

    if (clusterId < 1 || clusterId > 10)
    {
        refuse ("there is no cluster " + juce::String(clusterId) + ", they go from 1 to 10");
        return;
    }

    // Extract param name from address: "/wfs/cluster/lfoActive" -> "clusterLFOactive"
    juce::String suffix = address.fromLastOccurrenceOf("/wfs/cluster/lfo", false, true);
    if (suffix.isEmpty())
    {
        refuse (address + " is not an address of this app");
        return;
    }

    // Handle preset recall specially: /wfs/cluster/lfoPresetRecall <clusterId> <presetNumber>
    if (suffix == "PresetRecall")
    {
        int presetNumber = 0;
        if (message[1].isInt32())
            presetNumber = message[1].getInt32();
        else if (message[1].isFloat32())
            presetNumber = static_cast<int>(message[1].getFloat32());

        if (presetNumber >= 1 && presetNumber <= 16)
        {
            juce::MessageManager::callAsync([this, clusterId, presetIndex = presetNumber - 1]()
            { const Pair::NetworkWriteScope fromNetwork;
                state.recallClusterLFOPreset(clusterId, presetIndex);
            });
        }
        else
            refuse ("presets go from 1 to 16");
        return;
    }

    // Map OSC suffix to parameter ID
    using namespace WFSParameterIDs;
    static const std::map<juce::String, juce::Identifier> paramMap = {
        { "Active",         clusterLFOactive },
        { "Period",         clusterLFOperiod },
        { "Phase",          clusterLFOphase },
        { "ShapeX",         clusterLFOshapeX },
        { "ShapeY",         clusterLFOshapeY },
        { "ShapeZ",         clusterLFOshapeZ },
        { "ShapeRot",       clusterLFOshapeRot },
        { "ShapeScale",     clusterLFOshapeScale },
        { "RateX",          clusterLFOrateX },
        { "RateY",          clusterLFOrateY },
        { "RateZ",          clusterLFOrateZ },
        { "RateRot",        clusterLFOrateRot },
        { "RateScale",      clusterLFOrateScale },
        { "AmplitudeX",     clusterLFOamplitudeX },
        { "AmplitudeY",     clusterLFOamplitudeY },
        { "AmplitudeZ",     clusterLFOamplitudeZ },
        { "AmplitudeRot",   clusterLFOamplitudeRot },
        { "AmplitudeScale", clusterLFOamplitudeScale },
        { "PhaseX",         clusterLFOphaseX },
        { "PhaseY",         clusterLFOphaseY },
        { "PhaseZ",         clusterLFOphaseZ },
        { "PhaseRot",       clusterLFOphaseRot },
        { "PhaseScale",     clusterLFOphaseScale },
    };

    auto it = paramMap.find(suffix);
    if (it == paramMap.end())
    {
        refuse (address + " is not an address of this app");
        return;
    }

    juce::var value;
    if (message[1].isInt32())
        value = message[1].getInt32();
    else if (message[1].isFloat32())
        value = message[1].getFloat32();
    else
    {
        refuse (address + " takes a number");
        return;
    }

    // Refused like any other OSC write out of range. This used to reach the
    // tree as sent, past the store gate too: /wfs/cluster/lfoAmplitudeX 1 1e30
    // was stored, and a NaN passes every comparison.
    if (const auto bounds = WFSNetwork::getBounds (it->second))
    {
        const double d = static_cast<double> (value);
        if (! std::isfinite (d) || d < bounds->min || d > bounds->max)
        {
            logRefusalToSession (address, WFSNetwork::formatOutOfRangeReason (it->second, d));
            return;
        }
    }

    juce::MessageManager::callAsync([this, clusterId, paramId = it->second, value]()
    { const Pair::NetworkWriteScope fromNetwork;
        state.setClusterLFOParameter (clusterId, paramId, value);
    });
}

std::vector<juce::OSCMessage> OSCManager::collectRemoteChannelDumpMessages(int channelId)
{
    // channelId is a permanent channel NUMBER; resolve to the slot (the list
    // may have gaps after deletions)
    int channelIndex = state.getSlotForChannelNumber(channelId);
    if (channelIndex < 0)
        return {};

    // Helper lambda to get a parameter value as float (uses 0-based channelIndex).
    // varToFloat converts whatever var type the state holds — critically the
    // STRING vars a fresh project load produces; a type-checked fall-through
    // here used to dump zeros for every parameter after loading a project.
    auto getParam = [this, channelIndex](const juce::Identifier& paramId) -> float {
        return varToFloat(state.getInputParameter(channelIndex, paramId));
    };

    // Collect all input parameters for this channel
    std::map<juce::Identifier, float> paramValues;

    // Helper lambda to get an integer parameter value (uses 0-based channelIndex)
    auto getIntParam = [this, channelIndex](const juce::Identifier& paramId) -> int {
        return varToInt(state.getInputParameter(channelIndex, paramId));
    };

    // Integer parameters - sent with ,ii type tag
    std::map<juce::Identifier, int> intParamValues;
    intParamValues[WFSParameterIDs::inputCluster] = getIntParam(WFSParameterIDs::inputCluster);

    // Channel parameters
    paramValues[WFSParameterIDs::inputAttenuation] = getParam(WFSParameterIDs::inputAttenuation);
    paramValues[WFSParameterIDs::inputDelayLatency] = getParam(WFSParameterIDs::inputDelayLatency);
    paramValues[WFSParameterIDs::inputMinimalLatency] = getParam(WFSParameterIDs::inputMinimalLatency);
    paramValues[WFSParameterIDs::inputStereoWidth] = getParam(WFSParameterIDs::inputStereoWidth);
    paramValues[WFSParameterIDs::inputStereoAxisOffset] = getParam(WFSParameterIDs::inputStereoAxisOffset);
    paramValues[WFSParameterIDs::inputStereoAxisLock] = getParam(WFSParameterIDs::inputStereoAxisLock);

    // Position parameters
    paramValues[WFSParameterIDs::inputPositionX] = getParam(WFSParameterIDs::inputPositionX);
    paramValues[WFSParameterIDs::inputPositionY] = getParam(WFSParameterIDs::inputPositionY);
    paramValues[WFSParameterIDs::inputPositionZ] = getParam(WFSParameterIDs::inputPositionZ);
    paramValues[WFSParameterIDs::inputOffsetX] = getParam(WFSParameterIDs::inputOffsetX);
    paramValues[WFSParameterIDs::inputOffsetY] = getParam(WFSParameterIDs::inputOffsetY);
    paramValues[WFSParameterIDs::inputOffsetZ] = getParam(WFSParameterIDs::inputOffsetZ);
    paramValues[WFSParameterIDs::inputMaxSpeedActive] = getParam(WFSParameterIDs::inputMaxSpeedActive);
    paramValues[WFSParameterIDs::inputMaxSpeed] = getParam(WFSParameterIDs::inputMaxSpeed);
    paramValues[WFSParameterIDs::inputPathModeActive] = getParam(WFSParameterIDs::inputPathModeActive);
    paramValues[WFSParameterIDs::inputHeightFactor] = getParam(WFSParameterIDs::inputHeightFactor);
    paramValues[WFSParameterIDs::inputCoordinateMode] = getParam(WFSParameterIDs::inputCoordinateMode);
    paramValues[WFSParameterIDs::inputConstraintDistance] = getParam(WFSParameterIDs::inputConstraintDistance);
    paramValues[WFSParameterIDs::inputConstraintDistanceMin] = getParam(WFSParameterIDs::inputConstraintDistanceMin);
    paramValues[WFSParameterIDs::inputConstraintDistanceMax] = getParam(WFSParameterIDs::inputConstraintDistanceMax);

    // Attenuation parameters
    paramValues[WFSParameterIDs::inputAttenuationLaw] = getParam(WFSParameterIDs::inputAttenuationLaw);
    paramValues[WFSParameterIDs::inputDistanceAttenuation] = getParam(WFSParameterIDs::inputDistanceAttenuation);
    paramValues[WFSParameterIDs::inputDistanceRatio] = getParam(WFSParameterIDs::inputDistanceRatio);
    paramValues[WFSParameterIDs::inputCommonAtten] = getParam(WFSParameterIDs::inputCommonAtten);

    // Directivity parameters
    paramValues[WFSParameterIDs::inputDirectivity] = getParam(WFSParameterIDs::inputDirectivity);
    paramValues[WFSParameterIDs::inputRotation] = getParam(WFSParameterIDs::inputRotation);
    paramValues[WFSParameterIDs::inputTilt] = getParam(WFSParameterIDs::inputTilt);
    paramValues[WFSParameterIDs::inputHFshelf] = getParam(WFSParameterIDs::inputHFshelf);

    // Live Source Tamer parameters
    paramValues[WFSParameterIDs::inputLSactive] = getParam(WFSParameterIDs::inputLSactive);
    paramValues[WFSParameterIDs::inputLSradius] = getParam(WFSParameterIDs::inputLSradius);
    paramValues[WFSParameterIDs::inputLSshape] = getParam(WFSParameterIDs::inputLSshape);
    paramValues[WFSParameterIDs::inputLSattenuation] = getParam(WFSParameterIDs::inputLSattenuation);
    paramValues[WFSParameterIDs::inputLSpeakThreshold] = getParam(WFSParameterIDs::inputLSpeakThreshold);
    paramValues[WFSParameterIDs::inputLSpeakRatio] = getParam(WFSParameterIDs::inputLSpeakRatio);
    paramValues[WFSParameterIDs::inputLSslowThreshold] = getParam(WFSParameterIDs::inputLSslowThreshold);
    paramValues[WFSParameterIDs::inputLSslowRatio] = getParam(WFSParameterIDs::inputLSslowRatio);

    // Hackoustics (Floor Reflections) parameters
    paramValues[WFSParameterIDs::inputFRactive] = getParam(WFSParameterIDs::inputFRactive);
    paramValues[WFSParameterIDs::inputFRattenuation] = getParam(WFSParameterIDs::inputFRattenuation);
    paramValues[WFSParameterIDs::inputFRlowCutActive] = getParam(WFSParameterIDs::inputFRlowCutActive);
    paramValues[WFSParameterIDs::inputFRlowCutFreq] = getParam(WFSParameterIDs::inputFRlowCutFreq);
    paramValues[WFSParameterIDs::inputFRhighShelfActive] = getParam(WFSParameterIDs::inputFRhighShelfActive);
    paramValues[WFSParameterIDs::inputFRhighShelfFreq] = getParam(WFSParameterIDs::inputFRhighShelfFreq);
    paramValues[WFSParameterIDs::inputFRhighShelfGain] = getParam(WFSParameterIDs::inputFRhighShelfGain);
    paramValues[WFSParameterIDs::inputFRhighShelfSlope] = getParam(WFSParameterIDs::inputFRhighShelfSlope);
    paramValues[WFSParameterIDs::inputFRdiffusion] = getParam(WFSParameterIDs::inputFRdiffusion);

    // Jitter
    paramValues[WFSParameterIDs::inputJitter] = getParam(WFSParameterIDs::inputJitter);

    // Array attenuation (one level per output array)
    for (const auto& arrayAtten : { WFSParameterIDs::inputArrayAtten1, WFSParameterIDs::inputArrayAtten2,
                                    WFSParameterIDs::inputArrayAtten3, WFSParameterIDs::inputArrayAtten4,
                                    WFSParameterIDs::inputArrayAtten5, WFSParameterIDs::inputArrayAtten6,
                                    WFSParameterIDs::inputArrayAtten7, WFSParameterIDs::inputArrayAtten8,
                                    WFSParameterIDs::inputArrayAtten9, WFSParameterIDs::inputArrayAtten10 })
        paramValues[arrayAtten] = getParam(arrayAtten);

    // LFO parameters
    paramValues[WFSParameterIDs::inputLFOactive] = getParam(WFSParameterIDs::inputLFOactive);
    paramValues[WFSParameterIDs::inputLFOperiod] = getParam(WFSParameterIDs::inputLFOperiod);
    paramValues[WFSParameterIDs::inputLFOphase] = getParam(WFSParameterIDs::inputLFOphase);
    paramValues[WFSParameterIDs::inputLFOshapeX] = getParam(WFSParameterIDs::inputLFOshapeX);
    paramValues[WFSParameterIDs::inputLFOshapeY] = getParam(WFSParameterIDs::inputLFOshapeY);
    paramValues[WFSParameterIDs::inputLFOshapeZ] = getParam(WFSParameterIDs::inputLFOshapeZ);
    paramValues[WFSParameterIDs::inputLFOrateX] = getParam(WFSParameterIDs::inputLFOrateX);
    paramValues[WFSParameterIDs::inputLFOrateY] = getParam(WFSParameterIDs::inputLFOrateY);
    paramValues[WFSParameterIDs::inputLFOrateZ] = getParam(WFSParameterIDs::inputLFOrateZ);
    paramValues[WFSParameterIDs::inputLFOamplitudeX] = getParam(WFSParameterIDs::inputLFOamplitudeX);
    paramValues[WFSParameterIDs::inputLFOamplitudeY] = getParam(WFSParameterIDs::inputLFOamplitudeY);
    paramValues[WFSParameterIDs::inputLFOamplitudeZ] = getParam(WFSParameterIDs::inputLFOamplitudeZ);
    paramValues[WFSParameterIDs::inputLFOphaseX] = getParam(WFSParameterIDs::inputLFOphaseX);
    paramValues[WFSParameterIDs::inputLFOphaseY] = getParam(WFSParameterIDs::inputLFOphaseY);
    paramValues[WFSParameterIDs::inputLFOphaseZ] = getParam(WFSParameterIDs::inputLFOphaseZ);
    paramValues[WFSParameterIDs::inputLFOgyrophone] = getParam(WFSParameterIDs::inputLFOgyrophone);

    // Tracking
    paramValues[WFSParameterIDs::inputTrackingActive] = getParam(WFSParameterIDs::inputTrackingActive);
    paramValues[WFSParameterIDs::inputTrackingSmooth] = getParam(WFSParameterIDs::inputTrackingSmooth);
    intParamValues[WFSParameterIDs::inputTrackingID] = getIntParam(WFSParameterIDs::inputTrackingID);

    // Sidelines
    paramValues[WFSParameterIDs::inputSidelinesActive] = getParam(WFSParameterIDs::inputSidelinesActive);
    paramValues[WFSParameterIDs::inputSidelinesFringe] = getParam(WFSParameterIDs::inputSidelinesFringe);

    // Build float/int parameter messages (,if and ,ii)
    auto messages = OSCMessageBuilder::buildRemoteChannelDump(channelId, paramValues, intParamValues);

    // Append the input name (string parameter - separate builder)
    juce::var nameVal = state.getInputParameter(channelIndex, WFSParameterIDs::inputName);
    if (nameVal.isString())
    {
        auto nameMsg = OSCMessageBuilder::buildRemoteOutputStringMessage(
            WFSParameterIDs::inputName, channelId, nameVal.toString());
        if (nameMsg.has_value())
            messages.push_back(*nameMsg);
    }

    // Append the computed "fully tracked" state so it lands in the same burst.
    {
        bool fullyTracked = isInputFullyTracked(channelIndex);
        juce::OSCMessage trackedMsg("/remoteInput/isFullyTracked");
        trackedMsg.addInt32(channelId);
        trackedMsg.addInt32(fullyTracked ? 1 : 0);
        messages.push_back(std::move(trackedMsg));
    }

    return messages;
}

void OSCManager::sendRemoteChannelDump(int channelId, int selectedOnTarget)
{
    auto messages = collectRemoteChannelDumpMessages(channelId);
    if (messages.empty())
        return;

    // Send the whole per-input dump as a small sequence of OSC bundles (one or two
    // datagrams under MTU each). This bypasses the rate limiter, which previously
    // serialized ~95 messages per input through a 50 Hz coalescing queue (~1.9 s).
    // Not here: the bundles are paced with sleeps. Of selections made on one tablet
    // faster than they can be sent, only the newest is worth sending; another
    // tablet still waits for its own.
    auto& newest = remoteChannelDumpCount[static_cast<size_t>(selectedOnTarget >= 0 ? selectedOnTarget : MAX_TARGETS)];
    const int selection = ++newest;
    remoteDumpThread.addJob([this, &newest, selection, msgs = std::move(messages)]()
    {
        for (int i = 0; i < MAX_TARGETS && selection == newest; ++i)
        {
            const auto& config = targetConfigs[static_cast<size_t>(i)];
            if (config.protocol == Protocol::Remote && config.txEnabled)
                sendMessagesAsBundles(i, msgs);
        }
    });
}

bool OSCManager::isInputFullyTracked(int channelIndex) const
{
    // Get global tracking settings
    bool globalTracking = state.getIntParameter(WFSParameterIDs::trackingEnabled) != 0;
    bool protocolEnabled = state.getIntParameter(WFSParameterIDs::trackingProtocol) != 0;

    // Get per-input tracking setting
    bool localTracking = state.getIntParameter(WFSParameterIDs::inputTrackingActive, channelIndex) != 0;

    return globalTracking && protocolEnabled && localTracking;
}

void OSCManager::sendInputFullyTrackedState(int channelId)
{
    // channelId is the permanent channel number (wire convention)
    int channelIndex = state.getSlotForChannelNumber(channelId);
    if (channelIndex < 0)
        return;

    bool fullyTracked = isInputFullyTracked(channelIndex);

    // Build OSC message: /remoteInput/isFullyTracked <channelId> <0 or 1>
    juce::OSCMessage msg("/remoteInput/isFullyTracked");
    msg.addInt32(channelId);
    msg.addInt32(fullyTracked ? 1 : 0);

    // Send to all connected Remote protocol targets
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::Remote && config.txEnabled &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
        {
            sendMessage(i, msg);
        }
    }
}

void OSCManager::sendAllTrackingStatesToRemote()
{
    int numInputs = state.getIntParameter(WFSParameterIDs::inputChannels);

    // Collect all messages first, then send directly to bypass rate limiter.
    // The rate limiter coalesces by OSC address, so bulk sends for all channels
    // would result in only the last channel's data being sent.
    std::vector<juce::OSCMessage> messages;
    messages.reserve(static_cast<size_t>(numInputs));

    for (int i = 0; i < numInputs; ++i)
    {
        // /remoteInput/isFullyTracked carries the permanent number, as the
        // single-channel sendInputFullyTrackedState does; i is only the slot,
        // and numbers have gaps and are out of slot order after a reorder.
        int channelId = state.getInputChannelNumber(i);
        bool fullyTracked = isInputFullyTracked(i);

        juce::OSCMessage msg("/remoteInput/isFullyTracked");
        msg.addInt32(channelId);
        msg.addInt32(fullyTracked ? 1 : 0);
        messages.push_back(std::move(msg));
    }

    // Send directly to all connected Remote targets
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::Remote && config.txEnabled &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
        {
            if (connections[static_cast<size_t>(i)])
            {
                for (const auto& msg : messages)
                {
                    if (connections[static_cast<size_t>(i)]->send(msg))
                    {
                        ++messagesSent;
                        logger.logSentWithDetails(i, msg, config.protocol,
                                                  config.ipAddress, config.port, config.mode);
                    }
                }
            }
        }
    }
}

void OSCManager::sendAllClusterConfigsToRemote(int targetIndex)
{
    using namespace WFSParameterIDs;
    using namespace WFSParameterDefaults;

    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
    if (!connections[static_cast<size_t>(targetIndex)])
        return;

    auto sendDirect = [this, targetIndex, &config](const juce::OSCMessage& msg)
    {
        if (connections[static_cast<size_t>(targetIndex)]->send(msg))
        {
            ++messagesSent;
            logger.logSentWithDetails(targetIndex, msg, config.protocol,
                                      config.ipAddress, config.port, config.mode);
        }
    };

    int numInputs = state.getIntParameter(inputChannels);

    for (int c = 1; c <= maxClusters; ++c)
    {
        // Send reference mode (getClusterParameter takes 1-based cluster ID)
        juce::var refModeVar = state.getClusterParameter(c, clusterReferenceMode);
        int refMode = refModeVar.isVoid() ? 0 : static_cast<int>(refModeVar);

        juce::OSCMessage msgRefMode("/cluster/referenceMode");
        msgRefMode.addInt32(c);
        msgRefMode.addInt32(refMode);
        sendDirect(msgRefMode);

        // Find tracked input for this cluster (first fully-tracked input in the cluster)
        int trackedInputId = 0;
        for (int i = 0; i < numInputs; ++i)
        {
            juce::var clusterVar = state.getInputParameter(i, inputCluster);
            int inputClusterIdx = clusterVar.isVoid() ? 0 : static_cast<int>(clusterVar);

            if (inputClusterIdx == c && isInputFullyTracked(i))
            {
                // The tablet matches this id against the ones it received on
                // /remoteInput/*, which are permanent numbers; i is only the
                // slot. The 0 "none" sentinel stays unambiguous because a live
                // slot never yields number 0.
                trackedInputId = state.getInputChannelNumber(i);
                break;
            }
        }

        juce::OSCMessage msgTracked("/cluster/trackedInput");
        msgTracked.addInt32(c);
        msgTracked.addInt32(trackedInputId);
        sendDirect(msgTracked);

        // Send input order
        juce::String inputOrder = clusterOrderAsChannelNumbers (
            state, state.getClusterParameter(c, clusterInputOrder).toString());
        if (inputOrder.isNotEmpty())
        {
            juce::OSCMessage orderMsg("/cluster/inputOrder");
            orderMsg.addInt32(c);
            orderMsg.addString(inputOrder);
            sendDirect(orderMsg);
        }
    }

}

void OSCManager::sendStageConfigToRemote()
{
    auto stageTree = state.getStageState();
    if (!stageTree.isValid())
        return;

    // Gather stage parameters
    float originX = static_cast<float>(stageTree.getProperty(WFSParameterIDs::originWidth));
    float originY = static_cast<float>(stageTree.getProperty(WFSParameterIDs::originDepth));
    float originZ = static_cast<float>(stageTree.getProperty(WFSParameterIDs::originHeight));
    float width = static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageWidth));
    float depth = static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDepth));
    float height = static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageHeight));
    int shape = static_cast<int>(stageTree.getProperty(WFSParameterIDs::stageShape));
    float diameter = static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDiameter));
    float domeElev = static_cast<float>(stageTree.getProperty(WFSParameterIDs::domeElevation));

    // Build messages (note: /inputs is sent separately in onRemoteConnected before positions)
    std::vector<juce::OSCMessage> messages;
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/originX", originX));
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/originY", originY));
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/originZ", originZ));
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/width", width));
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/depth", depth));
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/height", height));
    messages.push_back(OSCMessageBuilder::buildConfigIntMessage("/stage/shape", shape));
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/diameter", diameter));
    messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/domeElevation", domeElev));
    // Note: /inputs is sent separately in onRemoteConnected() before positions

    // Send to all Remote protocol targets that are connected
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
            targetStatuses[static_cast<size_t>(i)] == ConnectionStatus::Connected)
        {
            for (const auto& msg : messages)
                sendMessage(i, msg);
        }
    }
}

void OSCManager::sendFindDevice(const juce::String& password)
{
    // Build /findDevice message with password argument
    juce::OSCMessage msg("/findDevice");
    msg.addString(password);

    // Send to all connected REMOTE targets
    int targetsSent = 0;
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
            targetStatuses[static_cast<size_t>(i)] == ConnectionStatus::Connected)
        {
            sendMessage(i, msg);
            ++targetsSent;
        }
    }

}

void OSCManager::sendInputSamplerPlayingState(int channelId, bool playing)
{
    if (channelId < 1)
        return;

    // /remoteInput/samplerPlaying <channelId> <0|1>
    juce::OSCMessage msg("/remoteInput/samplerPlaying");
    msg.addInt32(channelId);
    msg.addInt32(playing ? 1 : 0);

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::Remote && config.txEnabled &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
        {
            sendMessage(i, msg);
        }
    }
}

void OSCManager::sendCompositeDeltaToRemote(int inputId, float deltaX, float deltaY)
{
    // Build /remoteInput/compositeDelta message: inputId (int), deltaX (float), deltaY (float)
    // Delta is the difference between composite position and target position
    juce::OSCMessage msg("/remoteInput/compositeDelta");
    msg.addInt32(inputId);
    msg.addFloat32(deltaX);
    msg.addFloat32(deltaY);

    // Send to all connected REMOTE targets
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
            targetStatuses[static_cast<size_t>(i)] == ConnectionStatus::Connected)
        {
            sendMessage(i, msg);
        }
    }
}

void OSCManager::logTCPStatus(int targetIndex, ConnectionStatus newStatus)
{
    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
    const auto where = "OSC target " + juce::String(targetIndex + 1);
    const auto address = " (" + config.ipAddress + ":" + juce::String(config.port) + ")";

    auto& drops = tcpDrops[static_cast<size_t>(targetIndex)];
    const auto now = juce::Time::getMillisecondCounter();
    if (newStatus == ConnectionStatus::Connected && drops.connectedMs == 0)
    {
        drops.connectedMs = now;
        if (drops.shortOnes > 0)
            return;     // said once it has lasted
    }
    else if (newStatus == ConnectionStatus::Disconnected)
    {
        const bool lasted = drops.connectedMs != 0 && now - drops.connectedMs > OSCConnection::lastingMs;
        drops.connectedMs = 0;
        drops.shortOnes = lasted ? 0 : drops.shortOnes + 1;
        if (drops.shortOnes == 2)
            WFSLogger::getInstance().logWarning (where + " takes the connection and closes it at once, still trying" + address);
        if (drops.shortOnes >= 2)
            return;
    }
    else if (newStatus != ConnectionStatus::Connected)
        drops = {};

    if (newStatus == ConnectionStatus::Connected)
    {
        logger.logText("Connected to target " + juce::String(targetIndex + 1) + address);
        WFSLogger::getInstance().logInfo (where + " connected" + address);
    }
    else if (newStatus == ConnectionStatus::Error)
    {
        logger.logText("Failed to connect to target " + juce::String(targetIndex + 1) + address + ", still trying");
        WFSLogger::getInstance().logWarning (where + " does not answer, still trying" + address);
    }
    else if (newStatus == ConnectionStatus::Disconnected)
    {
        WFSLogger::getInstance().logWarning (where + " disconnected" + address);
    }
}

void OSCManager::updateTargetStatus(int targetIndex, ConnectionStatus newStatus)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    targetStatuses[static_cast<size_t>(targetIndex)] = newStatus;

    // Note: For Remote protocol, stage config is sent via onRemoteConnected() after handshake

    if (onConnectionStatusChanged)
        onConnectionStatusChanged(targetIndex, newStatus);
}

//==============================================================================
// Stage Bounds
//==============================================================================

float OSCManager::getStageMinX() const
{
    auto stageTree = state.getStageState();
    if (!stageTree.isValid())
        return -10.0f;

    int shape = stageTree.getProperty(WFSParameterIDs::stageShape);
    float halfSize = (shape == 0)
        ? static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageWidth)) / 2.0f
        : static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDiameter)) / 2.0f;
    float originWidth = static_cast<float>(stageTree.getProperty(WFSParameterIDs::originWidth));
    return -halfSize - originWidth;
}

float OSCManager::getStageMaxX() const
{
    auto stageTree = state.getStageState();
    if (!stageTree.isValid())
        return 10.0f;

    int shape = stageTree.getProperty(WFSParameterIDs::stageShape);
    float halfSize = (shape == 0)
        ? static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageWidth)) / 2.0f
        : static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDiameter)) / 2.0f;
    float originWidth = static_cast<float>(stageTree.getProperty(WFSParameterIDs::originWidth));
    return halfSize - originWidth;
}

float OSCManager::getStageMinY() const
{
    auto stageTree = state.getStageState();
    if (!stageTree.isValid())
        return -5.0f;

    int shape = stageTree.getProperty(WFSParameterIDs::stageShape);
    float halfSize = (shape == 0)
        ? static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDepth)) / 2.0f
        : static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDiameter)) / 2.0f;
    float originDepth = static_cast<float>(stageTree.getProperty(WFSParameterIDs::originDepth));
    return -halfSize - originDepth;
}

float OSCManager::getStageMaxY() const
{
    auto stageTree = state.getStageState();
    if (!stageTree.isValid())
        return 5.0f;

    int shape = stageTree.getProperty(WFSParameterIDs::stageShape);
    float halfSize = (shape == 0)
        ? static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDepth)) / 2.0f
        : static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDiameter)) / 2.0f;
    float originDepth = static_cast<float>(stageTree.getProperty(WFSParameterIDs::originDepth));
    return halfSize - originDepth;
}

float OSCManager::getStageMaxZ() const
{
    auto stageTree = state.getStageState();
    if (!stageTree.isValid())
        return 5.0f;

    return static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageHeight));
}

//==============================================================================
// Constraint Application
//==============================================================================

float OSCManager::applyConstraintX(int channelIndex, float value) const
{
    juce::var constraintVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintX);
    int constraint = varToInt(constraintVar, 1);

    if (constraint != 0)
    {
        // Check if distance constraint should take precedence over rectangular X bound
        juce::var coordModeVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCoordinateMode);
        int coordMode = varToInt(coordModeVar);
        juce::var constraintDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistance);
        int constraintDist = varToInt(constraintDistVar);

        // Skip rectangular X bound in cylindrical/spherical mode when distance constraint is enabled
        if ((coordMode == 1 || coordMode == 2) && constraintDist != 0)
            return value;

        return WFSHelpers::safeClamp(getStageMinX(), getStageMaxX(), value);
    }

    return value;
}

float OSCManager::applyConstraintY(int channelIndex, float value) const
{
    juce::var constraintVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintY);
    int constraint = varToInt(constraintVar, 1);

    if (constraint != 0)
    {
        // Check if distance constraint should take precedence over rectangular Y bound
        juce::var coordModeVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCoordinateMode);
        int coordMode = varToInt(coordModeVar);
        juce::var constraintDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistance);
        int constraintDist = varToInt(constraintDistVar);

        // Skip rectangular Y bound in cylindrical/spherical mode when distance constraint is enabled
        if ((coordMode == 1 || coordMode == 2) && constraintDist != 0)
            return value;

        return WFSHelpers::safeClamp(getStageMinY(), getStageMaxY(), value);
    }

    return value;
}

float OSCManager::applyConstraintZ(int channelIndex, float value) const
{
    juce::var constraintVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintZ);
    int constraint = varToInt(constraintVar, 1);

    if (constraint != 0)
    {
        // Check if distance constraint should take precedence over rectangular Z bound
        juce::var coordModeVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCoordinateMode);
        int coordMode = varToInt(coordModeVar);
        juce::var constraintDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistance);
        int constraintDist = varToInt(constraintDistVar);

        // Skip rectangular Z bound in spherical mode when distance constraint is enabled
        if (coordMode == 2 && constraintDist != 0)
            return value;

        return WFSHelpers::safeClamp(0.0f, getStageMaxZ(), value);
    }

    return value;
}

void OSCManager::applyConstraintDistance(int channelIndex, float& x, float& y, float& z) const
{
    // Get coordinate mode
    juce::var coordModeVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCoordinateMode);
    int coordMode = varToInt(coordModeVar);

    // Only apply in Cylindrical (1) or Spherical (2) modes
    if (coordMode != 1 && coordMode != 2)
        return;

    // Check if distance constraint is enabled
    juce::var constraintDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistance);
    int constraintDist = varToInt(constraintDistVar);
    if (constraintDist == 0)
        return;

    // Get min/max distance values
    juce::var minDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistanceMin);
    juce::var maxDistVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputConstraintDistanceMax);
    float minDist = varToFloat(minDistVar, 0.0f);
    float maxDist = varToFloat(maxDistVar, 50.0f);

    // Calculate current distance
    float currentDist;
    if (coordMode == 1)  // Cylindrical: radial distance in XY plane
        currentDist = std::sqrt(x * x + y * y);
    else  // Spherical: full 3D distance
        currentDist = std::sqrt(x * x + y * y + z * z);

    // Avoid division by zero
    if (currentDist < 0.0001f)
        currentDist = 0.0001f;

    float targetDist = WFSHelpers::safeClamp(minDist, maxDist, currentDist);

    if (!juce::approximatelyEqual(currentDist, targetDist))
    {
        float scale = targetDist / currentDist;
        if (coordMode == 1)  // Cylindrical: scale X, Y only
        {
            x *= scale;
            y *= scale;
        }
        else  // Spherical: scale X, Y, Z
        {
            x *= scale;
            y *= scale;
            z *= scale;
        }
    }
}

//==============================================================================
// Remote Handshake/Heartbeat Methods
//==============================================================================

void OSCManager::sendRemotePing(int targetIndex)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];
    int seqNum = remoteState.nextSequenceNumber++;
    remoteState.pendingSequenceNumber = seqNum;

    // v2 ping: sequence + our protocol version so the tablet can flag a mismatch.
    juce::OSCMessage msg("/remote/ping");
    msg.addInt32(seqNum);
    msg.addInt32(kRemoteProtocolVersion);
    sendMessage(targetIndex, msg);
    sendRemotePair(targetIndex);
}

void OSCManager::sendRemotePair(int targetIndex)
{
    // Only a processor that is half of a pair says it: a tablet that hears
    // nothing of the kind has one processor, as before
    if (pairForRemotes.role.isEmpty() || targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    juce::OSCMessage msg("/remote/pair");
    msg.addString(pairForRemotes.role);
    msg.addString(pairForRemotes.state);
    msg.addInt32(pairForRemotes.linked ? 1 : 0);
    msg.addInt32(pairForRemotes.inStep);
    msg.addString(pairForRemotes.alarm);
    sendMessage(targetIndex, msg);
}

void OSCManager::setPairForRemotes(const juce::String& role, const juce::String& state, bool linked, int inStep,
                                   const juce::String& alarm)
{
    const PairForRemotes now { role, state, alarm.substring (0, 300), linked, juce::jlimit (-1, 1, inStep) };
    if (now == pairForRemotes)
        return;

    pairForRemotes = now;

    // On a change, to every tablet that is there (the others get it with their next ping)
    for (int i = 0; i < MAX_TARGETS; ++i)
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote
            && remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
            sendRemotePair(i);
}

void OSCManager::sendRemoteHeartbeat(int targetIndex)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];
    int seqNum = remoteState.nextSequenceNumber++;
    remoteState.pendingSequenceNumber = seqNum;

    juce::OSCMessage msg("/remote/heartbeat");
    msg.addInt32(seqNum);
    sendMessage(targetIndex, msg);
    sendRemotePair(targetIndex);
}

void OSCManager::handleRemotePong(int targetIndex, int sequenceNumber, int remoteVersion)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];

    // Validate sequence number
    if (sequenceNumber != remoteState.pendingSequenceNumber)
    {
        DBG("OSCManager: Received /remote/pong with unexpected seq=" << sequenceNumber
            << " (expected " << remoteState.pendingSequenceNumber << ")");
        return;
    }

    remoteState.lastPongReceivedTime = sinceStartMs();
    remoteState.pingAttemptsWhileConnecting = 0;
    remoteState.stallNotified = false;
    remoteState.reportedProtocolVersion = remoteVersion;

    if (remoteState.phase == RemoteConnectionState::Phase::Connecting)
    {
        bool isReconnection = remoteState.wasConnectedBefore;
        remoteState.phase = RemoteConnectionState::Phase::Connected;
        remoteState.wasConnectedBefore = true;

        // Update target status to trigger onConnectionStatusChanged callback
        updateTargetStatus(targetIndex, ConnectionStatus::Connected);

        // Version check: warn (don't block) on mismatch. Fired on every connect so
        // the UI flag survives reconnect cycles (the status-changed callback clears
        // it on each new connection attempt).
        if (remoteVersion != kRemoteProtocolVersion)
        {
            DBG("OSCManager: Remote target " << targetIndex << " speaks protocol v"
                << remoteVersion << ", expected v" << kRemoteProtocolVersion);
            if (onRemoteProtocolMismatch)
                onRemoteProtocolMismatch(targetIndex, remoteVersion, kRemoteProtocolVersion);
        }

        onRemoteConnected(targetIndex, isReconnection);
    }

}

void OSCManager::handleRemoteHeartbeatAck(int targetIndex, int sequenceNumber)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];

    // Validate sequence number
    if (sequenceNumber != remoteState.pendingSequenceNumber)
    {
        DBG("OSCManager: Received /remote/heartbeatAck with unexpected seq=" << sequenceNumber);
        return;
    }

    remoteState.lastPongReceivedTime = sinceStartMs();
}

void OSCManager::onRemoteConnected(int targetIndex, bool /*isReconnection*/)
{
    DBG("OSCManager: Remote target " << targetIndex << " connected");

    // The state dump below hands the tablet a number-keyed snapshot it caches for
    // the session, and the protocol has no "the channels were renumbered" message
    // to correct it — every control on the tablet would keep writing to whatever
    // channel used to hold that number. A machine that holds hands it nothing:
    // its numbers are latched with the dump it sends the day the hold ends.
    if (! pairHolding.load())
        state.markChannelNumbersUserOwned("Remote client handshake");

    // Any pin belongs to the previous session; the tablet re-sends it on reconnect.
    remoteStates[static_cast<size_t>(targetIndex)].pinnedVisChannel = 0;
    remoteStates[static_cast<size_t>(targetIndex)].maybeOnInputOne = true;

    // Delay the initial state dump to let the connection stabilize
    juce::Timer::callAfterDelay(500, [this, targetIndex]()
    {
        // Verify the target is still connected before sending
        auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];
        if (remoteState.phase != RemoteConnectionState::Phase::Connected)
            return;

        // A machine that holds keeps the handshake and sends no state: the
        // tablet has the sending machine's. It gets this one's whole state the
        // day the hold ends (startTargetsAfterHold).
        if (pairHolding.load())
            return;

        dumpToRemote(targetIndex);
    });
}

void OSCManager::dumpToRemote(int targetIndex)
{
    state.markChannelNumbersUserOwned("Remote client handshake");   // see onRemoteConnected

    // Collect all state messages on the message thread (safe to read ValueTree),
    // then send them on a background thread as a sequence of OSC bundles. Each
    // bundle stays under typical Ethernet MTU so the receiver gets atomic chunks
    // of state instead of ~2,350 individual datagrams trickled at 2,000/sec.
    auto messages = collectStateDumpMessages(targetIndex);
    remoteDumpThread.addJob([this, targetIndex, msgs = std::move(messages)]()
    {
        sendMessagesAsBundles(targetIndex, msgs);
        juce::MessageManager::callAsync([this, targetIndex]()
        {
            if (onRemoteConnectionReady)
                onRemoteConnectionReady(targetIndex);
        });
    });
}

void OSCManager::onRemoteDisconnected(int targetIndex)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    auto& remoteState = remoteStates[static_cast<size_t>(targetIndex)];
    remoteState.phase = RemoteConnectionState::Phase::Disconnected;
    remoteState.pinnedVisChannel = 0;
    forgetClusterGesturesOf(targetIndex);   // their end would have come from there

    DBG("OSCManager: Remote target " << targetIndex << " disconnected");

    // Optionally send disconnect message (best effort, may not arrive)
    juce::OSCMessage msg("/remote/disconnect");
    sendMessage(targetIndex, msg);
}

void OSCManager::resendStateToRemoteTargets()
{
    // Collect and send the full state dump to all connected Remote targets, packed
    // into OSC bundles (single UDP datagram each, under MTU). Background thread
    // keeps the message thread responsive while bundles stream out.
    // The dump opens with /remote/channelList, so the config reload that brings us
    // here re-seeds the tablet's channel inventory along with everything else —
    // this path must not depend on the de-spam guard in sendRemoteChannelList.
    if (pairHolding.load())
        return;     // nothing to collect for: the dump after the hold is whole

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
        {
            auto messages = collectStateDumpMessages(i);
            remoteDumpThread.addJob([this, i, msgs = std::move(messages)]()
            {
                sendMessagesAsBundles(i, msgs);
                // The dump carries the vis config only; follow it with the
                // selection and rows (see resendChannelsToRemote).
                notifyRemoteVisRefreshAsync(i);
            });
        }
    }
}

void OSCManager::resendChannelsToRemote(int targetIndex, std::vector<int> channelIds)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;
    if (targetConfigs[static_cast<size_t>(targetIndex)].protocol != Protocol::Remote ||
        remoteStates[static_cast<size_t>(targetIndex)].phase != RemoteConnectionState::Phase::Connected)
        return;

    if (pairHolding.load())
        return;     // asked of a machine that holds: the sending one answers

    // Empty list means "resend everything" (full dump). Otherwise resend only the
    // requested channels' per-input messages. Collect on the message thread (safe
    // ValueTree read), send on a background thread as paced bundles.
    const bool fullDump = channelIds.empty();

    // A sender asking faster than it can be answered gets what is on its way
    auto& waiting = remoteResendsWaiting[static_cast<size_t>(targetIndex)];
    if (waiting >= 4)
        return;
    ++waiting;

    auto messages = fullDump ? collectStateDumpMessages(targetIndex)
                             : collectChannelDumpMessages(channelIds);
    remoteDumpThread.addJob([this, targetIndex, fullDump, msgs = std::move(messages)]()
    {
        sendMessagesAsBundles(targetIndex, msgs);
        --remoteResendsWaiting[static_cast<size_t>(targetIndex)];
        // A full dump carries the vis config but no selection or rows, so a
        // tablet that had lost the connect-time vis burst kept blank bars
        // through every resync. Follow it with the whole vis state; a
        // per-channel resend carries no vis data and needs none.
        if (fullDump)
            notifyRemoteVisRefreshAsync(targetIndex);
    });
}

void OSCManager::notifyRemoteVisRefreshAsync(int targetIndex)
{
    // Not onRemoteConnectionReady: that one also resends every composite
    // delta. Raw `this`, the same lifetime assumption as the connect-time
    // dump thread's post in onRemoteConnected.
    juce::MessageManager::callAsync([this, targetIndex]()
    {
        if (onRemoteVisRefreshRequested)
            onRemoteVisRefreshRequested(targetIndex, -1);
    });
}

void OSCManager::sendAllInputPositionsToRemote(int targetIndex)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    // Verify target is connected
    if (!connections[static_cast<size_t>(targetIndex)])
        return;

    // Collected here on the message thread (tree reads), sent below as paced
    // bundles from a background thread, like the dumps. This went out as one
    // datagram per message, back to back — eight per channel, every channel, on
    // every input-count change — and the /remote/channelList push that follows
    // the change was the tail of that burst, the first thing a busy or
    // power-saving tablet's Wi-Fi drops. Bundles bypass the rate limiter too,
    // which is critical here: it coalesces by address, so it would keep only
    // the last channel of each.
    std::vector<juce::OSCMessage> messages;
    auto sendDirect = [&messages](const juce::OSCMessage& msg) { messages.push_back(msg); };

    // Get number of input channels
    auto ioTree = state.getIOState();
    int numInputs = ioTree.isValid()
        ? static_cast<int>(ioTree.getProperty(WFSParameterIDs::inputChannels))
        : 8;

    // Send data for each input channel
    for (int channelIndex = 0; channelIndex < numInputs; ++channelIndex)
    {
        int channelId = state.getInputChannelNumber(channelIndex);  // permanent number on the wire

        // Get and send input name
        juce::var nameVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputName);
        if (nameVar.isString())
        {
            juce::OSCMessage msgName("/remoteInput/inputName");
            msgName.addInt32(channelId);
            msgName.addString(nameVar.toString());
            sendDirect(msgName);
        }

        // Get position values
        juce::var posXVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionX);
        juce::var posYVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionY);
        juce::var posZVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputPositionZ);

        // Use var's built-in conversion which handles both int and double types
        // (XML loading may store integer values like "3" as int, not double)
        float posX = varToFloat(posXVar);
        float posY = varToFloat(posYVar);
        float posZ = varToFloat(posZVar);

        // Build and send position messages
        juce::OSCMessage msgX("/remoteInput/positionX");
        msgX.addInt32(channelId);
        msgX.addFloat32(posX);
        sendDirect(msgX);

        juce::OSCMessage msgY("/remoteInput/positionY");
        msgY.addInt32(channelId);
        msgY.addFloat32(posY);
        sendDirect(msgY);

        juce::OSCMessage msgZ("/remoteInput/positionZ");
        msgZ.addInt32(channelId);
        msgZ.addFloat32(posZ);
        sendDirect(msgZ);

        // Get and send offset values
        juce::var offXVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputOffsetX);
        juce::var offYVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputOffsetY);
        juce::var offZVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputOffsetZ);

        float offX = varToFloat(offXVar);
        float offY = varToFloat(offYVar);
        float offZ = varToFloat(offZVar);

        juce::OSCMessage msgOffX("/remoteInput/offsetX");
        msgOffX.addInt32(channelId);
        msgOffX.addFloat32(offX);
        sendDirect(msgOffX);

        juce::OSCMessage msgOffY("/remoteInput/offsetY");
        msgOffY.addInt32(channelId);
        msgOffY.addFloat32(offY);
        sendDirect(msgOffY);

        juce::OSCMessage msgOffZ("/remoteInput/offsetZ");
        msgOffZ.addInt32(channelId);
        msgOffZ.addFloat32(offZ);
        sendDirect(msgOffZ);

        // Get and send cluster assignment as int
        juce::var clusterVar = state.getInputParameter(channelIndex, WFSParameterIDs::inputCluster);
        int clusterValue = clusterVar.isVoid() ? 0 : static_cast<int>(clusterVar);
        juce::OSCMessage msgCluster("/remoteInput/cluster");
        msgCluster.addInt32(channelId);
        msgCluster.addInt32(clusterValue);
        sendDirect(msgCluster);
    }

    remoteDumpThread.addJob([this, targetIndex, msgs = std::move(messages)]()
    {
        sendMessagesAsBundles(targetIndex, msgs);
    });
}

void OSCManager::sendAllInputParametersToRemote(int targetIndex)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;

    if (!connections[static_cast<size_t>(targetIndex)])
        return;

    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
    const auto& remoteMap = OSCMessageRouter::getRemoteAddressMap();

    int numInputs = state.getIntParameter(WFSParameterIDs::inputChannels);

    // Parameters already sent by sendAllInputPositionsToRemote — skip to avoid duplication
    auto isAlreadySent = [](const juce::String& name) {
        return name == "positionX" || name == "positionY" || name == "positionZ"
            || name == "offsetX"   || name == "offsetY"   || name == "offsetZ"
            || name == "cluster"   || name == "inputName";
    };

    // Collect all messages first, then send directly to bypass rate limiter.
    // The rate limiter coalesces by OSC address, so bulk sends for all channels
    // would result in only the last channel's data being sent.
    std::vector<juce::OSCMessage> messages;

    for (int ch = 0; ch < numInputs; ++ch)
    {
        int channelId = state.getInputChannelNumber(ch);  // permanent number on the wire

        for (const auto& [paramName, paramId] : remoteMap)
        {
            if (isAlreadySent(paramName))
                continue;

            juce::var value = state.getInputParameter(ch, paramId);
            if (value.isVoid())
                continue;

            juce::OSCMessage msg("/remoteInput/" + paramName);
            msg.addInt32(channelId);

            // Int-ness comes from the PARAMETER, not from the var: after a load
            // every stored value is a string, so this flipped the OSC type tag
            // from 'i' to 'f' for every integer parameter in the dump.
            const auto bounds = WFSNetwork::getBounds (paramId);
            if (bounds && bounds->isInt)
                msg.addInt32(varToInt(value));
            else
                msg.addFloat32(varToFloat(value));

            messages.push_back(std::move(msg));
        }
    }

    // Send directly to target, bypassing rate limiter
    if (connections[static_cast<size_t>(targetIndex)])
    {
        for (const auto& msg : messages)
        {
            if (connections[static_cast<size_t>(targetIndex)]->send(msg))
            {
                ++messagesSent;
                logger.logSentWithDetails(targetIndex, msg, config.protocol,
                                          config.ipAddress, config.port, config.mode);
            }
        }
    }

}

void OSCManager::appendInputMessages(std::vector<juce::OSCMessage>& messages, int ch)
{
    const int channelId = state.getInputChannelNumber(ch);  // permanent number on the wire

    // Name
    juce::var nameVar = state.getInputParameter(ch, WFSParameterIDs::inputName);
    if (nameVar.isString())
    {
        juce::OSCMessage msg("/remoteInput/inputName");
        msg.addInt32(channelId);
        msg.addString(nameVar.toString());
        messages.push_back(std::move(msg));
    }

    // Position + offset
    auto addPosMsg = [&](const char* addr, float val) {
        juce::OSCMessage msg(addr);
        msg.addInt32(channelId);
        msg.addFloat32(val);
        messages.push_back(std::move(msg));
    };

    addPosMsg("/remoteInput/positionX", varToFloat(state.getInputParameter(ch, WFSParameterIDs::inputPositionX)));
    addPosMsg("/remoteInput/positionY", varToFloat(state.getInputParameter(ch, WFSParameterIDs::inputPositionY)));
    addPosMsg("/remoteInput/positionZ", varToFloat(state.getInputParameter(ch, WFSParameterIDs::inputPositionZ)));
    addPosMsg("/remoteInput/offsetX",   varToFloat(state.getInputParameter(ch, WFSParameterIDs::inputOffsetX)));
    addPosMsg("/remoteInput/offsetY",   varToFloat(state.getInputParameter(ch, WFSParameterIDs::inputOffsetY)));
    addPosMsg("/remoteInput/offsetZ",   varToFloat(state.getInputParameter(ch, WFSParameterIDs::inputOffsetZ)));

    // Cluster assignment
    juce::var clusterVar = state.getInputParameter(ch, WFSParameterIDs::inputCluster);
    int clusterValue = clusterVar.isVoid() ? 0 : static_cast<int>(clusterVar);
    juce::OSCMessage msgCluster("/remoteInput/cluster");
    msgCluster.addInt32(channelId);
    msgCluster.addInt32(clusterValue);
    messages.push_back(std::move(msgCluster));

    // Tracking state
    juce::OSCMessage msgTracked("/remoteInput/isFullyTracked");
    msgTracked.addInt32(channelId);
    msgTracked.addInt32(isInputFullyTracked(ch) ? 1 : 0);
    messages.push_back(std::move(msgTracked));

    // All other per-input parameters (everything in the remote map not already sent above)
    const auto& remoteMap = OSCMessageRouter::getRemoteAddressMap();
    auto isAlreadySent = [](const juce::String& name) {
        return name == "positionX" || name == "positionY" || name == "positionZ"
            || name == "offsetX"   || name == "offsetY"   || name == "offsetZ"
            || name == "cluster"   || name == "inputName";
    };

    for (const auto& [paramName, paramId] : remoteMap)
    {
        if (isAlreadySent(paramName))
            continue;

        juce::var value = state.getInputParameter(ch, paramId);
        if (value.isVoid())
            continue;

        juce::OSCMessage msg("/remoteInput/" + paramName);
        msg.addInt32(channelId);

        // Int-ness comes from the PARAMETER, not from the var: after a load
        // every stored value is a string, so this flipped the OSC type tag
        // from 'i' to 'f' for every integer parameter in the dump.
        const auto bounds = WFSNetwork::getBounds (paramId);
        if (bounds && bounds->isInt)
            msg.addInt32(varToInt(value));
        else
            msg.addFloat32(varToFloat(value));

        messages.push_back(std::move(msg));
    }
}

std::vector<juce::OSCMessage> OSCManager::collectChannelDumpMessages(const std::vector<int>& channelIds)
{
    std::vector<juce::OSCMessage> messages;

    for (int channelId : channelIds)
    {
        // channelIds are permanent channel numbers from the remote's resend
        // request; resolve each to its slot (gaps possible after deletions)
        const int ch = state.getSlotForChannelNumber(channelId);
        if (ch < 0)
            continue;
        appendInputMessages(messages, ch);
    }

    return messages;
}

std::vector<juce::OSCMessage> OSCManager::collectStateDumpMessages(int targetIndex)
{
    std::vector<juce::OSCMessage> messages;

    const int dumpSeq = nextDumpSequence++;

    // Carries every channel whole, so a per-channel push still pending for this
    // target is redundant (see sendRemoteChannelList).
    if (targetIndex >= 0 && targetIndex < MAX_TARGETS)
        ++fullDumpsCollected[static_cast<size_t>(targetIndex)];

    // --- /inputs ---
    auto ioTree = state.getIOState();
    int numInputs = ioTree.isValid()
        ? static_cast<int>(ioTree.getProperty(WFSParameterIDs::inputChannels))
        : 8;

    // --- Start-of-dump marker ---
    // First message: announces a fresh full dump so the tablet resets its
    // completeness tracking for this cycle (its previous dump's bookkeeping would
    // otherwise mask channels lost in transit during a project-load re-dump).
    {
        juce::OSCMessage begin ("/remote/dumpBegin");
        begin.addInt32 (dumpSeq);
        begin.addInt32 (numInputs);
        messages.push_back (std::move (begin));
    }

    messages.push_back(OSCMessageBuilder::buildConfigIntMessage("/inputs", numInputs));

    // --- Channel inventory (protocol v4) ---
    // Third message, ahead of everything per-channel: the count above says how
    // many channels exist but not WHICH, and the per-channel messages that follow
    // are addressed by permanent number. A tablet that enumerated 1..count would
    // spend this dump asking for numbers that were deleted and discarding the
    // ones numbered above the count. Sent unconditionally — a v3 tablet drops the
    // unknown address at its catch-all.
    {
        auto payload = buildRemoteChannelListPayload();

        // Re-seeding the de-spam cache is what keeps its invariant true: it may
        // only ever suppress a repeat of what the remotes already hold, and this
        // dump is what they will hold. Project load and snapshot recall reach the
        // remotes through here alone (handleConfigReloaded never runs the count-
        // change path), so without this write the cache would keep asserting the
        // pre-load inventory and silently swallow the next structural edit that
        // happened to land on that same shape.
        lastChannelListPayload = payload;

        buildRemoteChannelListMessages(messages, payload);
    }

    // --- Stage config ---
    auto stageTree = state.getStageState();
    if (stageTree.isValid())
    {
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/originX",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::originWidth))));
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/originY",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::originDepth))));
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/originZ",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::originHeight))));
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/width",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageWidth))));
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/depth",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDepth))));
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/height",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageHeight))));
        messages.push_back(OSCMessageBuilder::buildConfigIntMessage("/stage/shape",
            static_cast<int>(stageTree.getProperty(WFSParameterIDs::stageShape))));
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/diameter",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDiameter))));
        messages.push_back(OSCMessageBuilder::buildConfigFloatMessage("/stage/domeElevation",
            static_cast<float>(stageTree.getProperty(WFSParameterIDs::domeElevation))));
    }

    // --- Cluster configs ---
    {
        using namespace WFSParameterIDs;
        using namespace WFSParameterDefaults;

        for (int c = 1; c <= maxClusters; ++c)
        {
            juce::var refModeVar = state.getClusterParameter(c, clusterReferenceMode);
            int refMode = refModeVar.isVoid() ? 0 : static_cast<int>(refModeVar);

            juce::OSCMessage msgRefMode("/cluster/referenceMode");
            msgRefMode.addInt32(c);
            msgRefMode.addInt32(refMode);
            messages.push_back(std::move(msgRefMode));

            int trackedInputId = 0;
            for (int i = 0; i < numInputs; ++i)
            {
                juce::var clusterVar = state.getInputParameter(i, inputCluster);
                int inputClusterIdx = clusterVar.isVoid() ? 0 : static_cast<int>(clusterVar);
                if (inputClusterIdx == c && isInputFullyTracked(i))
                {
                    // Must agree with the live path in
                    // sendAllClusterConfigsToRemote: /cluster/trackedInput
                    // carries the permanent number the tablet also sees on
                    // /remoteInput/*, not the slot.
                    trackedInputId = state.getInputChannelNumber(i);
                    break;
                }
            }

            juce::OSCMessage msgTracked("/cluster/trackedInput");
            msgTracked.addInt32(c);
            msgTracked.addInt32(trackedInputId);
            messages.push_back(std::move(msgTracked));

            juce::String inputOrder = clusterOrderAsChannelNumbers (
                state, state.getClusterParameter(c, clusterInputOrder).toString());
            if (inputOrder.isNotEmpty())
            {
                juce::OSCMessage orderMsg("/cluster/inputOrder");
                orderMsg.addInt32(c);
                orderMsg.addString(inputOrder);
                messages.push_back(std::move(orderMsg));
            }
        }
    }

    // --- Cluster LFO active states ---
    {
        using namespace WFSParameterIDs;

        for (int c = 1; c <= WFSParameterDefaults::maxClusters; ++c)
        {
            auto lfoSection = state.getClusterLFOSection (c);
            int active = lfoSection.isValid()
                ? static_cast<int> (lfoSection.getProperty (clusterLFOactive, 0)) : 0;

            juce::OSCMessage msg ("/remote/cluster/lfoActive");
            msg.addInt32 (c);
            msg.addInt32 (active);
            messages.push_back (std::move (msg));
        }
    }

    // --- Array mutes (session state, still v4) ---
    messages.push_back (buildRemoteArrayMuteMessage());

    // --- Cluster LFO presets ---
    {
        using namespace WFSParameterIDs;

        auto presets = state.getClusterLFOPresetsSection();
        int numPresets = presets.getNumChildren();

        juce::OSCMessage cntMsg ("/remote/cluster/presetCount");
        cntMsg.addInt32 (numPresets);
        messages.push_back (std::move (cntMsg));

        const juce::Identifier shapeIds[] = {
            clusterLFOshapeX, clusterLFOshapeY, clusterLFOshapeZ,
            clusterLFOshapeRot, clusterLFOshapeScale
        };

        for (int p = 0; p < numPresets; ++p)
        {
            auto preset = presets.getChild (p);
            int presetNumber = p + 1;

            // Name
            juce::String presetName = preset.getProperty (clusterLFOPresetName, "").toString();
            {
                juce::OSCMessage msg ("/remote/cluster/presetName");
                msg.addInt32 (presetNumber);
                msg.addString (presetName);
                messages.push_back (std::move (msg));
            }

            // Populated + per-axis automation bitmask (X=1 Y=2 Z=4 R=8 S=16)
            bool populated = false;
            int axesBitmask = 0;
            for (int axis = 0; axis < 5; ++axis)
            {
                if (static_cast<int> (preset.getProperty (shapeIds[axis], 0)) != 0)
                {
                    populated = true;
                    axesBitmask |= (1 << axis);
                }
            }
            {
                juce::OSCMessage msg ("/remote/cluster/presetPopulated");
                msg.addInt32 (presetNumber);
                msg.addInt32 (populated ? 1 : 0);
                messages.push_back (std::move (msg));
            }
            {
                juce::OSCMessage msg ("/remote/cluster/presetAxes");
                msg.addInt32 (presetNumber);
                msg.addInt32 (axesBitmask);
                messages.push_back (std::move (msg));
            }
        }
    }

    // --- Per-input parameters (name, positions, offsets, cluster, tracking, all others) ---
    for (int ch = 0; ch < numInputs; ++ch)
        appendInputMessages(messages, ch);

    // --- Pad configuration (for remote XY pads) ---
    {
        juce::OSCMessage padEnabled ("/remote/pad/enabled");
        padEnabled.addInt32 (cachedPadConfig.enabled ? 1 : 0);
        messages.push_back (std::move (padEnabled));

        if (cachedPadConfig.enabled)
        {
            juce::OSCMessage grid ("/remote/pad/gridLayout");
            grid.addInt32 (cachedPadConfig.gridCols);
            grid.addInt32 (cachedPadConfig.gridRows);
            messages.push_back (std::move (grid));

            juce::OSCMessage sens ("/remote/pad/sensitivity");
            sens.addFloat32 (cachedPadConfig.sensitivity);
            messages.push_back (std::move (sens));

            int totalPads = cachedPadConfig.gridCols * cachedPadConfig.gridRows;
            for (int z = 0; z < totalPads; ++z)
            {
                juce::OSCMessage cfg ("/remote/pad/zoneConfig");
                cfg.addInt32 (z);
                auto it = cachedPadConfig.zoneToInput.find (z);
                if (it != cachedPadConfig.zoneToInput.end())
                {
                    float hue = std::fmod (static_cast<float> (it->second) * 0.13f, 1.0f);
                    auto colour = juce::Colour::fromHSV (hue, 0.7f, 0.9f, 1.0f);
                    cfg.addInt32 (state.getInputChannelNumber (it->second));  // permanent number on the wire
                    cfg.addInt32 (static_cast<int> (colour.getRed()));
                    cfg.addInt32 (static_cast<int> (colour.getGreen()));
                    cfg.addInt32 (static_cast<int> (colour.getBlue()));
                }
                else
                {
                    cfg.addInt32 (0);
                    cfg.addInt32 (80);
                    cfg.addInt32 (80);
                    cfg.addInt32 (80);
                }
                messages.push_back (std::move (cfg));
            }

            juce::OSCMessage cnt ("/remote/pad/zoneCount");
            cnt.addInt32 (totalPads);
            messages.push_back (std::move (cnt));
        }
    }

    // --- Selected-channel detailed dump ---
    // The per-input block above carries names/positions plus the remote address-map
    // params; finish with the full ~80-message detailed dump of the currently
    // selected channel. Both sides default their selection to channel 1 and the
    // tablet only re-requests a channel when the operator taps it — which never
    // happens for the already-selected default — so without this, channel 1 is the
    // one channel that can't recover from load-time loss. Costs ~3 bundles.
    {
        auto selectedMessages = collectRemoteChannelDumpMessages(remoteStates[static_cast<size_t>(targetIndex)].selectedChannel);
        messages.insert(messages.end(),
                        std::make_move_iterator(selectedMessages.begin()),
                        std::make_move_iterator(selectedMessages.end()));
        if (const auto& remote = remoteStates[static_cast<size_t>(targetIndex)]; remote.maybeOnInputOne && remote.selectedChannel != 1)
        {
            auto ofInputOne = collectRemoteChannelDumpMessages(1);
            messages.insert(messages.end(), std::make_move_iterator(ofInputOne.begin()), std::make_move_iterator(ofInputOne.end()));
        }
    }

    // --- Visualisation config (protocol v3) ---
    // Channel counts + per-output array assignments for the Visualisation tab.
    // Also re-sent alongside every visualisation update by MainComponent, but
    // riding the dump means /remote/requestResync re-delivers it too — the
    // one-shot connect-time send proved lossy on congested Wi-Fi (the tablet
    // otherwise sits on "waiting for data" forever).
    // Counts MUST come from the child-count accessors, not the Config/IO
    // properties: in sessions saved by older versions the properties drift
    // from the actual channel trees (see getNumReverbChannels), and a dump
    // announcing e.g. 0 outputs makes the tablet clear its rows and wedge on
    // "waiting for data" — while the per-update config (child counts) fights
    // it back, flip-flopping on every resync.
    buildRemoteVisConfigMessages(messages,
                                 state.getNumOutputChannels(),
                                 state.getNumReverbChannels());

    // --- Tablet map: speakers + drawn shapes (additive, still v4) ---
    // Refreshed first so the dump carries the current revision; a change found
    // here still goes to the other tablets through the flush timer.
    remoteMapPendingBroadcast |= refreshRemoteMapPayload();
    buildRemoteMapMessages(messages, RemoteMapGeometry::maskSpeakers | RemoteMapGeometry::maskShapes);

    // --- End-of-dump marker ---
    // Last message: tells the tablet the dump is finished and how many channels to
    // expect, so it can verify completeness and re-request any channels lost in
    // transit. Carries the dump sequence so the tablet can detect a lost dumpBegin.
    {
        juce::OSCMessage done ("/remote/stateComplete");
        done.addInt32 (numInputs);
        done.addInt32 (dumpSeq);
        messages.push_back (std::move (done));
    }

    return messages;
}

int OSCManager::findRemoteTargetByIP(const juce::String& senderIP) const
{
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::Remote && config.txEnabled)
        {
            // Match against the target's configured IP, or the one its name stands for
            if (config.ipAddress == senderIP
                || (connections[static_cast<size_t>(i)] != nullptr
                    && connections[static_cast<size_t>(i)]->isAddressOf(config.ipAddress, senderIP)))
                return i;
        }
    }
    return -1;
}

void OSCManager::sendInputPositionXYToRemote(int channelId, float x, float y)
{
    // Build combined XY message: /remoteInput/positionXY <channelId:i> <x:f> <y:f>
    juce::OSCMessage msg("/remoteInput/positionXY");
    msg.addInt32(channelId);
    msg.addFloat32(x);
    msg.addFloat32(y);

    // Send directly to all connected Remote targets, bypassing rate limiter
    // This ensures immediate position updates for smooth movement.
    // Since we're already batching X+Y into a single message, the message rate
    // is already reduced by half, making rate limiting unnecessary here.
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::Remote &&
            config.txEnabled &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
        {
            // Skip the tablet this came from (loop prevention)
            if (isWhereItCameFrom (i))
                continue;

            // Send directly through connection, bypassing rate limiter for zero latency
            if (connections[static_cast<size_t>(i)])
            {
                if (connections[static_cast<size_t>(i)]->send(msg))
                {
                    ++messagesSent;
                    logger.logSentWithDetails(i, msg, config.protocol,
                                              config.ipAddress, config.port, config.mode);
                }
            }
        }
    }
}

void OSCManager::sendClusterMembersBundle(int clusterId)
{
    if (clusterId <= 0 || clusterId > 10)
        return;

    int numInputs = state.getIntParameter(WFSParameterIDs::inputChannels);

    juce::OSCBundle bundle;
    for (int i = 0; i < numInputs; ++i)
    {
        juce::var cv = state.getInputParameter(i, WFSParameterIDs::inputCluster);
        int memberCluster = varToInt(cv);
        if (memberCluster != clusterId)
            continue;

        float posX = varToFloat(state.getInputParameter(i, WFSParameterIDs::inputPositionX));
        float posY = varToFloat(state.getInputParameter(i, WFSParameterIDs::inputPositionY));

        juce::OSCMessage msg("/remoteInput/positionXY");
        // Same address as the single-channel sendInputPositionXYToRemote, whose
        // caller passes a permanent number; i is only the slot, and the two
        // coincide only while the list is dense and unreordered.
        msg.addInt32(state.getInputChannelNumber(i));
        msg.addFloat32(posX);
        msg.addFloat32(posY);
        bundle.addElement(msg);
    }

    if (bundle.size() == 0)
        return;

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::Remote &&
            config.txEnabled &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
        {
            // Callers must release any Remote ScopedIncomingProtocol before
            // invoking (see applyPendingClusterMove); a member echo skipped here
            // would be silently lost because the flush timer has already drained
            // its dirty flag by the time this runs.
            jassert (incomingProtocol != Protocol::Remote);

            if (connections[static_cast<size_t>(i)])
            {
                if (connections[static_cast<size_t>(i)]->send(bundle))
                {
                    messagesSent += bundle.size();
                    for (const auto& element : bundle)
                    {
                        if (element.isMessage())
                            logger.logSentWithDetails(i, element.getMessage(), config.protocol,
                                                      config.ipAddress, config.port, config.mode);
                    }
                }
            }
        }
    }
}

//==============================================================================
// REMOTE Visualisation mirroring (protocol v3, /remote/vis/*)
//==============================================================================

void OSCManager::sendRemoteVisBundle(const juce::OSCBundle& bundle, int targetIndex)
{
    if (bundle.size() == 0 || pairHolding.load())
        return;

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetIndex >= 0 && i != targetIndex)
            continue;

        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::Remote &&
            config.txEnabled &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected &&
            connections[static_cast<size_t>(i)])
        {
            if (connections[static_cast<size_t>(i)]->send(bundle))
            {
                messagesSent += bundle.size();
                for (const auto& element : bundle)
                {
                    if (! element.isMessage())
                        continue;

                    const auto& msg = element.getMessage();

                    // Keepalive repeat (ScopedQuietRemoteVisLog): the selection and
                    // the rows are what repeats unchanged, so only the rig
                    // description (config + outputArrays) reaches the log.
                    if (remoteVisLogQuiet)
                    {
                        const auto address = msg.getAddressPattern().toString();
                        if (address == "/remote/vis/selection"
                            || address == "/remote/vis/delays"
                            || address == "/remote/vis/levels")
                            continue;
                    }

                    logger.logSentWithDetails(i, msg, config.protocol,
                                              config.ipAddress, config.port, config.mode);
                }
            }
        }
    }
}

void OSCManager::buildRemoteVisConfigMessages(std::vector<juce::OSCMessage>& out,
                                              int numOutputs, int numReverbs)
{
    juce::OSCMessage cfg("/remote/vis/config");
    cfg.addInt32(numOutputs);
    cfg.addInt32(numReverbs);
    out.push_back(std::move(cfg));

    juce::OSCMessage arrays("/remote/vis/outputArrays");
    arrays.addInt32(numOutputs);
    for (int i = 0; i < numOutputs; ++i)
        arrays.addInt32(varToInt(state.getOutputParameter(i, WFSParameterIDs::outputArray)));
    out.push_back(std::move(arrays));
}

std::vector<int> OSCManager::buildRemoteChannelListPayload() const
{
    const int n = state.getNumInputChannels();

    std::vector<int> payload;
    payload.reserve(static_cast<size_t>(1 + 2 * n));
    payload.push_back(n);

    // Slot order IS display order (drag-to-reorder moves the node), and the
    // permanent number is decoupled from the slot, so the walk must be over
    // slots and must not sort: the array index is what tells the tablet where
    // to draw the channel.
    for (int slot = 0; slot < n; ++slot)
    {
        payload.push_back(state.getInputChannelNumber(slot));
        payload.push_back(state.isInputChannelStereo(slot) ? 1 : 0);
    }

    return payload;
}

void OSCManager::buildRemoteChannelListMessages(std::vector<juce::OSCMessage>& out,
                                                const std::vector<int>& payload)
{
    juce::OSCMessage list("/remote/channelList");
    for (int v : payload)
        list.addInt32(v);
    out.push_back(std::move(list));
}

namespace
{
    // Channel numbers a remote holding the `before` inventory has not seen as
    // they are in `after`: numbers new to the list, and channels whose type
    // flipped between mono and stereo. Both are /remote/channelList payloads
    // (count, then one number/isStereo pair per channel).
    std::vector<int> channelsNewOrRetyped (const std::vector<int>& before,
                                           const std::vector<int>& after)
    {
        std::map<int, int> knownTypes;
        for (size_t k = 1; k + 1 < before.size(); k += 2)
            knownTypes[before[k]] = before[k + 1];

        std::vector<int> changed;
        for (size_t k = 1; k + 1 < after.size(); k += 2)
        {
            const auto known = knownTypes.find (after[k]);
            if (known == knownTypes.end() || known->second != after[k + 1])
                changed.push_back (after[k]);
        }
        return changed;
    }
}

void OSCManager::sendRemoteChannelList()
{
    auto payload = buildRemoteChannelListPayload();

    // De-spam. Skipping an identical payload cannot starve a tablet of the
    // inventory, because the cache only ever suppresses a repeat of what the
    // connected remotes already hold — every path that hands them a different one
    // (connect dump, project load, snapshot recall) writes the cache too, in
    // collectStateDumpMessages.
    if (payload == lastChannelListPayload)
        return;

    // A channel added (or retyped) while a tablet is connected reached it only as
    // the name/position/cluster burst of the inputChannels hook
    // (sendAllInputPositionsToRemote). Everything else the tablet shows for it —
    // the stereo width/axis/lock its map draws the spread bar from, the colour,
    // the per-array levels — travels in the channel's own dump, which the tablet
    // never asks for, so a stereo pair added mid-session drew no bar until the
    // next full resync. The cache is exactly what the tablets hold, so the
    // difference against it names the channels to send.
    const auto changedChannels = channelsNewOrRetyped (lastChannelListPayload, payload);

    lastChannelListPayload = payload;
    lastChannelListSendMs = juce::Time::getMillisecondCounter();  // the repeat can wait

    std::vector<juce::OSCMessage> messages;
    buildRemoteChannelListMessages(messages, payload);

    // Deliberately NOT gated on the remote's reported protocol version: a v3
    // tablet drops an unknown address at its catch-all with no side effect, so
    // branching would leave it no better off while adding a failure mode (and a
    // version we mis-read would then cost a v4 tablet its inventory).
    // Sent direct rather than through the rate limiter: the inventory has to be
    // in place before the tablet acts on the per-channel messages that a
    // structural edit is already spraying at it.
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::Remote &&
            targetConfigs[static_cast<size_t>(i)].txEnabled &&
            remoteStates[static_cast<size_t>(i)].phase == RemoteConnectionState::Phase::Connected)
        {
            for (const auto& msg : messages)
                sendMessageDirect(i, msg);

            // After the list, so the tablet already knows the numbers: the same
            // per-channel dump a /remote/requestResync <number> gets, paced on a
            // background thread. One message-loop turn later, and not at all if
            // a full dump was collected for this tablet in between: it carries
            // these channels too, and both at once would double the burst.
            if (! changedChannels.empty())
            {
                const int dumpsSoFar = fullDumpsCollected[static_cast<size_t>(i)];
                juce::MessageManager::callAsync([this, i, changedChannels, dumpsSoFar]()
                {
                    if (fullDumpsCollected[static_cast<size_t>(i)] == dumpsSoFar)
                        resendChannelsToRemote(i, changedChannels);
                });
            }
        }
    }
}

void OSCManager::sendRemoteVisConfig(int numOutputs, int numReverbs, int targetIndex)
{
    std::vector<juce::OSCMessage> messages;
    buildRemoteVisConfigMessages(messages, numOutputs, numReverbs);

    juce::OSCBundle bundle;
    for (auto& msg : messages)
        bundle.addElement(msg);

    sendRemoteVisBundle(bundle, targetIndex);
}

void OSCManager::sendRemoteVisSelection(int primaryChannel, int clusterId,
                                        const std::vector<int>& multiSelection, int targetIndex)
{
    juce::OSCMessage msg("/remote/vis/selection");
    msg.addInt32(primaryChannel);
    msg.addInt32(clusterId);
    msg.addInt32(static_cast<int>(multiSelection.size()));
    for (int ch : multiSelection)
        msg.addInt32(ch);

    juce::OSCBundle bundle;
    bundle.addElement(msg);
    sendRemoteVisBundle(bundle, targetIndex);
}

void OSCManager::sendRemoteVisRows(int channelId,
                                   const float* delaysMs, const float* levelsLinear,
                                   int outputStride, int numOutputs,
                                   const float* reverbDelaysMs, const float* reverbLevelsLinear,
                                   int reverbStride, int numReverbs,
                                   int targetIndex)
{
    if (channelId < 1 || delaysMs == nullptr || levelsLinear == nullptr)
        return;

    // channelId is the permanent number (wire); the engine matrices are
    // slot-indexed, so resolve the row through the state.
    const int row = state.getSlotForChannelNumber(channelId);
    if (row < 0)
        return;

    juce::OSCMessage delays("/remote/vis/delays");
    delays.addInt32(channelId);
    delays.addInt32(numOutputs);
    delays.addInt32(numReverbs);

    juce::OSCMessage levels("/remote/vis/levels");
    levels.addInt32(channelId);
    levels.addInt32(numOutputs);
    levels.addInt32(numReverbs);

    // Levels travel as display-ready dB (clamped [-60, 0]) so the tablet's
    // numeric labels match the desktop bargraph exactly.
    auto linearToDb = [](float linear)
    {
        return linear > 0.0f ? juce::jlimit(-60.0f, 0.0f, 20.0f * std::log10(linear))
                             : -60.0f;
    };

    for (int o = 0; o < numOutputs; ++o)
    {
        delays.addFloat32(delaysMs[row * outputStride + o]);
        levels.addFloat32(linearToDb(levelsLinear[row * outputStride + o]));
    }
    for (int r = 0; r < numReverbs; ++r)
    {
        const bool haveReverb = reverbDelaysMs != nullptr && reverbLevelsLinear != nullptr;
        delays.addFloat32(haveReverb ? reverbDelaysMs[row * reverbStride + r] : 0.0f);
        levels.addFloat32(haveReverb ? linearToDb(reverbLevelsLinear[row * reverbStride + r]) : -60.0f);
    }

    // Two datagrams, not one bundle: at 128 outputs + 32 reverbs the pair was
    // 1704 B, over the 1472 B UDP payload of a 1500 B Ethernet MTU, so Wi-Fi
    // had to deliver two IP fragments or lose the lot. Each is now <= 860 B,
    // and receivers already take delays and levels independently.
    juce::OSCBundle delaysBundle;
    delaysBundle.addElement(delays);
    sendRemoteVisBundle(delaysBundle, targetIndex);

    juce::OSCBundle levelsBundle;
    levelsBundle.addElement(levels);
    sendRemoteVisBundle(levelsBundle, targetIndex);
}

int OSCManager::getRemoteVisPinnedChannel(int targetIndex) const
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return 0;
    return remoteStates[static_cast<size_t>(targetIndex)].pinnedVisChannel;
}

std::vector<std::pair<int, int>> OSCManager::getConnectedRemoteVisPins() const
{
    std::vector<std::pair<int, int>> pins;
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& rs = remoteStates[static_cast<size_t>(i)];
        if (rs.phase == RemoteConnectionState::Phase::Connected && rs.pinnedVisChannel > 0)
            pins.emplace_back(i, rs.pinnedVisChannel);
    }
    return pins;
}

namespace
{
    // Conservative serialized-size estimate for a juce::OSCMessage.
    // Matches OSC 1.0 wire format: address (null-terminated, 4-byte aligned) +
    // type-tag string (',' + tags + null, 4-byte aligned) + each argument.
    static size_t estimateOSCMessageSize(const juce::OSCMessage& msg)
    {
        auto pad4 = [](size_t s) { return (s + 3u) & ~size_t(3u); };

        // Address pattern: UTF-8 bytes + null terminator, padded to 4 bytes.
        const auto address = msg.getAddressPattern().toString();
        size_t total = pad4(static_cast<size_t>(address.getNumBytesAsUTF8()) + 1);

        // Type tag string: ',' + one char per arg + null terminator, padded.
        const size_t numArgs = static_cast<size_t>(msg.size());
        total += pad4(1 + numArgs + 1);

        for (const auto& arg : msg)
        {
            if (arg.isInt32() || arg.isFloat32())
                total += 4;
            else if (arg.isString())
                total += pad4(static_cast<size_t>(arg.getString().getNumBytesAsUTF8()) + 1);
            else if (arg.isBlob())
                total += 4 + pad4(static_cast<size_t>(arg.getBlob().getSize()));
            else if (arg.isColour())
                total += 4;
            else
                total += 4; // safe default for unknown arg types
        }
        return total;
    }
}

void OSCManager::sendMessagesAsBundles(int targetIndex, const std::vector<juce::OSCMessage>& messages)
{
    if (targetIndex < 0 || targetIndex >= MAX_TARGETS)
        return;
    if (messages.empty())
        return;

    const auto& config = targetConfigs[static_cast<size_t>(targetIndex)];
    if (! config.txEnabled)
        return;
    if (pairHolding.load())
        return;     // a dump collected before this machine began to hold
    if (config.protocol == Protocol::Remote &&
        remoteStates[static_cast<size_t>(targetIndex)].phase != RemoteConnectionState::Phase::Connected)
    {
        DBG("OSCManager: dropping " << (int) messages.size()
            << " dump messages for target " << targetIndex << " (not connected)");
        return;
    }
    // Note: deliberately NO incomingProtocol loop-prevention check here. Every caller
    // is an explicit state/channel dump (connect, project load, requestResync,
    // channel select) — never a ValueTree-listener echo — and this runs on detached
    // background threads, where a transient read of incomingProtocol (set on the
    // message thread while processing an unrelated tablet gesture) used to silently
    // discard the entire dump. Per-parameter echo suppression lives in the
    // ValueTree-listener send path. Invariant: callers must not invoke this
    // synchronously from inside a Remote ScopedIncomingProtocol scope.

    auto& connection = connections[static_cast<size_t>(targetIndex)];
    if (! connection)
        return;

    // 1200 bytes leaves headroom under typical Ethernet MTU (1500 - IP/UDP headers)
    // so each bundle fits in one UDP datagram without IP fragmentation.
    constexpr size_t maxBundleBytes = 1200;
    constexpr size_t bundleHeaderBytes = 16; // "#bundle\0" (8) + timetag (8)

    // Sleep briefly between bundles so a ~70-bundle full dump (32 channels) does not
    // arrive as one back-to-back burst. Spreads the dump over ~350ms, which is
    // imperceptible but lowers the chance a transient WiFi/queue hiccup drops a run
    // of packets. The completeness/re-request path is the actual delivery guarantee;
    // this is cheap insurance. Safe to sleep: all callers run this on a detached
    // background thread.
    constexpr int kInterBundleDelayMs = 5;

    juce::OSCBundle current;
    size_t currentBytes = bundleHeaderBytes;
    const bool loggingEnabled = logger.getEnabled();

    auto flush = [&]()
    {
        if (current.size() == 0)
            return;
        if (connection->send(current))
        {
            messagesSent += current.size();
            if (loggingEnabled)
            {
                for (const auto& element : current)
                {
                    if (element.isMessage())
                        logger.logSentWithDetails(targetIndex, element.getMessage(),
                                                  config.protocol, config.ipAddress,
                                                  config.port, config.mode);
                }
            }
            std::this_thread::sleep_for(std::chrono::milliseconds(kInterBundleDelayMs));
        }
        current = juce::OSCBundle{};
        currentBytes = bundleHeaderBytes;
    };

    for (const auto& msg : messages)
    {
        const size_t msgBytes = estimateOSCMessageSize(msg);
        const size_t addedBytes = 4 + msgBytes; // 4-byte size prefix + message

        if (currentBytes + addedBytes > maxBundleBytes && current.size() > 0)
            flush();

        current.addElement(msg);
        currentBytes += addedBytes;

        // If a single message exceeds the soft cap on its own, flush it as a
        // solo-element bundle. UDP/IP may fragment but at least we don't drop it.
        if (currentBytes > maxBundleBytes)
            flush();
    }

    flush();
}

void OSCManager::ClusterMemberFlushTimer::timerCallback()
{
    // The drained values are used purely as per-cluster dirty flags:
    // sendClusterMembersBundle re-reads live ValueTree state, so a late flush
    // always sends fresh positions, never the buffered ones.
    std::array<std::map<int, std::pair<float, float>>, 11> drained;
    bool anyPending = false;
    {
        const juce::ScopedLock lock(owner.clusterPendingMutex);
        for (int c = 1; c <= 10; ++c)
        {
            if (! owner.clusterPendingMemberUpdates[static_cast<size_t>(c)].empty())
            {
                drained[static_cast<size_t>(c)].swap(owner.clusterPendingMemberUpdates[static_cast<size_t>(c)]);
                anyPending = true;
            }
        }
    }

    if (! anyPending)
    {
        stopTimer();
        return;
    }

    for (int c = 1; c <= 10; ++c)
    {
        if (! drained[static_cast<size_t>(c)].empty())
            owner.sendClusterMembersBundle(c);
    }
}

//==============================================================================
// QLab Integration
//==============================================================================

bool OSCManager::hasQLabTarget() const
{
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::QLab)
            return true;
    }
    return false;
}

int OSCManager::getQLabPatchNumber() const
{
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::QLab)
            return targetConfigs[static_cast<size_t>(i)].qlabPatchNumber;
    }
    return 1;
}

void OSCManager::sendToQLab (const QLabCueSequence& sequence,
                              std::function<void(int sentCount)> onComplete,
                              std::function<void (const juce::String& targets)> onFailed)
{
    if (sequence.groupMessages.empty() && sequence.networkCues.empty())
    {
        if (onComplete)
            juce::MessageManager::callAsync ([onComplete]() { onComplete (0); });
        return;
    }

    // Find all QLab target indices — let sendMessageDirect handle connection errors
    std::vector<int> qlabTargets;
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::QLab)
            qlabTargets.push_back (i);
    }

    if (qlabTargets.empty())
    {
        logger.logText ("QLab send failed: no QLab target configured");
        if (onComplete)
            juce::MessageManager::callAsync ([onComplete]() { onComplete (0); });
        return;
    }

    // A machine that holds writes no cue: nothing is said of a cue made
    if (refuseExportWhileHolding ("QLab"))
        return;

    // QLab writes these cues into its own workspace file, so the channel numbers
    // in them outlive this session and this application; nothing here can reach
    // back into that file to fix them up if the inputs were renumbered later.
    state.markChannelNumbersUserOwned("QLab cue send");

    // Log the targets being used
    for (int idx : qlabTargets)
    {
        const auto& cfg = targetConfigs[static_cast<size_t>(idx)];
        logger.logText ("QLab: sending to target " + juce::String (idx + 1)
            + " (" + cfg.ipAddress + ":" + juce::String (cfg.port) + ")");
    }

    // One export at a time: they share the reply port. And one machine at a time:
    // a cue is moved into its group by identifiers the machine gives them, which
    // mean nothing to another one.
    qlabExportThread.addJob ([this, sequence, qlabTargets, done = std::move (onComplete), notDone = std::move (onFailed)]()
    {
        int cues = 0;
        juce::StringArray failed;
        for (int target : qlabTargets)
        {
            // Each QLab row with its own network patch: they all got the first row's
            const auto made = exportToQLab (sequence.withPatch (targetConfigs[static_cast<size_t> (target)].qlabPatchNumber),
                                            target, qlabTargets.size() > 1);
            cues = juce::jmax (cues, made.cues);
            if (! made.answered)
                failed.add (targetConfigs[static_cast<size_t> (target)].ipAddress
                            + (made.cues > 0 ? " (" + juce::String (made.cues) + "/" + juce::String (sequence.networkCues.size()) + ")"
                                             : juce::String()));
        }

        juce::MessageManager::callAsync ([done, notDone, cues, failed]()
        {
            if (! failed.isEmpty())
            {
                if (notDone)
                    notDone (failed.joinIntoString (", "));
            }
            else if (done)
                done (cues);
        });
    });
}

OSCManager::QLabExport OSCManager::exportToQLab (const QLabCueSequence& sequence, int target, bool checkSender)
{
    constexpr int delayBetweenMs = 30;
    constexpr int queryTimeoutMs = 2000;
    int sentCount = 0;

    // Also when this machine of a pair has stopped sending: every message from
    // here on is held back, and the export would end as if it had been written
    const auto stopping = [this]
    {
        auto* job = juce::ThreadPoolJob::getCurrentThreadPoolJob();
        return (job != nullptr && job->shouldExit()) || pairHolding.load();
    };
    // As replies name their sender: the field can hold a computer's name. The
    // addresses its connection has found, never a lookup from here: one that
    // hangs is still there when the app quits, which ended in an abort.
    juce::StringArray targetIPs;
    if (checkSender)
    {
        const auto host = targetConfigs[static_cast<size_t> (target)].ipAddress;
        targetIPs = juce::IPAddress (host).toString() == host ? juce::StringArray (host)
                  : connections[static_cast<size_t> (target)] != nullptr ? connections[static_cast<size_t> (target)]->getAddressesOf (host)
                                                                         : juce::StringArray();
        if (targetIPs.isEmpty())
            return {};
    }

    // --- Set up reply listener on port 53001 ---
    juce::String replyUID;
    juce::CriticalSection replyLock;
    juce::WaitableEvent replyEvent;

    // QLab replies arrive on the receiver's own thread. juce::OSCReceiver
    // parsed every datagram on this port with no limit on bundle nesting,
    // so one deep bundle could overflow its thread's stack (re-audit B3).
    // QLab replies are plain messages: anything else is dropped unread,
    // and a message is read by spatcore's OSCParser. Declared after the
    // three locals the callback uses; its destructor joins the thread.
    OSCReceiverWithSenderIP replyReceiver;
    replyReceiver.setRawDataCallback ([&replyUID, &replyLock, &replyEvent, targetIPs, checkSender]
        (juce::MemoryBlock data, juce::String senderIP, int /*senderPort*/)
    {
        if (checkSender && ! targetIPs.contains (senderIP))
            return;   // another QLab, late

        const auto* bytes = static_cast<const char*> (data.getData());
        const int size = static_cast<int> (data.getSize());
        if (size < 4 || bytes[0] != '/')
            return;

        try
        {
            int pos = 0;
            const auto msg = spatcore::control::osc::OSCParser::parseMessage (bytes, size, pos);
            if (msg.getAddressPattern().toString().contains ("uniqueID") && msg.size() > 0 && msg[0].isString())
            {
                auto json = spatcore::control::osc::parseNetworkJson (msg[0].getString());
                if (json.isObject())
                {
                    auto status = json.getProperty (juce::Identifier ("status"), "").toString();
                    if (status == "ok")
                    {
                        const juce::ScopedLock sl (replyLock);
                        replyUID = json.getProperty (juce::Identifier ("data"), "").toString();
                    }
                }
                replyEvent.signal();
            }
        }
        catch (const juce::OSCFormatError&) {}
    });

    const bool hearsReplies = replyReceiver.connect (DEFAULT_QLAB_REPLY_PORT);
    if (! hearsReplies)
    {
        DBG ("OSCManager::sendToQLab - failed to bind reply listener on port "
             << DEFAULT_QLAB_REPLY_PORT);
        logger.logText ("QLab: failed to bind reply port "
            + juce::String (DEFAULT_QLAB_REPLY_PORT)
            + " - uniqueID queries will time out");
    }

    // Helper lambda: send a message to the target
    auto sendMsg = [&](const juce::OSCMessage& msg)
    {
        if (stopping())
            return;
        sendMessageDirect (target, msg);
        ++sentCount;
        juce::Thread::sleep (delayBetweenMs);
    };

    // Helper lambda: query unique ID from QLab and wait for reply
    auto queryUniqueID = [&]() -> juce::String
    {
        {
            const juce::ScopedLock sl (replyLock);
            replyUID = {};
        }
        replyEvent.reset();

        sendMsg (juce::OSCMessage ("/cue/selected/uniqueID"));

        if (! stopping() && replyEvent.wait (queryTimeoutMs))
        {
            const juce::ScopedLock sl (replyLock);
            return replyUID;
        }

        DBG ("OSCManager::sendToQLab - uniqueID query timed out");
        logger.logText ("QLab: uniqueID query timed out (no reply on port "
            + juce::String (DEFAULT_QLAB_REPLY_PORT) + ")");
        return {};
    };

    // --- Phase 1: Create group cue (if any) ---
    juce::String groupUID;
    if (!sequence.groupMessages.empty())
    {
        for (const auto& msg : sequence.groupMessages)
            sendMsg (msg);

        groupUID = queryUniqueID();
        if (groupUID.isEmpty())
        {
            DBG ("OSCManager::sendToQLab - failed to get group uniqueID, aborting");
            logger.logText ("QLab: failed to get group cue uniqueID, aborting send");
            replyReceiver.disconnect();
            return {};
        }
    }

    // --- Phase 2: Create network cues and move into group (if group exists) ---
    int cueIndex = 0;
    bool answered = true;
    for (const auto& cue : sequence.networkCues)
    {
        for (const auto& msg : cue.messages)
            sendMsg (msg);

        // A cue on its own, without a group, asks nothing of QLab: whether it is
        // there at all is asked once. Not when another program holds the port the
        // answer comes to: it is sent, and nobody can say more.
        if (groupUID.isEmpty() && cueIndex == 0 && hearsReplies && queryUniqueID().isEmpty())
        {
            answered = false;
            break;
        }

        // Only query UID and move if we have a group to move into
        if (groupUID.isNotEmpty() && cue.movePosition > 0)
        {
            // Asked twice, for a datagram that was lost; then it is not there
            // any more, and waiting two seconds for each of the rest is no use
            auto cueUID = queryUniqueID();
            if (cueUID.isEmpty() && ! stopping())
                cueUID = queryUniqueID();
            if (cueUID.isEmpty())
            {
                logger.logText ("QLab: no answer for network cue " + juce::String (cueIndex + 1) + ", the export stops there");
                answered = false;
                break;
            }

            // Move cue into group: /move/{cueUID} {position} {groupUID}
            auto moveMsg = juce::OSCMessage (juce::String ("/move/" + cueUID),
                                              cue.movePosition, groupUID);
            sendMsg (moveMsg);
        }

        ++cueIndex;
    }

    // --- Cleanup ---
    replyReceiver.disconnect();

    answered = answered && ! stopping();
    logger.logText (juce::String (answered ? "QLab: completed - sent " : "QLab: NOT completed - sent ") + juce::String (sentCount)
        + " messages, " + juce::String (cueIndex) + " cues created");
    if (! answered)
        WFSLogger::getInstance().logWarning ("QLab export to " + targetConfigs[static_cast<size_t> (target)].ipAddress + " stopped after "
                                             + juce::String (cueIndex) + " of " + juce::String (sequence.networkCues.size()) + " cues: "
                                             + (pairHolding.load() ? "this computer no longer sends" : "QLab does not answer"));

    return { cueIndex, answered };
}

//==============================================================================
// Go.dot Integration (Go.dot's docs/godot-authoring-protocol-0.1.md)
//==============================================================================

bool OSCManager::hasGoDotTarget() const
{
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        if (targetConfigs[static_cast<size_t>(i)].protocol == Protocol::GoDot)
            return true;
    }
    return false;
}

void OSCManager::declareToGoDot()
{
    if (pairHolding.load())
        return;     // the machine that sends is the one Go.dot talks to

    const int queryPort = (oscQueryServer != nullptr && oscQueryServer->isRunning())
                              ? oscQueryServer->getHttpPort() : 0;

    // A declare nobody answered is said the other way next time: a Go.dot
    // older than its namespace draft 88 refuses the seventh argument (that
    // WFS-DIY reads bundles) without a word, and one that knows it answers
    // either. The long form answered is kept; the short one is tried against
    // the long form once (handleGoDotAnswer) before it is.
    if (! goDotDeclareAnswered && goDotLastDeclareMs > 0
        && sinceStartMs() - goDotLastDeclareMs > GoDot::answerTimeoutMs)
        goDotDeclareSaysBundles = ! goDotDeclareSaysBundles;

    const auto message = GoDot::declareMessage (globalConfig.udpReceivePort, queryPort, goDotDeclareSaysBundles);
    bool sent = false;

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::GoDot && config.txEnabled)
        {
            sendMessageDirect (i, message);
            sent = true;
        }
    }

    if (sent)
    {
        goDotLastDeclareMs = sinceStartMs();
        goDotDeclareAnswered = false;
    }

    // And where the other processor of the pair is, after the declare it
    // belongs to (W4)
    sendGoDotPair();
}

void OSCManager::setPairForGoDot (const juce::String& role, const juce::String& peerHost, int peerPort, int peerQueryPort)
{
    if (role == goDotPairRole && peerHost == goDotPairHost && peerPort == goDotPairPort && peerQueryPort == goDotPairQueryPort)
        return;

    goDotPairRole = role;
    goDotPairHost = peerHost;
    goDotPairPort = peerPort;
    goDotPairQueryPort = peerQueryPort;
    sendGoDotPair();
}

void OSCManager::sendGoDotPair()
{
    // The machine that sends is the one Go.dot talks to; and there is nothing
    // to say before the other one is known
    if (pairHolding.load() || goDotPairRole.isEmpty() || goDotPairHost.isEmpty())
        return;

    const auto message = GoDot::pairMessage (goDotPairRole, goDotPairHost, goDotPairPort, goDotPairQueryPort);
    bool sent = false;

    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::GoDot && config.txEnabled)
        {
            sendMessageDirect (i, message);

            // Told, unless the system refused the datagram (sendMessageDirect says why)
            const auto& connection = connections[static_cast<size_t>(i)];
            sent = sent || connection == nullptr || connection->getLastSendError() == 0;
        }
    }

    if (! sent)
        return;

    // Said in the session log once for each thing told: whether Go.dot was
    // ever told of the other processor is the first question after a takeover
    // that Go.dot did not follow
    const auto toldAs = goDotPairRole + " " + goDotPairHost + ":" + juce::String (goDotPairPort) + " " + juce::String (goDotPairQueryPort);

    if (toldAs != goDotPairToldAs)
    {
        goDotPairToldAs = toldAs;
        WFSLogger::getInstance().logInfo ("Pair: Go.dot is told this processor is the " + goDotPairRole + " of two, the other one at "
                                          + goDotPairHost + ", UDP port " + juce::String (goDotPairPort)
                                          + (goDotPairQueryPort > 0 ? ", OSCQuery port " + juce::String (goDotPairQueryPort)
                                                                    : juce::String (", no OSCQuery")));
    }

    const auto now = sinceStartMs();
    goDotPairSentRepeatMs = now;    // ten seconds from the last one, whatever sent it
    goDotPairSentMs = now;

    // A GO.DOT THAT IS THERE AND DOES NOT KNOW OF PAIRS: it answers the
    // declare, and says nothing of this. Judged only while the last declare
    // stands answered (a Go.dot that is not running answers neither), and
    // three answer times after the first telling it could have answered.
    // Said once; it works on with the processor that declares.
    if (! goDotDeclareAnswered || goDotPairAnswered)
    {
        goDotPairWaitingSinceMs = 0;
    }
    else if (goDotPairWaitingSinceMs == 0)
    {
        goDotPairWaitingSinceMs = now;
    }
    else if (! goDotPairUnknownSaid && now - goDotPairWaitingSinceMs > 3 * GoDot::answerTimeoutMs)
    {
        goDotPairUnknownSaid = true;
        logger.logText ("Go.dot does not answer about the pair of processors: an older Go.dot, which works with the one that declares");
        WFSLogger::getInstance().logWarning ("Pair: Go.dot does not answer about the pair of processors (an older version): "
                                             "it works with the processor that declares, and must be pointed at the other one by hand after a takeover");
    }
}

void OSCManager::notifySnapshotsChanged()
{
    if (oscQueryServer)
        oscQueryServer->snapshotsChanged();

    if (hasGoDotTarget())
        declareToGoDot();
}

void OSCManager::sendToGoDot (const GoDot::Cue& cue, std::function<void (const GoDot::Answer&)> onDone)
{
    std::vector<int> targets;
    for (int i = 0; i < MAX_TARGETS; ++i)
    {
        const auto& config = targetConfigs[static_cast<size_t>(i)];
        if (config.protocol == Protocol::GoDot && config.txEnabled)
            targets.push_back (i);
    }

    if (targets.empty() || cue.messages.empty() || ! GoDot::isCueId (cue.id))
    {
        logger.logText ("Go.dot send skipped: " + juce::String (targets.empty() ? "no Go.dot target with Tx on"
                                                                : cue.messages.empty() ? "the cue has no message"
                                                                                       : "the cue has no identifier"));
        if (onDone)
            juce::MessageManager::callAsync ([onDone]() { onDone ({}); });
        return;
    }

    if (refuseExportWhileHolding ("Go.dot"))
        return;

    // Go.dot keeps these cues in its show file, so the channel numbers in them
    // outlive this session, exactly as QLab's do.
    state.markChannelNumbersUserOwned ("Go.dot cue send");

    const auto chunks = GoDot::captureMessages ("standby", {}, cue);

    // A second send of the same cue before the first was answered replaces the
    // first's wait: the newer one is what the operator is looking at.
    const auto datagrams = static_cast<int> (chunks.size() * targets.size());

    auto& pending = pendingGoDotCaptures[cue.id];
    pending = {};
    pending.expected = datagrams;
    pending.deadline = sinceStartMs() + GoDot::answerTimeoutMs
                       + static_cast<juce::int64> (datagrams) * GoDot::chunkGapMs;
    pending.onDone = std::move (onDone);

    // SPACED (Go.dot namespace draft 88): a snapshot of seventy inputs is
    // nearly two hundred chunks, and back to back they overran Go.dot's
    // receive buffer on the way - a lost chunk is a few dozen messages
    // missing from the cue with nothing said. On a thread of its own, as the
    // paced bundle dumps are, so the message thread never sleeps; a capture
    // of one datagram goes at once.
    if (datagrams == 1)
    {
        sendMessageDirect (targets.front(), chunks.front());
    }
    else
    {
        goDotExportThread.addJob ([this, targets, chunks]()
        {
            bool first = true;

            for (int target : targets)
                for (const auto& chunk : chunks)
                {
                    if (! first)
                        std::this_thread::sleep_for (std::chrono::milliseconds (GoDot::chunkGapMs));

                    first = false;
                    sendMessageDirect (target, chunk);
                }
        });
    }

    logger.logText ("Go.dot: cue " + cue.id + " sent, " + juce::String (cue.messages.size())
                    + " message(s) in " + juce::String (chunks.size()) + " datagram(s) to "
                    + juce::String (targets.size()) + " target(s)");
}

void OSCManager::handleGoDotAnswer (const juce::OSCMessage& message, const juce::String& senderIP)
{
    const auto answer = GoDot::readAnswer (message);

    if (answer.isPaired())
    {
        // W4: Go.dot knows of pairs, and says what it did with this one (a
        // locked show refuses a host that changes)
        if (! goDotPairAnswered || answer.outcome != goDotPairOutcome)
            WFSLogger::getInstance().logInfo ("Pair: Go.dot at " + senderIP + " answers about the pair of processors: " + answer.outcome.substring (0, 64));
        goDotPairOutcome = answer.outcome;
        goDotPairAnswered = true;
        goDotPairUnknownSaid = false;
        logger.logText ("Go.dot at " + senderIP + ": " + answer.address + " " + answer.id + " " + answer.outcome);
        return;
    }

    if (! answer.isCaptured())
    {
        if (answer.isDeclared())
            goDotDeclareAnswered = true;

        logger.logText ("Go.dot at " + senderIP + ": " + answer.address + " " + answer.id + " " + answer.outcome
                        + (answer.isDescribed() ? " (" + juce::String (answer.nodeCount) + " nodes)" : juce::String()));
        if (onGoDotAnswer)
            onGoDotAnswer (answer);

        // A SHORT DECLARE ANSWERED: Go.dot is up, and the short form may only
        // be the one it heard first, WFS-DIY having started before it. The
        // long form once more, at once: a Go.dot that reads it switches the
        // device's Bundles on (its namespace draft 88, AVE); an older one
        // leaves it unanswered, and the next declare is short for good.
        if (answer.isDeclared() && ! goDotDeclareSaysBundles && ! goDotDeclareProbed)
        {
            goDotDeclareProbed = true;
            goDotDeclareSaysBundles = true;
            declareToGoDot();
        }
        return;
    }

    const auto it = pendingGoDotCaptures.find (answer.id);
    if (it == pendingGoDotCaptures.end())
        return;   // late, or for a capture already reported

    auto& pending = it->second;
    ++pending.answered;

    if (pending.answered == 1)
        pending.first = answer;

    const bool refused = ! answer.landed();
    const bool complete = pending.answered >= pending.expected;

    if (! pending.reported && (refused || complete))
    {
        pending.reported = true;
        if (pending.onDone)
            pending.onDone (refused ? answer : pending.first);
    }

    if (complete)
        pendingGoDotCaptures.erase (it);
}

void OSCManager::expireGoDotCaptures()
{
    const auto now = sinceStartMs();

    for (auto it = pendingGoDotCaptures.begin(); it != pendingGoDotCaptures.end();)
    {
        if (now < it->second.deadline)
        {
            ++it;
            continue;
        }

        auto pending = std::move (it->second);
        const auto id = it->first;
        it = pendingGoDotCaptures.erase (it);

        if (! pending.reported && pending.onDone)
        {
            // Some answers but not all: what arrived decides; none: the empty Answer.
            GoDot::Answer answer;
            if (pending.answered > 0)
                answer = pending.first;
            answer.id = id;
            logger.logText ("Go.dot: cue " + id + " - " + juce::String (pending.answered) + " of "
                            + juce::String (pending.expected) + " answers arrived in time");
            pending.onDone (answer);
        }
    }
}

//==============================================================================
// ADM-OSC Handling
//==============================================================================

void OSCManager::rebuildADMOSCMappingCache()
{
    auto admosc = state.getADMOSCState();
    if (!admosc.isValid()) return;

    int cartIdx = 0, polarIdx = 0;
    for (int c = 0; c < admosc.getNumChildren(); ++c)
    {
        auto child = admosc.getChild (c);
        if (child.getType() == WFSParameterIDs::ADMCartMapping && cartIdx < 4)
        {
            admCartConfigs[cartIdx] = ADMOSCMapping::loadCartesianConfig (child);
            ++cartIdx;
        }
        else if (child.getType() == WFSParameterIDs::ADMPolarMapping && polarIdx < 4)
        {
            admPolarConfigs[polarIdx] = ADMOSCMapping::loadPolarConfig (child);
            ++polarIdx;
        }
    }

    admMappingCacheDirty = false;
    admPolarHeld.clear();   // angles and distances of the mapping as it was
}

void OSCManager::handleADMOSCMessage (const juce::OSCMessage& message)
{
    auto parsed = OSCMessageRouter::parseADMOSCMessage (message);
    if (!parsed.valid)
    {
        refuseIncomplete (message, "an object number and a parameter this app takes (xyz, x, y, z, xy, aed, azim, elev, dist, gain, name) with its values");
        return;
    }

    // ADM object ids are permanent channel numbers; resolve to the slot (the
    // list may have gaps after deletions)
    int channelIndex = resolveExternalInputSlot (parsed.objectId);
    if (channelIndex < 0)
        return;

    // Handle gain (no mapping needed)
    if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::Gain)
    {
        float gainLinear = juce::jlimit (0.0f, 1.0f, parsed.v1);
        float dB = (gainLinear <= 0.00001f) ? -92.0f
                   : 20.0f * std::log10 (gainLinear);
        dB = juce::jlimit (-92.0f, 0.0f, dB);

        juce::MessageManager::callAsync ([this, channelIndex, dB]()
        {
            admReceiving = true;
            ScopedIncomingProtocol incomingGuard (*this, Protocol::ADMOSC);
            state.setInputParameter (channelIndex, WFSParameterIDs::inputAttenuation, dB);
            admReceiving = false;
        });
        return;
    }

    // Handle name (no mapping needed)
    if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::Name)
    {
        juce::String name = parsed.stringValue.substring (0, 128);

        juce::MessageManager::callAsync ([this, channelIndex, name]()
        {
            admReceiving = true;
            ScopedIncomingProtocol incomingGuard (*this, Protocol::ADMOSC);
            state.setInputParameter (channelIndex, WFSParameterIDs::inputName, name);
            admReceiving = false;
        });
        return;
    }

    // Position, on the message thread. The whole read-modify-write goes in one
    // callback: a message that moves one axis takes the other two from the tree,
    // and an /x and a /y that arrive together must each see what the other did.
    juce::MessageManager::callAsync ([this, channelIndex, parsed]
    { const Pair::NetworkWriteScope fromNetwork;
        applyADMOSCPosition (channelIndex, parsed);
    });
}

void OSCManager::applyADMOSCPosition (int channelIndex, const OSCMessageRouter::ParsedADMOSCMessage& parsed)
{
    // Get input's ADM mapping assignment
    juce::var mappingVar = state.getInputParameter (channelIndex, WFSParameterIDs::inputAdmMapping);
    int mapping = static_cast<int> (mappingVar);
    if (mapping < 0 || mapping >= 8)
        return;

    bool isCartMapping = (mapping < 4);
    bool isPolarMapping = (mapping >= 4);

    // Only process matching coordinate types
    if (isCartMapping && !parsed.isCartesian())
        return;
    if (isPolarMapping && !parsed.isPolar())
        return;

    // Rebuild cache if needed
    if (admMappingCacheDirty)
        rebuildADMOSCMappingCache();

    // Compute WFS position
    float x, y, z;
    AdmPolarHeld polar;

    if (isCartMapping)
    {
        int cartIdx = mapping;
        const auto& cfg = admCartConfigs[cartIdx];

        if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::XYZ)
        {
            auto pos = ADMOSCMapping::applyCartesianMapping (parsed.v1, parsed.v2, parsed.v3, cfg);
            x = pos.x; y = pos.y; z = pos.z;
        }
        else
        {
            // Individual axis: get current position, update one axis
            juce::var curX = state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionX);
            juce::var curY = state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionY);
            juce::var curZ = state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionZ);
            x = static_cast<float> (curX);
            y = static_cast<float> (curY);
            z = static_cast<float> (curZ);

            // Compute inverse to get current normalized values, update one, re-map
            float admX, admY, admZ;
            ADMOSCMapping::inverseCartesianMapping (x, y, z, cfg, admX, admY, admZ);

            if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::X)
                admX = parsed.v1;
            else if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::Y)
                admY = parsed.v1;
            else if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::Z)
                admZ = parsed.v1;
            else if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::XY)
            {
                admX = parsed.v1;
                admY = parsed.v2;
            }

            auto pos = ADMOSCMapping::applyCartesianMapping (admX, admY, admZ, cfg);
            x = pos.x; y = pos.y; z = pos.z;
        }
    }
    else // polar mapping
    {
        int polarIdx = mapping - 4;
        const auto& cfg = admPolarConfigs[polarIdx];

        if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::AED)
        {
            auto pos = ADMOSCMapping::applyPolarMapping (parsed.v1, parsed.v2, parsed.v3, cfg);
            x = pos.x; y = pos.y; z = pos.z;
            polar = { mapping, parsed.v1, parsed.v2, parsed.v3 };
        }
        else
        {
            // Individual polar axis: update one, re-map. The other two are the
            // ones ADM sent last, as long as the input is still where they put
            // it: the position cannot give them back when it is at distance 0,
            // which has no direction, or was held at the edge of the stage.
            // Otherwise they are worked out from the position.
            juce::var curX = state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionX);
            juce::var curY = state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionY);
            juce::var curZ = state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionZ);

            float admAz, admEl, admDist;
            ADMOSCMapping::inversePolarMapping (
                static_cast<float> (curX), static_cast<float> (curY), static_cast<float> (curZ),
                cfg, admAz, admEl, admDist);

            if (const auto held = admPolarHeld.find (parsed.objectId);
                held != admPolarHeld.end() && held->second.mapping == mapping
                    && held->second.x == varToFloat (curX) && held->second.y == varToFloat (curY) && held->second.z == varToFloat (curZ))
            {
                admAz = held->second.azimuth;
                admEl = held->second.elevation;
                admDist = held->second.distance;
            }

            if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::Azim)
                admAz = parsed.v1;
            else if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::Elev)
                admEl = parsed.v1;
            else if (parsed.type == OSCMessageRouter::ParsedADMOSCMessage::Type::Dist)
                admDist = parsed.v1;

            auto pos = ADMOSCMapping::applyPolarMapping (admAz, admEl, admDist, cfg);
            x = pos.x; y = pos.y; z = pos.z;
            polar = { mapping, admAz, admEl, admDist };
        }
    }

    // Apply position constraints
    x = applyConstraintX (channelIndex, x);
    y = applyConstraintY (channelIndex, y);
    z = applyConstraintZ (channelIndex, z);
    applyConstraintDistance (channelIndex, x, y, z);

    admReceiving = true;
    ScopedIncomingProtocol incomingGuard (*this, Protocol::ADMOSC);
    WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Input);
    state.beginUndoTransaction ("ADM-OSC Input");

    state.setInputParameter (channelIndex, WFSParameterIDs::inputPositionX, x);
    state.setInputParameter (channelIndex, WFSParameterIDs::inputPositionY, y);
    state.setInputParameter (channelIndex, WFSParameterIDs::inputPositionZ, z);

    if (isPolarMapping)
    {
        polar.x = varToFloat (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionX));
        polar.y = varToFloat (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionY));
        polar.z = varToFloat (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionZ));
        admPolarHeld[parsed.objectId] = polar;
    }

    admReceiving = false;
}

void OSCManager::sendADMOSCPosition (int channelIndex)
{
    // Guard against echo loops
    if (admReceiving) return;

    int numInputs = state.getIntParameter (WFSParameterIDs::inputChannels);
    if (channelIndex < 0 || channelIndex >= numInputs) return;

    juce::var mappingVar = state.getInputParameter (channelIndex, WFSParameterIDs::inputAdmMapping);
    int mapping = static_cast<int> (mappingVar);
    if (mapping < 0 || mapping >= 8) return;

    if (admMappingCacheDirty)
        rebuildADMOSCMappingCache();

    float x = static_cast<float> (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionX));
    float y = static_cast<float> (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionY));
    float z = static_cast<float> (state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionZ));

    int objId = state.getInputChannelNumber (channelIndex);  // permanent number on the wire
    juce::String oscAddress;
    juce::OSCMessage msg ("/placeholder");

    if (mapping < 4)
    {
        // Cartesian: send /adm/obj/N/xyz
        float admX, admY, admZ;
        ADMOSCMapping::inverseCartesianMapping (x, y, z, admCartConfigs[mapping], admX, admY, admZ);

        oscAddress = "/adm/obj/" + juce::String (objId) + "/xyz";
        msg = juce::OSCMessage (oscAddress);
        msg.addFloat32 (admX);
        msg.addFloat32 (admY);
        msg.addFloat32 (admZ);
    }
    else
    {
        // Polar: send /adm/obj/N/aed
        float admAz, admEl, admDist;
        ADMOSCMapping::inversePolarMapping (x, y, z, admPolarConfigs[mapping - 4], admAz, admEl, admDist);

        oscAddress = "/adm/obj/" + juce::String (objId) + "/aed";
        msg = juce::OSCMessage (oscAddress);
        msg.addFloat32 (admAz);
        msg.addFloat32 (admEl);
        msg.addFloat32 (admDist);
    }

    // Send to all ADM-OSC targets with txEnable
    for (int t = 0; t < MAX_TARGETS; ++t)
    {
        if (targetConfigs[static_cast<size_t>(t)].protocol == Protocol::ADMOSC &&
            targetConfigs[static_cast<size_t>(t)].txEnabled)
        {
            sendMessage (t, msg);
        }
    }
}

void OSCManager::updateADMOSCListeners()
{
    if (!listening) return;

    // Collect unique ports needed for ADM-OSC targets with rxEnabled
    std::set<int> neededPorts;
    for (int t = 0; t < MAX_TARGETS; ++t)
    {
        const auto& tc = targetConfigs[static_cast<size_t>(t)];
        if (tc.protocol == Protocol::ADMOSC && tc.rxEnabled && tc.port > 0)
        {
            // Skip if same as global UDP receive port (already covered)
            if (tc.port != globalConfig.udpReceivePort)
                neededPorts.insert (tc.port);
        }
    }

    // Remove extra listeners whose ports are no longer needed
    admExtraListeners.erase (
        std::remove_if (admExtraListeners.begin(), admExtraListeners.end(),
            [&neededPorts] (const ADMExtraListener& el)
            {
                return neededPorts.find (el.port) == neededPorts.end();
            }),
        admExtraListeners.end());

    // Collect currently active ports
    std::set<int> activePorts;
    for (const auto& el : admExtraListeners)
        activePorts.insert (el.port);

    // Open new listeners for ports not yet active
    for (int port : neededPorts)
    {
        if (activePorts.find (port) != activePorts.end())
            continue;  // already listening

        ADMExtraListener el;
        el.port     = port;
        el.receiver = std::make_unique<OSCReceiverWithSenderIP>();
        el.listener = std::make_unique<UDPListener> (*this);

        // Same routing as the main UDP receiver — push into the shared
        // ingest queue so ADM-OSC traffic also benefits from coalesce +
        // bounded FIFO. Set before connect, as for the main receiver.
        {
            auto* gatePtr = &pairGate;
            const int admPort = port;
            el.receiver->setRawDataCallback ([gatePtr, admPort]
                (juce::MemoryBlock data, juce::String senderIP, int /*senderPort*/)
            {
                gatePtr->receive (std::move (data), std::move (senderIP),
                                  admPort, ConnectionMode::UDP);
            });
            el.receiver->addListener (el.listener.get());
        }

        if (el.receiver->connect (port))
        {
            logger.logText ("ADM-OSC: listening on extra port " + juce::String (port));
            admExtraListeners.push_back (std::move (el));
        }
        else
        {
            portUnavailable ("ADM-OSC", port, "UDP");
        }
    }
}

void OSCManager::sendADMOSCGain (int channelIndex)
{
    if (admReceiving) return;

    int numInputs = state.getIntParameter (WFSParameterIDs::inputChannels);
    if (channelIndex < 0 || channelIndex >= numInputs) return;

    float dB = static_cast<float> (state.getInputParameter (channelIndex, WFSParameterIDs::inputAttenuation));
    dB = juce::jlimit (-92.0f, 0.0f, dB);
    float gainLinear = (dB <= -92.0f) ? 0.0f : std::pow (10.0f, dB / 20.0f);
    gainLinear = juce::jlimit (0.0f, 1.0f, gainLinear);

    int objId = state.getInputChannelNumber (channelIndex);  // permanent number on the wire
    juce::OSCMessage msg ("/adm/obj/" + juce::String (objId) + "/gain");
    msg.addFloat32 (gainLinear);

    for (int t = 0; t < MAX_TARGETS; ++t)
    {
        if (targetConfigs[static_cast<size_t>(t)].protocol == Protocol::ADMOSC &&
            targetConfigs[static_cast<size_t>(t)].txEnabled)
        {
            sendMessage (t, msg);
        }
    }
}

void OSCManager::sendADMOSCName (int channelIndex)
{
    if (admReceiving) return;

    int numInputs = state.getIntParameter (WFSParameterIDs::inputChannels);
    if (channelIndex < 0 || channelIndex >= numInputs) return;

    juce::var nameVar = state.getInputParameter (channelIndex, WFSParameterIDs::inputName);
    juce::String name = nameVar.toString();

    int objId = state.getInputChannelNumber (channelIndex);  // permanent number on the wire
    juce::OSCMessage msg ("/adm/obj/" + juce::String (objId) + "/name");
    msg.addString (name);

    for (int t = 0; t < MAX_TARGETS; ++t)
    {
        if (targetConfigs[static_cast<size_t>(t)].protocol == Protocol::ADMOSC &&
            targetConfigs[static_cast<size_t>(t)].txEnabled)
        {
            sendMessage (t, msg);
        }
    }
}

void OSCManager::sendRemotePadConfig (bool enabled, int gridCols, int gridRows,
                                      float sensitivity, const std::map<int, int>& zoneToInput)
{
    // Cache for state dump replay on reconnect
    cachedPadConfig.enabled = enabled;
    cachedPadConfig.gridCols = gridCols;
    cachedPadConfig.gridRows = gridRows;
    cachedPadConfig.sensitivity = sensitivity;
    cachedPadConfig.zoneToInput = zoneToInput;

    // Build messages
    std::vector<juce::OSCMessage> messages;

    {
        juce::OSCMessage msg ("/remote/pad/enabled");
        msg.addInt32 (enabled ? 1 : 0);
        messages.push_back (std::move (msg));
    }

    if (enabled)
    {
        {
            juce::OSCMessage msg ("/remote/pad/gridLayout");
            msg.addInt32 (gridCols);
            msg.addInt32 (gridRows);
            messages.push_back (std::move (msg));
        }
        {
            juce::OSCMessage msg ("/remote/pad/sensitivity");
            msg.addFloat32 (sensitivity);
            messages.push_back (std::move (msg));
        }

        // Send config for ALL zones (assigned get colour, unassigned get grey)
        int totalPads = gridCols * gridRows;
        for (int z = 0; z < totalPads; ++z)
        {
            juce::OSCMessage msg ("/remote/pad/zoneConfig");
            msg.addInt32 (z);

            auto it = zoneToInput.find (z);
            if (it != zoneToInput.end())
            {
                int inputChannel = it->second;
                float hue = std::fmod (static_cast<float> (inputChannel) * 0.13f, 1.0f);
                auto colour = juce::Colour::fromHSV (hue, 0.7f, 0.9f, 1.0f);
                msg.addInt32 (state.getInputChannelNumber (inputChannel));  // permanent number on the wire
                msg.addInt32 (static_cast<int> (colour.getRed()));
                msg.addInt32 (static_cast<int> (colour.getGreen()));
                msg.addInt32 (static_cast<int> (colour.getBlue()));
            }
            else
            {
                msg.addInt32 (0);  // unassigned
                msg.addInt32 (80);
                msg.addInt32 (80);
                msg.addInt32 (80);
            }
            messages.push_back (std::move (msg));
        }

        {
            juce::OSCMessage msg ("/remote/pad/zoneCount");
            msg.addInt32 (totalPads);
            messages.push_back (std::move (msg));
        }
    }

    // Send to all connected Remote targets
    for (int t = 0; t < MAX_TARGETS; ++t)
    {
        if (targetConfigs[static_cast<size_t> (t)].protocol == Protocol::Remote &&
            remoteStates[static_cast<size_t> (t)].phase == RemoteConnectionState::Phase::Connected)
        {
            for (auto& msg : messages)
                sendMessage (t, msg);
        }
    }
}

} // namespace WFSNetwork
