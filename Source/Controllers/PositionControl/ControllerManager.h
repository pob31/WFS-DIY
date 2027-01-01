#pragma once

/**
 * ControllerManager — Central orchestrator for input controller devices.
 *
 * Owns all ControllerDevice instances, receives their events on the GUI thread,
 * applies axis mappings (dead zone, sensitivity, exponent curve), and performs
 * velocity integration at 50 Hz to produce smooth position deltas.
 *
 * One push of the puck is one undo step, as one map drag is: the owner is told
 * (onEditGestureStart) when the puck starts moving after resting, and opens the
 * step before the push's first write.
 *
 * Owned by MainComponent, wired to MapTab via callbacks.
 */

#include <JuceHeader.h>
#include "../../../spatcore/controllers/ControllerEvent.h"
#include "../../gui/TabIndex.h"
#include "../../../spatcore/controllers/ControllerDevice.h"
#include "../../../spatcore/controllers/ControllerMapping.h"
#include "../../Network/OSCProtocolTypes.h"

class ControllerManager : private juce::Timer
{
public:
    //==========================================================================
    // Callbacks (set by MainComponent to wire into MapTab / InputsTab)
    //==========================================================================

    struct Callbacks
    {
        /** Move all currently selected inputs by a delta in meters. */
        std::function<void (float dx, float dy, float dz)> moveSelectedDelta;

        /** Rotate selected input orientation by deltaDeg degrees. */
        std::function<void (float deltaDeg)> rotateSelected;

        /** Shift layer: widen (+) or narrow (-) the stereo image of the
            selected stereo inputs by deltaMetres. Mono targets are ignored. */
        std::function<void (float deltaMetres)> adjustStereoWidth;

        /** Shift layer: rotate the stereo image axis of the selected stereo
            inputs by deltaDeg degrees. Mono targets are ignored. */
        std::function<void (float deltaDeg)> adjustStereoAxis;

        /** Cycle input selection: +1 = next, -1 = prev. */
        std::function<void (int delta)> cycleInput;

        /** Get number of inputs for cycling bounds. */
        std::function<int()> getNumInputs;

        /** Get the set of currently selected input indices (for rotation). */
        std::function<std::set<int>()> getSelectedInputs;

        /** Trigger map repaint after position changes. */
        std::function<void()> repaintMap;

        /** Cycle channel on the active tab (like spacebar): +1 = next, -1 = prev. */
        std::function<void (int delta)> cycleChannel;

        /** Move the current InputsTab channel by a delta (when no map selection). */
        std::function<void (float dx, float dy, float dz)> moveCurrentChannel;

        /** Check if the selected input on the map is a cluster reference.
            Returns the cluster number (>0) if so, or 0 if not. */
        std::function<int()> getSelectedClusterRef;

        /** Fit all inputs to screen (twist left with no selection). */
        std::function<void()> fitAllInputs;

        /** Fit stage to screen (twist right with no selection). */
        std::function<void()> fitStage;

        /** Pan the map view by a delta (meters). */
        std::function<void (float dx, float dy)> panMap;

        /** Zoom the map view (multiplicative factor, >1 = zoom in). */
        std::function<void (float factor)> zoomMap;

        /** Visual feedback: raw axis deflection values (-1..+1), fired every tick. */
        std::function<void (float x, float y, float z)> axisDeflection;

        /** Cycle cluster selection on Clusters tab: +1 = next, -1 = prev. */
        std::function<void (int delta)> cycleCluster;

        // Cluster callbacks (used on the Clusters tab, or when a cluster ref is selected on Map)
        std::function<void (float dx, float dy, float dz)> moveClusterDelta;
        std::function<void (float deltaDeg)> rotateCluster;
        std::function<void (float scaleFactor)> scaleCluster;  // multiplicative, 1.0 = no change

        /** A push starts: the first tick that moves after the puck has rested
            (every axis inside its dead zone) for kGestureRestTicks, or after
            the tab it drives has changed. Called on the tick, before the
            push's writes are queued; the owner opens one undo step. */
        std::function<void()> onEditGestureStart;
    };

    /** How long the puck must rest before the next push is a new undo step:
        300 ms at 50 Hz. A shorter return to rest - the edge of a dead zone
        flickering under a light hand - stays in the same step. */
    static constexpr int kGestureRestTicks = 15;

    Callbacks callbacks;

