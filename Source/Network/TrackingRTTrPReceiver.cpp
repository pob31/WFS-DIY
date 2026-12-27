#include "TrackingRTTrPReceiver.h"
#include "TrackingOrientation.h"
#include "../../spatcore/dsp/TrackingPositionFilter.h"
#include "OSCLogger.h"
#include <cmath>

namespace WFSNetwork
{

//==============================================================================
// TrackingRTTrPReceiver
//==============================================================================

TrackingRTTrPReceiver::TrackingRTTrPReceiver(WFSValueTreeState& valueTreeState)
    : Thread("RTTrP Tracking Receiver")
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

TrackingRTTrPReceiver::~TrackingRTTrPReceiver()
{
    stop();
}

bool TrackingRTTrPReceiver::start(int portNumber)
{
    // Stop any existing receiver
    stop();

    port = portNumber;

    // Bind socket to port
    socket.setEnablePortReuse(false);   // a port another program has is then refused, not shared
    if (!socket.bindToPort(port))
    {
        DBG("TrackingRTTrPReceiver: Failed to bind to port " << port);
        return false;
    }

    // Start the receiver thread
    shouldStop = false;
    startThread();

    return true;
}

void TrackingRTTrPReceiver::stop()
{
    if (isThreadRunning())
    {
        shouldStop = true;
        socket.shutdown();  // Unblock any waiting read
        stopThread(1000);   // Wait up to 1 second
    }
}

void TrackingRTTrPReceiver::setTransformations(float newOffsetX, float newOffsetY, float newOffsetZ,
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

TrackingRTTrPReceiver::Statistics TrackingRTTrPReceiver::getStatistics() const
{
    return {
        packetsReceived.load(),
        trackersProcessed.load(),
        positionsRouted.load(),
        orientationsRouted.load()
    };
}

void TrackingRTTrPReceiver::resetStatistics()
{
    packetsReceived = 0;
    trackersProcessed = 0;
    positionsRouted = 0;
    orientationsRouted = 0;
}

//==============================================================================
// Thread
//==============================================================================

void TrackingRTTrPReceiver::run()
{
    char buffer[RTTrP::MAX_PACKET_SIZE];

    while (!shouldStop.load() && !threadShouldExit())
    {
        // Wait for data with timeout to allow checking shouldStop periodically
        if (!socket.waitUntilReady(true, 50))  // 50ms timeout
            continue;

        int bytesRead = socket.read(buffer, sizeof(buffer), false);

        if (bytesRead > 0)
        {
            ++packetsReceived;

            // Decode the RTTrP packet
            if (decoder.decode(buffer, static_cast<size_t>(bytesRead)))
            {
                // Process all trackables in the decoded data
                for (const auto& [id, trackable] : decoder.getTrackables())
                {
                    processTrackable(trackable);
                }
            }
        }
    }
}

//==============================================================================
// Internal Processing
//==============================================================================

void TrackingRTTrPReceiver::processTrackable(const RTTrP::Trackable& trackable)
{
    // NETWORK THREAD — decode + transform only. Never touch the ValueTree here;
    // build one decoded update and push it to the queue, which drains and writes
    // on the message thread.
    ++trackersProcessed;

    TrackingUpdate update;
    update.key = trackable.id;

    // Process position if available
    if (trackable.hasPosition)
    {
        const auto& pos = trackable.position;

        // Apply transformations: offset -> scale -> flip
        float x = static_cast<float>((pos.x + offsetX.load()) * scaleX.load());
        float y = static_cast<float>((pos.y + offsetY.load()) * scaleY.load());
        float z = static_cast<float>((pos.z + offsetZ.load()) * scaleZ.load());

        if (flipX.load()) x = -x;
        if (flipY.load()) y = -y;
        if (flipZ.load()) z = -z;

        update.x = x;
        update.y = y;
        update.z = z;
        update.hasPos = true;
    }

    // Process orientation if available
    // Prefer quaternion if available, otherwise use Euler angles
    if (trackable.hasQuaternion)
    {
        const auto& q = trackable.quaternion;
        update.rotation = TrackingOrientation::yawFromQuaternion (q.qx, q.qy, q.qz, q.qw);
        update.hasOri = true;
    }
    else if (trackable.hasEuler)
    {
        // The angle about Z, whose place depends on the order. BlackTrax always
        // sends 0x0123 (X, then Y, then Z). Radians, as the specification says.
        const auto& e = trackable.euler;
        const bool zIsThird = (e.order & 0x00F) == 0x003;
        const double yaw = zIsThird ? e.r3
                         : (e.order & 0x0F0) == 0x030 ? e.r2
                         : (e.order & 0xF00) == 0x300 ? e.r1
                                                      : e.r3;
        update.rotation = static_cast<float>(juce::radiansToDegrees (std::remainder (yaw, juce::MathConstants<double>::twoPi)));
        update.hasOri = true;
    }

    if (update.hasPos || update.hasOri)
        ingestQueue.push (update);
}

void TrackingRTTrPReceiver::routePositionToInputs(int trackingId, float x, float y, float z)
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
        // Phase 5b: tag as Tracking-origin for the MCP staleness/notifications path.
        OriginTagScope originScope { OriginTag::Tracking };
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
            entry.protocol = Protocol::RTTrP;
            entry.transport = ConnectionMode::UDP;
            entry.port = port;
            entry.address = "/tracking/rttrp/" + juce::String (trackingId);
            entry.arguments = "x=" + juce::String (x, 3) + " y=" + juce::String (y, 3) + " z=" + juce::String (z, 3);
            logger->logEntry (entry);
        }
    }
}

void TrackingRTTrPReceiver::routeOrientationToInputs(int trackingId, float rotation)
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
