#pragma once

#include <JuceHeader.h>
#include "../Parameters/WFSValueTreeState.h"
#include "../Parameters/WFSParameterIDs.h"
#include "../Parameters/WFSParameterDefaults.h"
#include "../Parameters/ParameterDirtyTracker.h"
#include "../Helpers/ChannelOrderWatch.h"
#include "../Helpers/CoordinateConverter.h"
#include "../Network/OSCProtocolTypes.h"

/**
 * What a family of animated channels looks like to the processor.
 *
 * Inputs and effect returns are animated by the same motion law. They differ in
 * where their properties live, what those are called, which guards apply and,
 * above all, in what a step of the animation DOES: an input's position is
 * written back to the tree, while an effect return keeps the position the
 * operator authored and the animation is published as an offset that the
 * calculation engine adds. A family carries those differences and nothing else,
 * so the law below has exactly one implementation.
 *
 * An invalid Identifier means the family has no such property, and its reader
 * applies the documented fallback instead of a default value.
 */
struct AutomOtionFamily
{
    // The sections of one channel. channelSection may return an invalid tree.
    std::function<juce::ValueTree (int)> otomoSection, positionSection, channelSection;

    /** How the operator names this channel, lower case: "input 3", "effect 2".
        Status-bar text is built from it, so it carries the number the operator
        sees - a permanent channel number for inputs - and never a slot. */
    std::function<juce::String (int)> channelLabel;

    /** The cluster this channel belongs to, 0 = none. Effects have no clusters. */
    std::function<int (int)> clusterOf;

    // The base position a movement starts from
    juce::Identifier posX, posY, posZ;

    // The movement itself. stayReturn invalid = this family always returns.
    juce::Identifier otomoX, otomoY, otomoZ, absRel, stayReturn, speedProfile,
                     duration, curve, trigger, threshold, reset, coordMode,
                     r, theta, rsph, phi;

    // Guards. Either one invalid = that guard never blocks this family.
    juce::Identifier trackingActive, samplerActive;

    // The stored pause latch (0 = paused, 1 = running). The processor acts on
    // writes to it and keeps it equal to its own run-state.
    juce::Identifier pauseLatch;

    int numSlots = 64;

    /** How long the level has to stay below the reset threshold before an audio
        trigger re-arms. Zero re-arms on the first tick below it. */
    float rearmHoldSeconds = 0.0f;

    /** Non-null puts the family in OFFSET MODE: every step publishes
        (current - authored) through this sink and the position properties are
        never written. Null writes the position itself. */
    std::function<void (int, float, float, float)> writeOffset;

    /** The input family: today's behaviour, property for property. */
    static AutomOtionFamily inputs (WFSValueTreeState& vts, int numInputs = 64)
    {
        AutomOtionFamily f;
        f.otomoSection    = [&vts] (int i) { return vts.getInputAutoMotionSection (i); };
        f.positionSection = [&vts] (int i) { return vts.getInputPositionSection (i); };
        f.channelSection  = [&vts] (int i) { return vts.getInputChannelSection (i); };
        f.channelLabel    = [&vts] (int i) { return "input " + juce::String (vts.getInputChannelNumber (i)); };
        f.clusterOf       = [&vts] (int i)
        {
            return static_cast<int> (vts.getInputPositionSection (i)
                                         .getProperty (WFSParameterIDs::inputCluster, 0));
        };
        f.posX = WFSParameterIDs::inputPositionX;
        f.posY = WFSParameterIDs::inputPositionY;
        f.posZ = WFSParameterIDs::inputPositionZ;
        f.otomoX = WFSParameterIDs::inputOtomoX;
        f.otomoY = WFSParameterIDs::inputOtomoY;
        f.otomoZ = WFSParameterIDs::inputOtomoZ;
        f.absRel = WFSParameterIDs::inputOtomoAbsoluteRelative;
        f.stayReturn = WFSParameterIDs::inputOtomoStayReturn;
        f.speedProfile = WFSParameterIDs::inputOtomoSpeedProfile;
        f.duration = WFSParameterIDs::inputOtomoDuration;
        f.curve = WFSParameterIDs::inputOtomoCurve;
        f.trigger = WFSParameterIDs::inputOtomoTrigger;
        f.threshold = WFSParameterIDs::inputOtomoThreshold;
        f.reset = WFSParameterIDs::inputOtomoReset;
        f.coordMode = WFSParameterIDs::inputOtomoCoordinateMode;
        f.r = WFSParameterIDs::inputOtomoR;
        f.theta = WFSParameterIDs::inputOtomoTheta;
        f.rsph = WFSParameterIDs::inputOtomoRsph;
        f.phi = WFSParameterIDs::inputOtomoPhi;
        f.trackingActive = WFSParameterIDs::inputTrackingActive;
        f.samplerActive = WFSParameterIDs::inputSamplerActive;
        f.pauseLatch = WFSParameterIDs::inputOtomoPauseResume;
        f.numSlots = numInputs;
        return f;
    }

    /** The effect family: an offset sink, no Stay, no tracking, no sampler.
        An effect return always comes home, because its authored position is
        where the operator put that room in the show, and a movement that ended
        somewhere else would move the room itself, silently and for good. */
    static AutomOtionFamily effects (WFSValueTreeState& vts,
                                     std::function<void (int, float, float, float)> sink,
                                     int numEffects = WFSParameterDefaults::maxEffectChannels)
    {
        AutomOtionFamily f;
        f.otomoSection    = [&vts] (int i) { return vts.getEffectAutoMotionSection (i); };
        f.positionSection = [&vts] (int i) { return vts.getEffectPositionSection (i); };
        f.channelSection  = [&vts] (int i) { return vts.getEffectChannelSection (i); };
        f.channelLabel    = [] (int i) { return "effect " + juce::String (i + 1); };
        f.clusterOf       = [] (int) { return 0; };
        f.posX = WFSParameterIDs::effectPositionX;
        f.posY = WFSParameterIDs::effectPositionY;
        f.posZ = WFSParameterIDs::effectPositionZ;
        f.otomoX = WFSParameterIDs::effectOtomoX;
        f.otomoY = WFSParameterIDs::effectOtomoY;
        f.otomoZ = WFSParameterIDs::effectOtomoZ;
        f.absRel = WFSParameterIDs::effectOtomoAbsoluteRelative;
        // stayReturn deliberately left invalid: this family always returns
        f.speedProfile = WFSParameterIDs::effectOtomoSpeedProfile;
        f.duration = WFSParameterIDs::effectOtomoDuration;
        f.curve = WFSParameterIDs::effectOtomoCurve;
        f.trigger = WFSParameterIDs::effectOtomoTrigger;
        f.threshold = WFSParameterIDs::effectOtomoThreshold;
        f.reset = WFSParameterIDs::effectOtomoReset;
        f.coordMode = WFSParameterIDs::effectOtomoCoordinateMode;
        f.r = WFSParameterIDs::effectOtomoR;
        f.theta = WFSParameterIDs::effectOtomoTheta;
        f.rsph = WFSParameterIDs::effectOtomoRsph;
        f.phi = WFSParameterIDs::effectOtomoPhi;
        // trackingActive / samplerActive left invalid: neither guard applies
        f.pauseLatch = WFSParameterIDs::effectOtomoPauseResume;
        f.numSlots = numEffects;
        f.rearmHoldSeconds = 0.5f;
        f.writeOffset = std::move (sink);
        return f;
    }
};