    /** Active tab index (TabIndex::*) — set by MainComponent on tab change.
        On Clusters the SpaceMouse controls the selected cluster. */
    int activeTab = -1;

    //==========================================================================
    // Construction / Destruction
    //==========================================================================

    ControllerManager()
    {
    }

    ~ControllerManager() override
    {
        stopTimer();
        for (auto& device : devices)
            device->stopMonitoring();
    }

    //==========================================================================
    // Device Management
    //==========================================================================

    /** Add a controller device and start monitoring it.
        The manager takes ownership and wires the event callback. */
    void addDevice (std::unique_ptr<ControllerDevice> device)
    {
        device->onEvent = [this] (const ControllerEvent& e) { handleEvent (e); };
        device->startMonitoring();
        devices.push_back (std::move (device));
    }

    /** Get the number of registered devices. */
    int getNumDevices() const { return static_cast<int> (devices.size()); }

    /** Get a device by index. */
    ControllerDevice* getDevice (int index) const
    {
        if (index >= 0 && index < static_cast<int> (devices.size()))
            return devices[static_cast<size_t> (index)].get();
        return nullptr;
    }

    //==========================================================================
    // Profile Management
    //==========================================================================

    /** Set the active profile for a given device ID. */
    void setProfile (int deviceId, const ControllerProfile& profile)
    {
        profiles[deviceId] = profile;
    }

    /** Get the active profile for a device ID, or nullptr if none. */
    const ControllerProfile* getProfile (int deviceId) const
    {
        auto it = profiles.find (deviceId);
        return (it != profiles.end()) ? &it->second : nullptr;
    }

    //==========================================================================
    // Enable / Disable
    //==========================================================================

    void setEnabled (bool shouldBeEnabled)
    {
        enabled = shouldBeEnabled;

        if (enabled && ! isTimerRunning())
            startTimer (20);  // 50 Hz velocity integration
        else if (! enabled)
        {
            stopTimer();

            // Events are dropped while disabled, so what was held now could be
            // released unseen and still be held when enabled again.
            latestAxisValues.clear();
            buttonStates.clear();
            if (callbacks.axisDeflection)
                callbacks.axisDeflection (0.0f, 0.0f, 0.0f);
        }
    }

    bool isEnabled() const { return enabled; }

    /** Start the velocity integration timer. Call after setting callbacks. */
    void start()
    {
        enabled = true;
        startTimer (20);  // 50 Hz
    }

    /** The self-test drives the manager without a device or a message loop:
        an event as a device would deliver it, one 50 Hz tick, and forgetting
        everything a test device left behind. */
    void injectEventForTest (const ControllerEvent& e) { handleEvent (e); }
    void tickForTest() { timerCallback(); }
    void forgetDeviceForTest (int deviceId)
    {
        forgetDeviceState (deviceId);
        profiles.erase (deviceId);
        restTicks = kGestureRestTicks;
        gestureTab = -1;
    }

private:
    //==========================================================================
    // Event Handling (called on GUI thread via device's callAsync)
    //==========================================================================

    void handleEvent (const ControllerEvent& event)
    {
        // Always process connection events (profile setup must happen even when disabled)
        switch (event.type)
        {
            case ControllerEvent::Connected:
                forgetDeviceState (event.deviceId);
                handleConnection (event);
                return;

            case ControllerEvent::Disconnected:
                forgetDeviceState (event.deviceId);
                DBG ("Controller disconnected: " + event.deviceName);
                return;

            default:
                break;
        }

        // Gate axis/button events on enabled state
        if (! enabled)
            return;

        switch (event.type)
        {
            case ControllerEvent::AxisMoved:
                handleAxisEvent (event);
                break;

            case ControllerEvent::ButtonPressed:
            case ControllerEvent::ButtonReleased:
                handleButtonEvent (event);
                break;

            default:
                break;
        }
    }

    /** Drop what a device was holding. An axis keeps its last value until the
        device reports another, so a puck unplugged while pushed would go on
        moving its source; back at rest when plugged in again, it has no change
        to report and could not stop it either. */
    void forgetDeviceState (int deviceId)
    {
        for (auto it = latestAxisValues.begin(); it != latestAxisValues.end(); )
            it = it->first.first == deviceId ? latestAxisValues.erase (it) : std::next (it);
        for (auto it = buttonStates.begin(); it != buttonStates.end(); )
            it = it->first.first == deviceId ? buttonStates.erase (it) : std::next (it);
    }

