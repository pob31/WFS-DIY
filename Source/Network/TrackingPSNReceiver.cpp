#include "TrackingPSNReceiver.h"
#include "../../spatcore/dsp/TrackingPositionFilter.h"
#include "OSCLogger.h"
#include "TrackingOrientation.h"

#if JUCE_WINDOWS
 #include <winsock2.h>
 #include <ws2tcpip.h>
#else
 #include <arpa/inet.h>
 #include <netinet/in.h>
 #include <sys/socket.h>
#endif

namespace WFSNetwork
{

//==============================================================================
// TrackingPSNReceiver
//==============================================================================

TrackingPSNReceiver::TrackingPSNReceiver(WFSValueTreeState& valueTreeState)
    : Thread("PSN Tracking Receiver")
    , state(valueTreeState)
{
    // The queue drains on the message thread and applies each update via the
    // existing (now message-thread-only) routing methods.
    ingestQueue.setApply ([this] (const TrackingUpdate& u)
    {
        if (u.hasPos) routePositionToInputs (u.key, u.x, u.y, u.z);
        if (u.hasOri) routeOrientationToInputs (u.key, u.rotation);
    });
}

TrackingPSNReceiver::~TrackingPSNReceiver()
{
    stop();
}

bool TrackingPSNReceiver::start(int portNumber,
                                 const juce::String& interfaceAddress,
                                 const juce::String& multicast)
{
    // Stop any existing receiver
    stop();

    port = portNumber;
    networkInterface = interfaceAddress;
    multicastAddress = multicast;

    // On every address: outside Windows, a socket bound to an interface's own
    // address never gets what is sent to a multicast group.
    if (!socket.bindToPort(port))
    {
        DBG("TrackingPSNReceiver: Failed to bind to port " << port);
        return false;
    }

    // Join multicast group
    if (!joinGroup())
    {
        DBG("TrackingPSNReceiver: Failed to join multicast group " << multicastAddress);
        socket.shutdown();
        return false;
    }

    // Start the receiver thread
    shouldStop = false;
    startThread();

    return true;
}

bool TrackingPSNReceiver::joinGroup()
{
    const auto handle = socket.getRawSocketHandle();

   #if JUCE_LINUX && defined (IP_MULTICAST_ALL)
    // Linux hands a socket the groups any program on the computer has joined,
    // on any interface, unless told not to
    const int off = 0;
    setsockopt (handle, IPPROTO_IP, IP_MULTICAST_ALL, &off, sizeof (off));
   #endif

    const auto join = [this, handle] (const juce::String& address)
    {
        ip_mreq request {};
        return inet_pton (AF_INET, multicastAddress.toRawUTF8(), &request.imr_multiaddr) == 1
            && inet_pton (AF_INET, address.toRawUTF8(), &request.imr_interface) == 1
            && setsockopt (handle, IPPROTO_IP, IP_ADD_MEMBERSHIP,
                           reinterpret_cast<const char*> (&request), sizeof (request)) == 0;
    };

    if (networkInterface.isNotEmpty())
        return join (networkInterface);

    // No interface chosen: all of them. Joining on the default one alone finds
    // the tracker only when it happens to be on that network.
    bool joined = false;
    for (const auto& address : juce::IPAddress::getAllAddresses (false))
        if (! address.isNull() && address.address[0] < 224)
            joined = join (address.toString()) || joined;
    return joined;
}

void TrackingPSNReceiver::stop()
{
    if (isThreadRunning())
    {
        shouldStop = true;
        socket.shutdown();  // Unblock any waiting read
        stopThread(1000);   // Wait up to 1 second
    }
}

void TrackingPSNReceiver::setTransformations(float newOffsetX, float newOffsetY, float newOffsetZ,
                                              float newScaleX, float newScaleY, float newScaleZ,
                                              bool newFlipX, bool newFlipY, bool newFlipZ)
{
    offsetX = newOffsetX;
    offsetY = newOffsetY;
    offsetZ = newOffsetZ;
    scaleX = newScaleX;
    scaleY = newScaleY;
    scaleZ = newScaleZ;
    flipX = newFlipX;
    flipY = newFlipY;
    flipZ = newFlipZ;
}

TrackingPSNReceiver::Statistics TrackingPSNReceiver::getStatistics() const
{
    return {
        packetsReceived.load(),
        trackersProcessed.load(),
        positionsRouted.load(),
        orientationsRouted.load()
    };
}

void TrackingPSNReceiver::resetStatistics()
{
    packetsReceived = 0;
    trackersProcessed = 0;
    positionsRouted = 0;
    orientationsRouted = 0;
}

//==============================================================================
// Thread
//==============================================================================

void TrackingPSNReceiver::run()
{
    char buffer[::psn::MAX_UDP_PACKET_SIZE];

    while (!shouldStop.load() && !threadShouldExit())
    {
        // Wait for data with timeout to allow checking shouldStop periodically
        if (!socket.waitUntilReady(true, 50))  // 50ms timeout
            continue;

        int bytesRead = socket.read(buffer, sizeof(buffer), false);

        if (bytesRead > 0)
        {
            ++packetsReceived;

            // Decode the PSN packet
            if (decoder.decode(buffer, static_cast<size_t>(bytesRead)))
            {
                // Process all trackers in the decoded data
                const auto& data = decoder.get_data();
                for (const auto& [id, tracker] : data.trackers)
                {
                    processTrackerData(tracker);
                }
            }
        }
    }
}

//==============================================================================
// Internal Processing
//==============================================================================

void TrackingPSNReceiver::processTrackerData(const ::psn::tracker& tracker)
{
    // NETWORK THREAD — decode + transform only. Never touch the ValueTree here;
    // build one decoded update and push it to the queue, which drains and writes
    // on the message thread.
    ++trackersProcessed;

    TrackingUpdate update;
    update.key = tracker.get_id();

    // Process position if available
    if (tracker.is_pos_set())
    {
        auto pos = tracker.get_pos();

        // Apply transformations: offset -> scale -> flip
        float x = (pos.x + offsetX.load()) * scaleX.load();
        float y = (pos.y + offsetY.load()) * scaleY.load();
        float z = (pos.z + offsetZ.load()) * scaleZ.load();

        if (flipX.load()) x = -x;
        if (flipY.load()) y = -y;
        if (flipZ.load()) z = -z;

        update.x = x;
        update.y = y;
        update.z = z;
        update.hasPos = true;
    }

    // Process orientation if available
    if (tracker.is_ori_set())
    {
        auto ori = tracker.get_ori();
        // A rotation axis whose length is the angle in radians (PosiStageNet
        // 2.03). Its yaw goes to inputRotation, for the directivity.
        update.rotation = TrackingOrientation::yawFromRotationVector (ori.x, ori.y, ori.z);
        update.hasOri = true;
    }

    if (update.hasPos || update.hasOri)
        ingestQueue.push (update);
}

void TrackingPSNReceiver::routePositionToInputs(int trackingId, float x, float y, float z)
{
    JUCE_ASSERT_MESSAGE_THREAD  // runs only on the ingest-queue drain

    int numInputs = state.getNumInputChannels();
    bool anyRouted = false;

    // Inputs can be added while tracking runs
    if (positionFilter != nullptr && positionFilter->getNumInputs() < numInputs)
        positionFilter->resize (numInputs);

    for (int ch = 0; ch < numInputs; ++ch)
    {
        auto posSection = state.getInputPositionSection(ch);
        if (!posSection.isValid())
            continue;

        // Check if this input's tracking ID matches
        int inputTrackingId = posSection.getProperty(WFSParameterIDs::inputTrackingID, 0);
        if (inputTrackingId != trackingId)
            continue;

        // Check if tracking is active for this input
        bool trackingActive = posSection.getProperty(WFSParameterIDs::inputTrackingActive, false);
        if (!trackingActive)
            continue;

        // Apply position filter (smoothing + jump detection)
        float fx = x, fy = y, fz = z;
        float smooth = static_cast<float> (posSection.getProperty (WFSParameterIDs::inputTrackingSmooth, 100));

        if (smooth > 0.0f && positionFilter != nullptr)
        {
            if (! positionFilter->filterPosition (ch, trackingId, fx, fy, fz,
                                                  true, true, true, smooth))
                continue; // sample rejected (jump detected)
        }

        // Update offset coordinates (tracking updates offset, not base position)
        // The write fires the ValueTree listeners, which update the map and broadcast to targets.
        // Live tracking is transient — suppress dirty flagging in the snapshot scope.
        // Phase 5b: tag as Tracking-origin so MCP staleness/notifications can
        // distinguish a live position update from a manual edit or AI write.
        WFSNetwork::OriginTagScope originScope { WFSNetwork::OriginTag::Tracking };
        ParameterDirtyTracker::ScopedInternalWrite guard (dirtyTracker);
        // Through the store (no undo), so its range clamp and its NaN refusal
        // hold for tracking as for every other writer.
        state.setParameterWithoutUndo (WFSParameterIDs::inputOffsetX, fx, ch);
        state.setParameterWithoutUndo (WFSParameterIDs::inputOffsetY, fy, ch);
        state.setParameterWithoutUndo (WFSParameterIDs::inputOffsetZ, fz, ch);

        anyRouted = true;
    }

    if (anyRouted)
    {
        ++positionsRouted;

        if (logger != nullptr && logger->getEnabled())
        {
            LogEntry entry;
            entry.timestamp = juce::Time::getCurrentTime();
            entry.direction = "Rx";
            entry.protocol = Protocol::PSN;
            entry.transport = ConnectionMode::UDP;
            entry.port = port;
            entry.address = "/tracking/psn/" + juce::String (trackingId);
            entry.arguments = "x=" + juce::String (x, 3) + " y=" + juce::String (y, 3) + " z=" + juce::String (z, 3);
            logger->logEntry (entry);
        }
    }
}

void TrackingPSNReceiver::routeOrientationToInputs(int trackingId, float rotation)
{
    JUCE_ASSERT_MESSAGE_THREAD  // runs only on the ingest-queue drain

    int numInputs = state.getNumInputChannels();
    bool anyRouted = false;

    for (int ch = 0; ch < numInputs; ++ch)
    {
        auto posSection = state.getInputPositionSection(ch);
        auto directivitySection = state.getInputDirectivitySection(ch);

        if (!posSection.isValid() || !directivitySection.isValid())
            continue;

        // Check if this input's tracking ID matches
        int inputTrackingId = posSection.getProperty(WFSParameterIDs::inputTrackingID, 0);
        if (inputTrackingId != trackingId)
            continue;

        // Check if tracking is active for this input
        bool trackingActive = posSection.getProperty(WFSParameterIDs::inputTrackingActive, false);
        if (!trackingActive)
            continue;

        // Update inputRotation in directivity section — live tracking, not a user edit.
        // Through the store, like the position.
        OriginTagScope originScope { OriginTag::Tracking };
        ParameterDirtyTracker::ScopedInternalWrite guard (dirtyTracker);
        state.setParameterWithoutUndo (WFSParameterIDs::inputRotation, TrackingOrientation::toInputRotation (rotation), ch);

        anyRouted = true;
    }

    if (anyRouted)
        ++orientationsRouted;
}

} // namespace WFSNetwork