/**
 * AutomOtion Processor for WFS Input Position Animation
 *
 * Provides programmed point-to-point movement for input channel positions.
 * Called at 50Hz from the MainComponent timer callback.
 *
 * Features:
 * - Absolute or relative destination coordinates
 * - Configurable duration (0.1s to 3600s)
 * - Speed profile (0% = constant speed, 100% = bell curve acceleration)
 * - Path curve (-100% to +100% bends perpendicular to direction in XY plane)
 * - Stay at destination or return to origin
 * - Global stop/pause controls
 * - Only active when tracking is disabled for the input
 */
class AutomOtionProcessor : private juce::ValueTree::Listener
{
public:
    //==========================================================================
    // A transport asked from outside
    //==========================================================================

    /** What was asked of this processor: a movement, a cluster's, all of them. */
    enum class Asked { start, stop, pause, resume, clusterStart, clusterStop, clusterPause, clusterResume,
                       stopAll, pauseAll, resumeAll };

    /** A transport asked from outside this processor (a screen, a controller,
        a message), once per call and after it was done: a cluster's start is
        one asking, not one for each of its members. Not the movements an audio
        trigger starts, which every machine that hears the audio starts by
        itself. The slot is the one given, -1 for all. For the other processor
        of a pair (Network/Pair/, stage R4). Message thread. */
    std::function<void (Asked what, int slot)> onTransportAsked;

    //==========================================================================
    // State Enumeration
    //==========================================================================
    enum class State
    {
        Stopped,
        Playing,
        Paused,
        Returning
    };

    //==========================================================================
    // Per-Input AutomOtion State
    //==========================================================================
    struct AutomOtionState
    {
        State state = State::Stopped;

        // Starting position (captured when movement begins)
        float startX = 0.0f;
        float startY = 0.0f;
        float startZ = 0.0f;

        // Target position (absolute coordinates)
        float targetX = 0.0f;
        float targetY = 0.0f;
        float targetZ = 0.0f;

        // Parameters (captured at movement start)
        float duration = 5.0f;
        int speedProfile = 0;     // 0-100%
        int curve = 0;            // -100 to +100
        bool isAbsolute = true;
        bool shouldReturn = false;

        // Progress tracking
        float elapsedTime = 0.0f;
        bool inReturnPhase = false;

        // Original position (for return functionality)
        float originalX = 0.0f;
        float originalY = 0.0f;
        float originalZ = 0.0f;

        // Output offsets (applied to base position)
        float offsetX = 0.0f;
        float offsetY = 0.0f;
        float offsetZ = 0.0f;

        // Current animated position (for UI display)
        float currentX = 0.0f;
        float currentY = 0.0f;
        float currentZ = 0.0f;

        // Return fade state (fade out 50ms → snap → fade in 50ms)
        enum class ReturnPhase { None, FadeOut, Snap, FadeIn };
        ReturnPhase returnPhase = ReturnPhase::None;
        float returnFadeTime = 0.0f;
        float returnGain = 1.0f;  // Read from audio thread (written at 50Hz, safe for audio)

        // Audio trigger state
        float currentShortPeakDb = -200.0f;  // Latest short peak level from audio
        float currentRmsDb = -200.0f;        // Latest RMS level from audio
        bool triggerArmed = true;            // Ready to trigger on audio peak
        bool waitingForRearm = false;        // Movement complete, waiting for RMS to drop
        float rearmHoldTime = 0.0f;          // How long the level has held below the reset threshold

        // Coordinate mode for this movement (captured at start)
        int coordinateMode = 0;  // 0=Cartesian, 1=Cylindrical, 2=Spherical

        // Polar start position (captured at movement start)
        float startR = 0.0f;       // Cylindrical radius
        float startTheta = 0.0f;   // Azimuth (shared cyl/sph)
        float startRsph = 0.0f;    // Spherical radius
        float startPhi = 0.0f;     // Elevation

        // Polar target position
        float targetR = 0.0f;
        float targetTheta = 0.0f;
        float targetRsph = 0.0f;
        float targetPhi = 0.0f;
    };

    //==========================================================================
    // Construction
    //==========================================================================
    AutomOtionProcessor (WFSValueTreeState& state, AutomOtionFamily channelFamily)
        : valueTreeState (state), family (std::move (channelFamily)),
          numInputChannels (family.numSlots)
    {
        states.resize (static_cast<size_t> (numInputChannels));
        valueTreeState.addListener (this);
    }

    ~AutomOtionProcessor() override
    {
        valueTreeState.removeListener (this);
    }

    /** The input family, which is what every caller that names a count means. */
    explicit AutomOtionProcessor (WFSValueTreeState& state, int numInputs = 64)
        : AutomOtionProcessor (state, AutomOtionFamily::inputs (state, numInputs))
    {
    }

    /** Wire up the dirty tracker so playback writes don't flag position as dirty. */
    void setDirtyTracker (ParameterDirtyTracker* tracker) { dirtyTracker = tracker; }

    //==========================================================================
    // Processing - Called at 50Hz
    //==========================================================================
    void process (float deltaTimeSeconds)
    {
        followReorderedChannels();

        // The triggers before the steps: one that starts a Shared Position cluster
        // starts all its members on the same tick
        for (int i = 0; i < numInputChannels; ++i)
            checkAudioTrigger (i, deltaTimeSeconds);

        for (int i = 0; i < numInputChannels; ++i)
            processInput (i, deltaTimeSeconds);

        syncPauseLatches();
    }

    /** Take every movement to the slot its channel is in now, and drop those of
        deleted channels: the states are kept by slot, and a step would move
        whichever channel is there. Each tick looks before it writes. */
    void followReorderedChannels()
    {
        std::vector<int> cameFrom;
        if (! channelOrder.moved (numInputChannels, family.channelSection, cameFrom))
            return;

        const auto old = states;
        for (size_t i = 0; i < states.size(); ++i)
        {
            states[i] = cameFrom[i] >= 0 ? old[static_cast<size_t> (cameFrom[i])] : AutomOtionState {};

            // Offset mode: the sink still holds the other channel's last step
            if (family.writeOffset != nullptr && states[i].state == State::Stopped)
                family.writeOffset (static_cast<int> (i), 0.0f, 0.0f, 0.0f);
        }
    }