    void handleAxisEvent (const ControllerEvent& event)
    {
        // Cache the latest raw axis value — velocity integration happens in timerCallback
        auto key = std::make_pair (event.deviceId, event.axisOrButton);
        latestAxisValues[key] = event.value;
    }

    void handleButtonEvent (const ControllerEvent& event)
    {
        // Track persistent button state (for modifier behavior)
        buttonStates[{ event.deviceId, event.axisOrButton }] =
            (event.type == ControllerEvent::ButtonPressed);

        // Only fire actions on press, not release
        if (event.type != ControllerEvent::ButtonPressed)
            return;

        const auto* profile = getProfile (event.deviceId);
        if (profile == nullptr)
            return;

        const auto* mapping = profile->findButtonMapping (event.axisOrButton);
        if (mapping == nullptr)
            return;

        int delta = 0;
        if (mapping->action == ControllerActions::nextInput)      delta = +1;
        else if (mapping->action == ControllerActions::prevInput) delta = -1;

        if (delta == 0)
            return;

        // Tab-aware routing:
        // Map tab: cycle map input selection
        // Clusters tab: cycle cluster selection
        // Channel tabs (Outputs, Reverb, Effects, Inputs): cycle channel like spacebar
        // Other tabs: no action
        if (activeTab == TabIndex::Map)
        {
            if (callbacks.cycleInput)
                callbacks.cycleInput (delta);
        }
        else if (activeTab == TabIndex::Clusters)
        {
            if (callbacks.cycleCluster)
                callbacks.cycleCluster (delta);
        }
        else if (activeTab == TabIndex::Outputs || activeTab == TabIndex::Reverb
              || activeTab == TabIndex::Effects || activeTab == TabIndex::Inputs)
        {
            if (callbacks.cycleChannel)
                callbacks.cycleChannel (delta);
        }
    }

    void handleConnection (const ControllerEvent& event)
    {
        DBG ("Controller connected: " + event.deviceName);

        // Auto-assign a default profile if none exists for this device
        if (profiles.find (event.deviceId) == profiles.end())
        {
            // (SpaceMouse, SpaceNavigator, SpacePilot, SpaceExplorer; the maker's
            // wireless receivers go by its own name)
            if (event.deviceName.containsIgnoreCase ("Space")
                || event.deviceName.containsIgnoreCase ("3Dconnexion"))
            {
                setProfile (event.deviceId, ControllerProfile::createSpaceMouseDefault());
                DBG ("  -> Applied default SpaceMouse profile");
            }
        }
    }

    //==========================================================================
    // Timer: Velocity Integration (50 Hz)
    //==========================================================================

