#pragma once

#include <JuceHeader.h>
#include <map>
#include <set>
#include "../WfsParameters.h"
#include "../Parameters/WFSParameterIDs.h"
#include "../Parameters/WFSParameterDefaults.h"
#include "../Parameters/WFSConstraints.h"
#include "../Helpers/ReverbNodePlacement.h"
#include "../Helpers/BinauralListenerGeometry.h"
#include "../Network/OSCProtocolTypes.h"
#include "ColorUtilities.h"
#include "InputColour.h"
#include "ColorScheme.h"
#include "WfsLookAndFeel.h"
#include "StatusBar.h"
#include "../Helpers/CoordinateConverter.h"
#include "../Localization/LocalizationManager.h"
#include "HelpCard.h"
#include "MapShapesEditor.h"
#include "MapShapeEditPanel.h"

/**
 * Map Tab Component
 * Interactive 2D spatial mapping and visualization for WFS sources, speakers, and clusters.
 */
class MapTab : public juce::Component,
               private juce::ValueTree::Listener,
               private juce::Timer,
               public HelpCardProvider
{
public:
    MapTab(WfsParameters& params)
        : parameters(params),
          inputsTree(params.getInputTree()),
          outputsTree(params.getOutputTree()),
          reverbsTree(params.getReverbTree()),
          configTree(params.getConfigTree())
    {
        setWantsKeyboardFocus(true);
        setMouseClickGrabsKeyboardFocus(false); // Grab focus explicitly on selection only

        // Add ValueTree listeners
        inputsTree.addListener(this);
        outputsTree.addListener(this);
        reverbsTree.addListener(this);
        configTree.addListener(this);

        // Skipped while the Map is off screen — becoming visible repaints it
        // anyway, so a hidden Map never pays for edits made while it was away.
        repaintCoalescer.onFlush = [this]() { if (isShowing()) repaint(); };

        // Home button to reset view to stage
        addAndMakeVisible(homeButton);
        homeButton.setButtonText(LOC("map.buttons.fitStage"));
        homeButton.onClick = [this]() {
            resetView();
            repaint();
        };

        // Fit all inputs button
        addAndMakeVisible(fitInputsButton);
        fitInputsButton.setButtonText(LOC("map.buttons.fitInputs"));
        fitInputsButton.onClick = [this]() {
            fitAllInputsToScreen();
            repaint();
        };

        // Level overlay toggle button
        addAndMakeVisible(levelOverlayButton);
        levelOverlayButton.setButtonText(LOC("map.buttons.showLevels"));
        levelOverlayButton.onClick = [this]() {
            levelOverlayEnabled = !levelOverlayEnabled;
            levelOverlayButton.setButtonText(levelOverlayEnabled
                ? LOC("map.buttons.hideLevels")
                : LOC("map.buttons.showLevels"));
            if (onLevelOverlayChanged)
                onLevelOverlayChanged(levelOverlayEnabled);
            repaint();
        };

        // Second-finger edits toggle. Session-only: nothing saves it, so every
        // launch starts with the second finger live. The toggled ("on") state is
        // the SUSPENDED one, so the reduced mode is the one that lights up.
        addAndMakeVisible(secondaryTouchButton);
        secondaryTouchButton.setClickingTogglesState(true);
        secondaryTouchButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFFFF5722));  // the "suppressed" orange of the mute buttons
        secondaryTouchButton.setButtonText(LOC("map.buttons.secondaryTouchOn"));
        secondaryTouchButton.onClick = [this]()
        {
            setSecondaryTouchSuspended(secondaryTouchButton.getToggleState());
        };

        // Detach button — pop out map into its own window
        addAndMakeVisible(detachButton);
        detachButton.setButtonText(juce::String::charToString(0x21F1));  // ⇱ (NW arrow to corner)
        detachButton.onClick = [this]()
        {
            if (onDetachRequested)
                onDetachRequested();
        };

        // The overlay buttons never take keyboard focus, so the arrow keys,
        // PageUp/Down, L and Escape keep reaching the map after a click on one.
        for (auto* button : { &homeButton, &fitInputsButton, &levelOverlayButton, &secondaryTouchButton, &detachButton })
            button->setWantsKeyboardFocus(false);

        // Drawn shapes (visual aids): always painted; the toggle opens the
        // draw-tools panel and routes the pointer to the shape editor.
        shapeEditor.toScreen = [this](juce::Point<float> p) { return stageToScreen(p); };
        shapeEditor.toStage = [this](juce::Point<float> p) { return screenToStage(p); };
        shapeEditor.getViewScale = [this]() { return viewScale; };
        shapeEditor.requestRepaint = [this]() { repaint(); };
        shapeEditor.onSelectionChanged = [this]() { shapePanel.refresh(); };
        shapeEditor.showMessage = [this](const juce::String& text)
        {
            if (statusBar != nullptr)
                statusBar->showTemporaryMessage(text);
        };

        addAndMakeVisible(editShapesButton);
        editShapesButton.setClickingTogglesState(true);
        editShapesButton.setButtonText(LOC("map.buttons.editShapes"));
        editShapesButton.onClick = [this]()
        {
            setShapeEditMode(editShapesButton.getToggleState());
        };
        editShapesButton.setWantsKeyboardFocus(false);
        addChildComponent(shapePanel);

        // Map help card
        addAndMakeVisible(mapHelpButton);
        addChildComponent(mapHelpCard);
        mapHelpCard.setContent(LOC("help.map.title"), LOC("help.map.body"));
        mapHelpButton.setCard(&mapHelpCard);

        // Initialize view to center on stage
        resetView();

        // Setup help text for status bar
        setupHelpText();
        setupMouseListeners();
    }

    ~MapTab() override
    {
        stopTimer();
        inputsTree.removeListener(this);
        outputsTree.removeListener(this);
        reverbsTree.removeListener(this);
        configTree.removeListener(this);
    }

    void setStatusBar(StatusBar* bar)
    {
        statusBar = bar;
        shapePanel.setStatusBar(bar);
    }

    /** Shape-edit mode: the draw-tools panel is shown and the pointer edits
        the drawn shapes. Inputs, clusters and reverbs are drawn but locked;
        pan and zoom still work. */
    void setShapeEditMode(bool enabled)
    {
        if (shapeEditMode == enabled)
            return;
        shapeEditMode = enabled;
        editShapesButton.setToggleState(enabled, juce::dontSendNotification);
        editShapesButton.setButtonText(enabled ? LOC("map.buttons.doneShapes")
                                               : LOC("map.buttons.editShapes"));
        if (enabled)
        {
            clearSelection();
            if (onMapSelectionChanged) onMapSelectionChanged();
        }
        shapeEditor.setActive(enabled);
        shapePanel.refresh();
        shapePanel.setVisible(enabled);
        if (enabled)
            grabKeyboardFocus();
        repaint();
    }
    bool getShapeEditMode() const { return shapeEditMode; }

    /** Get the currently selected input on the map (-1 if none) */
    int getSelectedInput() const { return selectedInput; }

    /** Get the currently selected cluster/barycenter on the map (-1 if none, 1-10 for cluster) */
    int getSelectedBarycenter() const { return selectedBarycenter; }

    /** Check if the user is currently dragging an input or barycenter (via touch/mouse) */
    bool getIsDragging() const { return isDraggingInput || isDraggingBarycenter; }

    /** What the mouse and the fingers now on the Map are moving of this input:
        0, or movesXY and movesZ together. An input is moved by a drag on its
        own marker, with the others selected with it, with its cluster when the
        cluster's reference or its barycentre is dragged, and along Z by a
        second finger beside its marker. For the press layer, which boxes the
        fields of the Inputs tab that show it. */
    enum { movesXY = 1, movesZ = 2 };

    /** The inputs the mouse and the fingers now on the Map are moving, by slot,
        with what of each (movedOfInput). For the other computer of a pair. */
    std::vector<std::pair<int, int>> inputsMovedNow() const
    {
        std::vector<std::pair<int, int>> moved;
        const auto now = movingNow();

        if (! now.any())
            return moved;

        for (int i = 0; i < parameters.getNumInputChannels(); ++i)
            if (const int what = now.of (i, static_cast<int> (parameters.getInputParam (i, "inputCluster"))); what != 0)
                moved.emplace_back (i, what);

        return moved;
    }

    /** The inputs moved at the other computer of a pair: each marker ringed in
        the other seat's colour, and not to be taken here while it lasts. */
    void setInputsHeldElsewhere (std::set<int> held)
    {
        if (held == inputsHeldElsewhere)
            return;

        inputsHeldElsewhere = std::move (held);
        repaint();
    }

    int movedOfInput (int inputIndex) const
    {
        if (inputIndex < 0 || inputIndex >= parameters.getNumInputChannels())
            return 0;

        const auto now = movingNow();
        return now.any() ? now.of (inputIndex, static_cast<int> (parameters.getInputParam (inputIndex, "inputCluster"))) : 0;
    }

    /*  WHAT THE GESTURES NOW ON THE MAP MOVE, worked out once for however many
        inputs are asked about: the inputs dragged themselves, the clusters
        that move whole (a reference dragged, a barycentre, two fingers
        turning one), and the inputs a second finger lifts. Asking each input
        in turn whether each dragged one was its cluster's reference was the
        square of the selection, ten times a second. */
    struct MovingNow
    {
        std::set<int> inputsXY, inputsZ, clustersXY;

        bool any() const noexcept { return ! (inputsXY.empty() && inputsZ.empty() && clustersXY.empty()); }

        int of (int inputIndex, int cluster) const
        {
            int moved = 0;

            if (inputsXY.count (inputIndex) != 0 || (cluster > 0 && clustersXY.count (cluster) != 0))
                moved |= movesXY;

            if (inputsZ.count (inputIndex) != 0)
                moved |= movesZ;

            return moved;
        }
    };

    MovingNow movingNow() const
    {
        MovingNow now;

        if (! isDraggingInput && ! isDraggingBarycenter && activeTouches.empty() && activeSecondaryTouches.empty())
            return now;

        // An input dragged, and its cluster with it when it is the cluster's reference
        const auto drags = [this, &now] (int dragged)
        {
            if (dragged < 0 || dragged >= parameters.getNumInputChannels())
                return;

            now.inputsXY.insert (dragged);
            const int cluster = static_cast<int> (parameters.getInputParam (dragged, "inputCluster"));

            if (cluster > 0 && isClusterDragReference (dragged, cluster))
                now.clustersXY.insert (cluster);
        };

        if (isDraggingInput)
            for (int dragged : selectedInputs)
                drags (dragged);

        if (isDraggingBarycenter && selectedBarycenter > 0)
            now.clustersXY.insert (selectedBarycenter);

        for (const auto& [source, touch] : activeTouches)
        {
            juce::ignoreUnused (source);

            if (touch.type == TouchInfo::Type::Input)
                drags (touch.targetIndex);
            else if (touch.type == TouchInfo::Type::Barycenter && touch.targetIndex > 0)
                now.clustersXY.insert (touch.targetIndex);
        }

        for (const auto& [source, second] : activeSecondaryTouches)
        {
            juce::ignoreUnused (source);

            if (second.targetType == SecondaryTouchInfo::TargetType::InputZ)
                now.inputsZ.insert (second.targetIndex);
            else if (second.targetType == SecondaryTouchInfo::TargetType::ClusterScaleRotation && second.targetIndex > 0)
                now.clustersXY.insert (second.targetIndex);
        }

        return now;
    }

    /** Get the number of selected inputs (0, 1, or N for multi-select) */
    int getMultiSelectionCount() const { return static_cast<int>(selectedInputs.size()); }

    /** Get the set of selected input indices */
    const std::set<int>& getSelectedInputSet() const { return selectedInputs; }

    /** Check if level overlay is enabled */
    bool getLevelOverlayEnabled() const { return levelOverlayEnabled; }

    /** Enable/disable reverb node editing on the map */
    void setReverbEditMode (bool enabled)
    {
        reverbEditMode = enabled;
        if (! enabled) { selectedReverbNode = -1; isDraggingReverb = false; }
        repaint();
    }
    bool getReverbEditMode() const { return reverbEditMode; }
    int getSelectedReverbNode() const { return selectedReverbNode; }

    /** Enable/disable effect return editing on the map. The STATE half only:
        the markers, the hit test and the drag land with drawEffects, and until
        they do this flag changes nothing the operator can see. */
    void setEffectEditMode (bool enabled)
    {
        effectEditMode = enabled;
        if (! enabled) { selectedEffectNode = -1; isDraggingEffect = false; }
        repaint();
    }
    bool getEffectEditMode() const { return effectEditMode; }
    int getSelectedEffectNode() const { return selectedEffectNode; }
    /** It is a place in the list, and the places hold other effects now. */
    void forgetSelectedEffect() { selectedEffectNode = -1; isDraggingEffect = false; repaint(); }

    //==========================================================================
    // Stream Deck programmatic control
    //==========================================================================

    /** Programmatically select an input on the map (for Stream Deck). */
    void selectInputProgrammatically (int inputIndex)
    {
        selectSingleInput(inputIndex);
        isDraggingInput = false;
        isDraggingBarycenter = false;
        repaint();
        if (onMapSelectionChanged) onMapSelectionChanged();
    }

    /** Select several inputs, as a marquee does (self-tests). */
    void selectInputsProgrammatically (const std::set<int>& inputs)
    {
        clearSelection();
        selectedInputs = inputs;
        syncSelectedInputFromSet();
        repaint();
        if (onMapSelectionChanged) onMapSelectionChanged();
    }

    /** Programmatically deselect everything on the map (for Stream Deck). */
    void deselectAllProgrammatically()
    {
        clearSelection();
        repaint();
        if (onMapSelectionChanged) onMapSelectionChanged();
    }

    /** Programmatically select a cluster/barycenter on the map (for Stream Deck). */
    void selectClusterProgrammatically (int clusterNum)
    {
        clearSelection();
        selectedBarycenter = clusterNum;  // 1-10
        repaint();
        if (onMapSelectionChanged) onMapSelectionChanged();
    }

    /** Programmatically toggle the level overlay (for Stream Deck). */
    void toggleLevelOverlay()
    {
        levelOverlayEnabled = ! levelOverlayEnabled;
        levelOverlayButton.setButtonText (levelOverlayEnabled
            ? LOC ("map.buttons.hideLevels")
            : LOC ("map.buttons.showLevels"));
        if (onLevelOverlayChanged)
            onLevelOverlayChanged (levelOverlayEnabled);
        repaint();
    }

    /** Move cluster reference point (tracking-aware). For Stream Deck dials. */
    void moveClusterRefFromStreamDeck (int clusterNum, float newX, float newY)
    {
        int refInput = getClusterReferenceInput (clusterNum);
        if (refInput >= 0 && isInputFullyTracked (refInput))
            moveClusterRelative (clusterNum, refInput, { newX, newY });
        else if (refInput >= 0)
            moveClusterWithReference (clusterNum, refInput, { newX, newY });
        else
        {
            // Barycenter mode: move all members by delta from current barycenter
            auto bary = getClusterBarycenter (clusterNum);
            float dx = newX - bary.x;
            float dy = newY - bary.y;
            int n = parameters.getNumInputChannels();
            for (int i = 0; i < n; ++i)
            {
                if (static_cast<int> (parameters.getInputParam (i, "inputCluster")) == clusterNum)
                {
                    float mx = static_cast<float> (parameters.getInputParam (i, "inputPositionX"));
                    float my = static_cast<float> (parameters.getInputParam (i, "inputPositionY"));
                    parameters.setInputParam (i, "inputPositionX", mx + dx);
                    parameters.setInputParam (i, "inputPositionY", my + dy);
                }
            }
        }
        repaint();
    }

    /** Apply relative scale to cluster (for Stream Deck dial). */
    void scaleClusterFromStreamDeck (int clusterNum, float scale)
    {
        applyClusterScale (clusterNum, scale, scale);
        repaint();
    }

    /** Apply relative rotation to cluster (for Stream Deck dial). */
    void rotateClusterFromStreamDeck (int clusterNum, float angleDeg)
    {
        applyClusterRotation (clusterNum, angleDeg);
        repaint();
    }

    /** Move all members of a cluster by a delta in meters (for SpaceMouse). */
    void moveClusterDelta (int clusterNum, float dx, float dy, float dz)
    {
        if (isSharedPositionCluster (clusterNum))
        {
            moveSharedCluster (clusterNum, dx, dy, dz);
            repaint();
            return;
        }

        int numInputs = parameters.getNumInputChannels();
        for (int i = 0; i < numInputs; ++i)
        {
            int inputCluster = static_cast<int> (parameters.getInputParam (i, "inputCluster"));
            if (inputCluster == clusterNum)
                moveInputByDelta (i, dx, dy, dz);
        }
        repaint();
    }

    /** Get the reference input index for a cluster, or -1 if barycenter mode. */
    int getClusterRef (int clusterNum) const { return getClusterReferenceInput (clusterNum); }

    /** Get the effective reference position for a cluster. */
    juce::Point<float> getClusterRefPosition (int clusterNum) const
    {
        int refInput = getClusterReferenceInput (clusterNum);
        if (refInput >= 0)
        {
            float x = static_cast<float> (parameters.getInputParam (refInput, "inputPositionX"));
            float y = static_cast<float> (parameters.getInputParam (refInput, "inputPositionY"));
            if (isInputFullyTracked (refInput))
            {
                x += static_cast<float> (parameters.getInputParam (refInput, "inputOffsetX"));
                y += static_cast<float> (parameters.getInputParam (refInput, "inputOffsetY"));
            }
            return { x, y };
        }
        return getClusterBarycenter (clusterNum);
    }

    /** Set whether the map is currently detached into its own window.
        Hides the detach button when detached (window close button serves that purpose). */
    void setDetached(bool detached)
    {
        isDetached = detached;
        detachButton.setVisible(!detached);
    }

    /** Callback when the user clicks the detach button. */
    std::function<void()> onDetachRequested;

    /** True while a finger or the mouse is pressed on the Map, false once all
        have let go. MainComponent holds the tab bar still meanwhile, so a
        second finger or the mouse on a tab cannot hide the Map mid-drag. */
    std::function<void (bool)> onPressStateChanged;

    /** Reset the map view to show the entire stage (for Stream Deck). */
    void requestResetView() { resetView(); repaint(); }

    /** Fit all inputs to the screen (for Stream Deck). */
    void requestFitAllInputsToScreen() { fitAllInputsToScreen(); repaint(); }

    /** Set callback for map selection changes (for Stream Deck rebuild). */
    void setMapSelectionChangedCallback (std::function<void()> callback)
    {
        onMapSelectionChanged = std::move (callback);
    }

    /** Move all selected inputs by a delta (for Stream Deck multi-select dials). */
    void moveSelectedInputsDelta(float dx, float dy, float dz)
    {
        if (selectedInputs.empty()) return;
        moveSelectedInputsByDelta(dx, dy, dz);
    }

    /** Assign all selected inputs to a cluster (F-key shortcut from MainComponent).
        Returns true if at least one input was assigned. */
    bool assignSelectedInputsToCluster (int cluster)
    {
        if (selectedInputs.empty() || selectedBarycenter >= 1) return false;
        cluster = juce::jlimit (0, 10, cluster);
        parameters.getValueTreeState().beginUndoTransaction ("Assign Cluster");
        for (int idx : selectedInputs)
            parameters.setInputParam (idx, "inputCluster", cluster);
        repaint();
        return true;
    }

    /** Remove all selected inputs from their clusters (set to Single).
        Returns true if at least one input was changed. */
    bool removeSelectedInputsFromCluster()
    {
        if (selectedInputs.empty()) return false;
        parameters.getValueTreeState().beginUndoTransaction ("Remove From Cluster");
        for (int idx : selectedInputs)
            parameters.setInputParam (idx, "inputCluster", 0);
        repaint();
        return true;
    }

    /** Break up the currently selected cluster: set all its members to Single.
        Returns true if a cluster was broken up. */
    bool breakUpSelectedCluster()
    {
        if (selectedBarycenter < 1) return false;
        int clusterToBreak = selectedBarycenter;
        parameters.getValueTreeState().beginUndoTransaction ("Break Up Cluster");
        int n = parameters.getNumInputChannels();
        for (int i = 0; i < n; ++i)
        {
            if (static_cast<int> (parameters.getInputParam (i, "inputCluster")) == clusterToBreak)
                parameters.setInputParam (i, "inputCluster", 0);
        }
        selectedBarycenter = -1;
        repaint();
        if (onMapSelectionChanged) onMapSelectionChanged();
        return true;
    }

    /** Move a single input by a delta (for Lightpad zone control). */
    void moveInputByDelta (int inputIndex, float dx, float dy, float dz = 0.0f)
    {
        int n = parameters.getNumInputChannels();
        if (inputIndex < 0 || inputIndex >= n) return;

        bool isTracked = isInputFullyTracked (inputIndex);

        if (isTracked)
        {
            float ox = static_cast<float> (parameters.getInputParam (inputIndex, "inputOffsetX")) + dx;
            float oy = static_cast<float> (parameters.getInputParam (inputIndex, "inputOffsetY")) + dy;
            float oz = static_cast<float> (parameters.getInputParam (inputIndex, "inputOffsetZ")) + dz;
            WFSConstraints::constrainOffset (parameters.getValueTreeState(), inputIndex, ox, oy, oz);
            parameters.setInputParam (inputIndex, "inputOffsetX", ox);
            parameters.setInputParam (inputIndex, "inputOffsetY", oy);
            if (std::abs (dz) > 0.001f)
                parameters.setInputParam (inputIndex, "inputOffsetZ", oz);
        }
        else
        {
            movePositionByDelta (inputIndex, dx, dy, dz);
        }

        repaint();
    }

    void mouseEnter(const juce::MouseEvent& event) override
    {
        if (statusBar == nullptr) return;

        juce::Component* component = event.eventComponent;
        while (component != nullptr)
        {
            if (helpTextMap.find(component) != helpTextMap.end())
            {
                statusBar->setHelpText(helpTextMap[component]);
                return;
            }
            component = component->getParentComponent();
        }
    }

    void mouseExit(const juce::MouseEvent& e) override
    {
        if (statusBar != nullptr)
            statusBar->clearText();
        if (shapeEditMode && e.eventComponent == this)
            shapeEditor.pointerExit();
    }

    void mouseMove(const juce::MouseEvent& e) override
    {
        if (shapeEditMode && e.eventComponent == this)
            shapeEditor.pointerMove(e.position, e.mods);
    }

    void modifierKeysChanged(const juce::ModifierKeys& mods) override
    {
        if (shapeEditMode)
            shapeEditor.modifiersChanged(mods);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(ColorScheme::get().background);

        drawGrid(g);
        drawStageBounds(g);
        drawOriginMarker(g);
        shapeEditor.paintShapes(g);
        drawOutputs(g);
        drawReverbs(g);
        drawEffects(g);
        drawBinauralListener(g);
        drawClusters(g);
        drawInputs(g);
        shapeEditor.paintEditOverlay(g);
        drawRubberBand(g);
        drawSecondaryTouchFeedback(g);
    }

    void resized() override
    {
        const float us = WfsLookAndFeel::uiScale;
        markerRadius = juce::jmax(8.0f, 14.0f * us);

        // Position Show Levels button in top-left corner
        const int btnH = juce::jmax(24, static_cast<int>(30.0f * us));
        const int margin = juce::jmax(6, static_cast<int>(10.0f * us));
        const int leftBtnW = juce::jmax(90, static_cast<int>(130.0f * us));
        levelOverlayButton.setBounds(margin, margin, leftBtnW, btnH);

        // Second-finger toggle right under it, on the help button's row
        secondaryTouchButton.setBounds(margin, margin + btnH + margin / 2, leftBtnW, btnH);

        // Shape editing toggle under that, and its panel below it
        editShapesButton.setBounds(margin, secondaryTouchButton.getBottom() + margin / 2, leftBtnW, btnH);
        {
            const int panelW = juce::jmax(220, static_cast<int>(leftBtnW * 1.9f));
            const int top = editShapesButton.getBottom() + margin / 2;
            const int panelH = juce::jmin(shapePanel.getIdealHeight(panelW), juce::jmax(0, getHeight() - top - margin));
            shapePanel.setBounds(margin, top, panelW, panelH);
        }

        // Position fit buttons in top-right corner
        const int fitW = juce::jmax(120, static_cast<int>(170.0f * us));
        const int homeW = juce::jmax(110, static_cast<int>(155.0f * us));
        const int fitBtnGap = juce::jmax(3, static_cast<int>(5.0f * us));
        homeButton.setBounds(getWidth() - margin - homeW, margin, homeW, btnH);
        fitInputsButton.setBounds(getWidth() - margin - homeW - fitBtnGap - fitW, margin, fitW, btnH);

        // Detach button — to the left of fitInputsButton
        {
            const int detachW = static_cast<int>(btnH * 1.4f);
            detachButton.setBounds(fitInputsButton.getX() - fitBtnGap - detachW, margin, detachW, btnH);
        }

        // Help button — below the fit buttons, top-right
        {
            const int btnSize = juce::jmax(20, static_cast<int>(24.0f * us));
            mapHelpButton.setBounds(getWidth() - margin - btnSize, margin + btnH + margin / 2, btnSize, btnSize);
            // Help card — centered on map. Wide enough for the full body
            // (Shift / stereo image bullets included) and clamped to the map
            // height so a small window can't push it off screen.
            int cardW = juce::jmin(getWidth() - 80, 800);
            int cardH = juce::jmin(getHeight() - 40, mapHelpCard.getIdealHeight(cardW));
            mapHelpCard.setBounds(getWidth() / 2 - cardW / 2, getHeight() / 2 - cardH / 2, cardW, cardH);
        }

        // Reset view offset to center when resized
        if (viewOffset.isOrigin())
            resetView();
    }

    //==========================================================================
    // Keyboard Handling
    //==========================================================================

    bool keyPressed(const juce::KeyPress& key) override
    {
        if (shapeEditMode)
        {
            if (shapeEditor.keyPressed(key))
                return true;
            // Escape with nothing left to cancel leaves edit mode
            if (key.getKeyCode() == juce::KeyPress::escapeKey)
            {
                setShapeEditMode(false);
                return true;
            }
            return false;
        }

        if (key.getKeyCode() == juce::KeyPress::escapeKey
            && (!selectedInputs.empty() || selectedBarycenter >= 0 || selectedReverbNode >= 0))
        {
            clearSelection();
            if (onMapSelectionChanged) onMapSelectionChanged();
            repaint();
            return true;
        }

        // L: lock or unlock the stereo image axis of the selected pairs. Falls
        // through to MainComponent when nothing stereo is selected, which owns
        // no L of its own, so the key stays free for the rest of the app.
        if ((key.getKeyCode() == 'L' || key.getKeyCode() == 'l') && ! key.getModifiers().isCommandDown()
            && ! key.getModifiers().isCtrlDown() && ! key.getModifiers().isAltDown()
            && toggleSelectedStereoAxisLock())
        {
            noteMarkerEdited();
            return true;
        }

        // Arrow keys and Page Up/Down: move selected reverb node
        if (selectedReverbNode >= 0)
        {
            float step = key.getModifiers().isShiftDown() ? 0.01f : 0.1f;
            float dx = 0.0f, dy = 0.0f, dz = 0.0f;
            int kc = key.getKeyCode();

            if      (kc == juce::KeyPress::leftKey)     dx = -step;
            else if (kc == juce::KeyPress::rightKey)    dx =  step;
            else if (kc == juce::KeyPress::upKey)       dy =  step;
            else if (kc == juce::KeyPress::downKey)     dy = -step;
            else if (kc == juce::KeyPress::pageUpKey)   dz =  step;
            else if (kc == juce::KeyPress::pageDownKey) dz = -step;
            else return false;

            bool mirrorPair = key.getModifiers().isCtrlDown() || key.getModifiers().isCommandDown();
            parameters.getValueTreeState().beginUndoTransaction ("Arrow Key Move Reverb");
            moveReverbByDelta (selectedReverbNode, dx, dy, dz, mirrorPair);
            orientReverbTowardsOrigin (selectedReverbNode);
            if (mirrorPair)
            {
                int numReverbs = parameters.getNumReverbChannels();
                int pairIdx = (selectedReverbNode % 2 == 0) ? selectedReverbNode + 1 : selectedReverbNode - 1;
                if (pairIdx >= 0 && pairIdx < numReverbs)
                    orientReverbTowardsOrigin (pairIdx);
            }
            noteMarkerEdited();
            repaint();
            return true;
        }

        // Arrow keys and Page Up/Down: move selected inputs
        if (!selectedInputs.empty())
        {
            float step = key.getModifiers().isShiftDown() ? 0.01f : 0.1f;
            float dx = 0.0f, dy = 0.0f, dz = 0.0f;
            int kc = key.getKeyCode();

            if      (kc == juce::KeyPress::leftKey)     dx = -step;
            else if (kc == juce::KeyPress::rightKey)    dx =  step;
            else if (kc == juce::KeyPress::upKey)       dy =  step;
            else if (kc == juce::KeyPress::downKey)     dy = -step;
            else if (kc == juce::KeyPress::pageUpKey)   dz =  step;
            else if (kc == juce::KeyPress::pageDownKey) dz = -step;
            else return false;

            parameters.getValueTreeState().beginUndoTransaction ("Arrow Key Move");
            moveSelectedInputsByDelta (dx, dy, dz);
            noteMarkerEdited();
            return true;
        }

        // Arrow keys and Page Up/Down: move the selected cluster as a whole
        if (selectedBarycenter >= 1)
        {
            float step = key.getModifiers().isShiftDown() ? 0.01f : 0.1f;
            float dx = 0.0f, dy = 0.0f, dz = 0.0f;
            int kc = key.getKeyCode();

            if      (kc == juce::KeyPress::leftKey)     dx = -step;
            else if (kc == juce::KeyPress::rightKey)    dx =  step;
            else if (kc == juce::KeyPress::upKey)       dy =  step;
            else if (kc == juce::KeyPress::downKey)     dy = -step;
            else if (kc == juce::KeyPress::pageUpKey)   dz =  step;
            else if (kc == juce::KeyPress::pageDownKey) dz = -step;
            else return false;

            parameters.getValueTreeState().beginUndoTransaction ("Arrow Key Cluster Move");
            moveClusterDelta (selectedBarycenter, dx, dy, dz);
            noteMarkerEdited();
            return true;
        }

        return false;
    }

    //==========================================================================
    // Mouse Handling
    /** Where an input's main marker is drawn, in this component's coordinates
        (the point getInputAtPosition hit-tests against). For the touch
        injection self-test, which has to put a finger on a marker. */
    juce::Point<float> getInputMarkerScreenPosition (int inputIndex) const
    {
        return stageToScreen (getInputPosition (inputIndex));
    }

    //==========================================================================

    void mouseDown(const juce::MouseEvent& e) override
    {
        // MapTab listens to its overlay buttons for the status-bar help, so JUCE
        // also hands it their presses, in BUTTON coordinates. They are not map
        // gestures: they used to clear the selection, start rubber bands, arm
        // long presses, feed stray second fingers and zero offsets on a
        // double-click. Same guard in mouseDrag/Up/DoubleClick/WheelMove.
        if (e.eventComponent != this)
            return;

        if (pressBlockedByOtherInput(e))
            return;

        int sourceIndex = e.source.getIndex();
        pointerPresses[pointerKey(e.source)] = { e.position, false };

        if (shapeEditMode && handleShapeEditMouseDown(e))
            return;

        // Handle touch input
        if (e.source.isTouch())
        {
            // Clear mouse selection when using touch
            clearSelection();
            if (onMapSelectionChanged) onMapSelectionChanged();

            TouchInfo touch;
            touch.startPos = e.position;
            touch.currentPos = e.position;

            // Check for input hit
            int hitInput = getInputAtPosition(e.position);
            if (hitInput >= 0)
            {
                touch.type = TouchInfo::Type::Input;
                touch.targetIndex = hitInput;
                beginTouchDragStep ("Touch Drag Input " + juce::String (hitInput + 1));

                // Get flip-applied position to match visual coordinate system
                auto rawPos = getInputPosition(hitInput);
                bool flipX = static_cast<int>(parameters.getInputParam(hitInput, "inputFlipX")) != 0;
                bool flipY = static_cast<int>(parameters.getInputParam(hitInput, "inputFlipY")) != 0;
                touch.startStagePos = { flipX ? -rawPos.x : rawPos.x,
                                        flipY ? -rawPos.y : rawPos.y };

                float offsetX = static_cast<float>(parameters.getInputParam(hitInput, "inputOffsetX"));
                float offsetY = static_cast<float>(parameters.getInputParam(hitInput, "inputOffsetY"));
                touch.startOffset = { offsetX, offsetY };
                activeTouches[sourceIndex] = touch;

                // Set up long-press state for navigation
                armLongPress(LongPressState::TargetType::Input, hitInput, e);

                // Notify path mode waypoint recording
                if (onDragStartCallback)
                    onDragStartCallback(hitInput);

                repaint();
                return;
            }

            // Check for hidden cluster reference marker hit
            auto [hitCluster, hitRefInput] = getHiddenClusterRefAtPosition(e.position);
            if (hitCluster > 0)
            {
                touch.type = TouchInfo::Type::Input;
                touch.targetIndex = hitRefInput;
                beginTouchDragStep ("Touch Drag Cluster " + juce::String (hitCluster));

                auto rawPos = getInputPosition(hitRefInput);
                bool flipX = static_cast<int>(parameters.getInputParam(hitRefInput, "inputFlipX")) != 0;
                bool flipY = static_cast<int>(parameters.getInputParam(hitRefInput, "inputFlipY")) != 0;
                touch.startStagePos = { flipX ? -rawPos.x : rawPos.x,
                                        flipY ? -rawPos.y : rawPos.y };

                float offsetX = static_cast<float>(parameters.getInputParam(hitRefInput, "inputOffsetX"));
                float offsetY = static_cast<float>(parameters.getInputParam(hitRefInput, "inputOffsetY"));
                touch.startOffset = { offsetX, offsetY };
                activeTouches[sourceIndex] = touch;

                // Set up long-press state for navigation to cluster
                armLongPress(LongPressState::TargetType::Cluster, hitCluster, e);

                if (onDragStartCallback)
                    onDragStartCallback(hitRefInput);

                repaint();
                return;
            }

            // Check for barycenter hit
            int hitBarycenter = getBarycenterAtPosition(e.position);
            if (hitBarycenter > 0)
            {
                touch.type = TouchInfo::Type::Barycenter;
                touch.targetIndex = hitBarycenter;
                beginTouchDragStep ("Touch Drag Cluster " + juce::String (hitBarycenter));
                activeTouches[sourceIndex] = touch;

                // Set up long-press state for navigation
                armLongPress(LongPressState::TargetType::Cluster, hitBarycenter, e);

                repaint();
                return;
            }

            // Check for output marker hit (not draggable, but long-press navigates)
            int hitOutput = getOutputAtPosition(e.position);
            if (hitOutput >= 0)
            {
                armLongPress(LongPressState::TargetType::Output, hitOutput, e);
                repaint();
                return;
            }

            // Check for reverb marker hit
            int hitReverb = getReverbAtPosition(e.position);
            if (hitReverb >= 0)
            {
                if (reverbEditMode)
                {
                    touch.type = TouchInfo::Type::Reverb;
                    touch.targetIndex = hitReverb;
                    float rx = static_cast<float>(parameters.getReverbParam (hitReverb, "reverbPositionX"));
                    float ry = static_cast<float>(parameters.getReverbParam (hitReverb, "reverbPositionY"));
                    touch.startStagePos = { rx, ry };
                    activeTouches[sourceIndex] = touch;

                    clearSelection();
                    selectedReverbNode = hitReverb;
                    isDraggingReverb = true;
                    reverbDragStartStagePos = { rx, ry };
                    parameters.getValueTreeState().beginUndoTransaction ("Touch Drag Reverb " + juce::String (hitReverb + 1));
                    if (onMapSelectionChanged) onMapSelectionChanged();
                }
                else
                {
                    armLongPress(LongPressState::TargetType::Reverb, hitReverb, e);
                }
                repaint();
                return;
            }

            // Touch on empty area - clear long-press state
            longPressState.active = false;
            int itemDraggingCount = countItemDraggingTouches();

            if (itemDraggingCount == 0)
            {
                // No items being dragged - this is a view gesture
                touch.type = TouchInfo::Type::ViewGesture;
                activeTouches[sourceIndex] = touch;

                int viewTouches = countViewGestureTouches();
                if (viewTouches == 2 || viewTouches == 3)
                    initializeViewGesture();

                repaint();
            }
            else
            {
                // Check if any active touch is dragging a reverb — second finger activates pair mirroring
                int reverbDragIdx = -1;
                for (const auto& [idx, t] : activeTouches)
                {
                    if (t.type == TouchInfo::Type::Reverb)
                    {
                        reverbDragIdx = t.targetIndex;
                        break;
                    }
                }
                if (reverbDragIdx >= 0)
                {
                    touch.type = TouchInfo::Type::ViewGesture;
                    activeTouches[sourceIndex] = touch;
                    reverbTouchMirrorActive = true;
                    selectedReverbNode = reverbDragIdx;
                    repaint();
                    return;
                }

                // Second-finger edits suspended ("2nd Finger: OFF"): leave the finger
                // untracked, exactly like one that finds no target below.
                if (secondaryTouchSuspended)
                    return;

                // Items being dragged - this could be a secondary touch
                auto [closestTarget, isClusterTarget] = findClosestSecondaryTouchTarget(e.position);

                if (closestTarget >= 0)
                {
                    // Create secondary touch
                    touch.type = TouchInfo::Type::SecondaryTouch;
                    touch.targetIndex = closestTarget;
                    activeTouches[sourceIndex] = touch;

                    // Initialize secondary touch info
                    int primarySource = findPrimaryTouchForTarget(closestTarget, isClusterTarget);
                    if (isClusterTarget)
                        activeSecondaryTouches[sourceIndex] = initSecondaryTouchForBarycenter(
                            closestTarget, primarySource, e.position);
                    else
                        activeSecondaryTouches[sourceIndex] = initSecondaryTouchForInput(
                            closestTarget, primarySource, e.position);

                    // The finger holding the marker now carries an edit too: its
                    // release restarts the long-press cooldown even if it never moved.
                    if (auto primary = activeTouches.find(primarySource); primary != activeTouches.end())
                        primary->second.hostedSecondaryTouch = true;

                    repaint();
                }
            }
            return;
        }

        // Mouse input (existing behavior)
        lastMousePos = e.position;
        dragStartPos = e.position;
        dragStartOffset = viewOffset;
        dragStartScale = viewScale;

        // Middle click resets view to fit stage
        if (e.mods.isMiddleButtonDown())
        {
            resetView();
            repaint();
            return;
        }

        // Right-click (with or without left): enter view gesture mode
        if (e.mods.isRightButtonDown())
        {
            isDraggingInput = false;
            isDraggingBarycenter = false;
            isInViewGesture = true;

            if (e.mods.isLeftButtonDown())
                gestureMode = GestureMode::Zoom;
            else
                gestureMode = GestureMode::Pan;

            startTimer(50);
            return;
        }

        // Left-click only: check for input/barycenter/output/reverb hit
        if (e.mods.isLeftButtonDown())
        {
            int hitInput = getInputAtPosition(e.position);
            if (hitInput >= 0)
            {
                selectedReverbNode = -1;
                isDraggingReverb = false;
                selectedEffectNode = -1;
                isDraggingEffect = false;
                if (e.mods.isShiftDown())
                {
                    // Shift+click: toggle input in/out of multi-selection, no drag
                    toggleInputInSelection(hitInput);
                    isDraggingInput = false;
                    isDraggingBarycenter = false;
                    isInViewGesture = false;
                }
                else
                {
                    // Normal click: select or keep multi-selection, start drag
                    if (!isInputSelected(hitInput))
                        selectSingleInput(hitInput);
                    // else: already in selection set, keep multi-select

                    isDraggingInput = true;
                    isDraggingBarycenter = false;
                    isInViewGesture = false;

                    // Begin undo transaction for this map drag gesture
                    parameters.getValueTreeState().beginUndoTransaction ("Map Drag Input " + juce::String (
                        parameters.getValueTreeState().getInputChannelNumber (hitInput)));

                    // Snapshot all selected inputs' positions and offsets for multi-drag
                    multiDragSnapshots.clear();
                    for (int idx : selectedInputs)
                    {
                        InputDragSnapshot snap;
                        auto rawP = getInputPosition(idx);
                        bool fX = static_cast<int>(parameters.getInputParam(idx, "inputFlipX")) != 0;
                        bool fY = static_cast<int>(parameters.getInputParam(idx, "inputFlipY")) != 0;
                        snap.stagePos = { fX ? -rawP.x : rawP.x, fY ? -rawP.y : rawP.y };
                        snap.offset = {
                            static_cast<float>(parameters.getInputParam(idx, "inputOffsetX")),
                            static_cast<float>(parameters.getInputParam(idx, "inputOffsetY"))
                        };
                        multiDragSnapshots[idx] = snap;
                    }

                    // Use the hit input as the drag anchor
                    inputDragStartStagePos = multiDragSnapshots[hitInput].stagePos;
                    inputDragStartOffset = multiDragSnapshots[hitInput].offset;

                    // Notify path mode waypoint recording (single input only)
                    if (!isMultiSelected() && onDragStartCallback)
                        onDragStartCallback(hitInput);
                }

                // Set up long-press state for navigation
                armLongPress(LongPressState::TargetType::Input, hitInput, e);

                if (onMapSelectionChanged) onMapSelectionChanged();
                grabKeyboardFocus();
                repaint();
                return;
            }

            // Check for hidden cluster reference marker hit
            auto [hitCluster, hitRefInput] = getHiddenClusterRefAtPosition(e.position);
            if (hitCluster > 0)
            {
                selectSingleInput(hitRefInput);
                isDraggingInput = true;
                isDraggingBarycenter = false;
                isInViewGesture = false;

                parameters.getValueTreeState().beginUndoTransaction ("Map Drag Input " + juce::String (
                        parameters.getValueTreeState().getInputChannelNumber (hitRefInput)));

                auto rawPos = getInputPosition(hitRefInput);
                bool flipX = static_cast<int>(parameters.getInputParam(hitRefInput, "inputFlipX")) != 0;
                bool flipY = static_cast<int>(parameters.getInputParam(hitRefInput, "inputFlipY")) != 0;
                inputDragStartStagePos = { flipX ? -rawPos.x : rawPos.x,
                                           flipY ? -rawPos.y : rawPos.y };

                float offsetX = static_cast<float>(parameters.getInputParam(hitRefInput, "inputOffsetX"));
                float offsetY = static_cast<float>(parameters.getInputParam(hitRefInput, "inputOffsetY"));
                inputDragStartOffset = { offsetX, offsetY };

                // Seed the multi-drag snapshot for the hit ref input so mouseDrag moves it.
                multiDragSnapshots.clear();
                InputDragSnapshot snap;
                snap.stagePos = inputDragStartStagePos;
                snap.offset = inputDragStartOffset;
                multiDragSnapshots[hitRefInput] = snap;

                // Set up long-press state for navigation to cluster
                armLongPress(LongPressState::TargetType::Cluster, hitCluster, e);

                if (onDragStartCallback)
                    onDragStartCallback(hitRefInput);

                if (onMapSelectionChanged) onMapSelectionChanged();
                grabKeyboardFocus();
                repaint();
                return;
            }

            int hitBarycenter = getBarycenterAtPosition(e.position);
            if (hitBarycenter > 0)
            {
                clearSelection();
                selectedBarycenter = hitBarycenter;
                isDraggingBarycenter = true;
                isInViewGesture = false;
                barycenterDragStartStagePos = getClusterBarycenter(hitBarycenter);

                // Begin undo transaction for cluster barycenter drag
                parameters.getValueTreeState().beginUndoTransaction ("Map Drag Cluster " + juce::String (hitBarycenter));

                // Set up long-press state for navigation
                armLongPress(LongPressState::TargetType::Cluster, hitBarycenter, e);

                if (onMapSelectionChanged) onMapSelectionChanged();
                grabKeyboardFocus();
                repaint();
                return;
            }

            // Check for output marker hit (not draggable, but long-press navigates)
            int hitOutput = getOutputAtPosition(e.position);
            if (hitOutput >= 0)
            {
                armLongPress(LongPressState::TargetType::Output, hitOutput, e);
                repaint();
                return;
            }

            // Check for reverb marker hit
            int hitReverb = getReverbAtPosition(e.position);
            if (hitReverb >= 0)
            {
                if (reverbEditMode)
                {
                    clearSelection();
                    selectedReverbNode = hitReverb;
                    isDraggingReverb = true;
                    isDraggingInput = false;
                    isDraggingBarycenter = false;
                    isInViewGesture = false;
                    float rx = static_cast<float>(parameters.getReverbParam (hitReverb, "reverbPositionX"));
                    float ry = static_cast<float>(parameters.getReverbParam (hitReverb, "reverbPositionY"));
                    reverbDragStartStagePos = { rx, ry };
                    parameters.getValueTreeState().beginUndoTransaction ("Map Drag Reverb " + juce::String (hitReverb + 1));
                    if (onMapSelectionChanged) onMapSelectionChanged();
                    grabKeyboardFocus();
                }
                else
                {
                    armLongPress(LongPressState::TargetType::Reverb, hitReverb, e);
                }
                repaint();
                return;
            }

            // Check for effect return marker hit
            int hitEffect = getEffectAtPosition(e.position);
            if (hitEffect >= 0)
            {
                if (effectEditMode)
                {
                    clearSelection();
                    selectedEffectNode = hitEffect;
                    isDraggingEffect = true;
                    isDraggingInput = false;
                    isDraggingReverb = false;
                    isDraggingBarycenter = false;
                    isInViewGesture = false;
                    parameters.getValueTreeState().beginUndoTransaction ("Map Drag Effect " + juce::String (parameters.getValueTreeState().getEffectChannelNumber (hitEffect)));
                    if (onMapSelectionChanged) onMapSelectionChanged();
                    grabKeyboardFocus();
                }
                else
                {
                    armLongPress(LongPressState::TargetType::Effect, hitEffect, e);
                }
                repaint();
                return;
            }

            // Left-click in empty area: start rubber-band selection
            if (!e.mods.isShiftDown())
                clearSelection();
            // With Shift: keep current selection for additive rubber-band

            preRubberBandSelection = selectedInputs;
            isRubberBanding = true;
            rubberBandStart = e.position;
            rubberBandEnd = e.position;
            isDraggingInput = false;
            isDraggingBarycenter = false;
            isInViewGesture = false;
            longPressState.active = false;
            if (onMapSelectionChanged) onMapSelectionChanged();
            grabKeyboardFocus();
            repaint();
        }
    }

    void mouseDrag(const juce::MouseEvent& e) override
    {
        if (e.eventComponent != this)   // an overlay button's press, see mouseDown
            return;

        if (isIgnoredPress(e))
            return;

        int sourceIndex = e.source.getIndex();

        // Latch "this press travelled" before the touch early return below: output
        // and plain-reverb presses are not in activeTouches, but their long press
        // must still see the pointer leave.
        if (auto press = pointerPresses.find(pointerKey(e.source));
            press != pointerPresses.end()
            && e.position.getDistanceFrom(press->second.startPos) > pressTolerance(e))
            press->second.travelled = true;

        if (shapeEditMode && shapeEditor.ownsPointer(pointerKey(e.source)))
        {
            shapeEditor.pointerDrag(pointerKey(e.source), e.position, e.mods);
            return;
        }

        // Handle touch input
        if (e.source.isTouch())
        {
            auto it = activeTouches.find(sourceIndex);
            if (it == activeTouches.end())
                return;

            TouchInfo& touch = it->second;
            touch.currentPos = e.position;

            switch (touch.type)
            {
                case TouchInfo::Type::Input:
                    applyTouchInputDrag(touch);
                    repaint();
                    break;

                case TouchInfo::Type::Barycenter:
                    applyTouchBarycenterDrag(touch);
                    repaint();
                    break;

                case TouchInfo::Type::Reverb:
                {
                    auto currentStagePos = screenToStage (touch.currentPos);
                    const float ownX = reverbTouchMirrorActive
                                         ? mirrorClampedReverbX (currentStagePos.x)
                                         : currentStagePos.x;
                    parameters.setReverbParam (touch.targetIndex, "reverbPositionX", ownX);
                    parameters.setReverbParam (touch.targetIndex, "reverbPositionY", currentStagePos.y);

                    if (reverbTouchMirrorActive)
                    {
                        reverbDragMirrored = true;
                        int numReverbs = parameters.getNumReverbChannels();
                        int pairIdx = (touch.targetIndex % 2 == 0) ? touch.targetIndex + 1 : touch.targetIndex - 1;
                        if (pairIdx >= 0 && pairIdx < numReverbs)
                        {
                            parameters.setReverbParam (pairIdx, "reverbPositionX", mirroredReverbX (currentStagePos.x));
                            parameters.setReverbParam (pairIdx, "reverbPositionY", currentStagePos.y);
                        }
                    }
                    repaint();
                    break;
                }

                case TouchInfo::Type::ViewGesture:
                {
                    int viewTouches = countViewGestureTouches();
                    if (viewTouches >= 2)
                        applyMultitouchPanZoom();
                    break;
                }

                case TouchInfo::Type::SecondaryTouch:
                    applySecondaryTouch(sourceIndex, e.position);
                    repaint();
                    break;

                default:
                    break;
            }
            return;
        }

        // Mouse input (existing behavior)
        lastMousePos = e.position;

        // If in view gesture mode (pan/zoom), apply gesture directly for smooth motion
        if (isInViewGesture)
        {
            if (gestureMode == GestureMode::Zoom)
            {
                auto delta = e.position - dragStartPos;
                float zoomFactor = 1.0f - delta.y * 0.005f;
                float newScale = dragStartScale * zoomFactor;
                viewScale = juce::jlimit(5.0f, 500.0f, newScale);
                repaint();
            }
            else if (gestureMode == GestureMode::Pan)
            {
                auto delta = e.position - dragStartPos;
                viewOffset = dragStartOffset + delta;
                repaint();
            }
            return;
        }

        // Handle reverb node dragging
        if (isDraggingReverb && selectedReverbNode >= 0)
        {
            auto currentStagePos = screenToStage (e.position);
            bool mirrorPair = e.mods.isCtrlDown() || e.mods.isCommandDown();

            const float ownX = mirrorPair ? mirrorClampedReverbX (currentStagePos.x)
                                          : currentStagePos.x;
            parameters.setReverbParam (selectedReverbNode, "reverbPositionX", ownX);
            parameters.setReverbParam (selectedReverbNode, "reverbPositionY", currentStagePos.y);

            if (mirrorPair)
            {
                reverbDragMirrored = true;
                int numReverbs = parameters.getNumReverbChannels();
                int pairIdx = (selectedReverbNode % 2 == 0) ? selectedReverbNode + 1 : selectedReverbNode - 1;
                if (pairIdx >= 0 && pairIdx < numReverbs)
                {
                    parameters.setReverbParam (pairIdx, "reverbPositionX", mirroredReverbX (currentStagePos.x));
                    parameters.setReverbParam (pairIdx, "reverbPositionY", currentStagePos.y);
                }
            }
            repaint();
            return;
        }

        // Handle effect return dragging. No mirror pair: effects are not laid
        // out as left/right couples the way reverb nodes are.
        if (isDraggingEffect && selectedEffectNode >= 0)
        {
            moveEffectTo (selectedEffectNode, screenToStage (e.position));
            return;
        }

        // Handle rubber-band selection
        if (isRubberBanding)
        {
            rubberBandEnd = e.position;

            // Compute selection: all visible, unlocked inputs within rectangle
            auto rect = juce::Rectangle<float>(rubberBandStart, rubberBandEnd);
            selectedInputs = preRubberBandSelection;  // Start from pre-existing (for Shift)

            int numInputs = parameters.getNumInputChannels();
            for (int i = 0; i < numInputs; ++i)
            {
                auto visibleVar = parameters.getInputParam(i, "inputMapVisible");
                bool visible = (visibleVar.isVoid() || static_cast<int>(visibleVar) != 0)
                             && static_cast<int>(parameters.getInputParam(i, "inputHiddenByCluster")) == 0;
                auto lockedVar = parameters.getInputParam(i, "inputMapLocked");
                bool isLocked = !lockedVar.isVoid() && static_cast<int>(lockedVar) != 0;

                if (!visible || isLocked) continue;

                float posX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
                float posY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
                auto screenPos = stageToScreen({ posX, posY });

                if (rect.contains(screenPos))
                    selectedInputs.insert(i);
            }
            syncSelectedInputFromSet();
            repaint();
            return;
        }

        // Handle input dragging (single or multi-select)
        if (isDraggingInput && !selectedInputs.empty())
        {
            auto stagePos = screenToStage(e.position);

            // Compute total delta from drag anchor
            float totalDeltaX = stagePos.x - inputDragStartStagePos.x;
            float totalDeltaY = stagePos.y - inputDragStartStagePos.y;

            // Track which clusters have been moved to avoid double-moves
            std::set<int> movedClusters;

            for (int idx : selectedInputs)
            {
                auto snapIt = multiDragSnapshots.find(idx);
                if (snapIt == multiDragSnapshots.end()) continue;

                float targetX = snapIt->second.stagePos.x + totalDeltaX;
                float targetY = snapIt->second.stagePos.y + totalDeltaY;

                // Apply position constraints
                float z = static_cast<float>(parameters.getInputParam(idx, "inputPositionZ"));
                WFSConstraints::constrainPosition(parameters.getValueTreeState(), idx,
                                                  targetX, targetY, z);

                bool isTracked = isInputFullyTracked(idx);
                bool motionActive = isAutoMotionActive && isAutoMotionActive (idx);
                int cluster = static_cast<int>(parameters.getInputParam(idx, "inputCluster"));
                bool isReference = isClusterDragReference(idx, cluster);

                if (isTracked || motionActive)
                {
                    // Tracked input: compute new offset from snapshot, apply constraints
                    float newOffsetX = snapIt->second.offset.x + totalDeltaX;
                    float newOffsetY = snapIt->second.offset.y + totalDeltaY;
                    float newOffsetZ = static_cast<float>(parameters.getInputParam(idx, "inputOffsetZ"));
                    WFSConstraints::constrainOffset(parameters.getValueTreeState(), idx,
                                                    newOffsetX, newOffsetY, newOffsetZ);

                    // Get old offset for cluster member delta
                    float oldOffsetX = static_cast<float>(parameters.getInputParam(idx, "inputOffsetX"));
                    float oldOffsetY = static_cast<float>(parameters.getInputParam(idx, "inputOffsetY"));

                    parameters.setInputParam(idx, "inputOffsetX", newOffsetX);
                    parameters.setInputParam(idx, "inputOffsetY", newOffsetY);

                    // If cluster reference, move non-selected cluster members
                    if (isReference && cluster > 0 && movedClusters.find(cluster) == movedClusters.end())
                    {
                        movedClusters.insert(cluster);
                        float instantDX = newOffsetX - oldOffsetX;
                        float instantDY = newOffsetY - oldOffsetY;

                        int numInputs = parameters.getNumInputChannels();
                        for (int i = 0; i < numInputs; ++i)
                        {
                            if (i == idx || selectedInputs.count(i)) continue;
                            if (static_cast<int>(parameters.getInputParam(i, "inputCluster")) == cluster)
                            {
                                float mx = static_cast<float>(parameters.getInputParam(i, "inputPositionX")) + instantDX;
                                float my = static_cast<float>(parameters.getInputParam(i, "inputPositionY")) + instantDY;
                                float mz = static_cast<float>(parameters.getInputParam(i, "inputPositionZ"));
                                WFSConstraints::constrainPosition(parameters.getValueTreeState(), i, mx, my, mz);
                                parameters.setInputParam(i, "inputPositionX", mx);
                                parameters.setInputParam(i, "inputPositionY", my);
                            }
                        }
                    }
                }
                else if (isReference && cluster > 0 && movedClusters.find(cluster) == movedClusters.end())
                {
                    // Non-tracked cluster reference: move all non-selected cluster members
                    movedClusters.insert(cluster);
                    float oldPosX = static_cast<float>(parameters.getInputParam(idx, "inputPositionX"));
                    float oldPosY = static_cast<float>(parameters.getInputParam(idx, "inputPositionY"));
                    float dx = targetX - oldPosX;
                    float dy = targetY - oldPosY;

                    parameters.setInputParam(idx, "inputPositionX", targetX);
                    parameters.setInputParam(idx, "inputPositionY", targetY);

                    int numInputs = parameters.getNumInputChannels();
                    for (int i = 0; i < numInputs; ++i)
                    {
                        if (i == idx || selectedInputs.count(i)) continue;
                        if (static_cast<int>(parameters.getInputParam(i, "inputCluster")) == cluster)
                        {
                            float mx = static_cast<float>(parameters.getInputParam(i, "inputPositionX")) + dx;
                            float my = static_cast<float>(parameters.getInputParam(i, "inputPositionY")) + dy;
                            float mz = static_cast<float>(parameters.getInputParam(i, "inputPositionZ"));
                            WFSConstraints::constrainPosition(parameters.getValueTreeState(), i, mx, my, mz);
                            parameters.setInputParam(i, "inputPositionX", mx);
                            parameters.setInputParam(i, "inputPositionY", my);
                        }
                    }
                }
                else
                {
                    // Normal input: update position
                    parameters.setInputParam(idx, "inputPositionX", targetX);
                    parameters.setInputParam(idx, "inputPositionY", targetY);

                    // Capture waypoint for path mode (single selection only)
                    if (!isMultiSelected() && waypointCaptureCallback)
                    {
                        float storedZ = static_cast<float>(parameters.getInputParam(idx, "inputPositionZ"));
                        waypointCaptureCallback(idx, targetX, targetY, storedZ);
                    }
                }
            }

            repaint();
        }
        else if (isDraggingBarycenter && selectedBarycenter > 0)
        {
            // Barycenter dragging: move all cluster members by the delta
            auto newStagePos = screenToStage(e.position);
            auto currentBarycenter = getClusterBarycenter(selectedBarycenter);

            float deltaX = newStagePos.x - currentBarycenter.x;
            float deltaY = newStagePos.y - currentBarycenter.y;

            // Move all cluster members
            const bool shared = isSharedPositionCluster(selectedBarycenter);
            if (shared)
                moveSharedCluster(selectedBarycenter, deltaX, deltaY, 0.0f);

            int numInputs = parameters.getNumInputChannels();
            for (int i = 0; i < numInputs && ! shared; ++i)
            {
                int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                if (inputCluster == selectedBarycenter)
                {
                    float memberX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
                    float memberY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
                    parameters.setInputParam(i, "inputPositionX", memberX + deltaX);
                    parameters.setInputParam(i, "inputPositionY", memberY + deltaY);
                }
            }

            repaint();
        }
        // Note: Pan/zoom handled by timer in timerCallback()
    }

    void mouseUp(const juce::MouseEvent& e) override
    {
        if (e.eventComponent != this)   // an overlay button's press, see mouseDown
            return;

        if (endPressForOtherInput(e))
            return;

        int sourceIndex = e.source.getIndex();
        const bool travelled = finishPointerPress(e);

        if (shapeEditMode && shapeEditor.ownsPointer(pointerKey(e.source)))
        {
            shapeEditor.pointerUp(pointerKey(e.source), e.position, e.mods);
            return;
        }

        // Handle touch input
        if (e.source.isTouch())
        {
            // Check for long-press gesture (navigation)
            // Note: Short double-tap (clear offsets) is handled immediately in mouseDoubleClick
            finishLongPress(e, travelled);

            auto it = activeTouches.find(sourceIndex);
            if (it != activeTouches.end())
            {
                bool wasViewGesture = (it->second.type == TouchInfo::Type::ViewGesture);
                bool wasSecondaryTouch = (it->second.type == TouchInfo::Type::SecondaryTouch);
                bool wasInputDrag = (it->second.type == TouchInfo::Type::Input);
                bool wasBarycenterDrag = (it->second.type == TouchInfo::Type::Barycenter);
                bool wasReverbDrag = (it->second.type == TouchInfo::Type::Reverb);
                int draggedInputIndex = it->second.targetIndex;

                // A marker that really moved, a second finger that really turned or
                // pinched, or a finger that held a marker for one: the long-press
                // cooldown starts now.
                if ((travelled && (wasInputDrag || wasBarycenterDrag || wasReverbDrag || wasSecondaryTouch))
                    || it->second.hostedSecondaryTouch)
                    noteMarkerEdited();

                // Notify path mode that drag ended (before erasing touch)
                if (wasInputDrag && draggedInputIndex >= 0 && onDragEndCallback)
                    onDragEndCallback(draggedInputIndex);

                if (wasReverbDrag)
                {
                    isDraggingReverb = false;
                    reverbTouchMirrorActive = false;
                    if (travelled)
                        orientDraggedReverb (draggedInputIndex);
                    reverbDragMirrored = false;
                }

                // Second finger lifted during reverb mirror — deactivate mirroring
                if (reverbTouchMirrorActive && !wasReverbDrag)
                    reverbTouchMirrorActive = false;

                activeTouches.erase(it);

                // Clean up secondary touch data if this was a secondary touch
                if (wasSecondaryTouch)
                    activeSecondaryTouches.erase(sourceIndex);

                // If a view gesture touch was released, re-initialize gesture
                // (in case we went from 3 fingers to 2, need to restart pan)
                if (wasViewGesture && countViewGestureTouches() >= 2)
                    initializeViewGesture();
            }
            repaint();
            return;
        }

        // Mouse input
        // A marker drag that left the tolerance, even one that came back, starts
        // the long-press cooldown. Read the drag flags before they are reset below.
        if (travelled && (isDraggingInput || isDraggingBarycenter || isDraggingReverb))
            noteMarkerEdited();

        // Handle rubber-band end
        if (isRubberBanding)
        {
            isRubberBanding = false;
            preRubberBandSelection.clear();
            // Selection was already updated during mouseDrag
            if (onMapSelectionChanged) onMapSelectionChanged();
            repaint();
            return;
        }

        // Notify path mode that drag ended (before clearing state)
        if (isDraggingInput && selectedInput >= 0 && onDragEndCallback)
            onDragEndCallback(selectedInput);

        isDraggingInput = false;
        isDraggingBarycenter = false;

        // An effect return has no orientation to re-aim on release: its feed
        // cone bearing is the operator's, not derived from where it sits.
        isDraggingEffect = false;

        if (isDraggingReverb)
        {
            isDraggingReverb = false;
            if (travelled)
                orientDraggedReverb (selectedReverbNode);
            reverbDragMirrored = false;
        }

        multiDragSnapshots.clear();
        isInViewGesture = false;
        gestureMode = GestureMode::None;
        stopTimer();

        // Notify Stream Deck that drag ended — page can now show dials
        if (onMapSelectionChanged)
            onMapSelectionChanged();

        // Check for long-press navigation gesture
        finishLongPress(e, travelled);
    }

    void mouseDoubleClick(const juce::MouseEvent& e) override
    {
        if (e.eventComponent != this)   // an overlay button's double-click, see mouseDown
            return;

        if (isIgnoredPress(e) || (! e.source.isTouch() && ! fingersDown.empty()))
            return;

        if (shapeEditMode)
        {
            if (! e.mods.isRightButtonDown() && ! e.mods.isMiddleButtonDown())
                shapeEditor.doubleClick(e.position);
            return;
        }

        // Double-tap/click on input marker: clear position offsets
        int hitInput = getInputAtPosition(e.position);
        if (hitInput >= 0)
        {
            parameters.setInputParam(hitInput, "inputOffsetX", 0.0f);
            parameters.setInputParam(hitInput, "inputOffsetY", 0.0f);
            parameters.setInputParam(hitInput, "inputOffsetZ", 0.0f);
            noteMarkerEdited();
            repaint();
            return;
        }

        // Double-tap/click on cluster barycenter: clear offsets for all cluster members
        int hitBarycenter = getBarycenterAtPosition(e.position);
        if (hitBarycenter > 0)
        {
            int numInputs = parameters.getNumInputChannels();
            for (int i = 0; i < numInputs; ++i)
            {
                int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                if (inputCluster == hitBarycenter)
                {
                    parameters.setInputParam(i, "inputOffsetX", 0.0f);
                    parameters.setInputParam(i, "inputOffsetY", 0.0f);
                    parameters.setInputParam(i, "inputOffsetZ", 0.0f);
                }
            }
            noteMarkerEdited();
            repaint();
        }
    }

    void mouseWheelMove(const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
    {
        // Over an overlay button the wheel arrives twice: forwarded up by the button
        // (eventComponent == this) and again as our listener copy. Keep the first.
        if (e.eventComponent != this)
            return;

        // No zooming the view out from under a finger: its marker would jump.
        if (! fingersDown.empty())
            return;

        // Stereo image axis on the wheel. With stereo inputs selected the wheel
        // turns the image instead of zooming: it is the only way to aim a pair
        // from the map on a machine with no touch screen and no Space Mouse,
        // and Shift+two-finger already means "stereo image layer" everywhere
        // else. Ctrl/Cmd forces the zoom through, because a selection that
        // outlives the edit must not cost the wheel entirely; Ctrl is otherwise
        // only read on reverb drags, so nothing collides.
        if (! e.mods.isCtrlDown() && ! e.mods.isCommandDown()
            && rotateSelectedStereoAxis(wheel, e.mods.isShiftDown()))
            return;

        // Zoom centered on mouse position
        auto mouseStagePos = screenToStage(e.position);

        float zoomFactor = 1.0f + wheel.deltaY * 0.1f;
        float newScale = viewScale * zoomFactor;
        viewScale = juce::jlimit(5.0f, 500.0f, newScale);

        // Adjust offset to keep mouse position stable
        auto newScreenPos = stageToScreen(mouseStagePos);
        viewOffset += e.position - newScreenPos;

        repaint();
    }

    /** Turns inputStereoAxisOffset on every selected stereo input. Returns false
        when there is nothing stereo selected, which is the caller's signal to
        zoom instead.

        5 degrees a notch matches WfsRotationDial's own wheel step; Shift drops
        it to 1, the same "Shift is the fine step" rule the arrow keys use above.
        The remainder is carried between events because the parameter is an
        integer and a trackpad delivers a small fraction of a notch at a time —
        rounding each one on its own would throw a slow scroll away entirely.
        Same reasoning as the Space Mouse's stereoAxisControllerAccum. */
    bool rotateSelectedStereoAxis(const juce::MouseWheelDetails& wheel, bool fineStep)
    {
        if (selectedInputs.empty())
            return false;

        auto& vts = parameters.getValueTreeState();

        std::vector<int> targets;
        for (int idx : selectedInputs)
            if (vts.isInputChannelStereo(idx))
                targets.push_back(idx);

        if (targets.empty())
            return false;

        float notches = wheel.deltaY;
        if (notches == 0.0f)
            return false;   // horizontal-only scroll: not ours, and not a zoom either
        if (wheel.isReversed)
            notches = -notches;

        wheelAxisAccum += notches * (fineStep ? 1.0f : 5.0f);

        const int step = static_cast<int>(wheelAxisAccum);   // truncates toward zero
        if (step == 0)
            return true;    // consumed: the motion is banked, not dropped into a zoom

        wheelAxisAccum -= static_cast<float>(step);

        vts.beginUndoTransaction("Stereo Axis Wheel");
        for (int idx : targets)
        {
            int current = static_cast<int>(parameters.getInputParam(idx, WFSParameterIDs::inputStereoAxisOffset.toString()));
            parameters.setInputParam(idx, WFSParameterIDs::inputStereoAxisOffset.toString(),
                                     WFSParameterDefaults::wrapAxisDegrees(current + step));
        }

        noteMarkerEdited();
        repaint();
        return true;
    }

    /** Toggles inputStereoAxisLock on every selected stereo input, off the L
        key. The target state is the inverse of the first one found, so a mixed
        selection converges instead of flipping each channel past the others. */
    bool toggleSelectedStereoAxisLock()
    {
        if (selectedInputs.empty())
            return false;

        auto& vts = parameters.getValueTreeState();

        std::vector<int> targets;
        for (int idx : selectedInputs)
            if (vts.isInputChannelStereo(idx))
                targets.push_back(idx);

        if (targets.empty())
            return false;

        const bool wasLocked = static_cast<int>(
            parameters.getInputParam(targets.front(), WFSParameterIDs::inputStereoAxisLock.toString())) != 0;
        const int target = wasLocked ? 0 : 1;

        vts.beginUndoTransaction("Stereo Axis Lock");
        for (int idx : targets)
            parameters.setInputParam(idx, WFSParameterIDs::inputStereoAxisLock.toString(), target);

        repaint();
        return true;
    }

    //==========================================================================
    // Timer Callback for Polling Button State
    //==========================================================================

    void timerCallback() override
    {
        // Poll current mouse button state
        bool leftDown = juce::ModifierKeys::currentModifiers.isLeftButtonDown();
        bool rightDown = juce::ModifierKeys::currentModifiers.isRightButtonDown();

        // Determine target gesture mode based on button state
        GestureMode targetMode = GestureMode::None;
        if (leftDown && rightDown)
            targetMode = GestureMode::Zoom;
        else if (rightDown)
            targetMode = GestureMode::Pan;
        else if (leftDown)
            targetMode = GestureMode::None;  // Left only in view gesture = do nothing (wait for right)

        // Mode transition
        if (targetMode != gestureMode)
        {
            // Reset reference point when entering a new mode
            if (targetMode == GestureMode::Zoom)
            {
                dragStartPos = lastMousePos;
                dragStartScale = viewScale;
            }
            else if (targetMode == GestureMode::Pan)
            {
                dragStartPos = lastMousePos;
                dragStartOffset = viewOffset;
            }
            gestureMode = targetMode;
        }

        // Apply gesture
        if (gestureMode == GestureMode::Zoom)
        {
            auto delta = lastMousePos - dragStartPos;
            float zoomFactor = 1.0f - delta.y * 0.005f;
            float newScale = dragStartScale * zoomFactor;
            viewScale = juce::jlimit(5.0f, 500.0f, newScale);
            repaint();
        }
        else if (gestureMode == GestureMode::Pan)
        {
            auto delta = lastMousePos - dragStartPos;
            viewOffset = dragStartOffset + delta;
            repaint();
        }

        // Stop timer if no buttons are held
        if (!leftDown && !rightDown)
        {
            isInViewGesture = false;
            gestureMode = GestureMode::None;
            stopTimer();
        }
    }

    //==========================================================================
    // Multitouch Types and State (must be declared before helper functions)
    //==========================================================================

    // Per-touch tracking info
    struct TouchInfo
    {
        enum class Type { None, Input, Barycenter, Reverb, ViewGesture, SecondaryTouch };
        Type type = Type::None;
        int targetIndex = -1;  // Input index or barycenter cluster number
        juce::Point<float> startPos;  // Screen position at touch start
        juce::Point<float> currentPos;  // Current screen position
        juce::Point<float> startStagePos;  // Stage position at touch start (for inputs)
        juce::Point<float> startOffset;  // Initial offset (for tracked inputs)
        bool hostedSecondaryTouch = false;  // a second finger edited through this touch's marker
    };

    // Secondary touch tracking (for two-finger gestures on inputs/clusters)
    struct SecondaryTouchInfo
    {
        enum class TargetType { None, InputZ, InputRotation, ClusterScaleRotation, StereoImage };
        TargetType targetType = TargetType::None;
        int targetIndex = -1;           // Input index or cluster number
        int primaryTouchSourceIndex = -1;  // Source index of the primary touch this is associated with
        juce::Point<float> initialMarkerScreenPos;  // Marker position when touch started
        juce::Point<float> initialTouchScreenPos;   // Touch position at start
        float initialDistance = 0.0f;    // Initial distance from marker to touch
        float initialAngle = 0.0f;       // Initial angle from marker to touch
        float startZ = 0.0f;             // Initial Z value (position or offset)
        float startRotation = 0.0f;      // Initial rotation value (inputRotation or cluster rotation)
        float startScaleX = 1.0f;        // For cluster scale (not used for inputs)
        float startScaleY = 1.0f;        // For cluster scale (not used for inputs)
        float startWidth = 0.0f;         // StereoImage: inputStereoWidth at the last mode switch (metres)
        int startAxis = 0;               // StereoImage: inputStereoAxisOffset at the last mode switch (degrees)
        TargetType plainType = TargetType::None;  // Stereo inputs: the type used while Shift is up (InputZ / InputRotation)
    };

    //==========================================================================
    // Multitouch Helpers
    //==========================================================================

    // Count touches that are dragging items (inputs or barycenters)
    int countItemDraggingTouches() const
    {
        int count = 0;
        for (const auto& [idx, touch] : activeTouches)
        {
            if (touch.type == TouchInfo::Type::Input ||
                touch.type == TouchInfo::Type::Barycenter ||
                touch.type == TouchInfo::Type::Reverb)
                ++count;
        }
        return count;
    }

    // Check if a specific input is being touch-dragged
    bool isInputBeingTouchDragged(int inputIndex) const
    {
        for (const auto& [idx, touch] : activeTouches)
        {
            if (touch.type == TouchInfo::Type::Input && touch.targetIndex == inputIndex)
                return true;
        }
        return false;
    }

    // Count touches in view gesture mode
    int countViewGestureTouches() const
    {
        int count = 0;
        for (const auto& [idx, touch] : activeTouches)
        {
            if (touch.type == TouchInfo::Type::ViewGesture)
                ++count;
        }
        return count;
    }

    // Get center point of all view gesture touches
    juce::Point<float> getViewGestureTouchCenter() const
    {
        juce::Point<float> sum { 0.0f, 0.0f };
        int count = 0;
        for (const auto& [idx, touch] : activeTouches)
        {
            if (touch.type == TouchInfo::Type::ViewGesture)
            {
                sum += touch.currentPos;
                ++count;
            }
        }
        return count > 0 ? sum / static_cast<float>(count) : juce::Point<float>();
    }

    // Get average Y position of view gesture touches (for 3-finger zoom)
    float getViewGestureAverageY() const
    {
        float sum = 0.0f;
        int count = 0;
        for (const auto& [idx, touch] : activeTouches)
        {
            if (touch.type == TouchInfo::Type::ViewGesture)
            {
                sum += touch.currentPos.y;
                ++count;
            }
        }
        return count > 0 ? sum / static_cast<float>(count) : 0.0f;
    }

    // Get distance between view gesture touches (for pinch-to-zoom)
    float getViewGestureTouchSpan() const
    {
        std::vector<juce::Point<float>> positions;
        for (const auto& [idx, touch] : activeTouches)
        {
            if (touch.type == TouchInfo::Type::ViewGesture)
                positions.push_back(touch.currentPos);
        }
        if (positions.size() < 2)
            return 0.0f;
        return positions[0].getDistanceFrom(positions[1]);
    }

    // Initialize view gesture when touch count reaches 2 or more
    void initializeViewGesture()
    {
        viewGestureStartCenter = getViewGestureTouchCenter();
        viewGestureStartOffset = viewOffset;
        viewGestureStartScale = viewScale;
        viewGestureStartSpan = getViewGestureTouchSpan();
    }

    // Apply multitouch pan + zoom gesture (2+ fingers)
    void applyMultitouchPanZoom()
    {
        auto currentCenter = getViewGestureTouchCenter();
        float currentSpan = getViewGestureTouchSpan();

        // Apply zoom if span changed (pinch gesture)
        if (viewGestureStartSpan > 10.0f && currentSpan > 10.0f)
        {
            float zoomFactor = currentSpan / viewGestureStartSpan;
            float newScale = viewGestureStartScale * zoomFactor;
            viewScale = juce::jlimit(5.0f, 500.0f, newScale);
        }

        // Apply pan (center movement)
        auto delta = currentCenter - viewGestureStartCenter;
        viewOffset = viewGestureStartOffset + delta;

        repaint();
    }

    // Handle touch input dragging
    void applyTouchInputDrag(TouchInfo& touch)
    {
        int inputIdx = touch.targetIndex;
        auto stagePos = screenToStage(touch.currentPos);

        // Apply position constraints (shared utility reads constraint flags from parameters)
        {
            float z = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionZ"));
            WFSConstraints::constrainPosition (parameters.getValueTreeState(), inputIdx,
                                                stagePos.x, stagePos.y, z);
        }

        // Determine drag behavior
        bool isTracked = isInputFullyTracked(inputIdx);
        int cluster = static_cast<int>(parameters.getInputParam(inputIdx, "inputCluster"));
        bool isReference = isClusterDragReference(inputIdx, cluster);

        if (isTracked)
        {
            // Tracked input: update offset incrementally
            float deltaX = stagePos.x - touch.startStagePos.x;
            float deltaY = stagePos.y - touch.startStagePos.y;

            float oldOffsetX = static_cast<float>(parameters.getInputParam(inputIdx, "inputOffsetX"));
            float oldOffsetY = static_cast<float>(parameters.getInputParam(inputIdx, "inputOffsetY"));

            float newOffsetX = touch.startOffset.x + deltaX;
            float newOffsetY = touch.startOffset.y + deltaY;

            parameters.setInputParam(inputIdx, "inputOffsetX", newOffsetX);
            parameters.setInputParam(inputIdx, "inputOffsetY", newOffsetY);

            if (isReference && cluster > 0)
            {
                float instantDeltaX = newOffsetX - oldOffsetX;
                float instantDeltaY = newOffsetY - oldOffsetY;

                int numInputs = parameters.getNumInputChannels();
                for (int i = 0; i < numInputs; ++i)
                {
                    if (i == inputIdx) continue;
                    int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                    if (inputCluster == cluster)
                    {
                        float memberX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
                        float memberY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
                        parameters.setInputParam(i, "inputPositionX", memberX + instantDeltaX);
                        parameters.setInputParam(i, "inputPositionY", memberY + instantDeltaY);
                    }
                }
            }
        }
        else if (isReference && cluster > 0)
        {
            moveClusterWithReference(cluster, inputIdx, stagePos);
        }
        else
        {
            // Note: Touch doesn't apply flip - it stores stagePos directly
            // This is different from mouse input which applies flip
            parameters.setInputParam(inputIdx, "inputPositionX", stagePos.x);
            parameters.setInputParam(inputIdx, "inputPositionY", stagePos.y);

            // Capture waypoint for path mode (read back stored values for consistency)
            if (waypointCaptureCallback)
            {
                float storedZ = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionZ"));
                waypointCaptureCallback(inputIdx, stagePos.x, stagePos.y, storedZ);
            }
        }
    }

    // Handle touch barycenter dragging
    void applyTouchBarycenterDrag(TouchInfo& touch)
    {
        int clusterNum = touch.targetIndex;
        auto newStagePos = screenToStage(touch.currentPos);
        auto currentBarycenter = getClusterBarycenter(clusterNum);

        float deltaX = newStagePos.x - currentBarycenter.x;
        float deltaY = newStagePos.y - currentBarycenter.y;

        int numInputs = parameters.getNumInputChannels();
        for (int i = 0; i < numInputs; ++i)
        {
            int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
            if (inputCluster == clusterNum)
            {
                float memberX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
                float memberY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
                parameters.setInputParam(i, "inputPositionX", memberX + deltaX);
                parameters.setInputParam(i, "inputPositionY", memberY + deltaY);
            }
        }
    }

    //==========================================================================
    // Secondary Touch Helpers
    //==========================================================================

    // Check if an input is already engaged in a secondary touch
    bool isInputEngagedInSecondaryTouch(int inputIndex) const
    {
        for (const auto& [idx, secTouch] : activeSecondaryTouches)
        {
            if (secTouch.targetType != SecondaryTouchInfo::TargetType::ClusterScaleRotation &&
                secTouch.targetIndex == inputIndex)
                return true;
        }
        return false;
    }

    // Check if a cluster is already engaged in a secondary touch
    bool isClusterEngagedInSecondaryTouch(int clusterNum) const
    {
        for (const auto& [idx, secTouch] : activeSecondaryTouches)
        {
            if (secTouch.targetType == SecondaryTouchInfo::TargetType::ClusterScaleRotation &&
                secTouch.targetIndex == clusterNum)
                return true;
        }
        return false;
    }

    // Find the closest eligible target for a secondary touch
    // Returns: pair<target index, is cluster (true) or input (false)>
    // Returns {-1, false} if no eligible target found
    std::pair<int, bool> findClosestSecondaryTouchTarget(juce::Point<float> screenPos) const
    {
        float minDistance = (std::numeric_limits<float>::max)();
        int closestTarget = -1;
        bool isCluster = false;

        // Check dragging inputs
        for (const auto& [sourceIdx, touch] : activeTouches)
        {
            if (touch.type == TouchInfo::Type::Input)
            {
                int inputIdx = touch.targetIndex;

                // Skip if already engaged in secondary touch
                if (isInputEngagedInSecondaryTouch(inputIdx))
                    continue;

                // Get current input screen position
                float posX = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionX"));
                float posY = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionY"));
                auto markerScreen = stageToScreen({ posX, posY });

                float dist = screenPos.getDistanceFrom(markerScreen);
                if (dist < minDistance)
                {
                    minDistance = dist;
                    closestTarget = inputIdx;
                    isCluster = false;
                }
            }
            else if (touch.type == TouchInfo::Type::Barycenter)
            {
                int clusterNum = touch.targetIndex;

                // Skip if already engaged in secondary touch
                if (isClusterEngagedInSecondaryTouch(clusterNum))
                    continue;

                // Get barycenter screen position
                auto baryStage = getClusterBarycenter(clusterNum);
                auto baryScreen = stageToScreen(baryStage);

                float dist = screenPos.getDistanceFrom(baryScreen);
                if (dist < minDistance)
                {
                    minDistance = dist;
                    closestTarget = clusterNum;
                    isCluster = true;
                }
            }
        }

        return { closestTarget, isCluster };
    }

    // Find the primary touch source index for a given input or barycenter
    int findPrimaryTouchForTarget(int targetIndex, bool isBarycenter) const
    {
        for (const auto& [sourceIdx, touch] : activeTouches)
        {
            if (isBarycenter && touch.type == TouchInfo::Type::Barycenter && touch.targetIndex == targetIndex)
                return sourceIdx;
            if (!isBarycenter && touch.type == TouchInfo::Type::Input && touch.targetIndex == targetIndex)
                return sourceIdx;
        }
        return -1;
    }

    // Initialize a secondary touch for an input
    SecondaryTouchInfo initSecondaryTouchForInput(int inputIdx, int primarySourceIdx, juce::Point<float> touchScreenPos)
    {
        SecondaryTouchInfo secTouch;
        secTouch.targetIndex = inputIdx;
        secTouch.primaryTouchSourceIndex = primarySourceIdx;
        secTouch.initialTouchScreenPos = touchScreenPos;

        // Get input position
        float posX = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionX"));
        float posY = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionY"));
        secTouch.initialMarkerScreenPos = stageToScreen({ posX, posY });

        // Calculate initial distance and angle
        auto delta = touchScreenPos - secTouch.initialMarkerScreenPos;
        secTouch.initialDistance = delta.getDistanceFromOrigin();
        secTouch.initialAngle = std::atan2(delta.y, delta.x);

        // Determine target type based on input state
        bool isTracked = isInputFullyTracked(inputIdx);
        int cluster = static_cast<int>(parameters.getInputParam(inputIdx, "inputCluster"));
        bool isReference = isClusterReferenceOrSharedMember(inputIdx, cluster);

        if (isTracked && cluster > 0)
        {
            // Tracked input in cluster - controls cluster scale/rotation
            secTouch.targetType = SecondaryTouchInfo::TargetType::ClusterScaleRotation;
            secTouch.targetIndex = cluster;  // Change to cluster number
            secTouch.initialMarkerScreenPos = getClusterPivotScreenPos(cluster);
            secTouch.startRotation = 0.0f;  // Rotation is applied incrementally
        }
        else if (isReference && cluster > 0)
        {
            // Reference input (not tracked) - controls cluster scale/rotation
            secTouch.targetType = SecondaryTouchInfo::TargetType::ClusterScaleRotation;
            secTouch.targetIndex = cluster;
            secTouch.initialMarkerScreenPos = getClusterPivotScreenPos(cluster);
            secTouch.startRotation = 0.0f;
        }
        else if (isTracked)
        {
            // Tracked input not in cluster - controls Offset Z and inputRotation
            secTouch.targetType = SecondaryTouchInfo::TargetType::InputZ;
            secTouch.startZ = static_cast<float>(parameters.getInputParam(inputIdx, "inputOffsetZ"));
            secTouch.startRotation = static_cast<float>(parameters.getInputParam(inputIdx, "inputRotation"));
        }
        else
        {
            // Normal input - controls Position Z and inputRotation
            secTouch.targetType = SecondaryTouchInfo::TargetType::InputRotation;
            secTouch.startZ = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionZ"));
            secTouch.startRotation = static_cast<float>(parameters.getInputParam(inputIdx, "inputRotation"));
        }

        // Shift is the stereo image layer: on a stereo input the second finger
        // rotates the image axis and pinches the width instead of rotation /
        // height. Remember the plain type so the gesture can flip between the
        // two layers as Shift goes down and up (see syncSecondaryTouchLayer).
        if ((secTouch.targetType == SecondaryTouchInfo::TargetType::InputZ
             || secTouch.targetType == SecondaryTouchInfo::TargetType::InputRotation)
            && parameters.getValueTreeState().isInputChannelStereo(inputIdx))
        {
            secTouch.plainType = secTouch.targetType;
            syncSecondaryTouchLayer(secTouch, secTouch.initialDistance, secTouch.initialAngle);
        }

        return secTouch;
    }

    // Stereo inputs: follow the live Shift state like the Space Mouse does.
    // Each switch re-baselines the gesture on the CURRENT finger geometry and
    // parameter values, so height -> width -> height within one touch never
    // jumps: every layer resumes from where it was left.
    void syncSecondaryTouchLayer(SecondaryTouchInfo& secTouch, float currentDistance, float currentAngle)
    {
        if (secTouch.plainType == SecondaryTouchInfo::TargetType::None)
            return;  // not a stereo input gesture

        // Realtime rather than e.mods: touch events don't reliably carry keyboard modifiers.
        const bool shiftHeld = juce::ModifierKeys::getCurrentModifiersRealtime().isShiftDown();
        const auto wanted = shiftHeld ? SecondaryTouchInfo::TargetType::StereoImage : secTouch.plainType;
        if (wanted == secTouch.targetType)
            return;

        const int inputIdx = secTouch.targetIndex;
        secTouch.targetType = wanted;
        secTouch.initialDistance = currentDistance;
        secTouch.initialAngle = currentAngle;

        if (wanted == SecondaryTouchInfo::TargetType::StereoImage)
        {
            secTouch.startWidth = static_cast<float>(parameters.getInputParam(inputIdx, WFSParameterIDs::inputStereoWidth.toString()));
            secTouch.startAxis = static_cast<int>(parameters.getInputParam(inputIdx, WFSParameterIDs::inputStereoAxisOffset.toString()));
        }
        else
        {
            const char* zParam = (wanted == SecondaryTouchInfo::TargetType::InputZ) ? "inputOffsetZ" : "inputPositionZ";
            secTouch.startZ = static_cast<float>(parameters.getInputParam(inputIdx, zParam));
            secTouch.startRotation = static_cast<float>(parameters.getInputParam(inputIdx, "inputRotation"));
        }
    }

    // Initialize a secondary touch for a barycenter (cluster)
    SecondaryTouchInfo initSecondaryTouchForBarycenter(int clusterNum, int primarySourceIdx, juce::Point<float> touchScreenPos)
    {
        SecondaryTouchInfo secTouch;
        secTouch.targetType = SecondaryTouchInfo::TargetType::ClusterScaleRotation;
        secTouch.targetIndex = clusterNum;
        secTouch.primaryTouchSourceIndex = primarySourceIdx;
        secTouch.initialTouchScreenPos = touchScreenPos;

        // Get pivot position (reference input if exists, otherwise barycenter)
        secTouch.initialMarkerScreenPos = getClusterPivotScreenPos(clusterNum);

        // Calculate initial distance and angle
        auto delta = touchScreenPos - secTouch.initialMarkerScreenPos;
        secTouch.initialDistance = delta.getDistanceFromOrigin();
        secTouch.initialAngle = std::atan2(delta.y, delta.x);
        secTouch.startRotation = 0.0f;  // Cluster rotation is applied incrementally

        return secTouch;
    }

    // Apply secondary touch effects (called during drag)
    void applySecondaryTouch(int sourceIndex, juce::Point<float> currentTouchPos)
    {
        auto it = activeSecondaryTouches.find(sourceIndex);
        if (it == activeSecondaryTouches.end())
            return;

        SecondaryTouchInfo& secTouch = it->second;

        // Get current marker position (may have moved since touch started)
        juce::Point<float> currentMarkerScreen;
        if (secTouch.targetType == SecondaryTouchInfo::TargetType::ClusterScaleRotation)
        {
            currentMarkerScreen = getClusterPivotScreenPos(secTouch.targetIndex);
        }
        else
        {
            float posX = static_cast<float>(parameters.getInputParam(secTouch.targetIndex, "inputPositionX"));
            float posY = static_cast<float>(parameters.getInputParam(secTouch.targetIndex, "inputPositionY"));
            currentMarkerScreen = stageToScreen({ posX, posY });
        }

        // Calculate current distance and angle
        auto delta = currentTouchPos - currentMarkerScreen;
        float currentDistance = delta.getDistanceFromOrigin();
        float currentAngle = std::atan2(delta.y, delta.x);

        // Stereo inputs: switch layer if Shift changed since the last frame
        syncSecondaryTouchLayer(secTouch, currentDistance, currentAngle);

        // Calculate ratio and rotation delta
        float distanceRatio = (secTouch.initialDistance > 10.0f) ? currentDistance / secTouch.initialDistance : 1.0f;
        float angleDelta = currentAngle - secTouch.initialAngle;

        // Normalize angle delta to -PI to PI
        while (angleDelta > juce::MathConstants<float>::pi) angleDelta -= juce::MathConstants<float>::twoPi;
        while (angleDelta < -juce::MathConstants<float>::pi) angleDelta += juce::MathConstants<float>::twoPi;

        switch (secTouch.targetType)
        {
            case SecondaryTouchInfo::TargetType::InputZ:
            {
                // Tracked input: modify offset Z by ratio, modify inputRotation by angle
                int inputIdx = secTouch.targetIndex;

                // For Z: if starting value is near 0, use additive offset instead of ratio
                // Scale factor converts screen distance change to meters (approximate)
                float newOffsetZ;
                if (std::abs(secTouch.startZ) < 0.1f)
                {
                    // Additive mode: distance change in pixels / 50 = meters offset
                    float distanceChange = currentDistance - secTouch.initialDistance;
                    newOffsetZ = secTouch.startZ + distanceChange / 50.0f;
                }
                else
                {
                    newOffsetZ = secTouch.startZ * distanceRatio;
                }

                // Check Z constraint - if enabled, limit to stage height
                int constraintZ = static_cast<int>(parameters.getInputParam(inputIdx, "inputConstraintZ"));
                if (constraintZ != 0)
                {
                    // Constrained: limit offset Z so total Z stays within stage height
                    float posZ = static_cast<float>(parameters.getInputParam(inputIdx, "inputPositionZ"));
                    float stageH = getStageHeight();
                    // Total Z = posZ + offsetZ must be in [0, stageH]
                    float minOffset = -posZ;
                    float maxOffset = stageH - posZ;
                    newOffsetZ = juce::jlimit(minOffset, maxOffset, newOffsetZ);
                }
                else
                {
                    // Unconstrained: use wide range
                    newOffsetZ = juce::jlimit(-20.0f, 20.0f, newOffsetZ);
                }
                parameters.setInputParam(inputIdx, "inputOffsetZ", newOffsetZ);

                float angleDeg = -juce::radiansToDegrees(angleDelta);
                float newRotation = secTouch.startRotation + angleDeg;
                // Wrap to -179 to 180
                while (newRotation > 180.0f) newRotation -= 360.0f;
                while (newRotation < -179.0f) newRotation += 360.0f;
                parameters.setInputParam(inputIdx, "inputRotation", static_cast<int>(newRotation));
                break;
            }

            case SecondaryTouchInfo::TargetType::InputRotation:
            {
                // Normal input: modify position Z by ratio, modify inputRotation by angle
                int inputIdx = secTouch.targetIndex;

                // For Z: if starting value is near 0, use additive offset instead of ratio
                float newPosZ;
                if (std::abs(secTouch.startZ) < 0.1f)
                {
                    // Additive mode: distance change in pixels / 50 = meters offset
                    float distanceChange = currentDistance - secTouch.initialDistance;
                    newPosZ = secTouch.startZ + distanceChange / 50.0f;
                }
                else
                {
                    newPosZ = secTouch.startZ * distanceRatio;
                }

                // Check Z constraint - if enabled, limit to stage height
                int constraintZ = static_cast<int>(parameters.getInputParam(inputIdx, "inputConstraintZ"));
                if (constraintZ != 0)
                {
                    // Constrained: limit position Z to stage height
                    float stageH = getStageHeight();
                    newPosZ = juce::jlimit(0.0f, stageH, newPosZ);
                }
                else
                {
                    // Unconstrained: use wide range
                    newPosZ = juce::jlimit(-20.0f, 20.0f, newPosZ);
                }
                parameters.setInputParam(inputIdx, "inputPositionZ", newPosZ);

                float angleDeg = -juce::radiansToDegrees(angleDelta);
                float newRotation = secTouch.startRotation + angleDeg;
                while (newRotation > 180.0f) newRotation -= 360.0f;
                while (newRotation < -179.0f) newRotation += 360.0f;
                parameters.setInputParam(inputIdx, "inputRotation", static_cast<int>(newRotation));
                break;
            }

            case SecondaryTouchInfo::TargetType::StereoImage:
            {
                // Stereo input + Shift: pinch scales the image width, rotation turns the image axis
                int inputIdx = secTouch.targetIndex;

                // Width: same law as Z - additive from (near) zero, ratio otherwise
                float newWidth;
                if (secTouch.startWidth < 0.1f)
                {
                    float distanceChange = currentDistance - secTouch.initialDistance;
                    newWidth = secTouch.startWidth + distanceChange / 50.0f;
                }
                else
                {
                    newWidth = secTouch.startWidth * distanceRatio;
                }
                newWidth = juce::jlimit(WFSParameterDefaults::inputStereoWidthMin,
                                        WFSParameterDefaults::inputStereoWidthMax, newWidth);
                parameters.setInputParam(inputIdx, WFSParameterIDs::inputStereoWidth.toString(), newWidth);

                // Axis: same sign as inputRotation (both CCW-positive; screen Y is down)
                float angleDeg = -juce::radiansToDegrees(angleDelta);
                int newAxis = WFSParameterDefaults::wrapAxisDegrees(secTouch.startAxis + juce::roundToInt(angleDeg));
                parameters.setInputParam(inputIdx, WFSParameterIDs::inputStereoAxisOffset.toString(), newAxis);
                break;
            }

            case SecondaryTouchInfo::TargetType::ClusterScaleRotation:
            {
                // Cluster: apply scale and rotation
                int clusterNum = secTouch.targetIndex;

                // Apply incremental scale based on distance ratio change
                // Use XY plane (matching ClustersTab default behavior)
                float scaleFactorX = distanceRatio;
                float scaleFactorY = distanceRatio;
                applyClusterScale(clusterNum, scaleFactorX, scaleFactorY);

                // Apply incremental rotation (negated: screen Y is down, stage Y is up)
                float angleDeg = -juce::radiansToDegrees(angleDelta);
                applyClusterRotation(clusterNum, angleDeg);

                // Update start values for next incremental update
                secTouch.initialDistance = currentDistance;
                secTouch.initialAngle = currentAngle;
                break;
            }

            default:
                break;
        }
    }

    // Get the screen position of the cluster's pivot point (reference input or barycenter)
    juce::Point<float> getClusterPivotScreenPos(int clusterNum) const
    {
        int refInput = getClusterReferenceInput(clusterNum);
        if (refInput >= 0)
        {
            float px = static_cast<float>(parameters.getInputParam(refInput, "inputPositionX"));
            float py = static_cast<float>(parameters.getInputParam(refInput, "inputPositionY"));
            return stageToScreen({ px, py });
        }
        return stageToScreen(getClusterBarycenter(clusterNum));
    }

    // Apply scale to cluster members around reference point (XY plane).
    // In Shared Position mode (referenceMode == 2) all members share the
    // same base position, so scale instead operates on the per-input
    // inputOffsetX/Y around the origin (which IS the shared position-relative
    // origin for offsets).
    void applyClusterScale(int clusterNum, float scaleX, float scaleY)
    {
        // Limit scale factor to reasonable range to prevent extreme values
        scaleX = juce::jlimit(0.1f, 10.0f, scaleX);
        scaleY = juce::jlimit(0.1f, 10.0f, scaleY);

        int refMode = static_cast<int>(parameters.getValueTreeState().getClusterParameter(
            clusterNum, WFSParameterIDs::clusterReferenceMode));

        int numInputs = parameters.getNumInputChannels();

        if (refMode == 2)
        {
            for (int i = 0; i < numInputs; ++i)
            {
                int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                if (inputCluster != clusterNum)
                    continue;

                float oxOld = static_cast<float>(parameters.getInputParam(i, "inputOffsetX"));
                float oyOld = static_cast<float>(parameters.getInputParam(i, "inputOffsetY"));

                parameters.setInputParam(i, "inputOffsetX", oxOld * scaleX);
                parameters.setInputParam(i, "inputOffsetY", oyOld * scaleY);
            }
            return;
        }

        // Find reference point (mode 0 / 1)
        int refInput = getClusterReferenceInput(clusterNum);
        juce::Point<float> refPos;

        if (refInput >= 0)
        {
            refPos.x = static_cast<float>(parameters.getInputParam(refInput, "inputPositionX"));
            refPos.y = static_cast<float>(parameters.getInputParam(refInput, "inputPositionY"));
        }
        else
        {
            refPos = getClusterBarycenter(clusterNum);
        }

        // Scale all members relative to reference
        for (int i = 0; i < numInputs; ++i)
        {
            int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
            if (inputCluster != clusterNum)
                continue;
            if (i == refInput)
                continue;  // Don't scale the reference input

            float posX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
            float posY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));

            float relX = posX - refPos.x;
            float relY = posY - refPos.y;

            float newPosX = refPos.x + relX * scaleX;
            float newPosY = refPos.y + relY * scaleY;

            // Clamp to stage bounds (shared utility)
            auto scaleBounds = WFSConstraints::getStageBounds (parameters.getValueTreeState());
            newPosX = juce::jlimit(scaleBounds.minX, scaleBounds.maxX, newPosX);
            newPosY = juce::jlimit(scaleBounds.minY, scaleBounds.maxY, newPosY);

            parameters.setInputParam(i, "inputPositionX", newPosX);
            parameters.setInputParam(i, "inputPositionY", newPosY);
        }
    }

    // Apply rotation to cluster members around reference point (XY plane).
    // In Shared Position mode (referenceMode == 2) the rotation operates on
    // the per-input inputOffsetX/Y vector around the origin instead of on
    // position, because all members share the same base position.
    void applyClusterRotation(int clusterNum, float angleDeg)
    {
        if (std::abs(angleDeg) < 0.01f)
            return;

        int refMode = static_cast<int>(parameters.getValueTreeState().getClusterParameter(
            clusterNum, WFSParameterIDs::clusterReferenceMode));

        float angleRad = juce::degreesToRadians(angleDeg);
        float cosA = std::cos(angleRad);
        float sinA = std::sin(angleRad);

        int numInputs = parameters.getNumInputChannels();

        if (refMode == 2)
        {
            for (int i = 0; i < numInputs; ++i)
            {
                int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                if (inputCluster != clusterNum)
                    continue;

                float oxOld = static_cast<float>(parameters.getInputParam(i, "inputOffsetX"));
                float oyOld = static_cast<float>(parameters.getInputParam(i, "inputOffsetY"));

                float newOx = oxOld * cosA - oyOld * sinA;
                float newOy = oxOld * sinA + oyOld * cosA;

                parameters.setInputParam(i, "inputOffsetX", newOx);
                parameters.setInputParam(i, "inputOffsetY", newOy);
            }
            return;
        }

        // Find reference point (mode 0 / 1)
        int refInput = getClusterReferenceInput(clusterNum);
        juce::Point<float> refPos;

        if (refInput >= 0)
        {
            refPos.x = static_cast<float>(parameters.getInputParam(refInput, "inputPositionX"));
            refPos.y = static_cast<float>(parameters.getInputParam(refInput, "inputPositionY"));
        }
        else
        {
            refPos = getClusterBarycenter(clusterNum);
        }

        // Rotate all members around reference
        for (int i = 0; i < numInputs; ++i)
        {
            int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
            if (inputCluster != clusterNum)
                continue;
            if (i == refInput)
                continue;  // Don't rotate the reference input

            float posX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
            float posY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));

            float relX = posX - refPos.x;
            float relY = posY - refPos.y;

            // Rotate
            float newRelX = relX * cosA - relY * sinA;
            float newRelY = relX * sinA + relY * cosA;

            float newPosX = refPos.x + newRelX;
            float newPosY = refPos.y + newRelY;

            // Clamp to stage bounds (shared utility)
            auto rotBounds = WFSConstraints::getStageBounds (parameters.getValueTreeState());
            newPosX = juce::jlimit(rotBounds.minX, rotBounds.maxX, newPosX);
            newPosY = juce::jlimit(rotBounds.minY, rotBounds.maxY, newPosY);

            parameters.setInputParam(i, "inputPositionX", newPosX);
            parameters.setInputParam(i, "inputPositionY", newPosY);
        }
    }

    // Get current marker screen position for secondary touch visual feedback
    juce::Point<float> getSecondaryTouchMarkerScreenPos(const SecondaryTouchInfo& secTouch) const
    {
        if (secTouch.targetType == SecondaryTouchInfo::TargetType::ClusterScaleRotation)
        {
            return getClusterPivotScreenPos(secTouch.targetIndex);
        }
        else
        {
            float posX = static_cast<float>(parameters.getInputParam(secTouch.targetIndex, "inputPositionX"));
            float posY = static_cast<float>(parameters.getInputParam(secTouch.targetIndex, "inputPositionY"));
            return stageToScreen({ posX, posY });
        }
    }

    //==========================================================================
    // LFO Offset Callback
    //==========================================================================

    /** Set callback to get LFO offsets for input visualization.
        The callback takes inputIndex and returns x, y, z offset values.
        If not set, LFO offsets are treated as zero. */
    /** The AutomOtion offset of one effect return. Same shape as the LFO
        callback: the offset lives in the calculation engine, never the tree,
        so the Map has to ask for it rather than read it. */
    void setEffectOtomoOffsetCallback(std::function<void(int, float&, float&, float&)> callback)
    {
        effectOtomoOffsetCallback = std::move(callback);
    }

    void setLFOOffsetCallback(std::function<void(int, float&, float&, float&)> callback)
    {
        lfoOffsetCallback = std::move(callback);
    }

    //==========================================================================
    // Sampler State Callback
    //==========================================================================

    /** Set callback reporting whether a sampler is playing for the given input
        and, if so, its current pad XY offset in stage meters. Returns true
        when the sampler engine is playing, false otherwise. */
    void setSamplerStateCallback(std::function<bool(int, float&, float&)> callback)
    {
        samplerStateCallback = std::move(callback);
    }

    //==========================================================================
    // Stereo Image Callback
    //==========================================================================

    /** Set callback reporting the resolved left and right legs of a stereo
        pair's image, as absolute stage meters. Returns true for a stereo
        channel whose image has been resolved, false otherwise.

        The legs are read back rather than derived here: the width-to-metres
        mapping and its inputs live in exactly one place, because a Map drawing
        an image the renderer is not producing is worse than no drawing at all. */
    void setStereoImageCallback (std::function<bool (int inputSlot,
                                                     juce::Point<float>& outLeft,
                                                     juce::Point<float>& outRight)> cb)
    {
        stereoImageCallback = std::move (cb);
    }

    //==========================================================================
    // Speed-Limited Position Callback
    //==========================================================================

    /** Set callback to get speed-limited positions for input visualization.
        The callback takes inputIndex and returns x, y, z position values.
        If not set, raw ValueTree positions are used. */
    void setSpeedLimitedPositionCallback(std::function<void(int, float&, float&, float&)> callback)
    {
        speedLimitedPositionCallback = std::move(callback);
    }

    /** Set callback for navigating to an item in another tab via long-press gesture.
        Parameters: (tabType, index) where tabType is: 0=Input, 1=Cluster, 2=Output, 3=Reverb */
    void setNavigateToItemCallback(std::function<void(int, int)> callback)
    {
        navigateToItemCallback = std::move(callback);
    }

    /** Set callback for when a drag operation starts on an input (for path mode waypoint recording) */
    void setDragStartCallback(std::function<void(int)> callback)
    {
        onDragStartCallback = std::move(callback);
    }

    /** Set callback for when a drag operation ends on an input (for path mode waypoint recording) */
    void setDragEndCallback(std::function<void(int)> callback)
    {
        onDragEndCallback = std::move(callback);
    }

    /** Query callback: check if AutomOtion is actively moving an input */
    std::function<bool(int inputIndex)> isAutoMotionActive;

    /** Set callback for capturing waypoints during drag (for path mode).
        Parameters: (inputIndex, x, y, z) - flip-adjusted coordinates */
    void setWaypointCaptureCallback(std::function<void(int, float, float, float)> callback)
    {
        waypointCaptureCallback = std::move(callback);
    }

    //==========================================================================
    // Level Overlay Callbacks
    //==========================================================================

    /** Set callback that will be called when level overlay is toggled */
    void setLevelOverlayChangedCallback(std::function<void(bool)> callback)
    {
        onLevelOverlayChanged = std::move(callback);
    }

    /** Set callback to get input peak level in dB for visualization */
    void setInputLevelCallback(std::function<float(int)> callback)
    {
        getInputLevelDb = std::move(callback);
    }

    /** Live head-tracker attitude (yaw/pitch/roll in radians), for the binaural
        listener glyph's facing. Returns false when nothing is tracking.

        Needed because tracker attitude deliberately bypasses the parameter
        system — it is read per block on the RT fast path and never reaches the
        ValueTree — so the glyph cannot find it any other way. Same provider
        MainComponent gives SystemConfigTab for its attitude readout. */
    void setBinauralTrackedAttitudeProvider(std::function<bool(float&, float&, float&)> provider)
    {
        getBinauralTrackedAttitude = std::move(provider);
    }

    /** Set callback to get output peak level in dB for visualization */
    void setOutputLevelCallback(std::function<float(int)> callback)
    {
        getOutputLevelDb = std::move(callback);
    }

    //==========================================================================
    // View accessors for Stream Deck+ pan/zoom
    //==========================================================================

    float getViewCenterX() const { return -viewOffset.x / viewScale; }
    float getViewCenterY() const { return viewOffset.y / viewScale; }
    void setViewCenterX (float x) { viewOffset.x = -x * viewScale; repaint(); }
    void setViewCenterY (float y) { viewOffset.y = y * viewScale; repaint(); }
    float getViewScale() const { return viewScale; }
    void setViewScale (float s) { viewScale = juce::jlimit (5.0f, 500.0f, s); repaint(); }

    std::vector<HelpCardButton*> getVisibleHelpButtons() override
    {
        return { &mapHelpButton };
    }