    /** Make every channel's pause latch say what the processor is doing. Every
        stop, start and end of a movement passes through here within a tick, so
        a movement stopped while paused no longer leaves its pause button lit,
        whichever control stopped it. Run-state, not an edit: no undo entry. */
    void syncPauseLatches()
    {
        if (! family.pauseLatch.isValid())
            return;

        const juce::ScopedValueSetter<bool> guard (writingPauseLatches, true);

        // This processor's own account of what it is doing, as its steps are:
        // not an edit for the other processor of a pair, which keeps its own
        // (a movement one of the two does not run would be resumed by it)
        const spatcore::control::osc::OriginTagScope ownAccount { spatcore::control::osc::OriginTag::Move };
        for (int i = 0; i < numInputChannels; ++i)
        {
            auto section = family.otomoSection (i);
            if (! section.isValid())
                continue;

            const int latch = isPaused (i) ? 0 : 1;
            if (static_cast<int> (section.getProperty (family.pauseLatch, 1)) != latch)
                section.setProperty (family.pauseLatch, latch, nullptr);
        }
    }

    //==========================================================================
    // Per-Input Control Methods
    //==========================================================================

    /** Callback when motion start is blocked (for UI feedback) */
    std::function<void (int inputIndex, const juce::String& reason)> onMotionBlocked;