    void timerCallback() override
    {
        if (! enabled)
            return;

        // Phase 7: every callback dispatched from this 50 Hz tick is a
        // hardware-driven write (SpaceMouse and any future ControllerDevice
        // subclass). Wrap once at the chokepoint so the entire dispatch
        // tree is credited to OriginTag::Hardware in change records and
        // cross-actor notifications.
        WFSNetwork::OriginTagScope originScope { WFSNetwork::OriginTag::Hardware };

        constexpr float dt = 0.02f;  // 50 Hz → 20ms per tick

        // Shift is the "stereo image" layer: while held, push/pull and twist
        // are redirected from height / orientation to the stereo width /
        // axis of the selected stereo inputs (XY keeps moving the source).
        // Read realtime so the state is right even without keyboard focus.
        const bool shiftHeld = juce::ModifierKeys::getCurrentModifiersRealtime().isShiftDown();

        float totalDx = 0.0f, totalDy = 0.0f, totalDz = 0.0f;
        float totalRotation = 0.0f;

        // Process all cached axis values through their mappings
        for (auto& [key, rawValue] : latestAxisValues)
        {
            auto [deviceId, axisIndex] = key;
            const auto* profile = getProfile (deviceId);
            if (profile == nullptr)
                continue;

            const auto* mapping = profile->findAxisMapping (axisIndex);
            if (mapping == nullptr || mapping->targetAction == ControllerActions::none)
                continue;

            float velocity = mapping->process (rawValue);  // m/s or deg/s
            if (std::abs (velocity) < 0.001f)
                continue;

            float delta = velocity * dt;

            if (mapping->targetAction == ControllerActions::moveX)
                totalDx += delta;
            else if (mapping->targetAction == ControllerActions::moveY)
                totalDy += delta;
            else if (mapping->targetAction == ControllerActions::moveZ)
                totalDz += delta;
            else if (mapping->targetAction == ControllerActions::rotate)
                totalRotation += delta;
        }

        // One undo step per push: a push starts on the first tick that moves
        // after the puck has rested for kGestureRestTicks, or after the tab it
        // drives has changed - announced here, before this tick queues its
        // writes, so the step is open when they land.
        const bool moving = std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f
                         || std::abs (totalDz) > 0.0001f || std::abs (totalRotation) > 0.01f;
        if (moving)
        {
            if (restTicks >= kGestureRestTicks || activeTab != gestureTab)
            {
                gestureTab = activeTab;
                if (callbacks.onEditGestureStart)
                    callbacks.onEditGestureStart();
            }
            restTicks = 0;
        }
        else if (restTicks < kGestureRestTicks)
        {
            ++restTicks;
        }

        // Fire visual deflection feedback (raw -1..+1 axis values for joystick display)
        if (callbacks.axisDeflection)
        {
            float defX = 0.0f, defY = 0.0f, defZ = 0.0f;
            for (auto& [key, rawValue] : latestAxisValues)
            {
                auto [deviceId, axisIndex] = key;
                const auto* profile = getProfile (deviceId);
                if (profile == nullptr) continue;
                const auto* mapping = profile->findAxisMapping (axisIndex);
                if (mapping == nullptr) continue;
                float v = rawValue;
                if (mapping->inverted) v = -v;
                if (std::abs (v) <= mapping->deadZone) v = 0.0f;
                if (mapping->targetAction == ControllerActions::moveX) defX = v;
                else if (mapping->targetAction == ControllerActions::moveY) defY = v;
                else if (mapping->targetAction == ControllerActions::moveZ) defZ = v;
            }
            callbacks.axisDeflection (defX, defY, defZ);
        }

        if (activeTab == TabIndex::Clusters)
        {
            // Clusters tab: TransZ switches between height and scale based on button state
            float moveZ = isAnyButtonPressed() ? 0.0f : totalDz;
            float scaleDelta = isAnyButtonPressed() ? totalDz : 0.0f;

            if (callbacks.moveClusterDelta
                && (std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f || std::abs (moveZ) > 0.0001f))
            {
                callbacks.moveClusterDelta (totalDx, totalDy, moveZ);
            }

            if (callbacks.rotateCluster && std::abs (totalRotation) > 0.01f)
                callbacks.rotateCluster (totalRotation);

            if (callbacks.scaleCluster && std::abs (scaleDelta) > 0.001f)
            {
                // Convert Z velocity delta (meters) to multiplicative scale factor
                float scaleFactor = 1.0f + scaleDelta * 0.5f;
                callbacks.scaleCluster (juce::jlimit (0.95f, 1.05f, scaleFactor));
            }
        }
        else if (activeTab == TabIndex::Map)
        {
            // Map tab: check if selected input is a cluster reference
            int clusterRef = callbacks.getSelectedClusterRef ? callbacks.getSelectedClusterRef() : 0;

            if (clusterRef > 0)
            {
                // Cluster reference or barycenter selected: XY moves cluster, Z scales, twist rotates
                if ((std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f)
                    && callbacks.moveClusterDelta)
                {
                    callbacks.moveClusterDelta (totalDx, totalDy, 0.0f);
                }

                if (callbacks.scaleCluster && std::abs (totalDz) > 0.001f)
                {
                    float scaleFactor = 1.0f + totalDz * 0.5f;
                    callbacks.scaleCluster (juce::jlimit (0.95f, 1.05f, scaleFactor));
                }

                if (callbacks.rotateCluster && std::abs (totalRotation) > 0.01f)
                    callbacks.rotateCluster (totalRotation);
            }
            else
            {
                // Check if anything is selected
                bool hasSelection = false;
                if (callbacks.getSelectedInputs)
                {
                    auto selected = callbacks.getSelectedInputs();
                    hasSelection = ! selected.empty();
                }

                if (hasSelection)
                {
                    if (shiftHeld)
                    {
                        // Shift: XY still moves, Z and twist go to the stereo image
                        if ((std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f)
                            && callbacks.moveSelectedDelta)
                        {
                            callbacks.moveSelectedDelta (totalDx, totalDy, 0.0f);
                        }

                        dispatchStereoImage (totalDz, totalRotation);
                    }
                    else
                    {
                        // Input selected: move + rotate
                        if ((std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f || std::abs (totalDz) > 0.0001f)
                            && callbacks.moveSelectedDelta)
                        {
                            callbacks.moveSelectedDelta (totalDx, totalDy, totalDz);
                        }

                        if (std::abs (totalRotation) > 0.01f && callbacks.rotateSelected)
                            callbacks.rotateSelected (totalRotation);
                    }
                }
                else
                {
                    // Twist: one-shot fit actions (fires once near full rotation, resets at center)
                    if (std::abs (totalRotation) > 0.9f)
                    {
                        if (! twistFitFired)
                        {
                            twistFitFired = true;
                            twistDebounceEnd = juce::Time::getMillisecondCounter() + 300;
                            if (totalRotation < 0.0f && callbacks.fitAllInputs)
                                callbacks.fitAllInputs();
                            else if (totalRotation > 0.0f && callbacks.fitStage)
                                callbacks.fitStage();
                        }
                    }
                    else
                    {
                        twistFitFired = false;
                    }

                    // Nothing selected: pan map (XY) and zoom (Z) — suppressed briefly after twist fit
                    if (juce::Time::getMillisecondCounter() > twistDebounceEnd)
                    {
                        if ((std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f) && callbacks.panMap)
                            callbacks.panMap (totalDx, totalDy);

                        if (std::abs (totalDz) > 0.001f && callbacks.zoomMap)
                        {
                            float zoomFactor = 1.0f + totalDz * 1.0f;
                            callbacks.zoomMap (juce::jlimit (0.9f, 1.1f, zoomFactor));
                        }
                    }
                }
            }
        }
        else if (activeTab == TabIndex::Inputs)
        {
            if (shiftHeld)
            {
                // Shift: XY still moves, Z and twist go to the stereo image
                if ((std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f)
                    && callbacks.moveCurrentChannel)
                {
                    callbacks.moveCurrentChannel (totalDx, totalDy, 0.0f);
                }

                dispatchStereoImage (totalDz, totalRotation);
            }
            else
            {
                // Inputs tab: move the current channel
                if ((std::abs (totalDx) > 0.0001f || std::abs (totalDy) > 0.0001f || std::abs (totalDz) > 0.0001f)
                    && callbacks.moveCurrentChannel)
                {
                    callbacks.moveCurrentChannel (totalDx, totalDy, totalDz);
                }

                if (std::abs (totalRotation) > 0.01f && callbacks.rotateSelected)
                    callbacks.rotateSelected (totalRotation);
            }
        }
        // Other tabs (0-3): no movement
    }