private:
    WfsParameters& parameters;
    juce::ValueTree inputsTree;
    juce::ValueTree outputsTree;
    juce::ValueTree reverbsTree;
    juce::ValueTree configTree;

    // LFO offset callback for visualization
    std::function<void(int, float&, float&, float&)> lfoOffsetCallback;
    std::function<void(int, float&, float&, float&)> effectOtomoOffsetCallback;

    // Sampler-playing state + pad XY offset (meters) for compound marker
    std::function<bool(int, float&, float&)> samplerStateCallback;

    // Resolved stereo-image legs (absolute stage meters) for the spread bar
    std::function<bool(int, juce::Point<float>&, juce::Point<float>&)> stereoImageCallback;

    // Speed-limited position callback for visualization
    std::function<void(int, float&, float&, float&)> speedLimitedPositionCallback;

    // Navigation callback for long-press gesture
    // Parameters: (tabType, index) where tabType is: 0=Input, 1=Cluster, 2=Output, 3=Reverb
    std::function<void(int, int)> navigateToItemCallback;

    // Path mode waypoint capture callbacks
    std::function<void(int)> onDragStartCallback;
    std::function<void(int)> onDragEndCallback;
    std::function<void(int, float, float, float)> waypointCaptureCallback;

    // Long-press gesture tracking (for navigating to item's tab)
    struct LongPressState
    {
        bool active = false;
        enum class TargetType { None, Input, Cluster, Output, Reverb, Effect };
        TargetType targetType = TargetType::None;
        int targetIndex = -1;
        int sourceKey = -1;      // pointerKey() of the press that armed it: only its release navigates
        int clickCounter = 0;    // Desktop::getMouseButtonClickCounter() when armed
        double startMs = 0.0;    // Time::getMillisecondCounterHiRes() when armed
    };
    LongPressState longPressState;

    // A long press navigates when released 700-1200 ms after it began, and only if
    // no marker was moved or edited in the 3 s before it began: grabbing a marker
    // again to fine-tune it is not a request to leave the map.
    static constexpr double longPressMinMs = 700.0;
    static constexpr double longPressMaxMs = 1200.0;
    static constexpr double longPressCooldownMs = 3000.0;
    double lastMarkerEditMs = -longPressCooldownMs;  // HiRes ms of the last marker edit (see noteMarkerEdited)

    // Per-pointer press record, keyed by pointerKey(). `travelled` latches the first
    // time the pointer is further than pressTolerance() from where it went down, and
    // stays set for the rest of the press: a drag away and back is still a drag.
    struct PointerPress
    {
        juce::Point<float> startPos;
        bool travelled = false;
    };
    std::map<int, PointerPress> pointerPresses;

    // Mouse and touch take turns on the Map. While a finger is down, a mouse
    // press, drag, double-click or wheel does nothing - the mouse could take
    // the marker from under the finger, or pan and zoom the view under it and
    // make its marker jump. While the mouse button is down, a finger that
    // lands is ignored until it lifts. A press ignored at its start stays
    // ignored to its end, even if the other input lets go first.
    std::set<int> fingersDown;        // touch source indices pressed on the Map
    std::set<int> ignoredFingers;
    bool mousePressActive = false;
    bool mousePressIgnored = false;

    bool pressedNotified = false;

    void notifyPressState()
    {
        const bool pressed = ! fingersDown.empty() || mousePressActive;
        if (pressed != pressedNotified)
        {
            pressedNotified = pressed;
            if (onPressStateChanged)
                onPressStateChanged(pressed);
        }
    }

    bool pressBlockedByOtherInput(const juce::MouseEvent& e)
    {
        const int index = e.source.getIndex();
        if (e.source.isTouch())
        {
            if (mousePressActive)
            {
                ignoredFingers.insert(index);
                return true;
            }
            fingersDown.insert(index);
            notifyPressState();
            return false;
        }

        if (! fingersDown.empty())
        {
            mousePressIgnored = true;
            return true;
        }
        mousePressActive = true;
        notifyPressState();
        return false;
    }

    bool isIgnoredPress(const juce::MouseEvent& e) const
    {
        return e.source.isTouch() ? ignoredFingers.count(e.source.getIndex()) > 0
                                  : mousePressIgnored;
    }

    // Called at mouseUp: ends the bookkeeping, and says whether the press was
    // one that was ignored (so the release must be too).
    bool endPressForOtherInput(const juce::MouseEvent& e)
    {
        const int index = e.source.getIndex();
        if (e.source.isTouch())
        {
            if (ignoredFingers.erase(index) > 0)
                return true;
            fingersDown.erase(index);
            notifyPressState();
            return false;
        }

        mousePressActive = false;
        notifyPressState();
        if (mousePressIgnored)
        {
            mousePressIgnored = false;
            return true;
        }
        return false;
    }

    // The mouse, a pen and the first finger all have source index 0.
    static int pointerKey(const juce::MouseInputSource& source) noexcept
    {
        return static_cast<int>(source.getType()) * 1000 + source.getIndex();
    }

    // Mouse: the old 5 px release test, now held for the whole press. Touch: a
    // resting fingertip rolls a few pixels on its own, so it gets a little more.
    static float pressTolerance(const juce::MouseEvent& e)
    {
        return e.source.isTouch() ? juce::jmax(10.0f, 10.0f * WfsLookAndFeel::uiScale) : 5.0f;
    }

    // Every map edit of a marker lands here - a drag, a second finger, a double-click
    // offset reset, a wheel or arrow-key edit of the selection - so it starts the
    // cooldown, and one made while a press is held cancels that press too.
    void noteMarkerEdited()
    {
        lastMarkerEditMs = juce::Time::getMillisecondCounterHiRes();
        longPressState.active = false;
    }

    void armLongPress(LongPressState::TargetType type, int index, const juce::MouseEvent& e)
    {
        const double now = juce::Time::getMillisecondCounterHiRes();
        auto& desktop = juce::Desktop::getInstance();

        // Another pointer already down, or a marker edited moments ago: this press
        // is part of an edit, not a request to navigate. Drop a pending one too.
        if (desktop.getNumDraggingMouseSources() > 1 || now - lastMarkerEditMs < longPressCooldownMs)
        {
            longPressState.active = false;
            return;
        }

        longPressState.active = true;
        longPressState.targetType = type;
        longPressState.targetIndex = index;
        longPressState.sourceKey = pointerKey(e.source);
        longPressState.clickCounter = desktop.getMouseButtonClickCounter();
        longPressState.startMs = now;
    }

    // Ends this pointer's press record. True if it ever left the tolerance, the
    // release point included (no drag event carries the last move). A press with
    // no record counts as travelled.
    bool finishPointerPress(const juce::MouseEvent& e)
    {
        auto it = pointerPresses.find(pointerKey(e.source));
        if (it == pointerPresses.end())
            return true;

        const bool travelled = it->second.travelled
                            || e.position.getDistanceFrom(it->second.startPos) > pressTolerance(e);
        pointerPresses.erase(it);
        return travelled;
    }

    // Navigates to the item's tab on the arming pointer's own release, if it never
    // strayed, no other pointer went down meanwhile (a mouse, a finger, or a tap on
    // one of the map's buttons) and it was held 700-1200 ms.
    void finishLongPress(const juce::MouseEvent& e, bool travelled)
    {
        if (! longPressState.active || pointerKey(e.source) != longPressState.sourceKey)
            return;

        longPressState.active = false;

        const double heldMs = juce::Time::getMillisecondCounterHiRes() - longPressState.startMs;
        if (travelled || heldMs < longPressMinMs || heldMs > longPressMaxMs
            || juce::Desktop::getInstance().getMouseButtonClickCounter() != longPressState.clickCounter
            || ! navigateToItemCallback)
            return;

        int tabType = -1;
        switch (longPressState.targetType)
        {
            case LongPressState::TargetType::Input:   tabType = 0; break;
            case LongPressState::TargetType::Cluster: tabType = 1; break;
            case LongPressState::TargetType::Output:  tabType = 2; break;
            case LongPressState::TargetType::Reverb:  tabType = 3; break;
            case LongPressState::TargetType::Effect:  tabType = 4; break;
            default: break;
        }
        if (tabType >= 0)
            navigateToItemCallback(tabType, longPressState.targetIndex);
    }

    // View state
    float viewScale = 30.0f;  // pixels per meter
    juce::Point<float> viewOffset { 0.0f, 0.0f };

    // Interaction state
    // Sub-degree remainder of a wheel turn on the stereo image axis: the
    // parameter is an integer and a trackpad notch is a fraction of one.
    float wheelAxisAccum = 0.0f;

    int selectedInput = -1;  // Derived cache: == single element of selectedInputs when size==1, else -1
    std::set<int> selectedInputs;  // Multi-selection set (0-based input indices)
    bool isDraggingInput = false;

    // Coalescing clock for ValueTree-driven repaints. It runs ONLY while a
    // repaint is pending — armed by the first change, fires once 50 ms later,
    // then stops itself. An idle Map therefore has no timer running at all, and
    // a stream of changes is capped at 20 Hz however fast the writes arrive.
    // (MapTab's own timer cannot do this: it is started by a pan/zoom gesture
    // and stopped the moment no mouse button is held.)
    struct PendingRepaintTimer : private juce::Timer
    {
        std::function<void()> onFlush;
        void arm() { if (! isTimerRunning()) startTimer(50); }
    private:
        void timerCallback() override { stopTimer(); if (onFlush) onFlush(); }
    };
    PendingRepaintTimer repaintCoalescer;

    // Rubber-band selection state
    bool isRubberBanding = false;
    juce::Point<float> rubberBandStart, rubberBandEnd;
    std::set<int> preRubberBandSelection;  // Selection before rubber-band (for Shift+rubber-band)

    // Multi-drag snapshots (per-input positions at drag start)
    struct InputDragSnapshot { juce::Point<float> stagePos, offset; };
    std::map<int, InputDragSnapshot> multiDragSnapshots;
    juce::Point<float> dragStartPos;
    juce::Point<float> dragStartOffset;
    float dragStartScale = 30.0f;  // For left+right zoom gesture
    juce::Point<float> inputDragStartStagePos;
    juce::Point<float> inputDragStartOffset;  // Initial offset at drag start (for tracked inputs)

    // View gesture state (pan/zoom when clicking on empty space - mouse only)
    enum class GestureMode { None, Pan, Zoom };
    GestureMode gestureMode = GestureMode::None;
    bool isInViewGesture = false;  // True when we started a gesture on empty space
    juce::Point<float> lastMousePos;  // For timer-based updates

    //==========================================================================
    // Multitouch State
    //==========================================================================

    std::map<int, TouchInfo> activeTouches;  // Keyed by source index
    std::map<int, SecondaryTouchInfo> activeSecondaryTouches;  // Keyed by touch source index

    // Multitouch view gesture state
    juce::Point<float> viewGestureStartCenter;
    juce::Point<float> viewGestureStartOffset;
    float viewGestureStartScale = 30.0f;
    float viewGestureStartSpan = 0.0f;  // For pinch-to-zoom

    // Barycenter dragging state
    int selectedBarycenter = -1;  // Cluster number (1-10), -1 if none
    bool isDraggingBarycenter = false;
    juce::Point<float> barycenterDragStartStagePos;

    // Detached state
    bool isDetached = false;

    // Reverb edit mode
    bool reverbEditMode = false;
    int selectedReverbNode = -1;  // 0-based reverb index, -1 = none
    bool effectEditMode = false;
    int selectedEffectNode = -1;  // 0-based effect index, -1 = none
    bool isDraggingEffect = false;
    bool isDraggingReverb = false;
    bool reverbDragMirrored = false;       // the pair node moved with it
    bool reverbTouchMirrorActive = false;  // Two-finger touch activates pair mirroring
    juce::Point<float> reverbDragStartStagePos;

    // UI Components
    juce::TextButton homeButton;
    juce::TextButton fitInputsButton;
    juce::TextButton levelOverlayButton;
    juce::TextButton secondaryTouchButton;
    juce::TextButton detachButton;
    juce::TextButton editShapesButton;

    // Drawn shapes: the editor (model + interaction) and its draw-tools panel
    bool shapeEditMode = false;
    MapShapesEditor shapeEditor { parameters.getValueTreeState(),
                                  [this]() { return parameters.getConfigTree(); } };
    MapShapeEditPanel shapePanel { shapeEditor };

    // Level overlay state
    bool levelOverlayEnabled = false;

    // "2nd Finger: OFF" - every second-finger edit suspended. Session-only, never saved.
    bool secondaryTouchSuspended = false;

    // Map selection change callback (for Stream Deck rebuild)
    std::function<void()> onMapSelectionChanged;

    // Level overlay callbacks
    std::function<void(bool)> onLevelOverlayChanged;
    std::function<float(int)> getInputLevelDb;   // Returns peak dB for input index
    std::function<bool(float&, float&, float&)> getBinauralTrackedAttitude;  // live tracker yaw/pitch/roll (rad)
    std::function<float(int)> getOutputLevelDb;  // Returns peak dB for output index

    // Status bar and help text
    StatusBar* statusBar = nullptr;
    std::map<juce::Component*, juce::String> helpTextMap;

    void setupHelpText()
    {
        helpTextMap[&mapHelpButton] = LOC("help.map.title");
        helpTextMap[&homeButton] = LOC("map.tooltips.fitStage");
        helpTextMap[&fitInputsButton] = LOC("map.tooltips.fitInputs");
        helpTextMap[&levelOverlayButton] = LOC("map.tooltips.levels");
        helpTextMap[&secondaryTouchButton] = LOC("map.tooltips.secondaryTouch");
        helpTextMap[&detachButton] = LOC("map.tooltips.detach");
        helpTextMap[&editShapesButton] = LOC("map.tooltips.editShapes");
    }

    // Shape-edit mode press routing. True when the press is consumed here.
    //  - Mouse: left presses edit shapes; right/middle fall through to pan,
    //    zoom and view reset.
    //  - Touch: the first finger edits; a second finger turns the gesture into
    //    a pan/zoom (the first finger's edit is undone and it joins the view
    //    gesture), so pinch-zoom still works while drawing.
    bool handleShapeEditMouseDown(const juce::MouseEvent& e)
    {
        if (! e.source.isTouch())
        {
            if (e.mods.isRightButtonDown() || e.mods.isMiddleButtonDown())
                return false;
            grabKeyboardFocus();
            shapeEditor.pointerDown(pointerKey(e.source), e.position, e.mods, false);
            return true;
        }

        const int sourceIndex = e.source.getIndex();
        auto joinViewGesture = [this](int index, juce::Point<float> pos)
        {
            TouchInfo touch;
            touch.type = TouchInfo::Type::ViewGesture;
            touch.startPos = pos;
            touch.currentPos = pos;
            activeTouches[index] = touch;
        };

        if (shapeEditor.hasPointer())
        {
            int ownerKey = -1;
            juce::Point<float> ownerPos;
            if (shapeEditor.yieldPointer(ownerKey, ownerPos))
                joinViewGesture(ownerKey % 1000, ownerPos);   // pointerKey -> source index
        }
        else if (activeTouches.empty())
        {
            shapeEditor.pointerDown(pointerKey(e.source), e.position, e.mods, true);
            return true;
        }

        joinViewGesture(sourceIndex, e.position);
        const int viewTouches = countViewGestureTouches();
        if (viewTouches == 2 || viewTouches == 3)
            initializeViewGesture();
        repaint();
        return true;
    }

    // "2nd Finger" toggle. Suspending mid-gesture drops the live secondary touches:
    // the finger keeps its SecondaryTouch TouchInfo but applySecondaryTouch finds
    // nothing, so it is inert until lifted, and its feedback lines vanish.
    void setSecondaryTouchSuspended(bool suspended)
    {
        secondaryTouchSuspended = suspended;
        secondaryTouchButton.setToggleState(suspended, juce::dontSendNotification);
        secondaryTouchButton.setButtonText(suspended ? LOC("map.buttons.secondaryTouchOff")
                                                     : LOC("map.buttons.secondaryTouchOn"));
        if (suspended)
            activeSecondaryTouches.clear();
        repaint();
    }

    void setupMouseListeners()
    {
        for (auto& pair : helpTextMap)
            pair.first->addMouseListener(this, false);
    }

    //==========================================================================
    // Multi-Selection Helpers
    //==========================================================================

    void syncSelectedInputFromSet()
    {
        selectedInput = (selectedInputs.size() == 1) ? *selectedInputs.begin() : -1;
        wheelAxisAccum = 0.0f;   // a banked part-notch belongs to the old target
    }

    void clearSelection()
    {
        wheelAxisAccum = 0.0f;
        selectedInputs.clear();
        selectedInput = -1;
        selectedBarycenter = -1;
        selectedReverbNode = -1;
        selectedEffectNode = -1;
        isDraggingInput = false;
        isDraggingBarycenter = false;
        isDraggingReverb = false;
        isDraggingEffect = false;
        reverbTouchMirrorActive = false;
    }

    void selectSingleInput(int idx)
    {
        selectedInputs.clear();
        selectedInputs.insert(idx);
        selectedBarycenter = -1;
        syncSelectedInputFromSet();
    }

    void toggleInputInSelection(int idx)
    {
        if (selectedInputs.count(idx))
            selectedInputs.erase(idx);
        else
            selectedInputs.insert(idx);
        selectedBarycenter = -1;
        syncSelectedInputFromSet();
    }

    bool isInputSelected(int idx) const { return selectedInputs.count(idx) > 0; }
    bool isMultiSelected() const { return selectedInputs.size() > 1; }

    /** Auto-orient a reverb node's feed direction toward the origin */
    /** A finger lands on a marker. Fingers that move markers at the same time
        share a step: their writes are mixed, and each step takes back whole ones. */
    void beginTouchDragStep (const juce::String& name)
    {
        for (const auto& [source, touch] : activeTouches)
            if (touch.type == TouchInfo::Type::Input || touch.type == TouchInfo::Type::Barycenter
                || touch.type == TouchInfo::Type::Reverb)
                return;
        parameters.getValueTreeState().beginUndoTransaction (name);
    }

    /** After a drag: the node that moved, and its pair when that moved with it.
        A press that only selects a node leaves the orientations as they are. */
    void orientDraggedReverb (int reverbIdx)
    {
        if (reverbIdx < 0)
            return;
        orientReverbTowardsOrigin (reverbIdx);
        const int pairIdx = reverbIdx % 2 == 0 ? reverbIdx + 1 : reverbIdx - 1;
        if (reverbDragMirrored && pairIdx < parameters.getNumReverbChannels())
            orientReverbTowardsOrigin (pairIdx);
    }

    void orientReverbTowardsOrigin (int reverbIdx)
    {
        float px = static_cast<float>(parameters.getReverbParam (reverbIdx, "reverbPositionX"));
        float py = static_cast<float>(parameters.getReverbParam (reverbIdx, "reverbPositionY"));
        float dist = std::sqrt (px * px + py * py);
        if (dist < 0.001f) return;  // At origin, skip
        float angleDeg = juce::radiansToDegrees (std::atan2 (px, -py));
        int angleInt = static_cast<int>(std::round (angleDeg));
        while (angleInt > 180)  angleInt -= 360;
        while (angleInt < -179) angleInt += 360;
        parameters.setReverbParam (reverbIdx, "reverbOrientation", angleInt);
    }

    /** Move a reverb node by delta. If mirrorPair, the paired channel (consecutive pairs)
        gets mirrored X delta: (-dx, dy, dz). */
    void moveReverbByDelta (int reverbIdx, float dx, float dy, float dz, bool mirrorPair)
    {
        float px = static_cast<float>(parameters.getReverbParam (reverbIdx, "reverbPositionX")) + dx;
        float py = static_cast<float>(parameters.getReverbParam (reverbIdx, "reverbPositionY")) + dy;
        float pz = static_cast<float>(parameters.getReverbParam (reverbIdx, "reverbPositionZ")) + dz;

        // Mirror about the stage centre, holding the pair apart near the axis
        // (see mirroredReverbX) — the old -px reflected about x = 0 and let the
        // two nodes merge there.
        if (mirrorPair)
            px = mirrorClampedReverbX (px);

        parameters.setReverbParam (reverbIdx, "reverbPositionX", px);
        parameters.setReverbParam (reverbIdx, "reverbPositionY", py);
        parameters.setReverbParam (reverbIdx, "reverbPositionZ", pz);

        if (mirrorPair)
        {
            int numReverbs = parameters.getNumReverbChannels();
            int pairIdx = (reverbIdx % 2 == 0) ? reverbIdx + 1 : reverbIdx - 1;
            if (pairIdx >= 0 && pairIdx < numReverbs)
            {
                parameters.setReverbParam (pairIdx, "reverbPositionX", mirroredReverbX (px));
                parameters.setReverbParam (pairIdx, "reverbPositionY", py);
                parameters.setReverbParam (pairIdx, "reverbPositionZ", pz);
            }
        }
    }

    /** Move all selected inputs by a delta. Handles tracking offsets, cluster references,
        and avoids double-moving cluster members. Used by arrow keys, Stream Deck, etc. */
    void moveSelectedInputsByDelta(float dx, float dy, float dz = 0.0f)
    {
        std::set<int> movedClusters;

        for (int idx : selectedInputs)
        {
            bool isTracked = isInputFullyTracked(idx);
            int cluster = static_cast<int>(parameters.getInputParam(idx, "inputCluster"));
            bool isReference = isClusterDragReference(idx, cluster);

            // A Shared Position cluster moves as one, once, however many of its
            // members are selected. A tracked member selected without the others
            // moves alone, through its offset, as when it is dragged.
            if (isSharedPositionCluster(cluster) && (!isTracked || std::any_of(selectedInputs.begin(), selectedInputs.end(),
                    [this, cluster](int i)
                    {
                        return static_cast<int>(parameters.getInputParam(i, "inputCluster")) == cluster && !isInputFullyTracked(i);
                    })))
            {
                if (movedClusters.insert(cluster).second)
                    moveSharedCluster(cluster, dx, dy, dz);
                continue;
            }

            if (isTracked)
            {
                // Tracked input: move offset with constraint check
                float ox = static_cast<float>(parameters.getInputParam(idx, "inputOffsetX")) + dx;
                float oy = static_cast<float>(parameters.getInputParam(idx, "inputOffsetY")) + dy;
                float oz = static_cast<float>(parameters.getInputParam(idx, "inputOffsetZ")) + dz;
                WFSConstraints::constrainOffset(parameters.getValueTreeState(), idx, ox, oy, oz);
                parameters.setInputParam(idx, "inputOffsetX", ox);
                parameters.setInputParam(idx, "inputOffsetY", oy);
                if (std::abs(dz) > 0.001f)
                    parameters.setInputParam(idx, "inputOffsetZ", oz);

                // If cluster reference, move non-selected cluster members' positions
                if (isReference && cluster > 0 && movedClusters.find(cluster) == movedClusters.end())
                {
                    movedClusters.insert(cluster);
                    int n = parameters.getNumInputChannels();
                    for (int i = 0; i < n; ++i)
                    {
                        if (i == idx || selectedInputs.count(i)) continue;
                        if (static_cast<int>(parameters.getInputParam(i, "inputCluster")) == cluster)
                        {
                            float mx = static_cast<float>(parameters.getInputParam(i, "inputPositionX")) + dx;
                            float my = static_cast<float>(parameters.getInputParam(i, "inputPositionY")) + dy;
                            float mz = static_cast<float>(parameters.getInputParam(i, "inputPositionZ")) + dz;
                            WFSConstraints::constrainPosition(parameters.getValueTreeState(), i, mx, my, mz);
                            parameters.setInputParam(i, "inputPositionX", mx);
                            parameters.setInputParam(i, "inputPositionY", my);
                            if (std::abs(dz) > 0.001f)
                                parameters.setInputParam(i, "inputPositionZ", mz);
                        }
                    }
                }
            }
            else if (isReference && cluster > 0 && movedClusters.find(cluster) == movedClusters.end())
            {
                // Non-tracked cluster reference: move all non-selected cluster members
                movedClusters.insert(cluster);
                int n = parameters.getNumInputChannels();
                for (int i = 0; i < n; ++i)
                {
                    if (selectedInputs.count(i) && i != idx) continue;
                    if (static_cast<int>(parameters.getInputParam(i, "inputCluster")) == cluster)
                    {
                        float mx = static_cast<float>(parameters.getInputParam(i, "inputPositionX")) + dx;
                        float my = static_cast<float>(parameters.getInputParam(i, "inputPositionY")) + dy;
                        float mz = static_cast<float>(parameters.getInputParam(i, "inputPositionZ")) + dz;
                        WFSConstraints::constrainPosition(parameters.getValueTreeState(), i, mx, my, mz);
                        parameters.setInputParam(i, "inputPositionX", mx);
                        parameters.setInputParam(i, "inputPositionY", my);
                        if (std::abs(dz) > 0.001f)
                            parameters.setInputParam(i, "inputPositionZ", mz);
                    }
                }
            }
            else
            {
                movePositionByDelta(idx, dx, dy, dz);
            }
        }

        repaint();
    }

    // Constants
    float markerRadius = 14.0f;
    std::set<int> inputsHeldElsewhere;      // by slot: moved at the other computer of a pair
    static constexpr float innerRadiusRatio = 0.6f;

    /** Convert level in dB to color for metering visualization.
        Green for quiet, yellow for moderate, red for loud. */
    static juce::Colour levelToColor(float db)
    {
        if (db < -12.0f)
            return juce::Colours::green;
        else if (db < -6.0f)
            return juce::Colours::yellow;
        else
            return juce::Colours::red;
    }

    /** Normalize level from dB to 0-1 range for visualization.
        -60 dB maps to 0, 0 dB maps to 1. */
    static float normalizeLevelDb(float db)
    {
        return juce::jlimit(0.0f, 1.0f, (db + 60.0f) / 60.0f);
    }

    //==========================================================================
    // Input State Detection Helpers
    //==========================================================================

    // Check if tracking is fully active for an input (all 3 conditions must be true)
    bool isInputFullyTracked(int inputIdx) const
    {
        int globalTracking = static_cast<int>(parameters.getConfigParam("trackingEnabled"));
        int protocolEnabled = static_cast<int>(parameters.getConfigParam("trackingProtocol"));
        int localTracking = static_cast<int>(parameters.getInputParam(inputIdx, "inputTrackingActive"));
        return (globalTracking != 0) && (protocolEnabled != 0) && (localTracking != 0);
    }

    // Get cluster reference input index (-1 if barycenter mode)
    // Priority: tracked input > first input (mode 0) > barycenter (mode 1)
    int getClusterReferenceInput(int clusterNum) const
    {
        std::vector<int> clusterMembers;
        int numInputs = parameters.getNumInputChannels();

        // Collect cluster members and check for tracked input
        for (int i = 0; i < numInputs; ++i)
        {
            int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
            if (inputCluster == clusterNum)
            {
                clusterMembers.push_back(i);
                if (isInputFullyTracked(i))
                    return i;  // Tracked input takes highest priority
            }
        }

        // Check reference mode from cluster parameters
        int refMode = static_cast<int>(parameters.getValueTreeState().getClusterParameter(
            clusterNum, WFSParameterIDs::clusterReferenceMode));

        // Mode 0 (First Input) and Mode 2 (Shared Position) both use the
        // first-ordered member as the canonical reference handle.
        if ((refMode == 0 || refMode == 2) && !clusterMembers.empty())
        {
            // Respect stored input order if available
            juce::String order = parameters.getValueTreeState().getClusterParameter(
                clusterNum, WFSParameterIDs::clusterInputOrder).toString();
            if (order.isNotEmpty())
            {
                int firstInOrder = order.upToFirstOccurrenceOf(",", false, false).getIntValue();
                if (std::find(clusterMembers.begin(), clusterMembers.end(), firstInOrder) != clusterMembers.end())
                    return firstInOrder;
            }
            return clusterMembers[0];  // Fallback to numeric order
        }

        return -1;  // Barycenter mode
    }

    bool isSharedPositionCluster (int clusterNum) const
    {
        return clusterNum > 0
            && static_cast<int> (parameters.getValueTreeState().getClusterParameter (
                   clusterNum, WFSParameterIDs::clusterReferenceMode)) == 2;
    }

    /** Move a Shared Position cluster. One write: the store copies a member's
        position to the others, so a loop over them would add the delta once per
        member. A tracked member moves with them and keeps its offset. */
    void moveSharedCluster (int clusterNum, float dx, float dy, float dz)
    {
        if (const int member = getClusterReferenceInput (clusterNum); member >= 0)
            movePositionByDelta (member, dx, dy, dz);
    }

    /** Move an input's position, within its constraints. */
    void movePositionByDelta (int inputIndex, float dx, float dy, float dz)
    {
        float px = static_cast<float> (parameters.getInputParam (inputIndex, "inputPositionX")) + dx;
        float py = static_cast<float> (parameters.getInputParam (inputIndex, "inputPositionY")) + dy;
        float pz = static_cast<float> (parameters.getInputParam (inputIndex, "inputPositionZ")) + dz;
        WFSConstraints::constrainPosition (parameters.getValueTreeState(), inputIndex, px, py, pz);
        parameters.setInputParam (inputIndex, "inputPositionX", px);
        parameters.setInputParam (inputIndex, "inputPositionY", py);
        if (std::abs (dz) > 0.001f)
            parameters.setInputParam (inputIndex, "inputPositionZ", pz);
    }

    // True when an input should be treated as a cluster for SCALE/ROTATION
    // gestures. In Shared Position mode (referenceMode == 2) every member
    // counts, because a two-finger gesture on any member should scale/rotate
    // the cluster (which operates on per-input offsets in shared mode).
    bool isClusterReferenceOrSharedMember (int inputIdx, int clusterNum) const
    {
        if (clusterNum <= 0) return false;
        int refMode = static_cast<int>(parameters.getValueTreeState().getClusterParameter(
            clusterNum, WFSParameterIDs::clusterReferenceMode));
        if (refMode == 2) return true;
        return getClusterReferenceInput(clusterNum) == inputIdx;
    }

    // True when an input is the cluster reference for POSITION DRAGS. Shared
    // Position (referenceMode == 2) returns false on purpose: shared members
    // move through setInputParameter's position propagation, NOT through the
    // per-member delta loop. Running both would compound (target + N*delta)
    // and make the cluster jump. So a shared member drags like a normal input
    // and propagation copies the new position to the rest.
    bool isClusterDragReference (int inputIdx, int clusterNum) const
    {
        if (clusterNum <= 0) return false;
        int refMode = static_cast<int>(parameters.getValueTreeState().getClusterParameter(
            clusterNum, WFSParameterIDs::clusterReferenceMode));
        if (refMode == 2) return false;
        return getClusterReferenceInput(clusterNum) == inputIdx;
    }

    //==========================================================================
    // Cluster Movement Helpers
    //==========================================================================

    // Move cluster members when tracked reference is moved
    // Reference input changes offset, other members change position
    void moveClusterRelative(int clusterNum, int referenceInput, juce::Point<float> newRefPos)
    {
        float oldPosX = static_cast<float>(parameters.getInputParam(referenceInput, "inputPositionX"));
        float oldPosY = static_cast<float>(parameters.getInputParam(referenceInput, "inputPositionY"));
        float oldOffsetX = static_cast<float>(parameters.getInputParam(referenceInput, "inputOffsetX"));
        float oldOffsetY = static_cast<float>(parameters.getInputParam(referenceInput, "inputOffsetY"));

        // Effective old position was pos + offset
        float effectiveOldX = oldPosX + oldOffsetX;
        float effectiveOldY = oldPosY + oldOffsetY;

        // Delta from effective old to new
        float deltaX = newRefPos.x - effectiveOldX;
        float deltaY = newRefPos.y - effectiveOldY;

        if (isSharedPositionCluster(clusterNum))
        {
            moveSharedCluster(clusterNum, deltaX, deltaY, 0.0f);
            return;
        }

        // Move all other cluster members by updating their positions
        int numInputs = parameters.getNumInputChannels();
        for (int i = 0; i < numInputs; ++i)
        {
            if (i == referenceInput) continue;

            int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
            if (inputCluster == clusterNum)
            {
                float memberX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
                float memberY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
                parameters.setInputParam(i, "inputPositionX", memberX + deltaX);
                parameters.setInputParam(i, "inputPositionY", memberY + deltaY);
            }
        }
    }

    // Move entire cluster when non-tracked reference is dragged
    void moveClusterWithReference(int clusterNum, int referenceInput, juce::Point<float> newRefPos)
    {
        // Get old position (no flip - marker displays at raw position)
        float oldPosX = static_cast<float>(parameters.getInputParam(referenceInput, "inputPositionX"));
        float oldPosY = static_cast<float>(parameters.getInputParam(referenceInput, "inputPositionY"));

        // Calculate delta from raw positions (no flip transformation)
        float deltaX = newRefPos.x - oldPosX;
        float deltaY = newRefPos.y - oldPosY;

        if (isSharedPositionCluster(clusterNum))
        {
            moveSharedCluster(clusterNum, deltaX, deltaY, 0.0f);
            return;
        }

        // Move ALL cluster members including reference by the same delta
        int numInputs = parameters.getNumInputChannels();
        for (int i = 0; i < numInputs; ++i)
        {
            int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
            if (inputCluster == clusterNum)
            {
                float memberX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
                float memberY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
                parameters.setInputParam(i, "inputPositionX", memberX + deltaX);
                parameters.setInputParam(i, "inputPositionY", memberY + deltaY);
            }
        }
    }

    //==========================================================================
    // Coordinate Conversion
    //==========================================================================

    juce::Point<float> stageToScreen(juce::Point<float> stagePos) const
    {
        // Convert origin-relative stage coordinates to screen coordinates
        // Stage Y increases upward, screen Y increases downward
        // stagePos.x = 0 means at the coordinate origin (screen center)
        float screenX = getWidth() / 2.0f + stagePos.x * viewScale + viewOffset.x;
        float screenY = getHeight() / 2.0f - stagePos.y * viewScale + viewOffset.y;

        return { screenX, screenY };
    }

    juce::Point<float> screenToStage(juce::Point<float> screenPos) const
    {
        // Convert screen coordinates to origin-relative stage coordinates
        // Screen center maps to stagePos = (0, 0) = coordinate origin
        float stageX = (screenPos.x - getWidth() / 2.0f - viewOffset.x) / viewScale;
        float stageY = (getHeight() / 2.0f + viewOffset.y - screenPos.y) / viewScale;

        return { stageX, stageY };
    }

    //==========================================================================
    // Stage Dimension Helpers
    //==========================================================================

    float getStageWidth() const
    {
        auto stageTree = configTree.getChildWithName(WFSParameterIDs::Stage);
        if (stageTree.isValid())
            return static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageWidth,
                                      WFSParameterDefaults::stageWidthDefault));
        return WFSParameterDefaults::stageWidthDefault;
    }

    float getStageDepth() const
    {
        auto stageTree = configTree.getChildWithName(WFSParameterIDs::Stage);
        if (stageTree.isValid())
            return static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDepth,
                                      WFSParameterDefaults::stageDepthDefault));
        return WFSParameterDefaults::stageDepthDefault;
    }

    /** X of a Ctrl-mirrored partner, given the dragged node's X.

        Two corrections over the old `-x`:

        • The mirror axis is the STAGE CENTRE, not x = 0. Stored positions are
          origin-relative and the origin need not be the stage centre, so with a
          non-zero originWidth `-x` reflected about the wrong line and threw the
          partner off to one side.
        • Near the axis the pair collapsed onto each other — at x = centre both
          nodes landed on the same point, which for SDN means an inter-node
          delay of a couple of samples and a chunk window of 1. The offset is
          held to half the minimum spacing so the pair can approach the centre
          line but never merge. */
    float mirroredReverbX (float draggedX) const
    {
        const float axis = -getOriginWidth();
        float offset = draggedX - axis;
        const float minOffset = 0.5f * ReverbNodePlacement::kMinNodeSpacing;
        if (std::abs (offset) < minOffset)
            offset = (offset < 0.0f ? -minOffset : minOffset);
        return axis - offset;
    }

    /** The dragged node's own X, clamped off the mirror axis so its partner
        (above) stays a full kMinNodeSpacing away rather than converging on it. */
    float mirrorClampedReverbX (float draggedX) const
    {
        const float axis = -getOriginWidth();
        float offset = draggedX - axis;
        const float minOffset = 0.5f * ReverbNodePlacement::kMinNodeSpacing;
        if (std::abs (offset) < minOffset)
            offset = (offset < 0.0f ? -minOffset : minOffset);
        return axis + offset;
    }

    float getOriginWidth() const
    {
        auto stageTree = configTree.getChildWithName(WFSParameterIDs::Stage);
        if (stageTree.isValid())
            return static_cast<float>(stageTree.getProperty(WFSParameterIDs::originWidth,
                                      WFSParameterDefaults::originWidthDefault));
        return WFSParameterDefaults::originWidthDefault;
    }

    float getOriginDepth() const
    {
        auto stageTree = configTree.getChildWithName(WFSParameterIDs::Stage);
        if (stageTree.isValid())
            return static_cast<float>(stageTree.getProperty(WFSParameterIDs::originDepth,
                                      WFSParameterDefaults::originDepthDefault));
        return WFSParameterDefaults::originDepthDefault;
    }

    float getStageHeight() const
    {
        auto stageTree = configTree.getChildWithName(WFSParameterIDs::Stage);
        if (stageTree.isValid())
            return static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageHeight,
                                      WFSParameterDefaults::stageHeightDefault));
        return WFSParameterDefaults::stageHeightDefault;
    }

    int getStageShape() const
    {
        auto stageTree = configTree.getChildWithName(WFSParameterIDs::Stage);
        if (stageTree.isValid())
            return static_cast<int>(stageTree.getProperty(WFSParameterIDs::stageShape,
                                    WFSParameterDefaults::stageShapeDefault));
        return WFSParameterDefaults::stageShapeDefault;
    }

    float getStageDiameter() const
    {
        auto stageTree = configTree.getChildWithName(WFSParameterIDs::Stage);
        if (stageTree.isValid())
            return static_cast<float>(stageTree.getProperty(WFSParameterIDs::stageDiameter,
                                      WFSParameterDefaults::stageDiameterDefault));
        return WFSParameterDefaults::stageDiameterDefault;
    }

    // Origin-relative stage bounds (center-referenced for X/Y, floor-referenced for Z)
    // For circular shapes (cylinder/dome), use diameter instead of width/depth
    float getStageMinX() const
    {
        float halfSize = (getStageShape() == 0) ? getStageWidth() / 2.0f : getStageDiameter() / 2.0f;
        return -halfSize - getOriginWidth();
    }
    float getStageMaxX() const
    {
        float halfSize = (getStageShape() == 0) ? getStageWidth() / 2.0f : getStageDiameter() / 2.0f;
        return halfSize - getOriginWidth();
    }
    float getStageMinY() const
    {
        float halfSize = (getStageShape() == 0) ? getStageDepth() / 2.0f : getStageDiameter() / 2.0f;
        return -halfSize - getOriginDepth();
    }
    float getStageMaxY() const
    {
        float halfSize = (getStageShape() == 0) ? getStageDepth() / 2.0f : getStageDiameter() / 2.0f;
        return halfSize - getOriginDepth();
    }
    float getStageMinZ() const { return 0.0f; }
    float getStageMaxZ() const { return getStageHeight(); }

    void resetView()
    {
        // Reset view to show entire stage centered in viewport
        int shape = getStageShape();
        float stageW = (shape == 0) ? getStageWidth() : getStageDiameter();
        float stageD = (shape == 0) ? getStageDepth() : getStageDiameter();
        float originW = getOriginWidth();
        float originD = getOriginDepth();

        // Calculate scale to fit stage in view with some padding
        float scaleW = (getWidth() > 0) ? (getWidth() * 0.8f) / stageW : 30.0f;
        float scaleD = (getHeight() > 0) ? (getHeight() * 0.8f) / stageD : 30.0f;
        viewScale = juce::jmin(scaleW, scaleD);
        viewScale = juce::jlimit(5.0f, 500.0f, viewScale);

        // Calculate offset to center the stage (not the origin) in the viewport
        // With center-referenced system, stage center is at (-originW, -originD) in origin-relative coords
        // stageToScreen: screenX = width/2 + stageX * scale + offsetX
        // To center the stage: offsetX = -stageCenterX * scale = originW * scale
        viewOffset.x = originW * viewScale;
        viewOffset.y = -originD * viewScale;  // Y is inverted in screen coords
    }

    void fitAllInputsToScreen()
    {
        int numInputs = parameters.getNumInputChannels();
        float minX = std::numeric_limits<float>::max();
        float maxX = std::numeric_limits<float>::lowest();
        float minY = std::numeric_limits<float>::max();
        float maxY = std::numeric_limits<float>::lowest();
        int visibleCount = 0;

        // Find bounding box of all visible inputs
        for (int i = 0; i < numInputs; ++i)
        {
            auto visibleVar = parameters.getInputParam(i, "inputMapVisible");
            bool visible = (visibleVar.isVoid() || static_cast<int>(visibleVar) != 0)
                         && static_cast<int>(parameters.getInputParam(i, "inputHiddenByCluster")) == 0;
            if (!visible)
                continue;

            float posX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
            float posY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
            minX = juce::jmin(minX, posX);
            maxX = juce::jmax(maxX, posX);
            minY = juce::jmin(minY, posY);
            maxY = juce::jmax(maxY, posY);
            visibleCount++;
        }

        if (visibleCount == 0)
        {
            resetView();  // Fall back to stage view if no visible inputs
            return;
        }

        // Add padding (1 meter around edges)
        const float padding = 1.0f;
        minX -= padding;
        maxX += padding;
        minY -= padding;
        maxY += padding;

        float boundsW = maxX - minX;
        float boundsH = maxY - minY;

        // Ensure minimum size to avoid extreme zoom
        boundsW = juce::jmax(boundsW, 2.0f);
        boundsH = juce::jmax(boundsH, 2.0f);

        // Calculate scale to fit bounds with 80% of viewport
        float scaleW = (getWidth() > 0) ? (getWidth() * 0.8f) / boundsW : 30.0f;
        float scaleH = (getHeight() > 0) ? (getHeight() * 0.8f) / boundsH : 30.0f;
        viewScale = juce::jmin(scaleW, scaleH);
        viewScale = juce::jlimit(5.0f, 500.0f, viewScale);

        // Calculate offset to center the bounding box
        float centerX = (minX + maxX) / 2.0f;
        float centerY = (minY + maxY) / 2.0f;
        viewOffset.x = -centerX * viewScale;
        viewOffset.y = centerY * viewScale;  // Y inverted in screen coords
    }

    //==========================================================================
    // Color Helpers (matching Android WFS Control app)
    //==========================================================================
    // NOTE: Color functions moved to ColorUtilities.h for shared use across components.
    // Use WfsColorUtilities::getMarkerColor(), getInputColor(), or getArrayColor() instead.

    //==========================================================================
    // Drawing Methods
    //==========================================================================

    void drawGrid(juce::Graphics& g)
    {
        g.setColour(juce::Colours::darkgrey);

        // Calculate visible stage area
        auto topLeft = screenToStage({ 0.0f, 0.0f });
        auto bottomRight = screenToStage({ static_cast<float>(getWidth()),
                                           static_cast<float>(getHeight()) });

        // Draw vertical lines (every 1 meter)
        int startX = static_cast<int>(std::floor(juce::jmin(topLeft.x, bottomRight.x)));
        int endX = static_cast<int>(std::ceil(juce::jmax(topLeft.x, bottomRight.x)));

        for (int x = startX; x <= endX; ++x)
        {
            auto screenX = stageToScreen({ static_cast<float>(x), 0.0f }).x;
            g.drawVerticalLine(static_cast<int>(screenX), 0.0f, static_cast<float>(getHeight()));
        }

        // Draw horizontal lines (every 1 meter)
        int startY = static_cast<int>(std::floor(juce::jmin(topLeft.y, bottomRight.y)));
        int endY = static_cast<int>(std::ceil(juce::jmax(topLeft.y, bottomRight.y)));

        for (int y = startY; y <= endY; ++y)
        {
            auto screenY = stageToScreen({ 0.0f, static_cast<float>(y) }).y;
            g.drawHorizontalLine(static_cast<int>(screenY), 0.0f, static_cast<float>(getWidth()));
        }
    }

    void drawStageBounds(juce::Graphics& g)
    {
        g.setColour(ColorScheme::get().textPrimary);

        int shape = getStageShape();
        if (shape == 0)  // Box - draw rectangle
        {
            auto topLeft = stageToScreen({ getStageMinX(), getStageMaxY() });
            auto bottomRight = stageToScreen({ getStageMaxX(), getStageMinY() });

            juce::Rectangle<float> stageRect(topLeft.x, topLeft.y,
                                             bottomRight.x - topLeft.x,
                                             bottomRight.y - topLeft.y);
            g.drawRect(stageRect, 2.0f);
        }
        else  // Cylinder or Dome - draw circle
        {
            // Circle center is at stage center (in origin-relative coords: -originW, -originD)
            float originW = getOriginWidth();
            float originD = getOriginDepth();
            auto center = stageToScreen({ -originW, -originD });

            // Circle radius in screen pixels
            float diameter = getStageDiameter();
            float radiusPixels = (diameter / 2.0f) * viewScale;

            g.drawEllipse(center.x - radiusPixels, center.y - radiusPixels,
                          radiusPixels * 2.0f, radiusPixels * 2.0f, 2.0f);
        }
    }

    void drawOriginMarker(juce::Graphics& g)
    {
        // Draw origin marker at (0, 0) in origin-relative coordinates
        auto originScreen = stageToScreen({ 0.0f, 0.0f });

        // Draw crosshairs
        float crosshairLength = 20.0f;
        g.setColour(ColorScheme::get().textPrimary.withAlpha(0.7f));
        g.drawLine(originScreen.x - crosshairLength, originScreen.y,
                   originScreen.x + crosshairLength, originScreen.y, 2.0f);
        g.drawLine(originScreen.x, originScreen.y - crosshairLength,
                   originScreen.x, originScreen.y + crosshairLength, 2.0f);

        // Draw small circle at origin
        g.drawEllipse(originScreen.x - 5.0f, originScreen.y - 5.0f, 10.0f, 10.0f, 2.0f);
    }

    void drawOutputs(juce::Graphics& g)
    {
        int numOutputs = parameters.getNumOutputChannels();

        for (int i = 0; i < numOutputs; ++i)
        {
            // Check visibility - individual or array-based
            int array = static_cast<int>(parameters.getOutputParam(i, "outputArray"));
            bool visible = true;

            if (array == 0)
            {
                // Single speaker - check individual visibility
                // For backwards compatibility, treat unset (void) as visible
                auto val = parameters.getOutputParam(i, "outputMapVisible");
                visible = val.isVoid() || static_cast<int>(val) != 0;
            }
            else
            {
                // Part of array - check array visibility
                auto val = parameters.getOutputParam(i, "outputArrayMapVisible");
                visible = val.isVoid() || static_cast<int>(val) != 0;
            }

            // An output switched off for the show is not on the stage
            if (!visible || !parameters.getValueTreeState().isOutputEnabled(i))
                continue;

            // Output positions are already origin-relative (like inputs)
            // stageToScreen expects origin-relative coordinates
            float posX = static_cast<float>(parameters.getOutputParam(i, "outputPositionX"));
            float posY = static_cast<float>(parameters.getOutputParam(i, "outputPositionY"));
            int orientation = static_cast<int>(parameters.getOutputParam(i, "outputOrientation"));

            auto screenPos = stageToScreen({ posX, posY });

            // Get membrane color - array color if part of array, light grey otherwise
            juce::Colour membraneColor = (array == 0) ? juce::Colours::lightgrey : WfsColorUtilities::getArrayColor(array);

            // Draw speaker keystone shape showing orientation
            // Speaker faces (sin(orient), cos(orient)) in screen coords
            // dir = narrow tip direction (opposite of facing)
            float orientRad = juce::degreesToRadians(static_cast<float>(orientation));
            float dirX = -std::sin(orientRad);
            float dirY = -std::cos(orientRad);
            // Perpendicular vector
            float perpX = -dirY;
            float perpY =  dirX;

            // Keystone dimensions - wide base at back, narrow tip at front (1.5x size)
            float height = 24.0f;        // Total height from back to front
            float backWidth = 21.0f;     // Wide end (back/base)
            float frontWidth = 11.0f;    // Narrow end (front/tip) - slightly larger

            // Calculate the 4 corners of the trapezoid
            // Front (narrow end) - in the direction the speaker points
            float frontCenterX = screenPos.x + dirX * height * 0.5f;
            float frontCenterY = screenPos.y + dirY * height * 0.5f;
            // Back (wide end) - opposite direction
            float backCenterX = screenPos.x - dirX * height * 0.5f;
            float backCenterY = screenPos.y - dirY * height * 0.5f;

            // Four corners
            float frontLeftX = frontCenterX + perpX * frontWidth * 0.5f;
            float frontLeftY = frontCenterY + perpY * frontWidth * 0.5f;
            float frontRightX = frontCenterX - perpX * frontWidth * 0.5f;
            float frontRightY = frontCenterY - perpY * frontWidth * 0.5f;
            float backLeftX = backCenterX + perpX * backWidth * 0.5f;
            float backLeftY = backCenterY + perpY * backWidth * 0.5f;
            float backRightX = backCenterX - perpX * backWidth * 0.5f;
            float backRightY = backCenterY - perpY * backWidth * 0.5f;

            // Draw keystone (trapezoid)
            juce::Path keystone;
            keystone.startNewSubPath(backLeftX, backLeftY);
            keystone.lineTo(frontLeftX, frontLeftY);
            keystone.lineTo(frontRightX, frontRightY);
            keystone.lineTo(backRightX, backRightY);
            keystone.closeSubPath();

            g.setColour(ColorScheme::get().background);  // Fill with background color
            g.fillPath(keystone);
            g.setColour(ColorScheme::get().textPrimary);
            g.strokePath(keystone, juce::PathStrokeType(1.5f));

            // Draw membrane triangle - base corners at trapezoid back corners, tip toward front
            float membraneHeight = height * 0.55f;  // How far the tip extends toward front
            float memTipX = backCenterX + dirX * membraneHeight;
            float memTipY = backCenterY + dirY * membraneHeight;

            juce::Path membrane;
            membrane.startNewSubPath(backLeftX, backLeftY);   // Use trapezoid's back left corner
            membrane.lineTo(memTipX, memTipY);
            membrane.lineTo(backRightX, backRightY);          // Use trapezoid's back right corner
            membrane.closeSubPath();

            g.setColour(membraneColor);
            g.fillPath(membrane);
            g.setColour(ColorScheme::get().textPrimary);
            g.strokePath(membrane, juce::PathStrokeType(1.0f));

            // Draw channel number at center of membrane triangle (centroid)
            float triangleCenterX = (backLeftX + backRightX + memTipX) / 3.0f;
            float triangleCenterY = (backLeftY + backRightY + memTipY) / 3.0f;
            const float us = WfsLookAndFeel::uiScale;
            g.setFont(juce::FontOptions().withHeight(juce::jmax(8.0f, 12.0f * us)).withStyle("Bold"));
            g.setColour(juce::Colours::black);
            const int tw = static_cast<int>(juce::jmax(14.0f, 20.0f * us));
            const int th = static_cast<int>(juce::jmax(8.0f, 12.0f * us));
            g.drawText(juce::String(i + 1),
                       static_cast<int>(triangleCenterX) - tw / 2, static_cast<int>(triangleCenterY) - th / 2,
                       tw, th, juce::Justification::centred);

            // Draw level overlay if enabled
            if (levelOverlayEnabled && getOutputLevelDb)
            {
                float levelDb = getOutputLevelDb(i);
                float normalized = normalizeLevelDb(levelDb);

                if (normalized > 0.01f)  // Only draw if there's signal
                {
                    juce::Colour levelColor = levelToColor(levelDb);
                    g.setColour(levelColor.withAlpha(0.5f * normalized));
                    g.fillPath(keystone);

                    // Draw level ring around the speaker
                    float ringRadius = height * 0.5f + 4.0f + normalized * 6.0f;
                    g.setColour(levelColor.withAlpha(0.4f * normalized));
                    g.drawEllipse(screenPos.x - ringRadius, screenPos.y - ringRadius,
                                  ringRadius * 2, ringRadius * 2, 2.0f);
                }
            }
        }
    }
    /** The binaural listener: where they sit and which way they are looking.

        This exists because the Orbit control is a SEAT PLACEMENT, not a head
        rotation, and nothing on screen used to say so. Turning it walks the
        listener around a circle about the origin, which changes the distance
        to every source and so changes the loudness of everything — an effect
        that reads as the renderer misbehaving when the only feedback is your
        ears. Drawn here, it reads as what it is: you moved.

        Position and facing come from WFSBinauralListener so this can never
        disagree with what BinauralCalculationEngine actually renders. */
    void drawBinauralListener(juce::Graphics& g)
    {
        auto binaural = parameters.getValueTreeState().getBinauralState();
        if (! binaural.isValid())
            return;

        using namespace WFSParameterDefaults;

        const int renderMode = juce::jlimit(binauralRenderModeMin, binauralRenderModeMax,
            (int) binaural.getProperty(WFSParameterIDs::binauralRenderMode, binauralRenderModeDefault));

        const float distance = (float) binaural.getProperty(
            WFSParameterIDs::binauralListenerDistance, binauralListenerDistanceDefault);
        const float orbitDeg = (float) (int) binaural.getProperty(
            WFSParameterIDs::binauralListenerAngle, binauralListenerAngleDefault);

        // ORTF legacy ignores the lateral offset (BinauralCalculationEngine::
        // recalculatePositions pins it to 0), so the glyph must ignore it too —
        // otherwise the Map would show a seat the renderer is not using, and
        // the legacy/HRTF switch would look like it does nothing when in fact
        // it moves the listener.
        const float lateralX = renderMode == 0 ? 0.0f
            : juce::jlimit(binauralListenerXMin, binauralListenerXMax,
                (float) binaural.getProperty(WFSParameterIDs::binauralListenerX, binauralListenerXDefault));

        // Head orientation: the tracked yaw when a tracker is driving it (it
        // never reaches the ValueTree — the renderer reads it on the fast path),
        // otherwise the manual value. Legacy reads neither.
        float yawDeg = 0.0f;
        if (renderMode != 0)
        {
            yawDeg = juce::jlimit(binauralListenerYawMin, binauralListenerYawMax,
                (float) binaural.getProperty(WFSParameterIDs::binauralListenerYaw, binauralListenerYawDefault));

            float ty = 0.0f, tp = 0.0f, tr = 0.0f;
            if (getBinauralTrackedAttitude && getBinauralTrackedAttitude(ty, tp, tr))
                yawDeg = juce::radiansToDegrees(ty);
        }

        const auto seat = WFSBinauralListener::seatPosition(distance, orbitDeg, lateralX);
        const auto facing = WFSBinauralListener::facingVector(orbitDeg, yawDeg);
        const auto centre = stageToScreen({ seat.x, seat.y });

        // Dimmed but still drawn when the renderer is off: the seat is part of
        // the scene whether or not it is currently being listened through.
        const bool active = parameters.getValueTreeState().getBinauralEnabled();
        const float alpha = active ? 0.9f : 0.35f;
        const auto colour = juce::Colour(0xFF26A69A).withAlpha(alpha);   // teal, as the binaural controls

        const float headR = juce::jmax(7.0f, markerRadius * 0.62f);

        // Plan-view head: a circle for the skull and a nose wedge for the
        // facing. A bare arrow would read as a source's directivity; the nose
        // says "this is a person, and this is where they are looking".
        const juce::Point<float> f(facing.x, -facing.y);        // stage +Y is screen up
        const juce::Point<float> side(-f.y, f.x);

        juce::Path nose;
        nose.startNewSubPath(centre + f * (headR * 1.85f));
        nose.lineTo(centre + side * (headR * 0.46f) + f * (headR * 0.72f));
        nose.lineTo(centre - side * (headR * 0.46f) + f * (headR * 0.72f));
        nose.closeSubPath();

        g.setColour(colour.withMultipliedAlpha(0.30f));
        g.fillEllipse(centre.x - headR, centre.y - headR, headR * 2.0f, headR * 2.0f);
        g.fillPath(nose);

        g.setColour(colour);
        g.drawEllipse(centre.x - headR, centre.y - headR, headR * 2.0f, headR * 2.0f, 1.6f);
        g.strokePath(nose, juce::PathStrokeType(1.6f, juce::PathStrokeType::curved,
                                                       juce::PathStrokeType::rounded));

        // Ears, so the head reads as a head at small sizes and the left/right
        // of the binaural image is unambiguous on screen.
        const float earR = headR * 0.26f;
        for (float s : { -1.0f, 1.0f })
        {
            const auto e = centre + side * (headR * s);
            g.fillEllipse(e.x - earR, e.y - earR, earR * 2.0f, earR * 2.0f);
        }
    }



    void drawReverbs(juce::Graphics& g)
    {
        // Check global reverb visibility toggle
        auto reverbsVisibleVar = parameters.getConfigParam("reverbsMapVisible");
        bool reverbsVisible = reverbsVisibleVar.isVoid() || static_cast<int>(reverbsVisibleVar) != 0;
        if (!reverbsVisible)
            return;

        int numReverbs = parameters.getNumReverbChannels();

        for (int i = 0; i < numReverbs; ++i)
        {
            // Reverb positions are already origin-relative (like inputs)
            // stageToScreen expects origin-relative coordinates
            float posX = static_cast<float>(parameters.getReverbParam(i, "reverbPositionX"));
            float posY = static_cast<float>(parameters.getReverbParam(i, "reverbPositionY"));

            auto screenPos = stageToScreen({ posX, posY });

            // Draw diamond shape for reverb
            juce::Path diamond;
            float size = 10.0f;
            diamond.startNewSubPath(screenPos.x, screenPos.y - size);
            diamond.lineTo(screenPos.x + size, screenPos.y);
            diamond.lineTo(screenPos.x, screenPos.y + size);
            diamond.lineTo(screenPos.x - size, screenPos.y);
            diamond.closeSubPath();

            g.setColour(juce::Colour(0xFF9C27B0).withAlpha(0.6f));  // Purple, semi-transparent
            g.fillPath(diamond);
            g.setColour(juce::Colour(0xFF9C27B0));
            g.strokePath(diamond, juce::PathStrokeType(1.5f));

            // Highlight selected reverb node with solid circle
            if (reverbEditMode && i == selectedReverbNode)
            {
                float circleRadius = size + 6.0f;
                g.setColour(juce::Colours::yellow.withAlpha(0.8f));
                g.drawEllipse(screenPos.x - circleRadius, screenPos.y - circleRadius,
                              circleRadius * 2, circleRadius * 2, 2.0f);
            }

            // Highlight paired channel with dashed circle
            if (reverbEditMode && selectedReverbNode >= 0)
            {
                int pairIdx = (selectedReverbNode % 2 == 0) ? selectedReverbNode + 1 : selectedReverbNode - 1;
                if (i == pairIdx && pairIdx >= 0 && pairIdx < numReverbs)
                {
                    float circleRadius = size + 6.0f;
                    g.setColour(juce::Colours::yellow.withAlpha(0.4f));
                    juce::Path circle;
                    circle.addEllipse(screenPos.x - circleRadius, screenPos.y - circleRadius,
                                      circleRadius * 2, circleRadius * 2);
                    juce::Path dashedCircle;
                    float dashLengths[] = { 4.0f, 4.0f };
                    juce::PathStrokeType(1.5f).createDashedStroke(dashedCircle, circle, dashLengths, 2);
                    g.fillPath(dashedCircle);
                }
            }

            // Draw channel number
            {
                const float us = WfsLookAndFeel::uiScale;
                g.setFont(juce::jmax(7.0f, 9.0f * us));
                g.setColour(ColorScheme::get().textPrimary);
                const int tw = static_cast<int>(juce::jmax(14.0f, 20.0f * us));
                const int th = static_cast<int>(juce::jmax(7.0f, 10.0f * us));
                g.drawText(LOC("map.labels.reverbPrefix") + juce::String(i + 1),
                           static_cast<int>(screenPos.x) - tw / 2, static_cast<int>(screenPos.y) - th / 2,
                           tw, th, juce::Justification::centred);
            }
        }
    }


    void drawEffects(juce::Graphics& g)
    {
        // The first reader of effectsMapVisible. The property has been stamped,
        // persisted, bounded and OSC-routed since the data model landed and
        // nothing looked at it until now.
        auto visibleVar = parameters.getConfigParam("effectsMapVisible");
        bool effectsVisible = visibleVar.isVoid() || static_cast<int>(visibleVar) != 0;
        if (!effectsVisible)
            return;

        const int numEffects = parameters.getNumEffectChannels();
        if (numEffects <= 0)
            return;

        auto& vts = parameters.getValueTreeState();
        const float us = WfsLookAndFeel::uiScale;
        const float size = juce::jmax(7.0f, 10.0f * us);

        for (int i = 0; i < numEffects; ++i)
        {
            // THE RETURN POSITION, not the feed's. An effect has two: the feed
            // listens where the channel sits, and the return is heard at base +
            // return offset. The marker is what the operator localises, so it
            // follows the return.
            const float baseX = static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectPositionX));
            const float baseY = static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectPositionY));
            const float offX  = static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectReturnOffsetX));
            const float offY  = static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectReturnOffsetY));

            const auto authored = stageToScreen({ baseX + offX, baseY + offY });

            // AutomOtion travels as an offset the calculation engine adds and
            // the tree never carries, so the moving dot comes through the same
            // callback shape the input LFO offsets already use.
            juce::Point<float> moved = authored;
            bool hasMotion = false;
            if (effectOtomoOffsetCallback)
            {
                float ox = 0.0f, oy = 0.0f, oz = 0.0f;
                effectOtomoOffsetCallback(i, ox, oy, oz);
                if (std::abs(ox) > 0.001f || std::abs(oy) > 0.001f)
                {
                    moved = stageToScreen({ baseX + offX + ox, baseY + offY + oy });
                    hasMotion = true;
                }
            }

            // A rounded square: a diamond is the reverb node's, and the two
            // must not read as the same kind of thing on one map.
            juce::Rectangle<float> box(authored.x - size, authored.y - size, size * 2.0f, size * 2.0f);
            g.setColour(juce::Colour(0xFF26A69A).withAlpha(0.55f));
            g.fillRoundedRectangle(box, size * 0.35f);
            g.setColour(juce::Colour(0xFF26A69A));
            g.drawRoundedRectangle(box, size * 0.35f, 1.5f);

            if (effectEditMode && i == selectedEffectNode)
            {
                const float r = size + juce::jmax(4.0f, 6.0f * us);
                g.setColour(juce::Colours::yellow.withAlpha(0.8f));
                g.drawEllipse(authored.x - r, authored.y - r, r * 2.0f, r * 2.0f, 2.0f);
            }

            if (hasMotion)
            {
                g.setColour(juce::Colours::grey.withAlpha(0.6f));
                g.drawLine(authored.x, authored.y, moved.x, moved.y, 1.0f);
                g.setColour(juce::Colours::grey.withAlpha(0.8f));
                g.fillEllipse(moved.x - size * 0.5f, moved.y - size * 0.5f, size, size);
            }

            {
                g.setFont(juce::jmax(7.0f, 9.0f * us));
                g.setColour(ColorScheme::get().textPrimary);
                const int tw = static_cast<int>(juce::jmax(14.0f, 20.0f * us));
                const int th = static_cast<int>(juce::jmax(7.0f, 10.0f * us));
                g.drawText(LOC("map.labels.effectPrefix") + juce::String(vts.getEffectChannelNumber(i)),
                           static_cast<int>(authored.x) - tw / 2, static_cast<int>(authored.y) - th / 2,
                           tw, th, juce::Justification::centred);
            }
        }
    }

    /** 0-based effect index under a point, or -1. Same generous touch radius as
        the reverb hit test, and the same visibility gate: a marker that is not
        drawn cannot be grabbed. */
    int getEffectAtPosition(juce::Point<float> position)
    {
        auto visibleVar = parameters.getConfigParam("effectsMapVisible");
        bool effectsVisible = visibleVar.isVoid() || static_cast<int>(visibleVar) != 0;
        if (!effectsVisible)
            return -1;

        auto& vts = parameters.getValueTreeState();
        const int numEffects = parameters.getNumEffectChannels();
        const float pickup = markerRadius * 2.0f;

        int best = -1;
        float bestDist = pickup;

        for (int i = 0; i < numEffects; ++i)
        {
            const float x = static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectPositionX))
                          + static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectReturnOffsetX));
            const float y = static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectPositionY))
                          + static_cast<float>(vts.getEffectParameter(i, WFSParameterIDs::effectReturnOffsetY));

            const auto screenPos = stageToScreen({ x, y });
            const float d = position.getDistanceFrom(screenPos);
            if (d < bestDist)
            {
                bestDist = d;
                best = i;
            }
        }

        return best;
    }

    /** Drag on the map writes the BASE position, so the return keeps whatever
        offset the operator gave it and the marker still lands under the finger. */
    void moveEffectTo(int effectIndex, juce::Point<float> stagePos)
    {
        if (effectIndex < 0 || effectIndex >= parameters.getNumEffectChannels())
            return;

        auto& vts = parameters.getValueTreeState();
        const float offX = static_cast<float>(vts.getEffectParameter(effectIndex, WFSParameterIDs::effectReturnOffsetX));
        const float offY = static_cast<float>(vts.getEffectParameter(effectIndex, WFSParameterIDs::effectReturnOffsetY));

        vts.setEffectParameter(effectIndex, WFSParameterIDs::effectPositionX, stagePos.x - offX);
        vts.setEffectParameter(effectIndex, WFSParameterIDs::effectPositionY, stagePos.y - offY);
        noteMarkerEdited();
        repaint();
    }

    void drawClusters(juce::Graphics& g)
    {
        int numInputs = parameters.getNumInputChannels();

        // For each cluster (1-10), draw lines from reference to members
        for (int cluster = 1; cluster <= 10; ++cluster)
        {
            std::vector<int> allClusterMembers;     // For calculations (ALL inputs)
            std::vector<int> visibleClusterMembers; // For drawing lines (VISIBLE only)

            // Collect ALL cluster members and track which are visible
            for (int i = 0; i < numInputs; ++i)
            {
                int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                if (inputCluster == cluster)
                {
                    allClusterMembers.push_back(i);

                    auto visibleVar = parameters.getInputParam(i, "inputMapVisible");
                    bool visible = (visibleVar.isVoid() || static_cast<int>(visibleVar) != 0)
                                 && static_cast<int>(parameters.getInputParam(i, "inputHiddenByCluster")) == 0;
                    if (visible)
                        visibleClusterMembers.push_back(i);
                }
            }

            // Need at least 2 total members to be a cluster (regardless of visibility)
            if (allClusterMembers.size() < 2)
                continue;

            // Find reference point
            juce::Point<float> refPos;
            int refInput = getClusterReferenceInput(cluster);

            if (refInput >= 0)
            {
                // Reference is a specific input
                float posX = static_cast<float>(parameters.getInputParam(refInput, "inputPositionX"));
                float posY = static_cast<float>(parameters.getInputParam(refInput, "inputPositionY"));
                refPos = stageToScreen({ posX, posY });

                // Draw cluster marker if reference input is hidden
                auto visibleVar = parameters.getInputParam(refInput, "inputMapVisible");
                bool refVisible = (visibleVar.isVoid() || static_cast<int>(visibleVar) != 0)
                                && static_cast<int>(parameters.getInputParam(refInput, "inputHiddenByCluster")) == 0;
                if (!refVisible)
                {
                    float clusterMarkerRadius = 10.0f;
                    bool isSelected = isInputSelected(refInput);

                    // Fill with cluster color
                    g.setColour(WfsColorUtilities::getMarkerColor(cluster, true));
                    g.fillEllipse(refPos.x - clusterMarkerRadius, refPos.y - clusterMarkerRadius,
                                  clusterMarkerRadius * 2, clusterMarkerRadius * 2);

                    // Selection highlight — persistent while the ref input is
                    // selected, so SpaceMouse/arrow-key moves keep the yellow ring.
                    if (isSelected)
                    {
                        g.setColour(juce::Colours::yellow);
                        g.drawEllipse(refPos.x - clusterMarkerRadius - 2, refPos.y - clusterMarkerRadius - 2,
                                      (clusterMarkerRadius + 2) * 2, (clusterMarkerRadius + 2) * 2, 2.0f);
                    }

                    // Draw cluster number in black
                    {
                        const float us = WfsLookAndFeel::uiScale;
                        g.setColour(juce::Colours::black);
                        g.setFont(juce::FontOptions().withHeight(juce::jmax(8.0f, 11.0f * us)).withStyle("Bold"));
                        const int tw = static_cast<int>(juce::jmax(11.0f, 16.0f * us));
                        const int th = static_cast<int>(juce::jmax(8.0f, 11.0f * us));
                        g.drawText(juce::String(cluster),
                                   static_cast<int>(refPos.x) - tw / 2, static_cast<int>(refPos.y) - th / 2,
                                   tw, th, juce::Justification::centred);
                    }
                }
            }
            else
            {
                // Barycenter mode - calculate center of mass using ALL members
                float sumX = 0, sumY = 0;
                for (int idx : allClusterMembers)
                {
                    sumX += static_cast<float>(parameters.getInputParam(idx, "inputPositionX"));
                    sumY += static_cast<float>(parameters.getInputParam(idx, "inputPositionY"));
                }
                float n = static_cast<float>(allClusterMembers.size());
                refPos = stageToScreen({ sumX / n, sumY / n });

                // Draw draggable barycenter marker
                float barycenterRadius = 10.0f;
                bool isSelected = (selectedBarycenter == cluster);

                // Fill with cluster color
                g.setColour(WfsColorUtilities::getMarkerColor(cluster, true));
                g.fillEllipse(refPos.x - barycenterRadius, refPos.y - barycenterRadius,
                              barycenterRadius * 2, barycenterRadius * 2);

                // Selection highlight — persistent while the barycenter is
                // selected, so SpaceMouse/arrow-key moves keep the yellow ring.
                if (isSelected)
                {
                    g.setColour(juce::Colours::yellow);
                    g.drawEllipse(refPos.x - barycenterRadius - 2, refPos.y - barycenterRadius - 2,
                                  (barycenterRadius + 2) * 2, (barycenterRadius + 2) * 2, 2.0f);
                }

                // Draw cluster number in black
                {
                    const float us = WfsLookAndFeel::uiScale;
                    g.setColour(juce::Colours::black);
                    g.setFont(juce::FontOptions().withHeight(juce::jmax(8.0f, 11.0f * us)).withStyle("Bold"));
                    const int tw = static_cast<int>(juce::jmax(11.0f, 16.0f * us));
                    const int th = static_cast<int>(juce::jmax(8.0f, 11.0f * us));
                    g.drawText(juce::String(cluster),
                               static_cast<int>(refPos.x) - tw / 2,
                               static_cast<int>(refPos.y) - th / 2,
                               tw, th, juce::Justification::centred);
                }
            }

            // Draw lines from reference to each VISIBLE member
            g.setColour(WfsColorUtilities::getMarkerColor(cluster, true).withAlpha(0.4f));

            for (int idx : visibleClusterMembers)
            {
                if (idx == refInput)
                    continue;  // Don't draw line to itself

                float posX = static_cast<float>(parameters.getInputParam(idx, "inputPositionX"));
                float posY = static_cast<float>(parameters.getInputParam(idx, "inputPositionY"));
                auto memberPos = stageToScreen({ posX, posY });

                g.drawLine(refPos.x, refPos.y, memberPos.x, memberPos.y, 1.5f);
            }
        }
    }

    void drawInputs(juce::Graphics& g)
    {
        int numInputs = parameters.getNumInputChannels();

        // Draw inputs in reverse order so lower indices are on top
        for (int i = numInputs - 1; i >= 0; --i)
        {
            // Check visibility
            auto visibleVar = parameters.getInputParam(i, "inputMapVisible");
            bool visible = (visibleVar.isVoid() || static_cast<int>(visibleVar) != 0)
                         && static_cast<int>(parameters.getInputParam(i, "inputHiddenByCluster")) == 0;
            if (!visible)
                continue;

            drawInputMarker(g, i, isInputSelected(i));

            // Moved at the other computer of a pair: a ring in the other seat's colour
            if (inputsHeldElsewhere.count (i) != 0)
            {
                const auto ring = juce::Rectangle<float> (markerRadius * 3.4f, markerRadius * 3.4f)
                                      .withCentre (getInputMarkerScreenPosition (i));
                g.setColour (juce::Colour (0xFFFFB300));
                g.drawEllipse (ring, 2.5f);
            }
        }
    }

    void drawRubberBand(juce::Graphics& g)
    {
        if (!isRubberBanding) return;

        auto rect = juce::Rectangle<float>(rubberBandStart, rubberBandEnd);
        g.setColour(juce::Colours::yellow.withAlpha(0.15f));
        g.fillRect(rect);
        g.setColour(juce::Colours::yellow.withAlpha(0.6f));
        g.drawRect(rect, 1.5f);
    }

    void drawInputMarker(juce::Graphics& g, int inputIndex, bool isSelected)
    {
        // Get TARGET position from ValueTree (what user is controlling/dragging)
        float targetX = static_cast<float>(parameters.getInputParam(inputIndex, "inputPositionX"));
        float targetY = static_cast<float>(parameters.getInputParam(inputIndex, "inputPositionY"));
        float targetZ = static_cast<float>(parameters.getInputParam(inputIndex, "inputPositionZ"));

        // Main marker shows RAW position (no flip) - this is the control position
        float posX = targetX;
        float posY = targetY;

        // Get flip settings (affects DSP position, not display)
        bool flipX = static_cast<int>(parameters.getInputParam(inputIndex, "inputFlipX")) != 0;
        bool flipY = static_cast<int>(parameters.getInputParam(inputIndex, "inputFlipY")) != 0;

        // Get speed-limited position for grey dot (actual DSP position)
        float speedLimitedX = targetX, speedLimitedY = targetY, speedLimitedZ = targetZ;
        if (speedLimitedPositionCallback)
            speedLimitedPositionCallback(inputIndex, speedLimitedX, speedLimitedY, speedLimitedZ);

        // Apply flip to speed-limited position for grey dot (DSP position)
        float actualPosX = flipX ? -speedLimitedX : speedLimitedX;
        float actualPosY = flipY ? -speedLimitedY : speedLimitedY;

        float offsetX = static_cast<float>(parameters.getInputParam(inputIndex, "inputOffsetX"));
        float offsetY = static_cast<float>(parameters.getInputParam(inputIndex, "inputOffsetY"));

        int lsActive = static_cast<int>(parameters.getInputParam(inputIndex, "inputLSactive"));
        float lsRadius = static_cast<float>(parameters.getInputParam(inputIndex, "inputLSradius"));

        auto screenPos = stageToScreen({ posX, posY });

        // Check if input is locked on map
        auto lockedVar = parameters.getInputParam(inputIndex, "inputMapLocked");
        bool isLocked = !lockedVar.isVoid() && static_cast<int>(lockedVar) != 0;
        bool isBeingMouseDragged = isSelected && isDraggingInput;
        bool isBeingTouchDragged = isInputBeingTouchDragged(inputIndex);
        bool isBeingDragged = isBeingMouseDragged || isBeingTouchDragged;

        // Draw LS radius if active - radial gradient following the shape profile
        if (lsActive != 0)
        {
            float radiusPixels = lsRadius * viewScale;
            int lsShape = static_cast<int>(parameters.getInputParam(inputIndex, "inputLSshape"));

            // Get input marker color for the gradient
            juce::Colour inputColor = WfsInputColour::resolveForSlot(parameters.getValueTreeState(), inputIndex);
            const float baseAlpha = 0.25f;

            // Create radial gradient with shape-dependent color stops
            // Shape: 0=linear, 1=log, 2=square, 3=sine
            juce::ColourGradient gradient(
                inputColor.withAlpha(baseAlpha),  // Center color
                screenPos.x, screenPos.y,          // Center point
                inputColor.withAlpha(0.0f),       // Edge color (transparent)
                screenPos.x + radiusPixels, screenPos.y,  // Edge point
                true);  // isRadial = true

            // Add intermediate color stops based on shape profile
            // t = normalized distance (0 = center, 1 = edge)
            // Shape: 0=linear, 1=log, 2=square d^2, 3=sine (matches Max patch gate order)
            auto calcAlpha = [baseAlpha, lsShape](float t) -> float {
                float attenuation;
                switch (lsShape)
                {
                    case 1:  // Log: 1 - log10(1 + 9*t)
                        attenuation = 1.0f - std::log10(1.0f + 9.0f * t);
                        break;
                    case 2:  // Square (d^2): 1 - t^2
                        attenuation = 1.0f - t * t;
                        break;
                    case 3:  // Sine: 0.5 + 0.5*cos(t*pi)
                        attenuation = 0.5f + 0.5f * std::cos(t * juce::MathConstants<float>::pi);
                        break;
                    default: // Linear (case 0): 1 - t
                        attenuation = 1.0f - t;
                        break;
                }
                return baseAlpha * attenuation;
            };

            // Add color stops at regular intervals to approximate the curve
            for (float t = 0.1f; t < 1.0f; t += 0.1f)
                gradient.addColour(t, inputColor.withAlpha(calcAlpha(t)));

            // Draw gradient-filled disc
            g.setGradientFill(gradient);
            g.fillEllipse(screenPos.x - radiusPixels, screenPos.y - radiusPixels,
                          radiusPixels * 2, radiusPixels * 2);

            // Draw outline circle at radius edge
            g.setColour(inputColor.withAlpha(0.4f));
            g.drawEllipse(screenPos.x - radiusPixels, screenPos.y - radiusPixels,
                          radiusPixels * 2, radiusPixels * 2, 1.0f);
        }

        // Get LFO offset if callback is available
        float lfoOffsetX = 0.0f, lfoOffsetY = 0.0f, lfoOffsetZ = 0.0f;
        if (lfoOffsetCallback)
            lfoOffsetCallback(inputIndex, lfoOffsetX, lfoOffsetY, lfoOffsetZ);

        // Query sampler state (playing + pad XY offset in stage meters)
        float samplerOffsetX = 0.0f, samplerOffsetY = 0.0f;
        bool samplerPlaying = false;
        if (samplerStateCallback)
            samplerPlaying = samplerStateCallback(inputIndex, samplerOffsetX, samplerOffsetY);

        // Calculate total offset (tracking offset + LFO offset + sampler pad offset)
        float totalOffsetX = offsetX + lfoOffsetX + samplerOffsetX;
        float totalOffsetY = offsetY + lfoOffsetY + samplerOffsetY;

        // Calculate grey dot position: speed-limited position + flip + offset + LFO + sampler
        // This shows the ACTUAL DSP position (where the sound is)
        float greyDotX = actualPosX + totalOffsetX;
        float greyDotY = actualPosY + totalOffsetY;

        // Stereo pair: the image spread, a bar drawn between the legs the
        // engine resolved. Width, axis and anchor are never re-derived here —
        // a second copy of that mapping would drift from the renderer's, and a
        // bar showing an image nobody is producing is worse than no bar.
        if (stereoImageCallback)
        {
            juce::Point<float> legLeft, legRight;

            // Below a centimetre the two markers overlap into a blob that reads
            // as a defect rather than as a collapsed image.
            if (stereoImageCallback(inputIndex, legLeft, legRight)
                && legLeft.getDistanceFrom(legRight) > 0.01f)
            {
                auto leftEnd  = stageToScreen(legLeft);
                auto rightEnd = stageToScreen(legRight);

                juce::Colour spreadColor = WfsInputColour::resolveForSlot(parameters.getValueTreeState(), inputIndex);
                g.setColour(spreadColor.withAlpha(0.55f));
                g.drawLine(leftEnd.x, leftEnd.y, rightEnd.x, rightEnd.y, 2.0f);

                // Filled right, hollow left: an axis offset of ±180° swaps the
                // legs, and between two identical end markers that swap would
                // be invisible.
                g.fillEllipse(rightEnd.x - 3.0f, rightEnd.y - 3.0f, 6.0f, 6.0f);
                g.drawEllipse(leftEnd.x - 3.0f, leftEnd.y - 3.0f, 6.0f, 6.0f, 1.5f);
            }
        }

        // Check if there's a reason to show the grey dot:
        // - Flip is active (DSP position is mirrored from control position)
        // - Speed limiting is active
        // - OR tracking offset is non-zero
        // - OR LFO offset is non-zero
        // - OR a sampler is actively playing (always visible when playing)
        bool hasFlip = flipX || flipY;
        bool maxSpeedActive = static_cast<int>(parameters.getInputParam(inputIndex, "inputMaxSpeedActive")) != 0;
        bool hasOffset = (std::abs(offsetX) > 0.001f || std::abs(offsetY) > 0.001f);
        bool hasLFO = (std::abs(lfoOffsetX) > 0.001f || std::abs(lfoOffsetY) > 0.001f);
        bool hasReasonForDifference = hasFlip || maxSpeedActive || hasOffset || hasLFO || samplerPlaying;

        // Show grey dot if there's a reason AND actual difference,
        // OR unconditionally while a sampler is playing (mark sample activity at base pos too).
        float diffFromTarget = std::abs(greyDotX - posX) + std::abs(greyDotY - posY);
        if (hasReasonForDifference && (diffFromTarget > 0.01f || samplerPlaying))
        {
            auto compositePos = stageToScreen({ greyDotX, greyDotY });

            // Draw thin grey line from input to composite position
            g.setColour(juce::Colours::grey);
            g.drawLine(screenPos.x, screenPos.y, compositePos.x, compositePos.y, 1.0f);

            // Draw small grey circle at composite position (half the marker size)
            float compositeRadius = markerRadius * 0.5f;
            g.setColour(juce::Colours::grey);
            g.fillEllipse(compositePos.x - compositeRadius, compositePos.y - compositeRadius,
                          compositeRadius * 2, compositeRadius * 2);

            // Orange ring when a sampler is playing on this channel
            if (samplerPlaying)
            {
                const float us = WfsLookAndFeel::uiScale;
                const float ringRadius = compositeRadius * 1.6f;
                const float ringThickness = juce::jmax(1.2f, 1.5f * us);
                g.setColour(juce::Colours::orange);
                g.drawEllipse(compositePos.x - ringRadius, compositePos.y - ringRadius,
                              ringRadius * 2.0f, ringRadius * 2.0f, ringThickness);
            }

            // Draw number in the composite circle (white text for better visibility)
            {
                const float us = WfsLookAndFeel::uiScale;
                g.setColour(juce::Colours::white);
                g.setFont(juce::FontOptions().withHeight(juce::jmax(8.0f, 11.0f * us)).withStyle("Bold"));
                const int tw = static_cast<int>(juce::jmax(14.0f, 20.0f * us));
                const int th = static_cast<int>(juce::jmax(8.0f, 11.0f * us));
                g.drawText(juce::String(parameters.getValueTreeState().getInputChannelNumber(inputIndex)),
                           static_cast<int>(compositePos.x) - tw / 2,
                           static_cast<int>(compositePos.y) - th / 2,
                           tw, th, juce::Justification::centred);
            }
        }

        // Determine input state for color coding
        bool isTracked = isInputFullyTracked(inputIndex);
        int cluster = static_cast<int>(parameters.getInputParam(inputIndex, "inputCluster"));
        bool isReference = (cluster > 0) && (getClusterReferenceInput(cluster) == inputIndex);

        // Determine colors based on state
        juce::Colour outerColor;
        juce::Colour labelColor;

        if (isLocked)
        {
            outerColor = juce::Colours::lightgrey;
            labelColor = juce::Colours::red;
        }
        else if (isBeingDragged)
        {
            outerColor = juce::Colours::white;
            // Keep state-based label color when dragging
            if (isTracked && isReference)
                labelColor = juce::Colour(0xFFADFF2F);  // Yellow-green for tracked+reference
            else if (isTracked)
                labelColor = juce::Colour(0xFF00FF00);  // Green for tracked
            else if (isReference)
                labelColor = juce::Colours::yellow;     // Yellow for reference
            else
                labelColor = juce::Colours::white;
        }
        else
        {
            outerColor = WfsInputColour::resolveForSlot(parameters.getValueTreeState(), inputIndex);  // 1-based for color

            // Label color based on tracking/reference state
            if (isTracked && isReference)
                labelColor = juce::Colour(0xFFADFF2F);  // Yellow-green for tracked+reference
            else if (isTracked)
                labelColor = juce::Colour(0xFF00FF00);  // Lime green for tracked only
            else if (isReference)
                labelColor = juce::Colours::yellow;     // Yellow for reference only
            else
                labelColor = juce::Colours::white;      // White for normal
        }

        // Draw outer circle
        g.setColour(outerColor);
        g.fillEllipse(screenPos.x - markerRadius, screenPos.y - markerRadius,
                      markerRadius * 2, markerRadius * 2);

        // Draw inner black circle
        float innerRadius = markerRadius * innerRadiusRatio;
        g.setColour(juce::Colours::black);
        g.fillEllipse(screenPos.x - innerRadius, screenPos.y - innerRadius,
                      innerRadius * 2, innerRadius * 2);

        // Draw channel number
        {
            const float us = WfsLookAndFeel::uiScale;
            const int th = static_cast<int>(juce::jmax(8.0f, 12.0f * us));
            g.setColour(labelColor);
            g.setFont(juce::FontOptions().withHeight(juce::jmax(8.0f, 12.0f * us)).withStyle("Bold"));
            g.drawText(juce::String(parameters.getValueTreeState().getInputChannelNumber(inputIndex)),
                       static_cast<int>(screenPos.x) - static_cast<int>(markerRadius),
                       static_cast<int>(screenPos.y) - th / 2,
                       static_cast<int>(markerRadius * 2), th,
                       juce::Justification::centred);
        }

        // Draw height indicator triangle if Z != 0
        if (std::abs(targetZ) > 0.01f)
        {
            juce::Path triangle;
            float triSize = 5.0f;
            float triOffset = markerRadius + 4.0f;

            if (targetZ > 0)  // Above ground
            {
                triangle.addTriangle(screenPos.x, screenPos.y - triOffset - triSize,
                                     screenPos.x - triSize, screenPos.y - triOffset,
                                     screenPos.x + triSize, screenPos.y - triOffset);
            }
            else  // Below ground
            {
                triangle.addTriangle(screenPos.x, screenPos.y + triOffset + triSize,
                                     screenPos.x - triSize, screenPos.y + triOffset,
                                     screenPos.x + triSize, screenPos.y + triOffset);
            }

            g.setColour(ColorScheme::get().textPrimary);
            g.fillPath(triangle);
        }

        // Selection highlight
        if (isSelected)
        {
            g.setColour(juce::Colours::yellow);
            g.drawEllipse(screenPos.x - markerRadius - 3, screenPos.y - markerRadius - 3,
                          (markerRadius + 3) * 2, (markerRadius + 3) * 2, 2.0f);
        }

        // Level overlay - pulsing ring around input
        if (levelOverlayEnabled && getInputLevelDb)
        {
            float levelDb = getInputLevelDb(inputIndex);
            float normalized = normalizeLevelDb(levelDb);

            if (normalized > 0.01f)  // Only draw if there's signal
            {
                juce::Colour levelColor = levelToColor(levelDb);

                // Draw pulsing ring with radius that scales with level
                float ringRadius = markerRadius + 4.0f + normalized * 10.0f;
                g.setColour(levelColor.withAlpha(0.6f * normalized));
                g.drawEllipse(screenPos.x - ringRadius, screenPos.y - ringRadius,
                              ringRadius * 2, ringRadius * 2, 2.5f);

                // Draw second outer ring for louder signals
                if (normalized > 0.3f)
                {
                    float outerRingRadius = ringRadius + 4.0f;
                    g.setColour(levelColor.withAlpha(0.3f * normalized));
                    g.drawEllipse(screenPos.x - outerRingRadius, screenPos.y - outerRingRadius,
                                  outerRingRadius * 2, outerRingRadius * 2, 1.5f);
                }
            }
        }

        // Show coordinates when dragging
        if (isBeingDragged)
        {
            // Get coordinate mode and format accordingly
            int mode = static_cast<int>(parameters.getInputParam(inputIndex, "inputCoordinateMode"));
            auto coordMode = static_cast<WFSCoordinates::Mode>(mode);
            juce::String coordText = WFSCoordinates::formatCoordinate(coordMode, posX, posY, targetZ);

            // Color coding: yellow for Cartesian, light blue for Cylindrical, pink for Spherical
            juce::Colour coordColor;
            if (coordMode == WFSCoordinates::Mode::Cylindrical)
                coordColor = juce::Colour(0xFF87CEEB);  // Light blue
            else if (coordMode == WFSCoordinates::Mode::Spherical)
                coordColor = juce::Colour(0xFFFFB6C1);  // Light pink
            else
                coordColor = juce::Colours::yellow;     // Cartesian

            {
                const float us = WfsLookAndFeel::uiScale;
                g.setColour(coordColor);
                g.setFont(juce::jmax(7.0f, 10.0f * us));
                const int ctw = static_cast<int>(juce::jmax(80.0f, 120.0f * us));
                const int cth = static_cast<int>(juce::jmax(8.0f, 12.0f * us));
                const int gap = static_cast<int>(juce::jmax(3.0f, 5.0f * us));

                // Position text to the right or left depending on screen position
                if (screenPos.x < getWidth() / 2)
                    g.drawText(coordText, static_cast<int>(screenPos.x + markerRadius + gap),
                               static_cast<int>(screenPos.y) - cth / 2, ctw, cth, juce::Justification::left);
                else
                    g.drawText(coordText, static_cast<int>(screenPos.x - markerRadius - gap - ctw),
                               static_cast<int>(screenPos.y) - cth / 2, ctw, cth, juce::Justification::right);
            }
        }

        // Draw input name beneath marker
        juce::String inputName = parameters.getInputParam(inputIndex, "inputName").toString();
        if (inputName.isEmpty())
            inputName = "Input " + juce::String(parameters.getValueTreeState().getInputChannelNumber(inputIndex));

        {
            const float us = WfsLookAndFeel::uiScale;
            g.setColour(ColorScheme::get().textPrimary.withAlpha(0.8f));
            g.setFont(juce::jmax(7.0f, 9.0f * us));
            const int ntw = static_cast<int>(juce::jmax(55.0f, 80.0f * us));
            const int nth = static_cast<int>(juce::jmax(8.0f, 12.0f * us));
            g.drawText(inputName,
                       static_cast<int>(screenPos.x) - ntw / 2,
                       static_cast<int>(screenPos.y) + static_cast<int>(markerRadius) + 2,
                       ntw, nth, juce::Justification::centred);
        }
    }

    void drawSecondaryTouchFeedback(juce::Graphics& g)
    {
        for (const auto& [sourceIdx, secTouch] : activeSecondaryTouches)
        {
            // Get current touch position from activeTouches
            auto touchIt = activeTouches.find(sourceIdx);
            if (touchIt == activeTouches.end())
                continue;

            juce::Point<float> currentTouchPos = touchIt->second.currentPos;

            // Get current marker screen position (marker may have moved during drag)
            juce::Point<float> currentMarkerScreen = getSecondaryTouchMarkerScreenPos(secTouch);

            // Calculate the initial reference vector (from initial marker to initial touch)
            juce::Point<float> initialVector = secTouch.initialTouchScreenPos - secTouch.initialMarkerScreenPos;

            // Translate reference vector to current marker position
            juce::Point<float> referenceEndpoint = currentMarkerScreen + initialVector;

            // Draw grey reference line (initial vector translated to current marker position)
            g.setColour(juce::Colours::grey);
            g.drawLine(currentMarkerScreen.x, currentMarkerScreen.y,
                       referenceEndpoint.x, referenceEndpoint.y, 2.0f);

            // Draw small grey circle at reference endpoint
            g.fillEllipse(referenceEndpoint.x - 4, referenceEndpoint.y - 4, 8, 8);

            // Draw white active line (from current marker to current touch)
            g.setColour(juce::Colours::white);
            g.drawLine(currentMarkerScreen.x, currentMarkerScreen.y,
                       currentTouchPos.x, currentTouchPos.y, 2.0f);

            // Draw small white circle at current touch position
            g.fillEllipse(currentTouchPos.x - 5, currentTouchPos.y - 5, 10, 10);

            // Show Z and rotation values for input secondary touches
            if (secTouch.targetType == SecondaryTouchInfo::TargetType::InputZ ||
                secTouch.targetType == SecondaryTouchInfo::TargetType::InputRotation)
            {
                float currentZ;
                if (secTouch.targetType == SecondaryTouchInfo::TargetType::InputZ)
                    currentZ = static_cast<float>(parameters.getInputParam(secTouch.targetIndex, "inputOffsetZ"));
                else
                    currentZ = static_cast<float>(parameters.getInputParam(secTouch.targetIndex, "inputPositionZ"));

                int currentRotation = static_cast<int>(parameters.getInputParam(secTouch.targetIndex, "inputRotation"));

                juce::String displayText = "Z=" + juce::String(currentZ, 2) + "m  R="
                                         + juce::String(currentRotation) + juce::String(juce::CharPointer_UTF8("\xC2\xB0"));

                {
                    const float us = WfsLookAndFeel::uiScale;
                    g.setColour(juce::Colours::yellow);
                    g.setFont(juce::jmax(7.0f, 10.0f * us));
                    const int stw = static_cast<int>(juce::jmax(80.0f, 120.0f * us));
                    const int sth = static_cast<int>(juce::jmax(8.0f, 12.0f * us));
                    const int sGap = static_cast<int>(juce::jmax(5.0f, 8.0f * us));

                    // Position text near the initial contact point (grey circle)
                    // to avoid overlapping with coordinate text shown near the marker
                    if (referenceEndpoint.x < getWidth() / 2)
                        g.drawText(displayText, static_cast<int>(referenceEndpoint.x + sGap),
                                   static_cast<int>(referenceEndpoint.y) - sth / 2, stw, sth, juce::Justification::left);
                    else
                        g.drawText(displayText, static_cast<int>(referenceEndpoint.x - sGap - stw),
                                   static_cast<int>(referenceEndpoint.y) - sth / 2, stw, sth, juce::Justification::right);
                }
            }
        }
    }

    //==========================================================================
    // Hit Testing
    //==========================================================================

    int getInputAtPosition(juce::Point<float> screenPos) const
    {
        int numInputs = parameters.getNumInputChannels();
        float pickupRadius = markerRadius * 2.5f;  // Generous for touch targeting

        int bestIndex = -1;
        float bestDistance = pickupRadius + 1.0f;

        for (int i = 0; i < numInputs; ++i)
        {
            // Skip hidden inputs
            auto visibleVar = parameters.getInputParam(i, "inputMapVisible");
            bool visible = (visibleVar.isVoid() || static_cast<int>(visibleVar) != 0)
                         && static_cast<int>(parameters.getInputParam(i, "inputHiddenByCluster")) == 0;
            if (!visible)
                continue;

            // Skip locked inputs (can't be dragged)
            auto lockedVar = parameters.getInputParam(i, "inputMapLocked");
            bool isLocked = !lockedVar.isVoid() && static_cast<int>(lockedVar) != 0;
            if (isLocked)
                continue;

            // Get TARGET position from ValueTree (main marker is displayed here)
            float posX = static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
            float posY = static_cast<float>(parameters.getInputParam(i, "inputPositionY"));

            // Hit-test at raw position (no flip) - this is where the marker is drawn
            auto markerScreenPos = stageToScreen({ posX, posY });
            float distance = screenPos.getDistanceFrom(markerScreenPos);

            if (distance <= pickupRadius && distance < bestDistance)
            {
                bestDistance = distance;
                bestIndex = i;
            }
        }

        // The nearest is being moved at the other computer of a pair: the press
        // is for it and takes nothing, not the next marker along
        if (bestIndex >= 0 && inputsHeldElsewhere.count (bestIndex) != 0)
            return -1;

        return bestIndex;
    }

    juce::Point<float> getInputPosition(int inputIndex) const
    {
        float posX = static_cast<float>(parameters.getInputParam(inputIndex, "inputPositionX"));
        float posY = static_cast<float>(parameters.getInputParam(inputIndex, "inputPositionY"));
        return { posX, posY };
    }

    // Check if a screen position hits a barycenter marker
    // Returns cluster number (1-10) if hit, -1 if none
    int getBarycenterAtPosition(juce::Point<float> screenPos) const
    {
        int numInputs = parameters.getNumInputChannels();
        float pickupRadius = 10.0f * 2.5f;  // Generous for touch targeting

        int bestCluster = -1;
        float bestDistance = pickupRadius + 1.0f;

        for (int cluster = 1; cluster <= 10; ++cluster)
        {
            // Check if this cluster is in barycenter mode
            int refInput = getClusterReferenceInput(cluster);
            if (refInput >= 0)
                continue;  // Not barycenter mode

            // Collect ALL cluster members (regardless of visibility)
            std::vector<int> clusterMembers;
            for (int i = 0; i < numInputs; ++i)
            {
                int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                if (inputCluster == cluster)
                    clusterMembers.push_back(i);
            }

            // Need at least 2 total members for barycenter hit test
            if (clusterMembers.size() < 2)
                continue;

            // Calculate barycenter
            float sumX = 0, sumY = 0;
            for (int idx : clusterMembers)
            {
                sumX += static_cast<float>(parameters.getInputParam(idx, "inputPositionX"));
                sumY += static_cast<float>(parameters.getInputParam(idx, "inputPositionY"));
            }
            float n = static_cast<float>(clusterMembers.size());
            auto barycenterScreen = stageToScreen({ sumX / n, sumY / n });

            float distance = screenPos.getDistanceFrom(barycenterScreen);
            if (distance <= pickupRadius && distance < bestDistance)
            {
                bestDistance = distance;
                bestCluster = cluster;
            }
        }

        return bestCluster;
    }

    // Check if a screen position hits a cluster marker for First Input/Tracked mode
    // when the reference input is hidden.
    // Returns {cluster, refInput} or {-1, -1} if none.
    std::pair<int, int> getHiddenClusterRefAtPosition(juce::Point<float> screenPos) const
    {
        int numInputs = parameters.getNumInputChannels();
        float pickupRadius = 10.0f * 2.5f;  // Generous for touch targeting

        int bestCluster = -1;
        int bestRefInput = -1;
        float bestDistance = pickupRadius + 1.0f;

        for (int cluster = 1; cluster <= 10; ++cluster)
        {
            int refInput = getClusterReferenceInput(cluster);
            if (refInput < 0)
                continue;  // Barycenter mode - handled by getBarycenterAtPosition()

            // Check if reference input is hidden
            auto visibleVar = parameters.getInputParam(refInput, "inputMapVisible");
            bool refVisible = (visibleVar.isVoid() || static_cast<int>(visibleVar) != 0)
                            && static_cast<int>(parameters.getInputParam(refInput, "inputHiddenByCluster")) == 0;
            if (refVisible)
                continue;  // Visible inputs are hit-tested by getInputAtPosition()

            // Count total cluster members to verify it's a valid cluster
            int memberCount = 0;
            for (int i = 0; i < numInputs; ++i)
            {
                int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
                if (inputCluster == cluster)
                    memberCount++;
            }
            if (memberCount < 2)
                continue;

            // Get reference position
            float posX = static_cast<float>(parameters.getInputParam(refInput, "inputPositionX"));
            float posY = static_cast<float>(parameters.getInputParam(refInput, "inputPositionY"));
            auto markerScreen = stageToScreen({ posX, posY });

            float distance = screenPos.getDistanceFrom(markerScreen);
            if (distance <= pickupRadius && distance < bestDistance)
            {
                bestDistance = distance;
                bestCluster = cluster;
                bestRefInput = refInput;
            }
        }

        return { bestCluster, bestRefInput };
    }

    // Check if a screen position hits an output marker
    // Returns output index (0-based) if hit, -1 if none
    int getOutputAtPosition(juce::Point<float> screenPos) const
    {
        int numOutputs = parameters.getNumOutputChannels();
        float pickupRadius = markerRadius * 2.0f;  // Generous for touch targeting

        int bestIndex = -1;
        float bestDistance = pickupRadius + 1.0f;

        for (int i = 0; i < numOutputs; ++i)
        {
            // Check visibility
            int array = static_cast<int>(parameters.getOutputParam(i, "outputArray"));
            bool visible = true;
            if (array == 0)
            {
                auto val = parameters.getOutputParam(i, "outputMapVisible");
                visible = val.isVoid() || static_cast<int>(val) != 0;
            }
            else
            {
                auto val = parameters.getOutputParam(i, "outputArrayMapVisible");
                visible = val.isVoid() || static_cast<int>(val) != 0;
            }
            if (!visible || !parameters.getValueTreeState().isOutputEnabled(i))
                continue;

            float posX = static_cast<float>(parameters.getOutputParam(i, "outputPositionX"));
            float posY = static_cast<float>(parameters.getOutputParam(i, "outputPositionY"));
            auto markerScreenPos = stageToScreen({ posX, posY });

            float distance = screenPos.getDistanceFrom(markerScreenPos);
            if (distance <= pickupRadius && distance < bestDistance)
            {
                bestDistance = distance;
                bestIndex = i;
            }
        }

        return bestIndex;
    }

    // Check if a screen position hits a reverb marker
    // Returns reverb index (0-based) if hit, -1 if none
    int getReverbAtPosition(juce::Point<float> screenPos) const
    {
        // Check global reverb visibility toggle
        auto reverbsVisibleVar = parameters.getConfigParam("reverbsMapVisible");
        bool reverbsVisible = reverbsVisibleVar.isVoid() || static_cast<int>(reverbsVisibleVar) != 0;
        if (!reverbsVisible)
            return -1;

        int numReverbs = parameters.getNumReverbChannels();
        float pickupRadius = markerRadius * 2.0f;  // Generous for touch targeting

        int bestIndex = -1;
        float bestDistance = pickupRadius + 1.0f;

        for (int i = 0; i < numReverbs; ++i)
        {
            float posX = static_cast<float>(parameters.getReverbParam(i, "reverbPositionX"));
            float posY = static_cast<float>(parameters.getReverbParam(i, "reverbPositionY"));
            auto markerScreenPos = stageToScreen({ posX, posY });

            float distance = screenPos.getDistanceFrom(markerScreenPos);
            if (distance <= pickupRadius && distance < bestDistance)
            {
                bestDistance = distance;
                bestIndex = i;
            }
        }

        return bestIndex;
    }

    // Get barycenter position in stage coordinates for a cluster
    juce::Point<float> getClusterBarycenter(int clusterNum) const
    {
        int numInputs = parameters.getNumInputChannels();
        float sumX = 0, sumY = 0;
        int count = 0;

        for (int i = 0; i < numInputs; ++i)
        {
            int inputCluster = static_cast<int>(parameters.getInputParam(i, "inputCluster"));
            if (inputCluster == clusterNum)
            {
                sumX += static_cast<float>(parameters.getInputParam(i, "inputPositionX"));
                sumY += static_cast<float>(parameters.getInputParam(i, "inputPositionY"));
                count++;
            }
        }

        if (count > 0)
            return { sumX / count, sumY / count };
        return { 0.0f, 0.0f };
    }

    //==========================================================================
    // ValueTree::Listener
    //==========================================================================

    void valueTreePropertyChanged(juce::ValueTree& treeWhosePropertyHasChanged,
                                  const juce::Identifier& property) override
    {
        juce::ignoreUnused(property);
        if (MapShapesEditor::isShapeTree(treeWhosePropertyHasChanged))
            shapeEditor.markModelDirty();
        // Raise a flag; timerCallback paints at most once per tick. This used to
        // filter by ORIGIN, repainting only for MCP and Snapshot, on the premise
        // that the high-frequency origins "all have their own existing repaint
        // paths". They do not: the compensating repaints in MainComponent's timer
        // are each gated on something ANIMATING (speed limiter, AutomOtion, LFO,
        // level overlay), so an ordinary edit — a dial, an OSC write, a tablet
        // message, enabling Live Source Tamer — repainted the Map zero times, and
        // the operator had to nudge something before it would show.
        //
        // Filtering by origin was the wrong lever for the right worry. Coalescing
        // costs less than the old gate ever did: the four listened trees already
        // scope this to inputs/outputs/reverbs/config, a burst of 64 position
        // writes now costs ONE paint instead of 64, and an idle Map costs none.
        repaintCoalescer.arm();
    }

    void valueTreeChildAdded(juce::ValueTree& parentTree, juce::ValueTree& child) override
    {
        if (MapShapesEditor::isShapeTree(parentTree) || MapShapesEditor::isShapeTree(child))
            shapeEditor.markModelDirty();
        repaintCoalescer.arm();
    }

    void valueTreeChildRemoved(juce::ValueTree& parentTree, juce::ValueTree& child, int index) override
    {
        juce::ignoreUnused(index);
        // A drawn shape coming or going is not a channel: keep the selection.
        if (MapShapesEditor::isShapeTree(parentTree) || MapShapesEditor::isShapeTree(child))
            shapeEditor.markModelDirty();
        else
            clearSelection();  // Clear selection if channel removed
        repaintCoalescer.arm();
    }

    void valueTreeChildOrderChanged(juce::ValueTree& parentTree, int oldIndex, int newIndex) override
    {
        // The selection is a set of SLOTS and a drag-to-reorder changes which
        // channel occupies each one, so without remapping the ring stays on the
        // slot and silently adopts whichever channel moved into it — the same
        // slot-vs-number trap the rest of the reorder work exists to close. The
        // shift mirrors ValueTree::moveChild's own, so it matches the tree edit
        // that provoked it.
        if (parentTree == inputsTree && oldIndex != newIndex && !selectedInputs.empty())
        {
            std::set<int> remapped;
            for (int slot : selectedInputs)
            {
                if (slot == oldIndex)
                    remapped.insert(newIndex);
                else if (oldIndex < newIndex)
                    remapped.insert((slot > oldIndex && slot <= newIndex) ? slot - 1 : slot);
                else
                    remapped.insert((slot >= newIndex && slot < oldIndex) ? slot + 1 : slot);
            }
            selectedInputs = std::move(remapped);
            selectedInput = (selectedInputs.size() == 1) ? *selectedInputs.begin() : -1;
        }
        repaintCoalescer.arm();
    }

    void valueTreeParentChanged(juce::ValueTree& tree) override
    {
        juce::ignoreUnused(tree);
    }

    HelpCardButton mapHelpButton;
    HelpCard mapHelpCard;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MapTab)
};