    /** Start motion for a specific input channel.
     *  @param inputIndex The input channel to animate
     *  @param autoMotionSourceIndex If >= 0, read AutomOtion parameters from this input
     *                               instead of inputIndex (used for cluster members)
     *  @param suppressBlockedFeedback If true, do not fire onMotionBlocked when the start
     *                                 is rejected (used by the audio-trigger path so a
     *                                 no-op trigger does not spam the status bar)
     *  @return true if a movement was actually started, false if it was blocked/no-op */
    bool startMotion (int inputIndex, int autoMotionSourceIndex = -1, bool suppressBlockedFeedback = false)
    {
        const TransportScope asked (*this, Asked::start, inputIndex, ! suppressBlockedFeedback);
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return false;

        followReorderedChannels();
        auto& state = states[static_cast<size_t> (inputIndex)];

        // If movement is already in progress, ignore (must complete before restart)
        if (state.state == State::Playing || state.state == State::Paused || state.state == State::Returning)
        {
            DBG ("AutomOtion: Cannot start motion on slot " << inputIndex << " - movement in progress");
            // inputIndex is a slot; these messages go to the status bar verbatim,
            // and slot + 1 would send the operator to a different live channel
            // once the list has a gap or has been reordered.
            if (onMotionBlocked && ! suppressBlockedFeedback)
                onMotionBlocked (inputIndex, "Motion already in progress on "
                                             + family.channelLabel (inputIndex));
            return false;
        }

        // The members of a Shared Position cluster are at one point and go
        // together: started with another of them, tracking or a sampler holds none
        // back. A tracker writes the offset, which goes along (as on the Map).
        const bool goesAlong = autoMotionSourceIndex >= 0 && isInSharedPositionCluster (inputIndex);

        // Check if tracking is enabled - reject if so
        if (! goesAlong && isTrackingActive (inputIndex))
        {
            DBG ("AutomOtion: Cannot start motion on slot " << inputIndex << " - tracking is active");
            if (onMotionBlocked && ! suppressBlockedFeedback)
                onMotionBlocked (inputIndex, "Tracking is active on "
                                             + family.channelLabel (inputIndex));
            return false;
        }

        // Check if sampler is active - reject if so
        if (! goesAlong && isSamplerActive (inputIndex))
        {
            DBG ("AutomOtion: Cannot start motion on slot " << inputIndex << " - sampler is active");
            if (onMotionBlocked && ! suppressBlockedFeedback)
                onMotionBlocked (inputIndex, "Sampler is active on "
                                             + family.channelLabel (inputIndex));
            return false;
        }

        // Note: the audio trigger flags (triggerArmed / waitingForRearm) are only
        // cleared once the start is committed (after the guards below). Clearing them
        // here would corrupt the trigger state on a blocked/no-op start — e.g. an
        // Absolute + Stay input re-triggered while already at its destination.

        // Get current base position from ValueTree
        auto posSection = family.positionSection (inputIndex);
        float baseX = static_cast<float> (posSection.getProperty (family.posX, 0.0f));
        float baseY = static_cast<float> (posSection.getProperty (family.posY, 0.0f));
        float baseZ = static_cast<float> (posSection.getProperty (family.posZ, 0.0f));

        // Get AutomOtion parameters (from source input if specified, for cluster support)
        int sourceIndex = (autoMotionSourceIndex >= 0) ? autoMotionSourceIndex : inputIndex;
        auto otomoSection = family.otomoSection (sourceIndex);
        bool isAbsolute = static_cast<int> (otomoSection.getProperty (family.absRel, 0)) == 0;
        // No Stay property at all means the family always returns
        bool shouldReturn = family.stayReturn.isValid()
                                ? static_cast<int> (otomoSection.getProperty (family.stayReturn, 0)) != 0
                                : true;
        int speedProfile = static_cast<int> (otomoSection.getProperty (family.speedProfile, 0));
        float duration = static_cast<float> (otomoSection.getProperty (family.duration, 5.0f));
        int curve = static_cast<int> (otomoSection.getProperty (family.curve, 0));
        int coordMode = static_cast<int> (otomoSection.getProperty (family.coordMode, 0));

        // Clamp duration to valid range
        duration = juce::jlimit (WFSParameterDefaults::inputOtomoDurationMin,
                                 WFSParameterDefaults::inputOtomoDurationMax,
                                 duration);

        // Store starting position (always Cartesian)
        state.startX = baseX;
        state.startY = baseY;
        state.startZ = baseZ;
        state.originalX = baseX;
        state.originalY = baseY;
        state.originalZ = baseZ;

        // Store coordinate mode
        state.coordinateMode = coordMode;

        if (coordMode == 1)  // Cylindrical
        {
            // Convert start position to cylindrical
            auto startCyl = WFSCoordinates::cartesianToCylindrical ({ baseX, baseY, baseZ });
            state.startR = startCyl.r;
            state.startTheta = startCyl.theta;
            // startZ already set

            // Get target in cylindrical
            float targetR = static_cast<float> (otomoSection.getProperty (family.r, 0.0f));
            float targetTheta = static_cast<float> (otomoSection.getProperty (family.theta, 0.0f));
            float targetZ = static_cast<float> (otomoSection.getProperty (family.otomoZ, 0.0f));

            if (isAbsolute)
            {
                state.targetR = targetR;
                state.targetTheta = targetTheta;
                state.targetZ = targetZ;
            }
            else
            {
                // Relative: add to start (radius clamped to >= 0)
                state.targetR = std::max (0.0f, state.startR + targetR);
                state.targetTheta = state.startTheta + targetTheta;  // Additive angle for spirals!
                state.targetZ = state.startZ + targetZ;
            }

            // Convert final target to Cartesian (for UI display and offset calculation)
            auto targetCart = WFSCoordinates::cylindricalToCartesian ({
                state.targetR, WFSCoordinates::normalizeAngle (state.targetTheta), state.targetZ });
            state.targetX = targetCart.x;
            state.targetY = targetCart.y;

            // Force curve to 0 for polar modes
            curve = 0;
        }
        else if (coordMode == 2)  // Spherical
        {
            // Convert start position to spherical
            auto startSph = WFSCoordinates::cartesianToSpherical ({ baseX, baseY, baseZ });
            state.startRsph = startSph.r;
            state.startTheta = startSph.theta;
            state.startPhi = startSph.phi;

            // Get target in spherical
            float targetR = static_cast<float> (otomoSection.getProperty (family.rsph, 0.0f));
            float targetTheta = static_cast<float> (otomoSection.getProperty (family.theta, 0.0f));
            float targetPhi = static_cast<float> (otomoSection.getProperty (family.phi, 0.0f));

            if (isAbsolute)
            {
                state.targetRsph = targetR;
                state.targetTheta = targetTheta;
                state.targetPhi = targetPhi;
            }
            else
            {
                // Relative: add to start (radius clamped to >= 0)
                state.targetRsph = std::max (0.0f, state.startRsph + targetR);
                state.targetTheta = state.startTheta + targetTheta;  // Additive angle for spirals!
                state.targetPhi = state.startPhi + targetPhi;        // Additive elevation for spirals!
            }

            // Convert final target to Cartesian (for UI display and offset
            // calculation). Elevation is not clamped, as on the way there
            // (calculatePolarPosition): past 90 the source goes over the pole.
            auto targetCart = WFSCoordinates::sphericalToCartesian ({
                state.targetRsph,
                WFSCoordinates::normalizeAngle (state.targetTheta),
                WFSCoordinates::normalizeAngle (state.targetPhi) });
            state.targetX = targetCart.x;
            state.targetY = targetCart.y;
            state.targetZ = targetCart.z;

            // Force curve to 0 for polar modes
            curve = 0;
        }
        else  // Cartesian (mode 0)
        {
            float destX = static_cast<float> (otomoSection.getProperty (family.otomoX, 0.0f));
            float destY = static_cast<float> (otomoSection.getProperty (family.otomoY, 0.0f));
            float destZ = static_cast<float> (otomoSection.getProperty (family.otomoZ, 0.0f));

            if (isAbsolute)
            {
                state.targetX = destX;
                state.targetY = destY;
                state.targetZ = destZ;
            }
            else
            {
                // Relative: destination is offset from current position
                state.targetX = baseX + destX;
                state.targetY = baseY + destY;
                state.targetZ = baseZ + destZ;
            }
        }

        // No further than a position goes: relative movements that stay add up,
        // and the stored place went on where nothing more was heard
        if (family.writeOffset == nullptr)
        {
            state.targetX = withinRange (state.targetX);
            state.targetY = withinRange (state.targetY);
            state.targetZ = withinRange (state.targetZ);
        }

        // Check if movement is meaningful: the path, not its end points. A
        // polar movement of whole turns (theta +360, the range allows +-3600
        // for that) ends where it starts and was refused as "(0, 0, 0)"
        // (re-audit F7). A source at the origin turning in place still is.
        constexpr float epsilon = 0.01f;
        bool travels = std::abs (state.targetX - baseX) >= epsilon
                    || std::abs (state.targetY - baseY) >= epsilon
                    || std::abs (state.targetZ - baseZ) >= epsilon;
        if (! travels && coordMode == 1)
            travels = juce::jmax (state.startR, state.targetR)
                        * juce::degreesToRadians (std::abs (state.targetTheta - state.startTheta)) >= epsilon;
        else if (! travels && coordMode == 2)
            travels = juce::jmax (state.startRsph, state.targetRsph)
                        * juce::degreesToRadians (std::abs (state.targetTheta - state.startTheta)
                                                  + std::abs (state.targetPhi - state.startPhi)) >= epsilon;

        if (! travels)
        {
            DBG ("AutomOtion: No meaningful movement on slot " << inputIndex << " - already at destination");
            if (onMotionBlocked && ! suppressBlockedFeedback)
                onMotionBlocked (inputIndex, isAbsolute
                    ? family.channelLabel (inputIndex).substring (0, 1).toUpperCase()
                        + family.channelLabel (inputIndex).substring (1)
                        + " is already at destination"
                    : "Relative destination is (0, 0, 0)");
            return false;
        }

        // All guards passed — commit the start. Disarm the audio trigger so it cannot
        // fire over this movement. It arms again once the movement is over, however
        // that ends and whatever started it, when the level has dropped.
        state.triggerArmed = false;
        state.waitingForRearm = true;
        state.rearmHoldTime = 0.0f;

        // Store parameters
        state.duration = duration;
        state.speedProfile = speedProfile;
        state.curve = curve;
        state.isAbsolute = isAbsolute;
        state.shouldReturn = shouldReturn;

        // Initialize motion
        state.elapsedTime = 0.0f;
        state.inReturnPhase = false;
        state.state = State::Playing;
        state.currentX = baseX;
        state.currentY = baseY;
        state.currentZ = baseZ;
        return true;
    }

    /** Stop motion for a specific input channel */
    void stopMotion (int inputIndex)
    {
        const TransportScope asked (*this, Asked::stop, inputIndex, true);
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return;

        auto& state = states[static_cast<size_t> (inputIndex)];
        state.state = State::Stopped;
        state.offsetX = 0.0f;
        state.offsetY = 0.0f;
        state.offsetZ = 0.0f;
        state.elapsedTime = 0.0f;
        state.inReturnPhase = false;
        state.returnPhase = AutomOtionState::ReturnPhase::None;
        state.returnGain = 1.0f;

        // In offset mode the sink holds the last step, so zeroing the local
        // copy alone would park the channel wherever the stop caught it.
        if (family.writeOffset != nullptr)
            family.writeOffset (inputIndex, 0.0f, 0.0f, 0.0f);
    }