    /** Shift layer dispatch shared by the Map and Inputs tabs. Both axes run
        the same way round as the map's Shift + second finger: the moveZ
        mapping is inverted so that lifting the puck is +Z, and +Z widens the
        pair as spreading the fingers does - pulling up is the pinch-out
        everywhere else too (it raises a source, grows a cluster and zooms the
        map in). The twist is counter-clockwise-positive like the finger's turn. */
    void dispatchStereoImage (float totalDz, float totalRotation)
    {
        if (std::abs (totalDz) > 0.0001f && callbacks.adjustStereoWidth)
            callbacks.adjustStereoWidth (totalDz);

        if (std::abs (totalRotation) > 0.01f && callbacks.adjustStereoAxis)
            callbacks.adjustStereoAxis (totalRotation);
    }

    //==========================================================================
    // State
    //==========================================================================

    std::vector<std::unique_ptr<ControllerDevice>> devices;
    std::map<int, ControllerProfile> profiles;

    // Latest axis values keyed by (deviceId, axisIndex), updated from events,
    // consumed by timerCallback for velocity integration.
    std::map<std::pair<int, int>, float> latestAxisValues;

    // Persistent button state for modifier behavior (e.g. held = scale mode)
    std::map<std::pair<int, int>, bool> buttonStates;

    bool isAnyButtonPressed() const
    {
        for (auto& [key, pressed] : buttonStates)
            if (pressed) return true;
        return false;
    }

    bool enabled = false;
    int restTicks = kGestureRestTicks; // ticks the puck has rested, capped: at the cap the next push is a new step
    int gestureTab = -1;               // the tab the current push drives
    bool twistFitFired = false;       // One-shot guard for twist fit actions
    uint32_t twistDebounceEnd = 0;   // Suppress pan/zoom for 300ms after twist fit

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ControllerManager)
};