    /** Pause motion for a specific input channel */
    void pauseMotion (int inputIndex)
    {
        const TransportScope asked (*this, Asked::pause, inputIndex, true);
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return;

        auto& state = states[static_cast<size_t> (inputIndex)];

        // The jump home at the end of a movement is not paused: the 0.1 s fade
        // around it would hold the source at whatever level it had reached.
        if (state.state == State::Playing)
        {
            state.state = State::Paused;
        }
    }

    /** Resume motion for a specific input channel */
    void resumeMotion (int inputIndex)
    {
        const TransportScope asked (*this, Asked::resume, inputIndex, true);
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return;

        auto& state = states[static_cast<size_t> (inputIndex)];
        if (state.state == State::Paused)
        {
            state.state = state.inReturnPhase ? State::Returning : State::Playing;
        }
    }

    //==========================================================================
    // Cluster-Aware Control Methods
    //==========================================================================

    /** Start motion for an input and all members of its cluster.
     *  If the input is a cluster reference, all cluster members use the
     *  reference input's AutomOtion parameters but their own start positions. */
    void startClusterMotion (int referenceInputIndex)
    {
        const TransportScope asked (*this, Asked::clusterStart, referenceInputIndex, true);
        if (referenceInputIndex < 0 || referenceInputIndex >= numInputChannels)
            return;

        startClusterMotionOf (referenceInputIndex, false);
    }

private:
    /** @param byTrigger  started by the reference's own audio trigger, which says
                          nothing in the status bar when nothing starts */
    bool startClusterMotionOf (int referenceInputIndex, bool byTrigger)
    {
        // Start the reference input itself
        const bool started = startMotion (referenceInputIndex, -1, byTrigger);

        // At one point, all of them go or none
        if (! started && isInSharedPositionCluster (referenceInputIndex))
            return false;

        // Check if this input belongs to a cluster. A family without clusters
        // reports 0 and returns here, so the input-shaped walk below is only
        // ever reached by the family whose channels are inputs.
        int clusterIdx = family.clusterOf (referenceInputIndex);

        if (clusterIdx < 1)
            return started;  // Not in a cluster, done

        // Start motion for all other inputs in the same cluster,
        // using the reference input's AutomOtion parameters
        auto inputs = valueTreeState.getInputsState();
        int numInputs = inputs.getNumChildren();

        for (int i = 0; i < numInputs; ++i)
        {
            if (i == referenceInputIndex)
                continue;

            auto input = inputs.getChild (i);
            auto pos = input.getChildWithName (WFSParameterIDs::Position);
            if (!pos.isValid())
                continue;

            int otherCluster = static_cast<int> (pos.getProperty (WFSParameterIDs::inputCluster, 0));
            if (otherCluster == clusterIdx)
            {
                // Start this cluster member with the reference input's AutomOtion params
                startMotion (i, referenceInputIndex, byTrigger);
            }
        }
        return started;
    }

    /** Its position is the cluster's: every write of it goes to all the members. */
    bool isInSharedPositionCluster (int inputIndex) const
    {
        const int cluster = family.clusterOf (inputIndex);
        return cluster > 0
            && static_cast<int> (valueTreeState.getClusterParameter (cluster, WFSParameterIDs::clusterReferenceMode)) == 2;
    }

public:

    /** Stop motion for an input and all members of its cluster */
    void stopClusterMotion (int referenceInputIndex)
    {
        const TransportScope asked (*this, Asked::clusterStop, referenceInputIndex, true);
        if (referenceInputIndex < 0 || referenceInputIndex >= numInputChannels)
            return;

        stopMotion (referenceInputIndex);

        int clusterIdx = family.clusterOf (referenceInputIndex);

        if (clusterIdx < 1)
            return;

        auto inputs = valueTreeState.getInputsState();
        int numInputs = inputs.getNumChildren();

        for (int i = 0; i < numInputs; ++i)
        {
            if (i == referenceInputIndex)
                continue;

            auto input = inputs.getChild (i);
            auto pos = input.getChildWithName (WFSParameterIDs::Position);
            if (!pos.isValid())
                continue;

            int otherCluster = static_cast<int> (pos.getProperty (WFSParameterIDs::inputCluster, 0));
            if (otherCluster == clusterIdx)
                stopMotion (i);
        }
    }

    /** Pause motion for an input and all members of its cluster */
    void pauseClusterMotion (int referenceInputIndex)
    {
        const TransportScope asked (*this, Asked::clusterPause, referenceInputIndex, true);
        if (referenceInputIndex < 0 || referenceInputIndex >= numInputChannels)
            return;

        pauseMotion (referenceInputIndex);

        int clusterIdx = family.clusterOf (referenceInputIndex);

        if (clusterIdx < 1)
            return;

        auto inputs = valueTreeState.getInputsState();
        int numInputs = inputs.getNumChildren();

        for (int i = 0; i < numInputs; ++i)
        {
            if (i == referenceInputIndex)
                continue;

            auto input = inputs.getChild (i);
            auto pos = input.getChildWithName (WFSParameterIDs::Position);
            if (!pos.isValid())
                continue;

            int otherCluster = static_cast<int> (pos.getProperty (WFSParameterIDs::inputCluster, 0));
            if (otherCluster == clusterIdx)
                pauseMotion (i);
        }
    }

    /** Resume motion for an input and all members of its cluster */
    void resumeClusterMotion (int referenceInputIndex)
    {
        const TransportScope asked (*this, Asked::clusterResume, referenceInputIndex, true);
        if (referenceInputIndex < 0 || referenceInputIndex >= numInputChannels)
            return;

        resumeMotion (referenceInputIndex);

        int clusterIdx = family.clusterOf (referenceInputIndex);

        if (clusterIdx < 1)
            return;

        auto inputs = valueTreeState.getInputsState();
        int numInputs = inputs.getNumChildren();

        for (int i = 0; i < numInputs; ++i)
        {
            if (i == referenceInputIndex)
                continue;

            auto input = inputs.getChild (i);
            auto pos = input.getChildWithName (WFSParameterIDs::Position);
            if (!pos.isValid())
                continue;

            int otherCluster = static_cast<int> (pos.getProperty (WFSParameterIDs::inputCluster, 0));
            if (otherCluster == clusterIdx)
                resumeMotion (i);
        }
    }

    //==========================================================================
    // Global Control Methods
    //==========================================================================

    /** Stop all active motions */
    /** Ends a movement where it is, for something that is about to write another
        position: nothing is written, and nobody else is told, since whatever
        asked for it reaches the other machine of a pair by itself. */
    void dropMotion (int inputIndex)
    {
        followReorderedChannels();
        if (! juce::isPositiveAndBelow (inputIndex, static_cast<int> (states.size()))
            || states[static_cast<size_t> (inputIndex)].state == State::Stopped)
            return;
        ++transportDepth;
        if (isInSharedPositionCluster (inputIndex))
            stopClusterMotion (inputIndex);     // the others would take it along
        else
            stopMotion (inputIndex);
        --transportDepth;
    }

    void dropAllMotion()
    {
        for (int i = 0; i < static_cast<int> (states.size()); ++i)
            dropMotion (i);
    }

    void stopAllMotion()
    {
        const TransportScope asked (*this, Asked::stopAll, -1, true);
        for (int i = 0; i < numInputChannels; ++i)
        {
            stopMotion (i);
        }
    }

    /** Pause all active motions */
    void pauseAllMotion()
    {
        const TransportScope asked (*this, Asked::pauseAll, -1, true);
        for (int i = 0; i < numInputChannels; ++i)
        {
            pauseMotion (i);
        }
    }

    /** Resume all paused motions */
    void resumeAllMotion()
    {
        const TransportScope asked (*this, Asked::resumeAll, -1, true);
        for (int i = 0; i < numInputChannels; ++i)
        {
            resumeMotion (i);
        }
    }

    /** Check if any motion is currently paused */
    bool isAnyPaused() const
    {
        for (int i = 0; i < numInputChannels; ++i)
        {
            if (states[static_cast<size_t> (i)].state == State::Paused)
                return true;
        }
        return false;
    }

    /** Check if any motion is currently active (playing or paused) */
    bool isAnyActive() const
    {
        for (int i = 0; i < numInputChannels; ++i)
        {
            auto s = states[static_cast<size_t> (i)].state;
            if (s == State::Playing || s == State::Paused || s == State::Returning)
                return true;
        }
        return false;
    }

    //==========================================================================
    // Audio Level Input (for audio triggering)
    //==========================================================================

    /** Set current audio levels for an input (called from timer thread at 50Hz) */
    void setInputLevels (int inputIndex, float shortPeakDb, float rmsDb)
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return;
        auto& state = states[static_cast<size_t> (inputIndex)];
        state.currentShortPeakDb = shortPeakDb;
        state.currentRmsDb = rmsDb;
    }

    /** Get current short peak level for an input */
    float getShortPeakDb (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels) return -200.0f;
        return states[static_cast<size_t> (inputIndex)].currentShortPeakDb;
    }

    /** Get current RMS level for an input */
    float getRmsDb (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels) return -200.0f;
        return states[static_cast<size_t> (inputIndex)].currentRmsDb;
    }

    //==========================================================================
    // Output Accessors
    //==========================================================================

    /** Get current offset X for an input */
    float getOffsetX (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 0.0f;
        return states[static_cast<size_t> (inputIndex)].offsetX;
    }

    /** Get current offset Y for an input */
    float getOffsetY (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 0.0f;
        return states[static_cast<size_t> (inputIndex)].offsetY;
    }

    /** Get current offset Z for an input */
    float getOffsetZ (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 0.0f;
        return states[static_cast<size_t> (inputIndex)].offsetZ;
    }

    /** Check if motion is active for an input (Playing, Paused, or Returning) */
    bool isActive (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return false;
        auto s = states[static_cast<size_t> (inputIndex)].state;
        return s == State::Playing || s == State::Paused || s == State::Returning;
    }

    /** Check if the input is actively being animated (Playing only, not Paused) */
    bool isMotionActive (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return false;
        auto s = states[static_cast<size_t> (inputIndex)].state;
        return s == State::Playing || s == State::Returning;
    }

    /** Get the return fade gain for an input (1.0 normally, ramps during return fade) */
    float getReturnGain (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 1.0f;
        return states[static_cast<size_t> (inputIndex)].returnGain;
    }

    /** Check if motion is paused for an input */
    bool isPaused (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return false;
        return states[static_cast<size_t> (inputIndex)].state == State::Paused;
    }

    /** Get motion progress (0.0 to 1.0) for an input */
    float getProgress (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 0.0f;
        const auto& state = states[static_cast<size_t> (inputIndex)];
        if (state.duration <= 0.0f)
            return 0.0f;
        return juce::jmin (1.0f, state.elapsedTime / state.duration);
    }

    /** Get current animated position X */
    float getCurrentX (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 0.0f;
        return states[static_cast<size_t> (inputIndex)].currentX;
    }

    /** Get current animated position Y */
    float getCurrentY (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 0.0f;
        return states[static_cast<size_t> (inputIndex)].currentY;
    }

    /** Get current animated position Z */
    float getCurrentZ (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= numInputChannels)
            return 0.0f;
        return states[static_cast<size_t> (inputIndex)].currentZ;
    }

private:
    // Tells onTransportAsked of the outermost transport call only
    int transportDepth = 0;

    struct TransportScope
    {
        TransportScope (AutomOtionProcessor& owner, Asked asked, int slotAsked, bool mayTell) noexcept
            : processor (owner), what (asked), slot (slotAsked), tells (mayTell && owner.transportDepth == 0)
        {
            ++processor.transportDepth;
        }

        ~TransportScope()
        {
            --processor.transportDepth;
            if (tells && processor.onTransportAsked)
                processor.onTransportAsked (what, slot);
        }

        AutomOtionProcessor& processor;
        const Asked what;
        const int slot;
        const bool tells;
    };

    //==========================================================================
    // Per-Input Processing
    //==========================================================================
    void checkAudioTrigger (int inputIndex, float deltaTime)
    {
        auto& state = states[static_cast<size_t> (inputIndex)];

        // Get trigger mode and thresholds
        auto otomoSection = family.otomoSection (inputIndex);
        bool audioTriggerEnabled = static_cast<int> (otomoSection.getProperty (family.trigger, 0)) == 1;

        // Handle audio triggering when stopped (skip if tracking or sampler active)
        if (audioTriggerEnabled && state.state == State::Stopped
            && ! isTrackingActive (inputIndex) && ! isSamplerActive (inputIndex))
        {
            float triggerThresholdDb = static_cast<float> (otomoSection.getProperty (family.threshold, -20.0f));
            float resetThresholdDb = static_cast<float> (otomoSection.getProperty (family.reset, -60.0f));

            // Check rearm condition: RMS dropped below reset threshold
            if (state.waitingForRearm)
            {
                // A family with a hold wants the level below the reset
                // threshold for that long before it re-arms. An effect return is
                // fed by a chain with a tail, and a tail that dips under the
                // threshold for a single tick would re-arm mid-decay and fire
                // the movement again on its own ring-out. A hold of zero
                // re-arms on the first tick below, which is what inputs do.
                if (state.currentRmsDb < resetThresholdDb)
                {
                    state.rearmHoldTime += deltaTime;
                    if (state.rearmHoldTime >= family.rearmHoldSeconds)
                    {
                        state.triggerArmed = true;
                        state.waitingForRearm = false;
                        state.rearmHoldTime = 0.0f;
                    }
                }
                else
                {
                    state.rearmHoldTime = 0.0f;
                }
            }

            // Check trigger condition: armed + short peak above threshold
            if (state.triggerArmed && state.currentShortPeakDb > triggerThresholdDb)
            {
                // Trigger the motion! (suppress blocked feedback — a no-op trigger is
                // expected when the source already sits on the destination)
                // In a Shared Position cluster it moves all of them.
                const bool started = isInSharedPositionCluster (inputIndex)
                                         ? startClusterMotionOf (inputIndex, true)
                                         : startMotion (inputIndex, -1, /*suppressBlockedFeedback*/ true);
                if (! started)
                {
                    // No-op trigger (e.g. Absolute + Stay input already at its
                    // destination). Consume it and rearm once the level drops again,
                    // so the trigger neither sticks nor refires every frame while the
                    // peak holds. Once the source is moved away, the next peak fires.
                    state.triggerArmed = false;
                    state.waitingForRearm = true;
                }
            }
        }
    }

    void processInput (int inputIndex, float deltaTime)
    {
        auto& state = states[static_cast<size_t> (inputIndex)];

        // Process return fade sequence (fade out → snap → fade in)
        if (state.state == State::Returning && state.returnPhase != AutomOtionState::ReturnPhase::None)
        {
            processReturnFade (state, deltaTime, inputIndex);
            return;
        }

        // Skip movement processing if not playing
        if (state.state != State::Playing && state.state != State::Returning)
            return;

        // Check if tracking became active, or the sampler, which starts nothing
        // either while it is on - stop if so. A member of a Shared Position
        // cluster goes on with the others.
        if ((isTrackingActive (inputIndex) || isSamplerActive (inputIndex)) && ! isInSharedPositionCluster (inputIndex))
        {
            // This processor's own doing, not a transport asked from outside
            ++transportDepth;
            stopMotion (inputIndex);
            --transportDepth;
            return;
        }

        // Update elapsed time
        state.elapsedTime += deltaTime;

        // Calculate linear progress (0 to 1)
        float linearProgress = juce::jmin (1.0f, state.elapsedTime / state.duration);

        // Apply speed profile
        float adjustedProgress = applySpeedProfile (linearProgress, state.speedProfile);

        // Calculate position based on coordinate mode
        if (state.coordinateMode == 0)  // Cartesian
            calculateCurvedPosition (state, adjustedProgress, inputIndex);
        else  // Polar (Cylindrical or Spherical)
            calculatePolarPosition (state, adjustedProgress, inputIndex);

        // Check if movement complete
        if (linearProgress >= 1.0f)
        {
            if (! state.inReturnPhase && state.shouldReturn)
            {
                // Start fade-out → snap → fade-in return sequence
                state.state = State::Returning;
                state.inReturnPhase = true;
                state.returnPhase = AutomOtionState::ReturnPhase::FadeOut;
                state.returnFadeTime = 0.0f;
                state.returnGain = 1.0f;
            }
            else if (! state.inReturnPhase)
            {
                // Stay at destination
                state.state = State::Stopped;
                state.currentX = state.targetX;
                state.currentY = state.targetY;
                state.currentZ = state.targetZ;
            }
        }
    }

    /** Process the fade-out → snap → fade-in return sequence */
    void processReturnFade (AutomOtionState& state, float deltaTime, int inputIndex)
    {
        constexpr float fadeDuration = 0.05f;  // 50ms

        state.returnFadeTime += deltaTime;

        switch (state.returnPhase)
        {
            case AutomOtionState::ReturnPhase::FadeOut:
            {
                float gain = 1.0f - juce::jmin (1.0f, state.returnFadeTime / fadeDuration);
                state.returnGain = gain;
                if (state.returnFadeTime >= fadeDuration)
                {
                    state.returnPhase = AutomOtionState::ReturnPhase::Snap;
                    state.returnFadeTime = 0.0f;
                    state.returnGain = 0.0f;
                }
                break;
            }
            case AutomOtionState::ReturnPhase::Snap:
            {
                // Instantly move back to original position
                publishStep (inputIndex, state.originalX, state.originalY, state.originalZ);
                state.currentX = state.originalX;
                state.currentY = state.originalY;
                state.currentZ = state.originalZ;
                state.returnPhase = AutomOtionState::ReturnPhase::FadeIn;
                state.returnFadeTime = 0.0f;
                break;
            }
            case AutomOtionState::ReturnPhase::FadeIn:
            {
                float gain = juce::jmin (1.0f, state.returnFadeTime / fadeDuration);
                state.returnGain = gain;
                if (state.returnFadeTime >= fadeDuration)
                {
                    // Return complete
                    state.returnPhase = AutomOtionState::ReturnPhase::None;
                    state.returnGain = 1.0f;
                    state.state = State::Stopped;
                    state.inReturnPhase = false;
                    state.elapsedTime = 0.0f;
                }
                break;
            }
            default:
                break;
        }
    }

    //==========================================================================
    // Speed Profile Algorithm
    //==========================================================================

    /**
     * Apply speed profile to transform linear progress into eased progress
     * @param linearProgress Linear progress 0→1
     * @param speedProfilePercent 0 = constant speed, 100 = full bell curve
     * @return Adjusted progress 0→1 with speed profile applied
     */
    float applySpeedProfile (float linearProgress, int speedProfilePercent) const
    {
        if (speedProfilePercent <= 0)
            return linearProgress;

        // Bell curve using cosine: (1 - cos(π * t)) / 2
        // This gives slow start, fast middle, slow end
        float bellProgress = (1.0f - std::cos (juce::MathConstants<float>::pi * linearProgress)) / 2.0f;

        // Blend between linear and bell based on speedProfile percentage
        float blend = static_cast<float> (speedProfilePercent) / 100.0f;
        return linearProgress * (1.0f - blend) + bellProgress * blend;
    }

    //==========================================================================
    // Curved Position Algorithm
    //==========================================================================

    /**
     * Calculate position along curved path
     * Curve bends perpendicular to direction of travel in XY plane
     */
    void calculateCurvedPosition (AutomOtionState& state, float progress, int inputIndex)
    {
        // Direction vector from start to target
        float dx = state.targetX - state.startX;
        float dy = state.targetY - state.startY;
        float dz = state.targetZ - state.startZ;

        // Linear interpolation position
        float linearX = state.startX + dx * progress;
        float linearY = state.startY + dy * progress;
        float linearZ = state.startZ + dz * progress;

        float finalX = linearX, finalY = linearY, finalZ = linearZ;

        if (state.curve != 0)
        {
            float pathLength2D = std::sqrt (dx * dx + dy * dy);
            if (pathLength2D >= 0.001f)
            {
                float perpX = -dy / pathLength2D;
                float perpY = dx / pathLength2D;
                float curveAmount = static_cast<float> (state.curve) / 100.0f;
                float maxDisp = pathLength2D * 0.5f * std::abs (curveAmount);
                float arcFactor = std::sin (juce::MathConstants<float>::pi * progress);
                float disp = maxDisp * arcFactor * (curveAmount > 0 ? 1.0f : -1.0f);
                finalX = linearX + perpX * disp;
                finalY = linearY + perpY * disp;
            }
        }

        state.currentX = finalX;
        state.currentY = finalY;
        state.currentZ = finalZ;

        publishStep (inputIndex, finalX, finalY, finalZ);
    }

    //==========================================================================
    // Polar Position Algorithm
    //==========================================================================

    /**
     * Calculate position along polar path (cylindrical or spherical)
     * Interpolates directly in polar space for natural spiral movements
     */
    void calculatePolarPosition (AutomOtionState& state, float progress, int inputIndex)
    {
        if (state.coordinateMode == 1)  // Cylindrical
        {
            float r = state.startR + (state.targetR - state.startR) * progress;
            float theta = state.startTheta + (state.targetTheta - state.startTheta) * progress;
            float z = state.startZ + (state.targetZ - state.startZ) * progress;
            r = std::max (0.0f, r);
            auto cart = WFSCoordinates::cylindricalToCartesian ({ r, WFSCoordinates::normalizeAngle (theta), z });

            state.currentX = cart.x;
            state.currentY = cart.y;
            state.currentZ = z;
            publishStep (inputIndex, cart.x, cart.y, z);
        }
        else if (state.coordinateMode == 2)  // Spherical
        {
            float r = state.startRsph + (state.targetRsph - state.startRsph) * progress;
            float theta = state.startTheta + (state.targetTheta - state.startTheta) * progress;
            float phi = state.startPhi + (state.targetPhi - state.startPhi) * progress;
            r = std::max (0.0f, r);
            // Elevation wrapped, not clamped: cos(phi) < 0 carries the source
            // over the pole. Clamped, a phi running 0 -> 360 parked it on the
            // top pole from 90 to 180, then jumped it to the bottom pole - 2r
            // in one tick (re-audit F7b).
            auto cart = WFSCoordinates::sphericalToCartesian ({
                r, WFSCoordinates::normalizeAngle (theta), WFSCoordinates::normalizeAngle (phi) });

            state.currentX = cart.x;
            state.currentY = cart.y;
            state.currentZ = cart.z;
            publishStep (inputIndex, cart.x, cart.y, cart.z);
        }
    }

    //==========================================================================
    // Position Writing
    //==========================================================================

    /** One step of the animation, published the way the family wants it.
        In offset mode the channel's authored position is left exactly as the
        operator wrote it and the movement travels as (current - authored);
        otherwise the position itself is written, which is what inputs do. */
    void publishStep (int index, float x, float y, float z)
    {
        if (family.writeOffset == nullptr)
        {
            writePositionToValueTree (index, x, y, z);
            return;
        }

        auto& state = states[static_cast<size_t> (index)];
        state.offsetX = x - state.originalX;
        state.offsetY = y - state.originalY;
        state.offsetZ = z - state.originalZ;
        family.writeOffset (index, state.offsetX, state.offsetY, state.offsetZ);
    }

    static float withinRange (float metres) noexcept
    {
        return juce::jlimit (WFSParameterDefaults::inputPositionMin, WFSParameterDefaults::inputPositionMax, metres);
    }

    /** Write animated position directly to input ValueTree.
     *  Suppresses snapshot-scope dirty marking — playback is not a user edit.
     *  Phase 5b: tags as Move-origin so MCP staleness/notifications can
     *  distinguish AutomOtion playback from operator edits. */
    void writePositionToValueTree (int inputIndex, float x, float y, float z)
    {
        WFSNetwork::OriginTagScope originScope { WFSNetwork::OriginTag::Move };
        ParameterDirtyTracker::ScopedInternalWrite guard (dirtyTracker);
        auto posSection = family.positionSection (inputIndex);
        posSection.setProperty (family.posX, withinRange (x), nullptr);
        posSection.setProperty (family.posY, withinRange (y), nullptr);
        posSection.setProperty (family.posZ, withinRange (z), nullptr);

        // The members of a Shared Position cluster stay together, also one that
        // joined it while it was on its way
        valueTreeState.propagateSharedClusterPosition (inputIndex, nullptr);
    }

    //==========================================================================
    // Tracking Check
    //==========================================================================

    /** Check if tracking is active for an input */
    bool isTrackingActive (int inputIndex) const
    {
        if (! family.trackingActive.isValid())
            return false;   // this family has no tracking to lose to

        // As everywhere else: the show's switch, a protocol, and the input's button
        const auto tracking = valueTreeState.getTrackingState();
        if (static_cast<int> (tracking.getProperty (WFSParameterIDs::trackingEnabled, 0)) == 0
            || static_cast<int> (tracking.getProperty (WFSParameterIDs::trackingProtocol, 0)) == 0)
            return false;

        auto posSection = family.positionSection (inputIndex);
        return static_cast<int> (posSection.getProperty (family.trackingActive, 0)) != 0;
    }

    /** Check if sampler is active for an input */
    bool isSamplerActive (int inputIndex) const
    {
        if (! family.samplerActive.isValid())
            return false;   // this family has no sampler to lose to
        auto channelSection = family.channelSection (inputIndex);
        if (! channelSection.isValid()) return false;
        return static_cast<int> (channelSection.getProperty (family.samplerActive, 0)) != 0;
    }

    //==========================================================================
    // Member Variables
    //==========================================================================
    WFSValueTreeState& valueTreeState;
    AutomOtionFamily family;
    int numInputChannels;
    std::vector<AutomOtionState> states;
    ChannelOrderWatch channelOrder;
    ParameterDirtyTracker* dirtyTracker = nullptr;
    bool writingPauseLatches = false;

    /** A write to the pause latch from anywhere (MCP, an OSC parameter write, a
        QLab cue, an undo) pauses or resumes the movement, the whole cluster for
        an input as the buttons do. A write that already matches the run-state
        (the buttons act first, then store) does nothing, and so does a pause
        sent to a channel with no movement: the next tick puts its latch back. */
    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        if (property != family.pauseLatch || writingPauseLatches)
            return;

        for (int i = 0; i < numInputChannels; ++i)
        {
            if (family.otomoSection (i) != tree)
                continue;

            const bool wantPaused = static_cast<int> (tree.getProperty (property, 1)) == 0;
            if (wantPaused && ! isPaused (i))
                pauseClusterMotion (i);
            else if (! wantPaused && isPaused (i))
                resumeClusterMotion (i);
            return;
        }
    }
};
