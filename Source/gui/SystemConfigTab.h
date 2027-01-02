#pragma once

#include <JuceHeader.h>
#include <set>
#include "../WfsParameters.h"
#include "TypedTextField.h"
#include "../Accessibility/TTSManager.h"
#include "../Localization/LocalizationManager.h"
#include "../Helpers/ExportFile.h"
#include "StatusBar.h"
#include "ColorScheme.h"
#include "ColorUtilities.h"
#include "SliderUIComponents.h"
#include "dials/WfsRotationDial.h"
#include "buttons/LongPressButton.h"
#include "ColumnFocusTraverser.h"
#include "../AppSettings.h"
#include "../WFSLogger.h"
#include "../Helpers/ImportFailedAlert.h"
#include "../Sampler/SamplerFileOps.h"
#include "../Network/OSCProtocolTypes.h"
#include "ScreenShareRendering.h"
#include "../../spatcore/controllers/lightpad/LightpadTypes.h"
#include "HelpCard.h"
#include "InputChannelListEditor.h"
#include "StoreGuard.h"
#include "ShowFilesCopy.h"
#include "ChannelOrderListEditor.h"
#include "ChannelIdentityGate.h"
#include "../Parameters/InputChannelDescription.h"
#include "LightpadArrangementOverlay.h"
#include "RefreshableComboBox.h"
#include "MessageBoxes.h"
#if WFS_GPU_NATIVE
 #include "../../spatcore/gpu/GpuDeviceManager.h"
#endif

#if JUCE_WINDOWS
    #include <winsock2.h>
    #include <ws2tcpip.h>
    #include <iphlpapi.h>
    #pragma comment(lib, "iphlpapi.lib")
    #pragma comment(lib, "ws2_32.lib")
#endif

//==============================================================================
// Custom Origin Preset Button - Front (broken rectangle with dot at bottom)
class OriginFrontButton : public juce::Button
{
public:
    OriginFrontButton() : juce::Button("Front") {}

    void paintButton(juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        // Background - use theme colors
        if (shouldDrawButtonAsDown)
            g.setColour(ColorScheme::get().buttonPressed);
        else if (shouldDrawButtonAsHighlighted)
            g.setColour(ColorScheme::get().buttonHover);
        else
            g.setColour(ColorScheme::get().buttonNormal);

        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        // Draw icon - broken rectangle (open at bottom) with dot at front center
        auto iconBounds = bounds.reduced(6.0f);
        float lineThickness = 2.0f;
        float gapSize = iconBounds.getWidth() * 0.55f;  // Wider gap in the middle of bottom edge

        g.setColour(ColorScheme::get().textPrimary);

        // Left side (full height)
        g.drawLine(iconBounds.getX(), iconBounds.getY(),
                   iconBounds.getX(), iconBounds.getBottom(), lineThickness);

        // Top (full width)
        g.drawLine(iconBounds.getX(), iconBounds.getY(),
                   iconBounds.getRight(), iconBounds.getY(), lineThickness);

        // Right side (full height)
        g.drawLine(iconBounds.getRight(), iconBounds.getY(),
                   iconBounds.getRight(), iconBounds.getBottom(), lineThickness);

        // Bottom left piece (partial - leaving gap in center)
        g.drawLine(iconBounds.getX(), iconBounds.getBottom(),
                   iconBounds.getCentreX() - gapSize * 0.5f, iconBounds.getBottom(), lineThickness);

        // Bottom right piece (partial - leaving gap in center)
        g.drawLine(iconBounds.getCentreX() + gapSize * 0.5f, iconBounds.getBottom(),
                   iconBounds.getRight(), iconBounds.getBottom(), lineThickness);

        // Dot at front center (positioned at the bottom edge, in the gap)
        float dotRadius = 2.5f;
        g.fillEllipse(iconBounds.getCentreX() - dotRadius,
                      iconBounds.getBottom() - dotRadius,
                      dotRadius * 2, dotRadius * 2);
    }
};

//==============================================================================
// Custom Origin Preset Button - Center Ground (complete rectangle with dot in center)
class OriginCenterGroundButton : public juce::Button
{
public:
    OriginCenterGroundButton() : juce::Button("Center Ground") {}

    void paintButton(juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        // Background - use theme colors
        if (shouldDrawButtonAsDown)
            g.setColour(ColorScheme::get().buttonPressed);
        else if (shouldDrawButtonAsHighlighted)
            g.setColour(ColorScheme::get().buttonHover);
        else
            g.setColour(ColorScheme::get().buttonNormal);

        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        // Draw icon - complete rectangle with dot in center
        auto iconBounds = bounds.reduced(6.0f);
        float lineThickness = 2.0f;

        g.setColour(ColorScheme::get().textPrimary);

        // Complete rectangle
        g.drawRect(iconBounds, lineThickness);

        // Dot in center
        float dotRadius = 2.5f;
        g.fillEllipse(iconBounds.getCentreX() - dotRadius,
                      iconBounds.getCentreY() - dotRadius,
                      dotRadius * 2, dotRadius * 2);
    }
};

//==============================================================================
// Custom Origin Preset Button - Center (3D cube with dot in center)
class OriginCenterButton : public juce::Button
{
public:
    OriginCenterButton() : juce::Button("Center") {}

    void paintButton(juce::Graphics& g, bool shouldDrawButtonAsHighlighted, bool shouldDrawButtonAsDown) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        // Background - use theme colors
        if (shouldDrawButtonAsDown)
            g.setColour(ColorScheme::get().buttonPressed);
        else if (shouldDrawButtonAsHighlighted)
            g.setColour(ColorScheme::get().buttonHover);
        else
            g.setColour(ColorScheme::get().buttonNormal);

        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        // Draw icon - 3D cube with dot in center
        auto iconBounds = bounds.reduced(6.0f);
        float lineThickness = 2.0f;
        float depth = iconBounds.getWidth() * 0.3f;  // Depth offset for 3D effect

        g.setColour(ColorScheme::get().textPrimary);

        // Front face (rectangle) - positioned at bottom-left
        auto frontFace = juce::Rectangle<float>(
            iconBounds.getX(),
            iconBounds.getY() + depth,
            iconBounds.getWidth() - depth,
            iconBounds.getHeight() - depth
        );
        g.drawRect(frontFace, lineThickness);

        // Back top-right corner position
        float backRight = iconBounds.getRight();
        float backTop = iconBounds.getY();

        // Top edge of back face
        g.drawLine(frontFace.getX() + depth, backTop, backRight, backTop, lineThickness);
        // Right edge of back face
        g.drawLine(backRight, backTop, backRight, frontFace.getBottom() - depth, lineThickness);

        // Connecting lines (front to back)
        g.drawLine(frontFace.getX(), frontFace.getY(), frontFace.getX() + depth, backTop, lineThickness);
        g.drawLine(frontFace.getRight(), frontFace.getY(), backRight, backTop, lineThickness);
        g.drawLine(frontFace.getRight(), frontFace.getBottom(), backRight, frontFace.getBottom() - depth, lineThickness);

        // Dot in center of cube (visual center)
        float dotRadius = 2.5f;
        float dotX = frontFace.getCentreX() + depth * 0.5f;
        float dotY = frontFace.getCentreY() - depth * 0.5f;
        g.fillEllipse(dotX - dotRadius, dotY - dotRadius, dotRadius * 2, dotRadius * 2);
    }
};

//==============================================================================
// Stage Reposition Button — Scale (arrows pointing outward from center)
class StageScaleButton : public LongPressButton
{
public:
    StageScaleButton() : LongPressButton(500) {}

    void paintButton(juce::Graphics& g, bool shouldHighlight, bool shouldBeDown) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        if (!isEnabled())
            g.setColour(ColorScheme::get().buttonNormal.withAlpha(0.4f));
        else if (shouldBeDown)
            g.setColour(ColorScheme::get().buttonPressed);
        else if (shouldHighlight)
            g.setColour(ColorScheme::get().buttonHover);
        else
            g.setColour(ColorScheme::get().buttonNormal);

        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        // Draw long-press progress if active
        drawLongPressOverlay(g, bounds);

        // Draw scale icon: 4 arrows pointing outward from center
        auto icon = bounds.reduced(6.0f);
        float cx = icon.getCentreX(), cy = icon.getCentreY();
        float len = icon.getWidth() * 0.35f;
        float arrow = 3.0f;
        float t = 1.5f;

        g.setColour(ColorScheme::get().textPrimary);

        // Draw 4 diagonal arrows from center
        for (int i = 0; i < 4; ++i)
        {
            float dx = (i % 2 == 0) ? -1.0f : 1.0f;
            float dy = (i < 2) ? -1.0f : 1.0f;
            float ex = cx + dx * len, ey = cy + dy * len;
            g.drawLine(cx + dx * 2.0f, cy + dy * 2.0f, ex, ey, t);
            // Arrowhead
            g.drawLine(ex, ey, ex - dx * arrow, ey, t);
            g.drawLine(ex, ey, ex, ey - dy * arrow, t);
        }
    }

private:
    void drawLongPressOverlay(juce::Graphics& g, juce::Rectangle<float> bounds)
    {
        if (isLongPressActive && !thresholdReached)
        {
            auto elapsed = (juce::Time::getCurrentTime() - pressStartTime).inMilliseconds();
            float progress = juce::jlimit(0.0f, 1.0f,
                static_cast<float>(elapsed) / static_cast<float>(getEffectiveDuration()));
            g.setColour(ColorScheme::get().accentBlue.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds.removeFromLeft(bounds.getWidth() * progress), 4.0f);
        }
        if (thresholdReached && isLongPressActive)
        {
            g.setColour(ColorScheme::get().accentGreen.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds, 4.0f);
        }
    }
};

//==============================================================================
// Stage Reposition Button — Fit (box with inward arrows)
class StageFitButton : public LongPressButton
{
public:
    StageFitButton() : LongPressButton(500) {}

    void paintButton(juce::Graphics& g, bool shouldHighlight, bool shouldBeDown) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        if (!isEnabled())
            g.setColour(ColorScheme::get().buttonNormal.withAlpha(0.4f));
        else if (shouldBeDown)
            g.setColour(ColorScheme::get().buttonPressed);
        else if (shouldHighlight)
            g.setColour(ColorScheme::get().buttonHover);
        else
            g.setColour(ColorScheme::get().buttonNormal);

        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        drawLongPressOverlay(g, bounds);

        // Draw fit icon: rectangle with 4 inward arrows
        auto icon = bounds.reduced(5.0f);
        float t = 1.5f;
        float arrow = 3.0f;

        g.setColour(ColorScheme::get().textPrimary);
        g.drawRect(icon, t);

        // Inward arrows from corners toward center
        float len = icon.getWidth() * 0.25f;

        for (int i = 0; i < 4; ++i)
        {
            float dx = (i % 2 == 0) ? -1.0f : 1.0f;
            float dy = (i < 2) ? -1.0f : 1.0f;
            float sx = (dx < 0) ? icon.getX() : icon.getRight();
            float sy = (dy < 0) ? icon.getY() : icon.getBottom();
            float ex = sx + dx * (-len);  // Toward center
            float ey = sy + dy * (-len);
            // Use center-pointing direction
            ex = sx - dx * len;
            ey = sy - dy * len;
            g.drawLine(sx, sy, ex, ey, t);
            // Arrowhead at the inward end
            g.drawLine(ex, ey, ex + dx * arrow, ey, t);
            g.drawLine(ex, ey, ex, ey + dy * arrow, t);
        }
    }

private:
    void drawLongPressOverlay(juce::Graphics& g, juce::Rectangle<float> bounds)
    {
        if (isLongPressActive && !thresholdReached)
        {
            auto elapsed = (juce::Time::getCurrentTime() - pressStartTime).inMilliseconds();
            float progress = juce::jlimit(0.0f, 1.0f,
                static_cast<float>(elapsed) / static_cast<float>(getEffectiveDuration()));
            g.setColour(ColorScheme::get().accentBlue.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds.removeFromLeft(bounds.getWidth() * progress), 4.0f);
        }
        if (thresholdReached && isLongPressActive)
        {
            g.setColour(ColorScheme::get().accentGreen.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds, 4.0f);
        }
    }
};

//==============================================================================
// Stage Reposition Button — Dismiss (X icon)
class StageDismissButton : public LongPressButton
{
public:
    StageDismissButton() : LongPressButton(500) {}

    void paintButton(juce::Graphics& g, bool shouldHighlight, bool shouldBeDown) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        if (!isEnabled())
            g.setColour(ColorScheme::get().buttonNormal.withAlpha(0.4f));
        else if (shouldBeDown)
            g.setColour(ColorScheme::get().buttonPressed);
        else if (shouldHighlight)
            g.setColour(ColorScheme::get().buttonHover);
        else
            g.setColour(ColorScheme::get().buttonNormal);

        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        drawLongPressOverlay(g, bounds);

        // Draw X icon
        auto icon = bounds.reduced(8.0f);
        float t = 2.0f;

        g.setColour(ColorScheme::get().textPrimary);
        g.drawLine(icon.getX(), icon.getY(), icon.getRight(), icon.getBottom(), t);
        g.drawLine(icon.getRight(), icon.getY(), icon.getX(), icon.getBottom(), t);
    }

private:
    void drawLongPressOverlay(juce::Graphics& g, juce::Rectangle<float> bounds)
    {
        if (isLongPressActive && !thresholdReached)
        {
            auto elapsed = (juce::Time::getCurrentTime() - pressStartTime).inMilliseconds();
            float progress = juce::jlimit(0.0f, 1.0f,
                static_cast<float>(elapsed) / static_cast<float>(getEffectiveDuration()));
            g.setColour(ColorScheme::get().accentBlue.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds.removeFromLeft(bounds.getWidth() * progress), 4.0f);
        }
        if (thresholdReached && isLongPressActive)
        {
            g.setColour(ColorScheme::get().accentGreen.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds, 4.0f);
        }
    }
};

//==============================================================================
// Origin Shift Button (horizontal arrows icon — shift/translate)
class OriginShiftButton : public LongPressButton
{
public:
    OriginShiftButton() : LongPressButton(500) {}

    void paintButton(juce::Graphics& g, bool shouldHighlight, bool shouldBeDown) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(2.0f);

        if (!isEnabled())
            g.setColour(ColorScheme::get().buttonNormal.withAlpha(0.4f));
        else if (shouldBeDown)
            g.setColour(ColorScheme::get().buttonPressed);
        else if (shouldHighlight)
            g.setColour(ColorScheme::get().buttonHover);
        else
            g.setColour(ColorScheme::get().buttonNormal);

        g.fillRoundedRectangle(bounds, 4.0f);
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 4.0f, 1.0f);

        drawLongPressOverlay(g, bounds);

        // Draw shift icon: horizontal double arrow (⇔)
        auto icon = bounds.reduced(6.0f);
        float cy = icon.getCentreY();
        float t = 1.5f;
        float arrow = 3.0f;

        g.setColour(ColorScheme::get().textPrimary);

        // Horizontal line
        g.drawLine(icon.getX(), cy, icon.getRight(), cy, t);
        // Left arrowhead
        g.drawLine(icon.getX(), cy, icon.getX() + arrow, cy - arrow, t);
        g.drawLine(icon.getX(), cy, icon.getX() + arrow, cy + arrow, t);
        // Right arrowhead
        g.drawLine(icon.getRight(), cy, icon.getRight() - arrow, cy - arrow, t);
        g.drawLine(icon.getRight(), cy, icon.getRight() - arrow, cy + arrow, t);
    }

private:
    void drawLongPressOverlay(juce::Graphics& g, juce::Rectangle<float> bounds)
    {
        if (isLongPressActive && !thresholdReached)
        {
            auto elapsed = (juce::Time::getCurrentTime() - pressStartTime).inMilliseconds();
            float progress = juce::jlimit(0.0f, 1.0f,
                static_cast<float>(elapsed) / static_cast<float>(getEffectiveDuration()));
            g.setColour(ColorScheme::get().accentBlue.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds.removeFromLeft(bounds.getWidth() * progress), 4.0f);
        }
        if (thresholdReached && isLongPressActive)
        {
            g.setColour(ColorScheme::get().accentGreen.withAlpha(0.5f));
            g.fillRoundedRectangle(bounds, 4.0f);
        }
    }
};

/**
 * System Configuration Tab Component
 * Contains all system-level configuration:
 * - Show (name, location)
 * - I/O (input/output/reverb channels, audio interface, processing toggle)
 * - Stage (dimensions, origin, speed of sound, temperature)
 * - Master Section (level, latency, Haas effect)
 * - Network (IP, ports, targets/servers)
 * - ADM-OSC (offset, scale, flip)
 * - Tracking (protocol, port, offset, scale, flip)
 * - Store/Reload (save/load buttons)
 */
class SystemConfigTab : public juce::Component,
                        private juce::ValueTree::Listener,
                        private juce::TextEditor::Listener,
                        private juce::Timer,   // live head-tracker attitude readout
                        public ColorScheme::Manager::Listener,
                        public HelpCardProvider
{
public:
    // Callback types for notifying MainComponent of changes
    using ProcessingCallback = std::function<void(bool enabled)>;
    // Carries no counts: the receiver reads every family's count from the
    // parameter tree, which is where this tab read them from anyway.
    using ChannelCountCallback = std::function<void()>;
    using AlgorithmCallback = std::function<void(int algorithmId)>;
    using GpuDepthCallback = std::function<void(int depthBlocks)>;
    using AudioInterfaceCallback = std::function<void()>;
    using ConfigReloadedCallback = std::function<void()>;
    using DialsAndButtonsCallback = std::function<void(int deviceIndex)>;  // 0=Off, 1=SD+, 2=QK
    using PositionControlCallback = std::function<void(int deviceIndex)>;  // 0=Off, 1=SpaceMouse, 2=Joystick, 3=GamePad
    using SamplerCallback = std::function<void(bool enabled)>;
    using LightpadSplitCallback = std::function<void(int padIndex, bool split)>;
    using BinauralCallback = std::function<void(bool enabled)>;
    using GettingStartedCallback = std::function<void()>;

    SystemConfigTab(WfsParameters& params)
        : parameters(params)
    {
        // Initialize project folder from saved config
        projectFolder = parameters.getFileManager().getProjectFolder();

        // This tab wants keyboard focus to prevent auto-focus on first TextEditor
        setWantsKeyboardFocus(true);
        setFocusContainerType(FocusContainerType::keyboardFocusContainer);

        // Show Section
        addAndMakeVisible(showNameLabel);
        showNameLabel.setText(LOC("systemConfig.labels.showName"), juce::dontSendNotification);
        addAndMakeVisible(showNameEditor);
        // (showNameEditor uses default border)

        addAndMakeVisible(showLocationLabel);
        showLocationLabel.setText(LOC("systemConfig.labels.showLocation"), juce::dontSendNotification);
        addAndMakeVisible(showLocationEditor);
        // (showLocationEditor uses default border)

        // I/O Section — global mono/stereo counts (stable-number model:
        // raising a count APPENDS channels after the last one, lowering it
        // removes the HIGHEST-NUMBERED channel of that type; numbers never
        // shift). Arrangement (interleaving) is done by drag in the channel
        // order dialog; a channel's type is fixed at creation.
        addAndMakeVisible(inputChannelsLabel);
        inputChannelsLabel.setText(LOC("systemConfig.labels.inputChannels"), juce::dontSendNotification);
        addAndMakeVisible(inputChannelsEditor);
        // (inputChannelsEditor uses default border)
        addAndMakeVisible(stereoChannelsLabel);
        stereoChannelsLabel.setText(LOC("systemConfig.labels.stereoInputs"), juce::dontSendNotification);
        addAndMakeVisible(stereoChannelsEditor);
        addAndMakeVisible(editChannelsButton);
        editChannelsButton.setButtonText(LOC("systemConfig.channelList.edit"));
        editChannelsButton.onClick = [this] { openChannelListEditor(); };
        // Render-source total: visible only when stereo-pair channels claim
        // derived slice slots, so the renderer budget consumption is visible
        // (handoff doc §6). Fed by MainComponent::recomputeRenderSourceCount().
        addAndMakeVisible(renderSourceTotalLabel);
        renderSourceTotalLabel.setAlpha(0.7f);

        addAndMakeVisible(outputChannelsLabel);
        outputChannelsLabel.setText(LOC("systemConfig.labels.outputChannels"), juce::dontSendNotification);
        addAndMakeVisible(outputChannelsEditor);
        // (outputChannelsEditor uses default border)
        addAndMakeVisible(editOutputsButton);
        editOutputsButton.setButtonText(LOC("systemConfig.channelList.edit"));
        editOutputsButton.onClick = [this] { showListEditor(new ChannelOrderListEditor(outputFamily()), LOC("systemConfig.outputList.title")); };

        addAndMakeVisible(reverbChannelsLabel);
        reverbChannelsLabel.setText(LOC("systemConfig.labels.reverbChannels"), juce::dontSendNotification);
        addAndMakeVisible(reverbChannelsEditor);
        // (reverbChannelsEditor uses default border)

        addAndMakeVisible(effectChannelsLabel);
        effectChannelsLabel.setText(LOC("systemConfig.labels.effectChannels"), juce::dontSendNotification);
        addAndMakeVisible(effectChannelsEditor);
        // (effectChannelsEditor uses default border)
        addAndMakeVisible(editEffectsButton);
        editEffectsButton.setButtonText(LOC("systemConfig.channelList.edit"));
        editEffectsButton.onClick = [this] { showListEditor(new ChannelOrderListEditor(effectFamily()), LOC("systemConfig.effectList.title")); };

        addAndMakeVisible(gettingStartedButton);
        gettingStartedButton.setButtonText(LOC("wizard.buttons.gettingStarted"));
        gettingStartedButton.onClick = [this]() {
            if (onGettingStartedRequested)
                onGettingStartedRequested();
        };

        addAndMakeVisible(audioPatchingButton);
        audioPatchingButton.setButtonText(LOC("systemConfig.buttons.audioPatch"));
        audioPatchingButton.onClick = [this]() {
            if (onAudioInterfaceWindowRequested)
                onAudioInterfaceWindowRequested();
        };

        // Algorithm selector
        addAndMakeVisible(algorithmLabel);
        algorithmLabel.setText(LOC("systemConfig.labels.algorithm"), juce::dontSendNotification);

        addAndMakeVisible(algorithmSelector);
        populateAlgorithmSelector();
        algorithmSelector.onChange = [this]() {
            // The combo id is internal; we persist the stable (algoId 1-4 +
            // deviceId) pair so the rest of the app is unchanged.
            const AlgoEntry* e = findAlgoEntry (algorithmSelector.getSelectedId());
            const int algoId = e ? e->algoId : 1;
            parameters.setConfigParam("ProcessingAlgorithm", algoId);
            parameters.setConfigParam("ProcessingAlgorithmDevice", e ? e->deviceId : juce::String("cpu"));
#if WFS_GPU_NATIVE
            updateGpuDepthVisibility();
#endif
            if (onAlgorithmChanged)
                onAlgorithmChanged(algoId);
            // TTS: Announce selection change
            TTSManager::getInstance().announceValueChange("Algorithm", algorithmSelector.getText());
        };

        addAndMakeVisible(processingButton);
        processingButton.setButtonText(LOC("systemConfig.buttons.processingOff"));
        processingButton.onLongPress = [this]() { toggleProcessing(); };

#if WFS_GPU_NATIVE
        // GPU async pipeline depth (blocks). Latency = depth x buffer/sr,
        // pre-subtracted from WFS delays; applies live while running.
        addAndMakeVisible(gpuDepthLabel);
        gpuDepthLabel.setText(LOC("systemConfig.labels.gpuPipelineDepth"), juce::dontSendNotification);

        addAndMakeVisible(gpuDepthSelector);
        for (int d = 1; d <= 8; ++d)
            gpuDepthSelector.addItem(juce::String(d) + " " + LOC("systemConfig.labels.gpuPipelineBlocks"), d);
        gpuDepthSelector.setSelectedId(4, juce::dontSendNotification);
        gpuDepthSelector.onChange = [this]() {
            int depth = gpuDepthSelector.getSelectedId();
            parameters.setConfigParam("GpuPipelineDepth", depth);
            if (onGpuDepthChanged)
                onGpuDepthChanged(depth);
            TTSManager::getInstance().announceValueChange("GPU pipeline depth", gpuDepthSelector.getText());
        };
        updateGpuDepthVisibility(); // hidden unless the Metal algorithm is selected
#endif

        addAndMakeVisible(soloModeButton);
        updateSoloModeButtonText();
        soloModeButton.onClick = [this]() { toggleSoloMode(); };

        // Stage Section
        addAndMakeVisible(stageShapeLabel);
        stageShapeLabel.setText(LOC("systemConfig.labels.stageShape"), juce::dontSendNotification);
        addAndMakeVisible(stageShapeSelector);
        stageShapeSelector.addItem(LOC("systemConfig.stageShapes.box"), 1);
        stageShapeSelector.addItem(LOC("systemConfig.stageShapes.cylinder"), 2);
        stageShapeSelector.addItem(LOC("systemConfig.stageShapes.dome"), 3);
        stageShapeSelector.setSelectedId(1, juce::dontSendNotification);
        stageShapeSelector.onChange = [this]() {
            onStageShapeChanged();
            // TTS: Announce selection change
            TTSManager::getInstance().announceValueChange("Stage Shape", stageShapeSelector.getText());
        };

        addAndMakeVisible(stageWidthLabel);
        stageWidthLabel.setText(LOC("systemConfig.labels.stageWidth"), juce::dontSendNotification);
        addAndMakeVisible(stageWidthEditor);
        addAndMakeVisible(stageWidthUnitLabel);
        stageWidthUnitLabel.setText(LOC("units.meters"), juce::dontSendNotification);

        addAndMakeVisible(stageDepthLabel);
        stageDepthLabel.setText(LOC("systemConfig.labels.stageDepth"), juce::dontSendNotification);
        addAndMakeVisible(stageDepthEditor);
        addAndMakeVisible(stageDepthUnitLabel);
        stageDepthUnitLabel.setText(LOC("units.meters"), juce::dontSendNotification);

        addAndMakeVisible(stageHeightLabel);
        stageHeightLabel.setText(LOC("systemConfig.labels.stageHeight"), juce::dontSendNotification);
        addAndMakeVisible(stageHeightEditor);
        addAndMakeVisible(stageHeightUnitLabel);
        stageHeightUnitLabel.setText(LOC("units.meters"), juce::dontSendNotification);

        addAndMakeVisible(stageDiameterLabel);
        stageDiameterLabel.setText(LOC("systemConfig.labels.stageDiameter"), juce::dontSendNotification);
        addAndMakeVisible(stageDiameterEditor);
        addAndMakeVisible(stageDiameterUnitLabel);
        stageDiameterUnitLabel.setText(LOC("units.meters"), juce::dontSendNotification);

        addAndMakeVisible(domeElevationLabel);
        domeElevationLabel.setText(LOC("systemConfig.labels.domeElevation"), juce::dontSendNotification);
        addAndMakeVisible(domeElevationEditor);
        addAndMakeVisible(domeElevationUnitLabel);
        domeElevationUnitLabel.setText(LOC("units.degrees"), juce::dontSendNotification);

        addAndMakeVisible(stageOriginWidthLabel);
        stageOriginWidthLabel.setText(LOC("systemConfig.labels.originWidth"), juce::dontSendNotification);
        addAndMakeVisible(stageOriginWidthEditor);
        addAndMakeVisible(stageOriginWidthUnitLabel);
        stageOriginWidthUnitLabel.setText(LOC("units.meters"), juce::dontSendNotification);

        addAndMakeVisible(stageOriginDepthLabel);
        stageOriginDepthLabel.setText(LOC("systemConfig.labels.originDepth"), juce::dontSendNotification);
        addAndMakeVisible(stageOriginDepthEditor);
        addAndMakeVisible(stageOriginDepthUnitLabel);
        stageOriginDepthUnitLabel.setText(LOC("units.meters"), juce::dontSendNotification);

        addAndMakeVisible(stageOriginHeightLabel);
        stageOriginHeightLabel.setText(LOC("systemConfig.labels.originHeight"), juce::dontSendNotification);
        addAndMakeVisible(stageOriginHeightEditor);
        addAndMakeVisible(stageOriginHeightUnitLabel);
        stageOriginHeightUnitLabel.setText(LOC("units.meters"), juce::dontSendNotification);

        // Origin preset buttons (custom drawn icons)
        addAndMakeVisible(originFrontButton);
        originFrontButton.onClick = [this]() { setOriginToFront(); };

        addAndMakeVisible(originCenterGroundButton);
        originCenterGroundButton.onClick = [this]() { setOriginToCenterGround(); };

        addAndMakeVisible(originCenterButton);
        originCenterButton.onClick = [this]() { setOriginToCenter(); };

        // Stage reposition buttons (hidden until stage geometry changes while
        // positions are user-owned — Map tab visited or a position edited)
        addChildComponent(stageScaleButton);
        stageScaleButton.onLongPress = [this]() {
            parameters.getValueTreeState().scaleAllInputPositions(
                prevStageWidth, prevStageDepth, prevStageHeight,
                stageOrigin.w, stageOrigin.d, stageOrigin.h);
            hideStageRepositionButtons();
            hideOriginShiftButtons (0);     // the scale took the inputs to the new origin too
        };

        addChildComponent(stageFitButton);
        stageFitButton.onLongPress = [this]() {
            parameters.getValueTreeState().fitAllInputPositionsToStage();
            hideStageRepositionButtons();
            hideOriginShiftButtons (0);
        };

        addChildComponent(stageDismissButton);
        stageDismissButton.onLongPress = [this]() {
            hideStageRepositionButtons();
        };

        // Origin shift buttons (next to I/O channel counts)
        addChildComponent(inputShiftButton);
        inputShiftButton.onLongPress = [this]() {
            const auto moved = originMovedSince (shiftOrigin[0]);
            parameters.getValueTreeState().shiftAllInputPositions (-moved.w, -moved.d, -moved.h);
            hideOriginShiftButtons (0);
        };
        addChildComponent(inputShiftDismissButton);
        inputShiftDismissButton.onLongPress = [this]() { hideOriginShiftButtons (0); };

        addChildComponent(outputShiftButton);
        outputShiftButton.onLongPress = [this]() {
            const auto moved = originMovedSince (shiftOrigin[1]);
            parameters.getValueTreeState().shiftAllOutputPositions (-moved.w, -moved.d, -moved.h);
            hideOriginShiftButtons (1);
        };
        addChildComponent(outputShiftDismissButton);
        outputShiftDismissButton.onLongPress = [this]() { hideOriginShiftButtons (1); };

        addChildComponent(reverbShiftButton);
        reverbShiftButton.onLongPress = [this]() {
            const auto moved = originMovedSince (shiftOrigin[2]);
            parameters.getValueTreeState().shiftAllReverbPositions (-moved.w, -moved.d, -moved.h);
            hideOriginShiftButtons (2);
        };
        addChildComponent(reverbShiftDismissButton);
        reverbShiftDismissButton.onLongPress = [this]() { hideOriginShiftButtons (2); };

        // Snapshot initial stage dimensions
        snapshotStageAndOrigins();

        addAndMakeVisible(speedOfSoundLabel);
        speedOfSoundLabel.setText(LOC("systemConfig.labels.speedOfSound"), juce::dontSendNotification);
        addAndMakeVisible(speedOfSoundEditor);
        addAndMakeVisible(speedOfSoundUnitLabel);
        speedOfSoundUnitLabel.setText(LOC("units.metersPerSecond"), juce::dontSendNotification);

        addAndMakeVisible(temperatureLabel);
        temperatureLabel.setText(LOC("systemConfig.labels.temperature"), juce::dontSendNotification);
        addAndMakeVisible(temperatureEditor);
        addAndMakeVisible(temperatureUnitLabel);
        temperatureUnitLabel.setText(LOC("units.celsius"), juce::dontSendNotification);

        // Master Section
        addAndMakeVisible(masterLevelLabel);
        masterLevelLabel.setText(LOC("systemConfig.labels.masterLevel"), juce::dontSendNotification);
        addAndMakeVisible(masterLevelEditor);
        addAndMakeVisible(masterLevelUnitLabel);
        masterLevelUnitLabel.setText(LOC("units.decibels"), juce::dontSendNotification);

        addAndMakeVisible(systemLatencyLabel);
        systemLatencyLabel.setText(LOC("systemConfig.labels.systemLatency"), juce::dontSendNotification);
        addAndMakeVisible(systemLatencyEditor);
        addAndMakeVisible(systemLatencyUnitLabel);
        systemLatencyUnitLabel.setText(LOC("units.milliseconds"), juce::dontSendNotification);

        addAndMakeVisible(haasEffectLabel);
        haasEffectLabel.setText(LOC("systemConfig.labels.haasEffect"), juce::dontSendNotification);
        addAndMakeVisible(haasEffectEditor);
        addAndMakeVisible(haasEffectUnitLabel);
        haasEffectUnitLabel.setText(LOC("units.milliseconds"), juce::dontSendNotification);

        // UI Section - Color Scheme
        addAndMakeVisible(colorSchemeLabel);
        colorSchemeLabel.setText(LOC("systemConfig.labels.colorScheme"), juce::dontSendNotification);

        addAndMakeVisible(colorSchemeSelector);
        colorSchemeSelector.addItem(LOC("systemConfig.colorSchemes.default"), 1);
        colorSchemeSelector.addItem(LOC("systemConfig.colorSchemes.black"), 2);
        colorSchemeSelector.addItem(LOC("systemConfig.colorSchemes.light"), 3);
        colorSchemeSelector.setSelectedId(ColorScheme::getThemeIndex() + 1, juce::dontSendNotification);
        colorSchemeSelector.onChange = [this]() {
            int schemeIndex = colorSchemeSelector.getSelectedId() - 1;  // Convert to 0-based
            ColorScheme::Manager::getInstance().setTheme(schemeIndex);
            parameters.setConfigParam("ColorScheme", schemeIndex);
            // TTS: Announce selection change
            TTSManager::getInstance().announceValueChange("Color Scheme", colorSchemeSelector.getText());
        };

        // Quick Long Press toggle
        addAndMakeVisible(quickLongPressLabel);
        quickLongPressLabel.setText(LOC("systemConfig.labels.quickLongPress"), juce::dontSendNotification);
        addAndMakeVisible(quickLongPressToggle);
        quickLongPressToggle.setClickingTogglesState(true);
        quickLongPressToggle.setToggleState(LongPressButton::isShortMode(), juce::dontSendNotification);
        updateQuickLongPressText();
        quickLongPressToggle.onClick = [this]() {
            bool enabled = quickLongPressToggle.getToggleState();
            LongPressButton::setShortMode(enabled);
            updateQuickLongPressText();
            if (onQuickLongPressChanged)
                onQuickLongPressChanged(enabled);
        };

        // Screen Rendering toggle: Accelerated (GPU) or Compatible (CPU, which
        // single-window screen sharing can capture). Windows only, Accelerated
        // at every launch.
        addChildComponent(screenRenderingLabel);
        screenRenderingLabel.setText(LOC("systemConfig.labels.screenRendering"), juce::dontSendNotification);
        addChildComponent(screenRenderingToggle);
        screenRenderingToggle.setClickingTogglesState(true);
        screenRenderingToggle.setToggleState(ScreenShareRendering::isOn(), juce::dontSendNotification);
        updateScreenRenderingText();
        screenRenderingLabel.setVisible(ScreenShareRendering::isSupported());
        screenRenderingToggle.setVisible(ScreenShareRendering::isSupported());

       #if JUCE_MAC
        // macOS takes the Windows-only Screen Rendering row for its USB touch
        // screens: which display each one covers, set up in their own window.
        addAndMakeVisible(touchScreensLabel);
        touchScreensLabel.setText(LOC("systemConfig.labels.touchScreens"), juce::dontSendNotification);
        addAndMakeVisible(touchScreensButton);
        touchScreensButton.setButtonText(LOC("systemConfig.buttons.touchScreensSetup"));
        touchScreensButton.onClick = [this]() {
            if (onTouchScreensRequested)
                onTouchScreensRequested();
        };
       #endif
        screenRenderingToggle.onClick = [this]() {
            bool enabled = screenRenderingToggle.getToggleState();
            ScreenShareRendering::setOn(enabled);
            updateScreenRenderingText();
            WFSLogger::getInstance().logInfo(juce::String("Screen Rendering: ")
                                             + (enabled ? "Compatible (software renderer)"
                                                        : "Accelerated (GPU renderer)"));
        };

        // Language selector
        addAndMakeVisible(languageLabel);
        languageLabel.setText(LOC("systemConfig.labels.language"), juce::dontSendNotification);

        addAndMakeVisible(languageSelector);
        addChildComponent(languageRestartCard);
        populateLanguageSelector();
        languageSelector.onChange = [this]() {
            int selectedIdx = languageSelector.getSelectedId() - 1;
            if (selectedIdx >= 0 && selectedIdx < availableLanguages.size())
            {
                juce::String locale = availableLanguages[selectedIdx];
                // Preserve the current translation tier across a language change.
                if (LocalizationManager::getInstance().loadLanguage(locale, LocalizationManager::getInstance().getCurrentTier()))
                {
                    // Save language to app settings (not project settings)
                    juce::PropertiesFile::Options options;
                    options.applicationName = "WFS-DIY";
                    options.filenameSuffix = ".settings";
                    options.osxLibrarySubFolder = "Application Support";
                    options.folderName = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                                            .getChildFile("WFS-DIY").getFullPathName();
                    juce::PropertiesFile props(options);
                    props.setValue("language", locale);
                    props.saveIfNeeded();

                    if (statusBar != nullptr)
                        statusBar->showTemporaryMessage(
                            LocalizationManager::getInstance().get("systemConfig.messages.languageChanged",
                                {{"language", languageSelector.getText()}}), 3000);

                    // Show restart popup in the newly selected language
                    languageRestartCard.setContent(
                        LOC("systemConfig.messages.restartTitle"),
                        LOC("systemConfig.messages.restartBody"));
                    resized();
                    languageRestartCard.show();

                    // TTS: Announce selection change
                    TTSManager::getInstance().announceValueChange("Language", languageSelector.getText());

                    // Refresh the tier control's enabled state (no-op for English)
                    // and its choices, which follow the language at once
                    updateTranslationTierEnabled();
                    updateTranslationTierTexts();
                }
            }
        };

        // Translation tier selector (how much of the UI is translated)
        addAndMakeVisible(translationTierLabel);
        translationTierLabel.setText(LOC("systemConfig.labels.translationTier"), juce::dontSendNotification);

        addAndMakeVisible(translationTierSelector);
        // Choices from the Full-tier file, see updateTranslationTierTexts()
        translationTierSelector.addItem(LocalizationManager::getInstance().getFullTier("systemConfig.translationTiers.minimal"), 1);
        translationTierSelector.addItem(LocalizationManager::getInstance().getFullTier("systemConfig.translationTiers.full"), 2);
        translationTierSelector.setSelectedId(
            LocalizationManager::getInstance().getCurrentTier() == LocalizationManager::TranslationTier::Full ? 2 : 1,
            juce::dontSendNotification);
        updateTranslationTierEnabled();
        translationTierSelector.onChange = [this]() {
            auto& locMgr = LocalizationManager::getInstance();
            auto tier = translationTierSelector.getSelectedId() == 2
                ? LocalizationManager::TranslationTier::Full
                : LocalizationManager::TranslationTier::Minimal;
            if (locMgr.loadLanguage(locMgr.getCurrentLocale(), tier))
            {
                // Save tier to app settings (same file as the language preference)
                juce::PropertiesFile::Options options;
                options.applicationName = "WFS-DIY";
                options.filenameSuffix = ".settings";
                options.osxLibrarySubFolder = "Application Support";
                options.folderName = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory)
                                        .getChildFile("WFS-DIY").getFullPathName();
                juce::PropertiesFile props(options);
                props.setValue("translationTier", LocalizationManager::tierToString(tier));
                props.saveIfNeeded();

                if (statusBar != nullptr)
                    statusBar->showTemporaryMessage(
                        locMgr.getFullTier("systemConfig.messages.translationTierChanged",
                            {{"tier", translationTierSelector.getText()}}), 3000);

                // Show restart popup (some UI strings are cached at construction)
                languageRestartCard.setContent(
                    LOC("systemConfig.messages.restartTitle"),
                    LOC("systemConfig.messages.restartBody"));
                resized();
                languageRestartCard.show();

                // TTS: Announce selection change
                TTSManager::getInstance().announceValueChange("Translation", translationTierSelector.getText());
            }
        };

        // Dials and Buttons device selector
        addAndMakeVisible (dialsAndButtonsLabel);
        dialsAndButtonsLabel.setText (LOC ("systemConfig.labels.dialsAndButtons"), juce::dontSendNotification);
        addAndMakeVisible (dialsAndButtonsSelector);
        dialsAndButtonsSelector.addItem (LOC ("systemConfig.devices.off"), 1);
        dialsAndButtonsSelector.addItem ("Stream Deck+", 2);
        dialsAndButtonsSelector.onChange = [this]()
        {
            if (isLoadingParameters) return;
            int deviceIndex = dialsAndButtonsSelector.getSelectedId() - 1;  // 0=Off, 1=SD+
            parameters.setConfigParam ("DialsAndButtonsDevice", deviceIndex);
            if (onDialsAndButtonsChanged)
                onDialsAndButtonsChanged (deviceIndex);
        };

        // Position Control device selector
        addAndMakeVisible (positionControlLabel);
        positionControlLabel.setText (LOC ("systemConfig.labels.positionControl"), juce::dontSendNotification);
        addAndMakeVisible (positionControlSelector);
        positionControlSelector.addItem (LOC ("systemConfig.devices.off"), 1);
        positionControlSelector.addItem ("Space Mouse", 2);
        positionControlSelector.addItem ("Joystick", 3);
        positionControlSelector.addItem ("Game Pad", 4);
        positionControlSelector.setItemEnabled (3, false);  // Not yet implemented
        positionControlSelector.setItemEnabled (4, false);  // Not yet implemented
        positionControlSelector.onChange = [this]()
        {
            if (isLoadingParameters) return;
            int deviceIndex = positionControlSelector.getSelectedId() - 1;  // 0=Off, 1=SpaceMouse, ...
            parameters.setConfigParam ("PositionControlDevice", deviceIndex);
            if (onPositionControlChanged)
                onPositionControlChanged (deviceIndex);
        };

        // Sampler controller selector (fused: Off / Lightpad / Remote)
        addAndMakeVisible (samplerLabel);
        samplerLabel.setText (LOC ("systemConfig.labels.sampler"), juce::dontSendNotification);
        addAndMakeVisible (controllerModeSelector);
        controllerModeSelector.addItem (LOC ("systemConfig.controller.off"), 1);
        controllerModeSelector.addItem (LOC ("systemConfig.controller.lightpad"), 2);
        controllerModeSelector.addItem (LOC ("systemConfig.controller.remote"), 3);
        controllerModeSelector.setSelectedId (1, juce::dontSendNotification);
        controllerModeSelector.onChange = [this]()
        {
            if (isLoadingParameters) return;
            int mode = controllerModeSelector.getSelectedId() - 1;  // 0-based
            bool enabled = (mode > 0);
            parameters.setConfigParam ("SamplerEnabled", enabled);
            parameters.setConfigParam ("SamplerControllerMode", mode);
            updateControllerSetupButton();
            if (onSamplerEnabledChanged)
                onSamplerEnabledChanged (enabled);
            if (onSamplerControllerModeChanged)
                onSamplerControllerModeChanged (mode);
            resized();
        };

        // Lightpad arrangement button
        lightpadArrangementButton.setButtonText(LOC("systemConfig.buttons.setup"));
        lightpadArrangementButton.onClick = [this] { showLightpadArrangementOverlay(); };
        lightpadArrangementButton.setVisible (false);
        addChildComponent (lightpadArrangementButton);

        // Remote pad setup button
        remotePadSetupButton.setButtonText(LOC("systemConfig.buttons.setup"));
        remotePadSetupButton.onClick = [this] { showRemotePadSetupOverlay(); };
        remotePadSetupButton.setVisible (false);
        addChildComponent (remotePadSetupButton);

        // Binaural Section
        addAndMakeVisible(binauralEnableButton);
        binauralEnableButton.setButtonText(LOC("systemConfig.buttons.binauralOff"));
        binauralEnableButton.onLongPress = [this]() { toggleBinauralProcessing(); };

        addAndMakeVisible(binauralOutputLabel);
        binauralOutputLabel.setText(LOC("systemConfig.labels.binauralOutput"), juce::dontSendNotification);

        // Get output patch tree for listening to patch changes
        auto audioPatchTree = parameters.getValueTreeState().getState()
            .getChildWithName(WFSParameterIDs::AudioPatch);
        outputPatchTree = audioPatchTree.getChildWithName(WFSParameterIDs::OutputPatch);
        outputPatchTree.addListener(this);

        addAndMakeVisible(binauralOutputSelector);
        rebuildBinauralOutputSelector();  // Build dynamically based on available channels
        binauralOutputSelector.onChange = [this]() {
            int selectedId = binauralOutputSelector.getSelectedId();
            int channel = (selectedId == 1) ? -1 : ((selectedId - 2) * 2);  // Map back to 0-based channel
            parameters.getValueTreeState().setBinauralOutputChannel(channel);
            updateBinauralControlsEnabledState();  // Dim controls when output is Off
        };
        // binauralOutputSelector.setTooltip(LOC("systemConfig.help.binauralOutput"));

        // Render mode (ORTF legacy / Structural HRTF / SOFA file)
        addAndMakeVisible(binauralModeLabel);
        binauralModeLabel.setText(LOC("systemConfig.labels.binauralMode"), juce::dontSendNotification);

        addAndMakeVisible(binauralModeSelector);
        binauralModeSelector.addItem(LOC("systemConfig.binauralMode.ortf"), 1);
        binauralModeSelector.addItem(LOC("systemConfig.binauralMode.structural"), 2);
        binauralModeSelector.addItem(LOC("systemConfig.binauralMode.sofa"), 3);
        binauralModeSelector.setSelectedId(WFSParameterDefaults::binauralRenderModeDefault + 1, juce::dontSendNotification);
        binauralModeSelector.onChange = [this]() {
            if (!isLoadingParameters)
            {
                int mode = binauralModeSelector.getSelectedId() - 1;  // combo id 1-3 → mode 0-2
                auto& vts = parameters.getValueTreeState();
                vts.getBinauralState().setProperty(WFSParameterIDs::binauralRenderMode, mode, nullptr);
            }
            updateBinauralModeControlsVisibility();
        };

        // SOFA HRTF file picker (visible in SOFA mode only)
        addChildComponent(binauralSofaLabel);
        binauralSofaLabel.setText(LOC("systemConfig.labels.binauralSofa"), juce::dontSendNotification);
        addChildComponent(binauralSofaSelector);
        refreshBinauralSofaList();
        binauralSofaSelector.onChange = [this]() { handleBinauralSofaSelection(); };

        // Head-orientation source (manual + trackers), rescans on popup open
        addChildComponent(binauralTrackerLabel);
        binauralTrackerLabel.setText(LOC("systemConfig.labels.binauralTracker"), juce::dontSendNotification);
        addChildComponent(binauralTrackerSelector);
        binauralTrackerSelector.onPopupAboutToShow = [this]() { rebuildBinauralTrackerList(); };
        rebuildBinauralTrackerList();
        binauralTrackerSelector.onChange = [this]() {
            if (isLoadingParameters)
                return;
            if (binauralTrackerSelector.getSelectedId() == setUpBoardsItemId)
            {
                rebuildBinauralTrackerList();   // back to what is selected
                if (onHeadTrackerSetUpBoards)
                    onHeadTrackerSetUpBoards();
                return;
            }
            const int idx = binauralTrackerSelector.getSelectedId() - 1;
            if (idx >= 0 && idx < binauralTrackerIds.size())
                parameters.getValueTreeState().getBinauralState().setProperty(
                    WFSParameterIDs::binauralHeadTrackerSource, binauralTrackerIds[idx], nullptr);
            updateBinauralSetZeroVisibility();
        };

        // "Set zero while looking at the stage" — calibrates the ACTIVE
        // tracker (camera or future IMU); hidden in manual mode where the
        // yaw/pitch/roll fields are the orientation.
        addChildComponent(binauralSetZeroButton);
        binauralSetZeroButton.setButtonText(LOC("systemConfig.buttons.binauralSetZero"));
        binauralSetZeroButton.onClick = [this]() {
            if (onHeadTrackerSetZero)
                onHeadTrackerSetZero();
        };

        // Live tracker attitude readout — the only place tracking is VISIBLE.
        // Tracker orientation bypasses the parameter system (fast path), so
        // the manual yaw/pitch/roll fields deliberately never move with it;
        // without this line users conclude tracking is dead.
        addChildComponent(binauralAttitudeLabel);
        binauralAttitudeLabel.setFont(juce::FontOptions(12.0f));
        binauralAttitudeLabel.setJustificationType(juce::Justification::centredLeft);
        startTimerHz(4);   // refresh the readout; no-op while it is hidden

        // Advanced listener-geometry panel (listener X / ear height / head
        // radius / manual orientation): rarely-touched settings live behind
        // one button so the binaural section fits above the file buttons.
        addChildComponent(binauralAdvancedButton);
        binauralAdvancedButton.onClick = [this]() {
            binauralAdvancedOpen = ! binauralAdvancedOpen;
            updateBinauralModeControlsVisibility();
        };
        addChildComponent(binauralAdvancedCard);
        binauralAdvancedCard.addAndMakeVisible(binauralAdvancedCloseButton);
        binauralAdvancedCloseButton.setButtonText(juce::String::fromUTF8("\xc3\x97"));
        binauralAdvancedCloseButton.onClick = [this]() {
            binauralAdvancedOpen = false;
            updateBinauralModeControlsVisibility();
        };

        // HRTF-mode listener geometry (visible when render mode != ORTF legacy)
        addChildComponent(binauralListenerXLabel);
        binauralListenerXLabel.setText(LOC("systemConfig.labels.binauralListenerX"), juce::dontSendNotification);
        addChildComponent(binauralListenerXEditor);
        binauralListenerXEditor.setText(juce::String(WFSParameterDefaults::binauralListenerXDefault, 2), juce::dontSendNotification);
        binauralListenerXEditor.setJustification(juce::Justification::centred);
        binauralListenerXEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        binauralListenerXEditor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        binauralListenerXEditor.addListener(this);
        addChildComponent(binauralListenerXUnitLabel);
        binauralListenerXUnitLabel.setText("m", juce::dontSendNotification);

        addChildComponent(binauralHeightLabel);
        binauralHeightLabel.setText(LOC("systemConfig.labels.binauralHeight"), juce::dontSendNotification);
        addChildComponent(binauralHeightEditor);
        binauralHeightEditor.setText(juce::String(WFSParameterDefaults::binauralListenerHeightDefault, 2), juce::dontSendNotification);
        binauralHeightEditor.setJustification(juce::Justification::centred);
        binauralHeightEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        binauralHeightEditor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        binauralHeightEditor.addListener(this);
        addChildComponent(binauralHeightUnitLabel);
        binauralHeightUnitLabel.setText("m", juce::dontSendNotification);

        // Head radius (structural mode only) — displayed in centimeters
        addChildComponent(binauralHeadRadiusLabel);
        binauralHeadRadiusLabel.setText(LOC("systemConfig.labels.binauralHeadRadius"), juce::dontSendNotification);
        addChildComponent(binauralHeadRadiusEditor);
        binauralHeadRadiusEditor.setText(juce::String(WFSParameterDefaults::binauralHeadRadiusDefault * 100.0f, 2), juce::dontSendNotification);
        binauralHeadRadiusEditor.setJustification(juce::Justification::centred);
        binauralHeadRadiusEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        binauralHeadRadiusEditor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        binauralHeadRadiusEditor.addListener(this);
        addChildComponent(binauralHeadRadiusUnitLabel);
        binauralHeadRadiusUnitLabel.setText("cm", juce::dontSendNotification);

        // Manual orientation offsets: yaw / pitch / roll (degrees)
        addChildComponent(binauralOrientationLabel);
        binauralOrientationLabel.setText(LOC("systemConfig.labels.binauralOrientation"), juce::dontSendNotification);
        for (auto* ed : { &binauralYawEditor, &binauralPitchEditor, &binauralRollEditor })
        {
            addChildComponent(*ed);
            ed->setText("0", juce::dontSendNotification);
            ed->setJustification(juce::Justification::centred);
            ed->setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
            ed->setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
            ed->addListener(this);
        }
        addChildComponent(binauralOrientationUnitLabel);
        binauralOrientationUnitLabel.setText(juce::String::fromUTF8("\xc2\xb0"), juce::dontSendNotification);

        // Listener Distance - WfsStandardSlider with TextEditor
        addAndMakeVisible(binauralDistanceLabel);
        binauralDistanceLabel.setText(LOC("systemConfig.labels.binauralDistance"), juce::dontSendNotification);

        addAndMakeVisible(binauralDistanceSlider);
        binauralDistanceSlider.setTrackColours(juce::Colour(0xFF1E1E1E), juce::Colour(0xFF26A69A)); // Teal (matches output pitch)
        binauralDistanceSlider.setValue(WFSParameterDefaults::binauralListenerDistanceDefault /
                                        WFSParameterDefaults::binauralListenerDistanceMax);
        binauralDistanceSlider.onValueChanged = [this](float v) {
            float distance = v * WFSParameterDefaults::binauralListenerDistanceMax;
            binauralDistanceEditor.setText(juce::String(distance, 1), juce::dontSendNotification);
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralListenerDistance, distance, nullptr);
        };
        // binauralDistanceSlider.setTooltip(LOC("systemConfig.help.binauralDistance"));

        addAndMakeVisible(binauralDistanceEditor);
        binauralDistanceEditor.setText(juce::String(WFSParameterDefaults::binauralListenerDistanceDefault, 1), juce::dontSendNotification);
        binauralDistanceEditor.setJustification(juce::Justification::centred);
        binauralDistanceEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        binauralDistanceEditor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        binauralDistanceEditor.addListener(this);

        addAndMakeVisible(binauralDistanceUnitLabel);
        binauralDistanceUnitLabel.setText("m", juce::dontSendNotification);

        // Orbit (binauralListenerAngle) - WfsRotationDial with TextEditor.
        // This is a SEAT PLACEMENT control, not a head rotation: it moves the
        // listener around a circle of Listener Distance about the origin, and
        // they face the origin from wherever it lands. Head rotation is the
        // Head Yaw dial below.
        addAndMakeVisible(binauralOrbitLabel);
        binauralOrbitLabel.setText(LOC("systemConfig.labels.binauralAngle"), juce::dontSendNotification);

        addAndMakeVisible(binauralOrbitDial);
        // Because the value IS a position on the Map, the dial reads like the
        // Map: 0 at the bottom (audience side), positive counter-clockwise.
        binauralOrbitDial.setPlanViewMapping(true);
        binauralOrbitDial.setAngle((float)WFSParameterDefaults::binauralListenerAngleDefault);
        binauralOrbitDial.onAngleChanged = [this](float angle) {
            // setAngle() fires this from inside the setter, so loadParametersToUI()
            // reaches it too — every other binaural control checks this flag and
            // this one did not.
            if (isLoadingParameters)
                return;
            // roundToInt, not a truncating cast: (int) rounds toward zero, so
            // the dial lost up to a degree on every write and had a 2-degree
            // dead band across 0 where the dot moved but nothing changed. The
            // Stream Deck mirror of this parameter already rounds.
            const int deg = juce::roundToInt(angle);
            binauralOrbitEditor.setText(juce::String(deg), juce::dontSendNotification);
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralListenerAngle, deg, nullptr);
        };

        addAndMakeVisible(binauralOrbitEditor);
        binauralOrbitEditor.setText(juce::String(WFSParameterDefaults::binauralListenerAngleDefault), juce::dontSendNotification);
        binauralOrbitEditor.setJustification(juce::Justification::centred);
        binauralOrbitEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        binauralOrbitEditor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        binauralOrbitEditor.addListener(this);

        addAndMakeVisible(binauralOrbitUnitLabel);
        binauralOrbitUnitLabel.setText(juce::String::fromUTF8("\xc2\xb0"), juce::dontSendNotification);

        // Head Yaw (binauralListenerYaw) - turns the head on the spot from the
        // seat Orbit chose. Keeps the DEFAULT dial mapping (0 at the top =
        // straight ahead, positive clockwise = turning right): this is a
        // head-relative angle, not a plan-view position, so it must NOT read
        // like the Map the way the Orbit dial does.
        addChildComponent(binauralYawLabel);
        binauralYawLabel.setText(LOC("systemConfig.labels.binauralYaw"), juce::dontSendNotification);

        addChildComponent(binauralYawDial);
        binauralYawDial.setAngle(WFSParameterDefaults::binauralListenerYawDefault);
        binauralYawDial.onAngleChanged = [this](float angle) {
            // isSuppressingYawWrite covers the tracker mirror in timerCallback,
            // which drives this dial for DISPLAY only. Without it the mirror
            // would write the tracked yaw into binauralListenerYaw four times a
            // second and destroy whatever the user had set manually.
            if (isLoadingParameters || isSuppressingYawWrite)
                return;
            binauralYawEditor.setText(juce::String(angle, 0), juce::dontSendNotification);
            binauralYawValueLabel.setText(juce::String(juce::roundToInt(angle)), juce::dontSendNotification);
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralListenerYaw, angle, nullptr);
        };

        addChildComponent(binauralYawValueLabel);
        binauralYawValueLabel.setText("0", juce::dontSendNotification);
        binauralYawValueLabel.setJustificationType(juce::Justification::centredRight);

        addChildComponent(binauralYawUnitLabel);
        binauralYawUnitLabel.setText(binauralOrbitUnitLabel.getText(), juce::dontSendNotification);


        // Binaural Level - WfsStandardSlider with TextEditor
        addAndMakeVisible(binauralAttenLabel);
        binauralAttenLabel.setText(LOC("systemConfig.labels.binauralAtten"), juce::dontSendNotification);

        addAndMakeVisible(binauralAttenSlider);
        binauralAttenSlider.setTrackColours(juce::Colour(0xFF2D2D2D), juce::Colour(0xFF4A90D9)); // Blue (matches input attenuation)
        // Convert dB to 0-1 slider value (0 dB = 1.0, -40 dB = 0.0)
        {
            float attenDefault = (WFSParameterDefaults::binauralAttenuationDefault - WFSParameterDefaults::binauralAttenuationMin) /
                                 (WFSParameterDefaults::binauralAttenuationMax - WFSParameterDefaults::binauralAttenuationMin);
            binauralAttenSlider.setValue(attenDefault);
        }
        binauralAttenSlider.onValueChanged = [this](float v) {
            float dB = WFSParameterDefaults::binauralAttenuationMin +
                       v * (WFSParameterDefaults::binauralAttenuationMax - WFSParameterDefaults::binauralAttenuationMin);
            binauralAttenEditor.setText(juce::String(dB, 1), juce::dontSendNotification);
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralAttenuation, dB, nullptr);
        };
        // binauralAttenSlider.setTooltip(LOC("systemConfig.help.binauralAtten"));

        addAndMakeVisible(binauralAttenEditor);
        binauralAttenEditor.setText(juce::String(WFSParameterDefaults::binauralAttenuationDefault, 1), juce::dontSendNotification);
        binauralAttenEditor.setJustification(juce::Justification::centred);
        binauralAttenEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        binauralAttenEditor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        binauralAttenEditor.addListener(this);

        addAndMakeVisible(binauralAttenUnitLabel);
        binauralAttenUnitLabel.setText("dB", juce::dontSendNotification);

        // Binaural Delay - WfsStandardSlider with TextEditor
        addAndMakeVisible(binauralDelayLabel);
        binauralDelayLabel.setText(LOC("systemConfig.labels.binauralDelay"), juce::dontSendNotification);

        addAndMakeVisible(binauralDelaySlider);
        binauralDelaySlider.setTrackColours(juce::Colour(0xFF1E1E1E), juce::Colour(0xFFD4A017)); // Yellow (matches input delay)
        binauralDelaySlider.setValue(WFSParameterDefaults::binauralDelayDefault / WFSParameterDefaults::binauralDelayMax);
        binauralDelaySlider.onValueChanged = [this](float v) {
            float delayMs = v * WFSParameterDefaults::binauralDelayMax;
            binauralDelayEditor.setText(juce::String(delayMs, 1), juce::dontSendNotification);
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralDelay, delayMs, nullptr);
        };
        // binauralDelaySlider.setTooltip(LOC("systemConfig.help.binauralDelay"));

        addAndMakeVisible(binauralDelayEditor);
        binauralDelayEditor.setText(juce::String(WFSParameterDefaults::binauralDelayDefault, 1), juce::dontSendNotification);
        binauralDelayEditor.setJustification(juce::Justification::centred);
        binauralDelayEditor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
        binauralDelayEditor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        binauralDelayEditor.addListener(this);

        addAndMakeVisible(binauralDelayUnitLabel);
        binauralDelayUnitLabel.setText("ms", juce::dontSendNotification);

        // Binaural Help Card
        addAndMakeVisible(binauralHelpButton);
        addChildComponent(binauralHelpCard);
        binauralHelpCard.setContent(LOC("help.binaural.title"), LOC("help.binaural.body"));
        binauralHelpButton.setCard(&binauralHelpCard);

        // System Overview help card
        addAndMakeVisible(overviewHelpButton);
        addChildComponent(overviewHelpCard);
        overviewHelpCard.setContent(LOC("help.overview.title"), LOC("help.overview.body"));
        overviewHelpCard.setFontScale(1.65f);
        overviewHelpButton.setCard(&overviewHelpCard);

        // Add checkbox as child of the help card (so clicks don't dismiss it)
        overviewHelpCard.addAndMakeVisible(overviewDontShowToggle);
        overviewDontShowToggle.setButtonText(LOC("help.overview.dontShow"));
        overviewDontShowToggle.setVisible(false);
        overviewDontShowToggle.onClick = [this]() {
            // Save to PropertiesFile for persistence across restarts
            juce::PropertiesFile::Options options;
            options.applicationName = "WFS-DIY";
            options.filenameSuffix = ".settings";
            options.osxLibrarySubFolder = "Application Support";
            juce::ApplicationProperties appProps;
            appProps.setStorageParameters(options);
            if (auto* props = appProps.getUserSettings())
            {
                props->setValue("OverviewDontShow", overviewDontShowToggle.getToggleState());
                props->saveIfNeeded();
            }
        };

        // Session Data help card
        addAndMakeVisible(sessionDataHelpButton);
        addChildComponent(sessionDataHelpCard);
        sessionDataHelpCard.setContent(LOC("help.sessionData.title"), LOC("help.sessionData.body"));
        sessionDataHelpButton.setCard(&sessionDataHelpCard);

        // Keyboard Shortcuts help card (scrollable — the list is long)
        addAndMakeVisible(shortcutsHelpButton);
        addChildComponent(shortcutsHelpCard);
        shortcutsHelpCard.setContent(LOC("help.shortcuts.title"), LOC("help.shortcuts.body"));
        shortcutsHelpButton.setCard(&shortcutsHelpCard);

        // Store/Reload Section
        addAndMakeVisible(selectProjectFolderButton);
        selectProjectFolderButton.setButtonText(LOC("systemConfig.buttons.selectProjectFolder"));
        selectProjectFolderButton.setBaseColour(juce::Colour(0xFF33668C));  // Light blue
        selectProjectFolderButton.onLongPress = [this]() { selectProjectFolder(); };

        addAndMakeVisible(storeCompleteConfigButton);
        storeCompleteConfigButton.setButtonText(LOC("systemConfig.buttons.storeComplete"));
        storeCompleteConfigButton.setBaseColour(juce::Colour(0xFF8C3333));  // Reddish
        storeCompleteConfigButton.onLongPress = [this]() { storeCompleteConfiguration(); };

        addAndMakeVisible(reloadCompleteConfigButton);
        reloadCompleteConfigButton.setButtonText(LOC("systemConfig.buttons.reloadComplete"));
        reloadCompleteConfigButton.setBaseColour(juce::Colour(0xFF338C33));  // Greenish
        reloadCompleteConfigButton.onLongPress = [this]() { reloadCompleteConfiguration(); };

        addAndMakeVisible(reloadCompleteConfigBackupButton);
        reloadCompleteConfigBackupButton.setButtonText(LOC("systemConfig.buttons.reloadCompleteBackup"));
        reloadCompleteConfigBackupButton.setBaseColour(juce::Colour(0xFF266626));  // Darker green
        reloadCompleteConfigBackupButton.onLongPress = [this]() { reloadCompleteConfigBackup(); };

        addAndMakeVisible(storeSystemConfigButton);
        storeSystemConfigButton.setButtonText(LOC("systemConfig.buttons.storeSystem"));
        storeSystemConfigButton.setBaseColour(juce::Colour(0xFF8C3333));  // Reddish
        storeSystemConfigButton.onLongPress = [this]() { storeSystemConfiguration(); };

        addAndMakeVisible(reloadSystemConfigButton);
        reloadSystemConfigButton.setButtonText(LOC("systemConfig.buttons.reloadSystem"));
        reloadSystemConfigButton.setBaseColour(juce::Colour(0xFF338C33));  // Greenish
        reloadSystemConfigButton.onLongPress = [this]() { reloadSystemConfiguration(); };

        addAndMakeVisible(reloadSystemConfigBackupButton);
        reloadSystemConfigBackupButton.setButtonText(LOC("systemConfig.buttons.reloadSystemBackup"));
        reloadSystemConfigBackupButton.setBaseColour(juce::Colour(0xFF266626));  // Darker green
        reloadSystemConfigBackupButton.onLongPress = [this]() { reloadSystemConfigBackup(); };

        addAndMakeVisible(importSystemConfigButton);
        importSystemConfigButton.setButtonText(LOC("systemConfig.buttons.importSystem"));
        importSystemConfigButton.setBaseColour(juce::Colour(0xFF338C33));  // Greenish
        importSystemConfigButton.onLongPress = [this]() { importSystemConfiguration(); };

        addAndMakeVisible(exportSystemConfigButton);
        exportSystemConfigButton.setButtonText(LOC("systemConfig.buttons.exportSystem"));
        exportSystemConfigButton.setBaseColour(juce::Colour(0xFF8C3333));  // Reddish
        exportSystemConfigButton.onLongPress = [this]() { exportSystemConfiguration(); };

        // Diagnostics Section
        addAndMakeVisible (diagnosticsToggleButton);
        diagnosticsToggleButton.setBaseColour (juce::Colours::grey);
        diagnosticsToggleButton.onLongPress = [this]()
        {
            diagnosticsExpanded = ! diagnosticsExpanded;
            if (! diagnosticsExpanded)
                AppSettings::setCleanShutdown (true);  // clear crash flag on dismiss
            updateDiagnosticsVisibility();
            resized();
            repaint();
        };

        addChildComponent (exportLogsButton);
        exportLogsButton.setButtonText (LOC ("systemConfig.buttons.exportLogs"));
        exportLogsButton.onClick = [this]() { exportDiagnosticLogs(); };

        addChildComponent (openLogFolderButton);
        openLogFolderButton.setButtonText (LOC ("systemConfig.buttons.openLogFolder"));
        openLogFolderButton.onClick = [this]()
        {
            auto logDir = WFSLogger::getInstance().getLogDirectory();
            if (logDir.isDirectory())
                logDir.revealToUser();
            else
                showStatusMessage (LOC ("systemConfig.messages.logDirNotFound"));
        };

        addChildComponent (copySystemInfoButton);
        copySystemInfoButton.setButtonText (LOC ("systemConfig.buttons.copySystemInfo"));
        copySystemInfoButton.onClick = [this]() { copySystemInfo(); };

        addChildComponent (githubIssueButton);
        githubIssueButton.setButtonText (LOC ("systemConfig.buttons.reportIssue"));
        githubIssueButton.onClick = [this]()
        {
            juce::URL ("https://github.com/pob31/WFS-DIY/issues").launchInDefaultBrowser();
        };

        diagnosticsExpanded = ! AppSettings::getCleanShutdown();
        updateDiagnosticsVisibility();

        // Version label — always visible, small text above the diagnostics toggle.
        addAndMakeVisible (versionLabel);
        versionLabel.setJustificationType (juce::Justification::centredLeft);
        versionLabel.setText (LocalizationManager::getInstance().get (
            "systemConfig.labels.version", {{"version", juce::String (ProjectInfo::versionString)}}),
            juce::dontSendNotification);

        // Update-available hyperlink — hidden until UpdateChecker reports a newer release.
        addChildComponent (updateAvailableLink);
        updateAvailableLink.setJustificationType (juce::Justification::centredLeft);

        // Diagnostics & Feedback help card — always visible (it also explains
        // how to reveal the long-press-hidden diagnostic tools). Added AFTER
        // versionLabel: the "?" sits inside the label's full-width row, so it
        // must be above it in z-order or the label swallows the clicks.
        addAndMakeVisible (diagnosticsHelpButton);
        addChildComponent (diagnosticsHelpCard);
        diagnosticsHelpCard.setContent (LOC ("help.diagnostics.title"), LOC ("help.diagnostics.body"));
        diagnosticsHelpButton.setCard (&diagnosticsHelpCard);

        // Setup numeric input filtering
        setupNumericEditors();

        // Add text editor listeners
        showNameEditor.addListener(this);
        showLocationEditor.addListener(this);
        inputChannelsEditor.addListener(this);
        stereoChannelsEditor.addListener(this);
        outputChannelsEditor.addListener(this);
        reverbChannelsEditor.addListener(this);
        effectChannelsEditor.addListener(this);
        stageWidthEditor.addListener(this);
        stageDepthEditor.addListener(this);
        stageHeightEditor.addListener(this);
        stageDiameterEditor.addListener(this);
        domeElevationEditor.addListener(this);
        stageOriginWidthEditor.addListener(this);
        stageOriginDepthEditor.addListener(this);
        stageOriginHeightEditor.addListener(this);
        speedOfSoundEditor.addListener(this);
        temperatureEditor.addListener(this);
        masterLevelEditor.addListener(this);
        systemLatencyEditor.addListener(this);
        haasEffectEditor.addListener(this);

        // Listen to parameter changes
        configTree = parameters.getConfigTree();
        configTree.addListener(this);

        // Load initial values
        loadParametersToUI();

        // Listen for color scheme changes to update dynamic colors
        ColorScheme::Manager::getInstance().addListener(this);
    }

    ~SystemConfigTab() override
    {
        ColorScheme::Manager::getInstance().removeListener(this);
        configTree.removeListener(this);
        if (outputPatchTree.isValid())
            outputPatchTree.removeListener(this);
    }

    /** ColorScheme::Manager::Listener callback - refresh colors when theme changes */
    void colorSchemeChanged() override
    {
        // Re-apply enabled/disabled colors with current theme colors
        binauralAdvancedButton.repaint();   // glyph color reads the theme at paint time
        updateIOControlsEnabledState();
        updateBinauralControlsEnabledState();

        // Update all TextEditor colors - JUCE TextEditors cache colors internally
        // and don't automatically refresh from LookAndFeel on theme change
        const auto& colors = ColorScheme::get();
        auto updateTextEditor = [&colors](juce::TextEditor& editor) {
            editor.setColour(juce::TextEditor::textColourId, colors.textPrimary);
            editor.setColour(juce::TextEditor::backgroundColourId, colors.surfaceCard);
            editor.setColour(juce::TextEditor::outlineColourId, colors.buttonBorder);
            editor.applyFontToAllText(editor.getFont(), true);  // Force text color refresh
        };

        updateTextEditor(showNameEditor);
        updateTextEditor(showLocationEditor);
        updateTextEditor(stageWidthEditor);
        updateTextEditor(stageDepthEditor);
        updateTextEditor(stageHeightEditor);
        updateTextEditor(stageDiameterEditor);
        updateTextEditor(domeElevationEditor);
        updateTextEditor(stageOriginWidthEditor);
        updateTextEditor(stageOriginDepthEditor);
        updateTextEditor(stageOriginHeightEditor);
        updateTextEditor(speedOfSoundEditor);
        updateTextEditor(temperatureEditor);
        updateTextEditor(masterLevelEditor);
        updateTextEditor(systemLatencyEditor);
        updateTextEditor(haasEffectEditor);

        // Binaural editors use transparent background
        auto updateBinauralEditor = [&colors](juce::TextEditor& editor) {
            editor.setColour(juce::TextEditor::textColourId, colors.textPrimary);
            editor.setColour(juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
            editor.setColour(juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
            editor.applyFontToAllText(editor.getFont(), true);
        };
        updateBinauralEditor(binauralDistanceEditor);
        updateBinauralEditor(binauralOrbitEditor);
        updateBinauralEditor(binauralAttenEditor);
        updateBinauralEditor(binauralDelayEditor);

        WfsLookAndFeel::scaleTextEditorFonts(*this, layoutScale);
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(ColorScheme::get().background);

        // Footer background (matching Input/Output tabs)
        const int footerH = 2 * scaled(30) + 3 * scaled(10);  // Two button rows
        g.setColour(ColorScheme::get().chromeSurface);
        g.fillRect(0, getHeight() - footerH, getWidth(), footerH);

        // Footer divider line
        g.setColour(ColorScheme::get().chromeDivider);
        g.drawLine(0.0f, (float)(getHeight() - footerH), (float)getWidth(), (float)(getHeight() - footerH), 1.0f);

        // Column dividers
        float topY = (float)scaled(10);
        float botY = (float)(getHeight() - footerH);
        g.drawVerticalLine(columnDividerX1, topY, botY);
        g.drawVerticalLine(columnDividerX2, topY, botY);

        // Calculate responsive column positions
        auto layout = calculateLayout();

        // Section headers (bold like NetworkTab)
        // Column 1: Show, I/O (channels only), UI
        // Column 2: Stage, Master
        // Column 3: WFS Processor, Binaural Renderer
        const int headerH = scaled(20);
        g.setColour(ColorScheme::get().textPrimary);
        g.setFont(juce::FontOptions().withHeight(juce::jmax(10.0f, 14.0f * layoutScale)).withStyle("Bold"));
        g.drawText(LOC("systemConfig.sections.show"), layout.col1X, scaled(10), layout.colWidth, headerH, juce::Justification::left);
        g.drawText(LOC("systemConfig.sections.io"), layout.col1X, scaled(130), layout.colWidth, headerH, juce::Justification::left);
        // 363 and 538, not 328 and 503: the I/O block grew an effects row
        // (rowHeight 30 + spacing 5), and every y in this column is absolute.
        // Controllers drops one more row where UI has the Screen Rendering row.
        g.drawText(LOC("systemConfig.sections.ui"), layout.col1X, scaled(363), layout.colWidth, headerH, juce::Justification::left);
        g.drawText(LOC("systemConfig.sections.controllers"), layout.col1X, scaled(538 + screenRenderingRowRef()), layout.colWidth, headerH, juce::Justification::left);
        g.drawText(LOC("systemConfig.sections.stage"), layout.col2X, scaled(10), layout.colWidth, headerH, juce::Justification::left);
        g.drawText(LOC("systemConfig.sections.master"), layout.col2X, scaled(400), layout.colWidth, headerH, juce::Justification::left);
        g.drawText(LOC("systemConfig.sections.wfsProcessor"), layout.col3X, scaled(10), layout.colWidth, headerH, juce::Justification::left);
        g.drawText(LOC("systemConfig.sections.binauralRenderer"), layout.col3X, scaled(200), layout.colWidth, headerH, juce::Justification::left);

    }

    void resized() override
    {
        layoutScale = static_cast<float>(getHeight()) / 932.0f;
        // Calculate responsive layout
        auto layout = calculateLayout();
        const int labelWidth = layout.labelWidth;
        const int editorWidth = layout.editorWidth;
        const int unitWidth = layout.unitWidth;
        const int rowHeight = layout.rowHeight;
        const int spacing = layout.spacing;
        const int fullWidth = layout.colWidth;
        const int columnGap = scaled(50);
        columnDividerX1 = layout.col1X + layout.colWidth + columnGap / 2;
        columnDividerX2 = layout.col2X + layout.colWidth + columnGap / 2;

        int x = layout.col1X;
        int y = scaled(40);

        //======================================================================
        // COLUMN 1: Show, I/O (channels only), UI
        //======================================================================

        // ComboBox/Button text starts ~6px inside its bounds; TextEditor text is flush.
        // Shrink editors by 6px on each side so their text aligns with combobox text.
        const int ei = 6;  // editor inset to match combobox content alignment

        // Show Section — text aligns with wide comboboxes (Color Scheme, Stream Deck+)
        showNameLabel.setBounds(x, y, labelWidth, rowHeight);
        showNameEditor.setBounds(x + labelWidth + ei, y, editorWidth * 2 - ei * 2, rowHeight);
        y += rowHeight + spacing;

        showLocationLabel.setBounds(x, y, labelWidth, rowHeight);
        showLocationEditor.setBounds(x + labelWidth + ei, y, editorWidth * 2 - ei * 2, rowHeight);

        // I/O Section — text aligns with Language combobox
        y = scaled(160); // Start after "I/O" header
        {
            int shiftBtnSize = rowHeight;  // Square buttons
            int shiftBtnX = x + labelWidth + editorWidth + spacing;

            // Mono count row: the arrange-channels button sits after the
            // shift buttons so the stereo row below keeps room for the
            // render-source total.
            inputChannelsLabel.setBounds(x, y, labelWidth, rowHeight);
            inputChannelsEditor.setBounds(x + labelWidth + ei, y, editorWidth - ei * 2, rowHeight);
            inputShiftButton.setBounds(shiftBtnX, y, shiftBtnSize, rowHeight);
            inputShiftDismissButton.setBounds(shiftBtnX + shiftBtnSize + spacing, y, shiftBtnSize, rowHeight);
            editChannelsButton.setBounds(shiftBtnX + (shiftBtnSize + spacing) * 2, y, scaled(110), rowHeight);
            y += rowHeight + spacing;

            stereoChannelsLabel.setBounds(x, y, labelWidth, rowHeight);
            stereoChannelsEditor.setBounds(x + labelWidth + ei, y, editorWidth - ei * 2, rowHeight);
            renderSourceTotalLabel.setBounds(shiftBtnX, y, scaled(170), rowHeight);
            y += rowHeight + spacing;

            outputChannelsLabel.setBounds(x, y, labelWidth, rowHeight);
            outputChannelsEditor.setBounds(x + labelWidth + ei, y, editorWidth - ei * 2, rowHeight);
            outputShiftButton.setBounds(shiftBtnX, y, shiftBtnSize, rowHeight);
            outputShiftDismissButton.setBounds(shiftBtnX + shiftBtnSize + spacing, y, shiftBtnSize, rowHeight);
            editOutputsButton.setBounds(shiftBtnX + (shiftBtnSize + spacing) * 2, y, scaled(110), rowHeight);
            y += rowHeight + spacing;

            reverbChannelsLabel.setBounds(x, y, labelWidth, rowHeight);
            reverbChannelsEditor.setBounds(x + labelWidth + ei, y, editorWidth - ei * 2, rowHeight);
            reverbShiftButton.setBounds(shiftBtnX, y, shiftBtnSize, rowHeight);
            reverbShiftDismissButton.setBounds(shiftBtnX + shiftBtnSize + spacing, y, shiftBtnSize, rowHeight);
            y += rowHeight + spacing;

            // Effects has no shift buttons, which move a family's positions
            effectChannelsLabel.setBounds(x, y, labelWidth, rowHeight);
            effectChannelsEditor.setBounds(x + labelWidth + ei, y, editorWidth - ei * 2, rowHeight);
            editEffectsButton.setBounds(shiftBtnX + (shiftBtnSize + spacing) * 2, y, scaled(110), rowHeight);
        }

        // UI Section
        y = scaled(393); // Start after the "UI" header (I/O grew a stereo row, then an effects row)
        colorSchemeLabel.setBounds(x, y, labelWidth, rowHeight);
        colorSchemeSelector.setBounds(x + labelWidth, y, editorWidth * 2, rowHeight);  // Wider for dropdown text
        y += rowHeight + spacing;

        quickLongPressLabel.setBounds(x, y, labelWidth, rowHeight);
        quickLongPressToggle.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        y += rowHeight + spacing;

        if (ScreenShareRendering::isSupported())
        {
            screenRenderingLabel.setBounds(x, y, labelWidth, rowHeight);
            screenRenderingToggle.setBounds(x + labelWidth, y, editorWidth, rowHeight);
            y += rowHeight + spacing;
        }
       #if JUCE_MAC
        else
        {
            touchScreensLabel.setBounds(x, y, labelWidth, rowHeight);
            touchScreensButton.setBounds(x + labelWidth, y, editorWidth * 2, rowHeight);
            y += rowHeight + spacing;
        }
       #endif

        languageLabel.setBounds(x, y, labelWidth, rowHeight);
        languageSelector.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        y += rowHeight + spacing;

        translationTierLabel.setBounds(x, y, labelWidth, rowHeight);
        translationTierSelector.setBounds(x + labelWidth, y, editorWidth * 2, rowHeight); // Wider for dropdown text

        // Language/translation restart card — positioned below the translation row
        {
            int cardW = labelWidth + editorWidth * 2;
            int cardH = languageRestartCard.getIdealHeight(cardW);
            languageRestartCard.setBounds(x, y + rowHeight + spacing, cardW, cardH);
        }

        // Controllers Section
        y = scaled(568 + screenRenderingRowRef()); // Start after the "Controllers" header (shifted down for the extra UI and I/O rows)
        dialsAndButtonsLabel.setBounds (x, y, labelWidth, rowHeight);
        dialsAndButtonsSelector.setBounds (x + labelWidth, y, editorWidth * 2, rowHeight);
        y += rowHeight + spacing;

        positionControlLabel.setBounds (x, y, labelWidth, rowHeight);
        positionControlSelector.setBounds (x + labelWidth, y, editorWidth * 2, rowHeight);
        y += rowHeight + spacing;

        // Sampler: [label] [Off/Lightpad/Remote selector] [setup button]
        {
            int selectorW = scaled (110);
            int rightEdge = x + labelWidth + editorWidth * 2;
            int btnX = x + labelWidth + selectorW + spacing;
            int btnW = rightEdge - btnX;

            samplerLabel.setBounds (x, y, labelWidth, rowHeight);
            controllerModeSelector.setBounds (x + labelWidth, y, selectorW, rowHeight);

            lightpadArrangementButton.setBounds (btnX, y, btnW, rowHeight);
            remotePadSetupButton.setBounds (btnX, y, btnW, rowHeight);
            updateControllerSetupButton();
        }

        //======================================================================
        // COLUMN 2: Stage, Master
        //======================================================================

        x = layout.col2X;
        y = scaled(40);

        // Stage Section
        stageShapeLabel.setBounds(x, y, labelWidth, rowHeight);
        stageShapeSelector.setBounds(x + labelWidth - 6, y, editorWidth + 12, rowHeight);
        y += rowHeight + spacing;

        // Origin / reposition button column X
        const int originButtonSize = scaled(30);
        int buttonX = x + labelWidth + editorWidth + spacing + unitWidth + spacing;

        // Dimension row 1: Width (box) or Diameter (cylinder/dome)
        stageWidthLabel.setBounds(x, y, labelWidth, rowHeight);
        stageWidthEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        stageWidthUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        stageDiameterLabel.setBounds(x, y, labelWidth, rowHeight);
        stageDiameterEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        stageDiameterUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        stageScaleButton.setBounds(buttonX, y, originButtonSize, rowHeight);
        y += rowHeight + spacing;

        // Dimension row 2: Depth (box) or Height (cylinder) or Elevation (dome)
        stageDepthLabel.setBounds(x, y, labelWidth, rowHeight);
        stageDepthEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        stageDepthUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        domeElevationLabel.setBounds(x, y, labelWidth, rowHeight);
        domeElevationEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        domeElevationUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        stageFitButton.setBounds(buttonX, y, originButtonSize, rowHeight);
        y += rowHeight + spacing;

        // Dimension row 3: Height (box/cylinder only)
        stageHeightLabel.setBounds(x, y, labelWidth, rowHeight);
        stageHeightEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        stageHeightUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        stageDismissButton.setBounds(buttonX, y, originButtonSize, rowHeight);
        y += rowHeight + spacing;

        // Origin coordinates with preset buttons
        stageOriginWidthLabel.setBounds(x, y, labelWidth, rowHeight);
        stageOriginWidthEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        stageOriginWidthUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        originFrontButton.setBounds(buttonX, y, originButtonSize, rowHeight);
        y += rowHeight + spacing;

        stageOriginDepthLabel.setBounds(x, y, labelWidth, rowHeight);
        stageOriginDepthEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        stageOriginDepthUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        originCenterGroundButton.setBounds(buttonX, y, originButtonSize, rowHeight);
        y += rowHeight + spacing;

        stageOriginHeightLabel.setBounds(x, y, labelWidth, rowHeight);
        stageOriginHeightEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        stageOriginHeightUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        originCenterButton.setBounds(buttonX, y, originButtonSize, rowHeight);
        y += rowHeight + spacing;

        speedOfSoundLabel.setBounds(x, y, labelWidth, rowHeight);
        speedOfSoundEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        speedOfSoundUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        y += rowHeight + spacing;

        temperatureLabel.setBounds(x, y, labelWidth, rowHeight);
        temperatureEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        temperatureUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);

        // Master Section
        y = scaled(430);
        masterLevelLabel.setBounds(x, y, labelWidth, rowHeight);
        masterLevelEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        masterLevelUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        y += rowHeight + spacing;

        systemLatencyLabel.setBounds(x, y, labelWidth, rowHeight);
        systemLatencyEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        systemLatencyUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);
        y += rowHeight + spacing;

        haasEffectLabel.setBounds(x, y, labelWidth, rowHeight);
        haasEffectEditor.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        haasEffectUnitLabel.setBounds(x + labelWidth + editorWidth + spacing, y, unitWidth, rowHeight);

        // Diagnostics Section — anchored from bottom, aligned with Getting Started button
        {
            const int footerH = 2 * scaled(30) + 3 * scaled(10);
            int diagBottomY = getHeight() - footerH - scaled(10);  // same as Getting Started bottom
            int diagY = diagBottomY - rowHeight;  // toggle button top

            diagnosticsToggleButton.setBounds (x, diagY, fullWidth, rowHeight);

            if (diagnosticsExpanded)
            {
                int halfWidth = (fullWidth - spacing) / 2;

                diagY -= (rowHeight + spacing);
                copySystemInfoButton.setBounds (x, diagY, halfWidth, rowHeight);
                githubIssueButton.setBounds (x + halfWidth + spacing, diagY, halfWidth, rowHeight);

                diagY -= (rowHeight + spacing);
                exportLogsButton.setBounds (x, diagY, halfWidth, rowHeight);
                openLogFolderButton.setBounds (x + halfWidth + spacing, diagY, halfWidth, rowHeight);
            }

            // Version label (and optional update-available link) directly above the
            // diagnostics section, always visible, scaled with the window.
            diagY -= (rowHeight + spacing);
            const float fontH = juce::jmax (9.0f, 12.0f * layoutScale);
            versionLabel.setFont (juce::FontOptions().withHeight (fontH));
            versionLabel.setColour (juce::Label::textColourId, ColorScheme::get().textSecondary);

            updateAvailableLink.setFont (juce::FontOptions().withHeight (fontH), false,
                                         juce::Justification::centredLeft);
            updateAvailableLink.setColour (juce::HyperlinkButton::textColourId,
                                           ColorScheme::get().accentBlue);

            if (updateAvailableLink.isVisible())
            {
                int halfWidth = (fullWidth - spacing) / 2;
                versionLabel.setBounds (x, diagY, halfWidth, rowHeight);
                updateAvailableLink.setBounds (x + halfWidth + spacing, diagY, halfWidth, rowHeight);
            }
            else
            {
                versionLabel.setBounds (x, diagY, fullWidth, rowHeight);
            }

            // Diagnostics help "?" — right end of the version-label row
            {
                const int btnSize = scaled(20);  // matches every other "?" button across the tabs
                diagnosticsHelpButton.setBounds (x + fullWidth - btnSize,
                                                 diagY + (rowHeight - btnSize) / 2,
                                                 btnSize, btnSize);
                int cardW = juce::jmin(getWidth() - scaled(60), scaled(700));
                int cardH = diagnosticsHelpCard.getIdealHeight(cardW);
                diagnosticsHelpCard.setBounds(getWidth() / 2 - cardW / 2,
                                              juce::jmax(scaled(20), getHeight() / 2 - cardH / 2),
                                              cardW, cardH);
            }
        }

        //======================================================================
        // COLUMN 3: Audio/Processing, Binaural Renderer
        //======================================================================

        x = layout.col3X;
        y = scaled(40);

        // Audio Interface / Processing Section
        audioPatchingButton.setBounds(x, y, fullWidth, rowHeight);
        y += rowHeight + spacing;

        algorithmLabel.setBounds(x, y, labelWidth, rowHeight);
        algorithmSelector.setBounds(x + labelWidth, y, editorWidth * 2, rowHeight);  // Wider for dropdown text
        y += rowHeight + spacing;

        processingButton.setBounds(x, y, fullWidth, rowHeight);
#if WFS_GPU_NATIVE
        y += rowHeight + spacing;
        gpuDepthLabel.setBounds(x, y, labelWidth, rowHeight);
        gpuDepthSelector.setBounds(x + labelWidth, y, editorWidth * 2, rowHeight);
#endif

        // Binaural Renderer Section
        y = scaled(230); // Start after "Binaural Renderer" header at y=200
        const int binauralFullWidth = fullWidth;
        const int binauralValueWidth = scaled(60);
        const int binauralUnitWidth = scaled(30);
        const int sliderHeight = scaled(32);

        binauralEnableButton.setBounds(x, y, binauralFullWidth, rowHeight);
        y += rowHeight + spacing;

        binauralOutputLabel.setBounds(x, y, labelWidth, rowHeight);
        binauralOutputSelector.setBounds(x + labelWidth, y, editorWidth, rowHeight);
        y += rowHeight + spacing;

        // Render mode, with the Listener Geometry panel toggle in the residual
        // width (no extra row for it)
        binauralModeLabel.setBounds(x, y, labelWidth, rowHeight);
        binauralModeSelector.setBounds(x + labelWidth, y, editorWidth * 2, rowHeight);
        if (binauralAdvancedButton.isVisible())
        {
            // Glyph button right of the mode selector; 12 px wider than
            // square because the LnF background trims 6 px off each side —
            // the VISIBLE surface ends up square.
            const int advX = x + labelWidth + editorWidth * 2 + spacing;
            binauralAdvancedButton.setBounds(advX, y, rowHeight + scaled(12), rowHeight);
        }
        y += rowHeight + spacing;

        // Fixed-height flex region so the controls below (distance, level,
        // delay, solo) sit at the SAME position in every render mode — no
        // expanding/contracting column. Legacy mode fills it with the angle
        // dial; the HRTF modes use it for their extra rows (SOFA set,
        // tracking + Set Zero, live attitude), which fit within the dial's
        // footprint.
        {
            const int dialSize = juce::jmax(60, static_cast<int>(100.0f * layoutScale));
            const int flexTop = y;
            const int flexHeight = rowHeight + dialSize + rowHeight + spacing;

            if (binauralModeSelector.getSelectedId() - 1 == 0)
            {
                // Legacy: listener angle dial block
                int dialCenterX = x + binauralFullWidth / 2;
                int ay = flexTop;
                binauralOrbitLabel.setBounds(x, ay, binauralFullWidth, rowHeight);
                binauralOrbitLabel.setJustificationType(juce::Justification::centred);
                ay += rowHeight;
                binauralOrbitDial.setBounds(dialCenterX - dialSize / 2, ay, dialSize, dialSize);
                ay += dialSize;
                const int angleValW = scaled(40), angleUnitW = scaled(20), overlap = scaled(5);
                int angleStartX = dialCenterX - (angleValW + angleUnitW - overlap) / 2;
                binauralOrbitEditor.setBounds(angleStartX, ay, angleValW, rowHeight);
                binauralOrbitUnitLabel.setBounds(angleStartX + angleValW - overlap, ay, angleUnitW, rowHeight);
            }
            else
            {
                int fy = flexTop;
                if (binauralSofaLabel.isVisible())
                {
                    binauralSofaLabel.setBounds(x, fy, labelWidth, rowHeight);
                    binauralSofaSelector.setBounds(x + labelWidth, fy, editorWidth * 2, rowHeight);
                    fy += rowHeight + spacing;
                }
                if (binauralTrackerLabel.isVisible())
                {
                    binauralTrackerLabel.setBounds(x, fy, labelWidth, rowHeight);
                    binauralTrackerSelector.setBounds(x + labelWidth, fy, editorWidth * 2, rowHeight);
                    // Set Zero takes the residual width right of the selector
                    const int zeroX = x + labelWidth + editorWidth * 2 + spacing;
                    binauralSetZeroButton.setBounds(zeroX, fy, x + binauralFullWidth - zeroX, rowHeight);
                    fy += rowHeight + spacing;
                }
                if (binauralAttitudeLabel.isVisible())
                {
                    binauralAttitudeLabel.setBounds(x + labelWidth, fy, binauralFullWidth - labelWidth, rowHeight);
                    fy += rowHeight + spacing;
                }
            }

            y = flexTop + flexHeight;
        }

        // Advanced listener-geometry overlay: a card floating over the column,
        // its rows laid out inside (the controls stay children of this tab —
        // updateBinauralModeControlsVisibility brings them above the card).
        const int panelDialSize = juce::jmax(60, static_cast<int>(90.0f * layoutScale));
        if (binauralAdvancedCard.isVisible())
        {
            const int cardW = layout.colWidth + scaled(20);
            const int rows = binauralHeadRadiusLabel.isVisible() ? 4 : 3;
            const int pad = scaled(12);
            const int angleBlockH = rowHeight + panelDialSize + rowHeight + spacing;
            const int cardH = scaled(30) + rows * (rowHeight + spacing) + angleBlockH + pad;
            const int cardX = layout.col3X - scaled(10);
            const int cardY = scaled(260);
            binauralAdvancedCard.setBounds(cardX, cardY, cardW, cardH);
            // 12 px wider than square: the LnF background trims cornerSize=6
            // off each side, so this leaves a square visible surface with the
            // x centred instead of clipped.
            binauralAdvancedCloseButton.setBounds(cardW - scaled(38), scaled(4), scaled(34), scaled(22));

            int ax = cardX + pad;
            int ay = cardY + scaled(30);
            const int aw = cardW - 2 * pad;

            binauralListenerXLabel.setBounds(ax, ay, labelWidth, rowHeight);
            binauralListenerXEditor.setBounds(ax + aw - binauralValueWidth - binauralUnitWidth, ay, binauralValueWidth, rowHeight);
            binauralListenerXUnitLabel.setBounds(ax + aw - binauralUnitWidth, ay, binauralUnitWidth, rowHeight);
            ay += rowHeight + spacing;

            binauralHeightLabel.setBounds(ax, ay, labelWidth, rowHeight);
            binauralHeightEditor.setBounds(ax + aw - binauralValueWidth - binauralUnitWidth, ay, binauralValueWidth, rowHeight);
            binauralHeightUnitLabel.setBounds(ax + aw - binauralUnitWidth, ay, binauralUnitWidth, rowHeight);
            ay += rowHeight + spacing;

            if (binauralHeadRadiusLabel.isVisible())
            {
                binauralHeadRadiusLabel.setBounds(ax, ay, labelWidth, rowHeight);
                binauralHeadRadiusEditor.setBounds(ax + aw - binauralValueWidth - binauralUnitWidth, ay, binauralValueWidth, rowHeight);
                binauralHeadRadiusUnitLabel.setBounds(ax + aw - binauralUnitWidth, ay, binauralUnitWidth, rowHeight);
                ay += rowHeight + spacing;
            }

            binauralOrientationLabel.setBounds(ax, ay, labelWidth + scaled(20), rowHeight);
            const int oriValW = scaled(42);
            int oriX = ax + aw - 3 * oriValW - binauralUnitWidth;
            binauralYawEditor.setBounds(oriX, ay, oriValW, rowHeight);
            binauralPitchEditor.setBounds(oriX + oriValW, ay, oriValW, rowHeight);
            binauralRollEditor.setBounds(oriX + 2 * oriValW, ay, oriValW, rowHeight);
            binauralOrientationUnitLabel.setBounds(ax + aw - binauralUnitWidth, ay, binauralUnitWidth, rowHeight);
            ay += rowHeight + spacing;

            // The two dials, side by side, because the whole point is that
            // they are DIFFERENT things: Orbit moves the seat around the stage
            // (a placement parameter — the tracker only supplies attitude and
            // never replaces it), Head Yaw turns the head on that seat. Seeing
            // them together is what stops Orbit being read as a rotation.
            const int halfW = (aw - spacing) / 2;
            const int dualDialSize = juce::jmin(panelDialSize, halfW);
            const int orbitCentreX = ax + halfW / 2;
            const int yawCentreX = ax + aw - halfW / 2;

            binauralOrbitLabel.setBounds(ax, ay, halfW, rowHeight);
            binauralOrbitLabel.setJustificationType(juce::Justification::centred);
            binauralYawLabel.setBounds(ax + aw - halfW, ay, halfW, rowHeight);
            binauralYawLabel.setJustificationType(juce::Justification::centred);
            ay += rowHeight;

            // Both dial blocks stay panelDialSize tall so the card height
            // (angleBlockH above) is unchanged whether one or two are shown.
            const int dialY = ay + (panelDialSize - dualDialSize) / 2;
            binauralOrbitDial.setBounds(orbitCentreX - dualDialSize / 2, dialY, dualDialSize, dualDialSize);
            binauralYawDial.setBounds(yawCentreX - dualDialSize / 2, dialY, dualDialSize, dualDialSize);
            ay += panelDialSize;

            const int pAngleValW = scaled(40), pAngleUnitW = scaled(20), pOverlap = scaled(5);
            const int pAngleStartX = orbitCentreX - (pAngleValW + pAngleUnitW - pOverlap) / 2;
            binauralOrbitEditor.setBounds(pAngleStartX, ay, pAngleValW, rowHeight);
            binauralOrbitUnitLabel.setBounds(pAngleStartX + pAngleValW - pOverlap, ay, pAngleUnitW, rowHeight);

            // Yaw's readout is a LABEL, not an editor: the yaw value is already
            // typeable in the Orientation Y/P/R row above, and a second editable
            // field for the same parameter is two places to fix a typo.
            const int pYawStartX = yawCentreX - (pAngleValW + pAngleUnitW - pOverlap) / 2;
            binauralYawValueLabel.setBounds(pYawStartX, ay, pAngleValW, rowHeight);
            binauralYawUnitLabel.setBounds(pYawStartX + pAngleValW - pOverlap, ay, pAngleUnitW, rowHeight);
        }

        // Listener Distance
        binauralDistanceLabel.setBounds(x, y, labelWidth, rowHeight);
        binauralDistanceEditor.setBounds(x + binauralFullWidth - binauralValueWidth - binauralUnitWidth, y, binauralValueWidth, rowHeight);
        binauralDistanceUnitLabel.setBounds(x + binauralFullWidth - binauralUnitWidth, y, binauralUnitWidth, rowHeight);
        y += rowHeight;
        binauralDistanceSlider.setBounds(x, y, binauralFullWidth, sliderHeight);
        y += sliderHeight + spacing;

        // Binaural Level
        binauralAttenLabel.setBounds(x, y, labelWidth, rowHeight);
        binauralAttenEditor.setBounds(x + binauralFullWidth - binauralValueWidth - binauralUnitWidth, y, binauralValueWidth, rowHeight);
        binauralAttenUnitLabel.setBounds(x + binauralFullWidth - binauralUnitWidth, y, binauralUnitWidth, rowHeight);
        y += rowHeight;
        binauralAttenSlider.setBounds(x, y, binauralFullWidth, sliderHeight);
        y += sliderHeight + spacing;

        // Binaural Delay
        binauralDelayLabel.setBounds(x, y, labelWidth, rowHeight);
        binauralDelayEditor.setBounds(x + binauralFullWidth - binauralValueWidth - binauralUnitWidth, y, binauralValueWidth, rowHeight);
        binauralDelayUnitLabel.setBounds(x + binauralFullWidth - binauralUnitWidth, y, binauralUnitWidth, rowHeight);
        y += rowHeight;
        binauralDelaySlider.setBounds(x, y, binauralFullWidth, sliderHeight);
        y += sliderHeight + spacing;

        // Solo mode button
        soloModeButton.setBounds(x, y, binauralFullWidth, rowHeight);

        // Binaural help button — right end of "Binaural Renderer" header line
        {
            const int btnSize = scaled(20);
            binauralHelpButton.setBounds(layout.col3X + layout.colWidth - btnSize - scaled(2),
                                          scaled(200), btnSize, btnSize);
            // Help card — bottom of column 2 where there's free space
            int cardW = layout.colWidth;
            int cardH = binauralHelpCard.getIdealHeight(cardW);
            const int footerH = 2 * scaled(30) + 3 * scaled(10);
            int cardY = getHeight() - footerH - scaled(10) - cardH;
            binauralHelpCard.setBounds(layout.col2X, cardY, cardW, cardH);
        }

        // Getting Started button — bottom of column 1, just above footer
        {
            const int footerH = 2 * scaled(30) + 3 * scaled(10);
            int gsY = getHeight() - footerH - scaled(10) - rowHeight;
            gettingStartedButton.setBounds(layout.col1X, gsY, layout.colWidth, rowHeight);

            // Overview help button — right-aligned in the row directly above the
            // Getting Started button. That row shares its Y with the diagnostics
            // "?" (which sits above the diagnostics toggle, itself level with
            // Getting Started), so the two "?" buttons line up horizontally.
            // scaled(20) matches every other "?" button across the tabs.
            // (The Keyboard Shortcuts button below reuses this btnSize.)
            const int btnSize = scaled(20);
            overviewHelpButton.setBounds (layout.col1X + layout.colWidth - btnSize,
                                          gsY - (rowHeight + spacing) + (rowHeight - btnSize) / 2,
                                          btnSize, btnSize);

            // Keyboard Shortcuts help button — same right-aligned column as the
            // overview "?", but up on the "UI" section header line (painted at
            // scaled(363) with a scaled(20) row, see paint()).
            shortcutsHelpButton.setBounds (layout.col1X + layout.colWidth - btnSize,
                                           scaled(363) + (scaled(20) - btnSize) / 2,
                                           btnSize, btnSize);

            // Keyboard Shortcuts card — large, centered; scrolls if it overflows
            int shortcutsW = juce::jmin(getWidth() - scaled(60), scaled(760));
            int shortcutsH = juce::jmin(getHeight() - scaled(80), scaled(640));
            shortcutsHelpCard.setBounds(getWidth() / 2 - shortcutsW / 2,
                                        getHeight() / 2 - shortcutsH / 2,
                                        shortcutsW, shortcutsH);

            // Overview help card — large, centered on screen
            int cardW = juce::jmin(getWidth() - scaled(60), scaled(900));
            int cardH = overviewHelpCard.getIdealHeight(cardW);
            int cardX = getWidth() / 2 - cardW / 2;
            int cardY = getHeight() / 2 - cardH / 2 - scaled(20);
            // Add extra height for the checkbox inside the card
            int checkboxH = scaled(28);
            overviewHelpCard.setBounds(cardX, cardY, cardW, cardH + checkboxH);

            // Checkbox at the bottom of the card (in card-local coordinates)
            overviewDontShowToggle.setBounds(20, cardH, cardW - 40, checkboxH);
        }

        // Session Data help button — above footer, aligned with binaural "?"
        {
            const int btnSize = scaled(20);
            const int footerH = 2 * scaled(30) + 3 * scaled(10);
            sessionDataHelpButton.setBounds(layout.col3X + layout.colWidth - btnSize - scaled(2),
                                             getHeight() - footerH - scaled(10) - btnSize,
                                             btnSize, btnSize);
            // Help card — bottom of column 2
            int cardW = layout.colWidth;
            int cardH = sessionDataHelpCard.getIdealHeight(cardW);
            int cardY = getHeight() - footerH - scaled(10) - cardH;
            sessionDataHelpCard.setBounds(layout.col2X, cardY, cardW, cardH);
        }

        // Footer buttons - full width at bottom (matching Output tab style)
        const int footerHeight = 2 * scaled(30) + 3 * scaled(10);  // Two 30px button rows + 10px spacing + 20px padding
        const int footerPadding = scaled(10);
        const int buttonRowHeight = scaled(30);  // Same as Output tab buttons
        auto footerArea = getLocalBounds().removeFromBottom(footerHeight).reduced(footerPadding, footerPadding);

        // Row 1: Project folder + Complete config buttons - 4 items
        auto row1 = footerArea.removeFromTop(buttonRowHeight);
        const int row1ButtonWidth = (row1.getWidth() - spacing * 3) / 4;

        selectProjectFolderButton.setBounds(row1.removeFromLeft(row1ButtonWidth));
        row1.removeFromLeft(spacing);
        storeCompleteConfigButton.setBounds(row1.removeFromLeft(row1ButtonWidth));
        row1.removeFromLeft(spacing);
        reloadCompleteConfigButton.setBounds(row1.removeFromLeft(row1ButtonWidth));
        row1.removeFromLeft(spacing);
        reloadCompleteConfigBackupButton.setBounds(row1);

        footerArea.removeFromTop(footerPadding);  // Same spacing as padding for consistency

        // Row 2: System config buttons - 5 equal-width buttons
        auto row2 = footerArea.removeFromTop(buttonRowHeight);
        const int sysButtonWidth = (row2.getWidth() - spacing * 4) / 5;

        storeSystemConfigButton.setBounds(row2.removeFromLeft(sysButtonWidth));
        row2.removeFromLeft(spacing);
        reloadSystemConfigButton.setBounds(row2.removeFromLeft(sysButtonWidth));
        row2.removeFromLeft(spacing);
        reloadSystemConfigBackupButton.setBounds(row2.removeFromLeft(sysButtonWidth));
        row2.removeFromLeft(spacing);
        importSystemConfigButton.setBounds(row2.removeFromLeft(sysButtonWidth));
        row2.removeFromLeft(spacing);
        exportSystemConfigButton.setBounds(row2);

        WfsLookAndFeel::scaleTextEditorFonts(*this, layoutScale);
    }

    /** Opening the Map tab latches position ownership to the user (persisted
        with the session) — from then on stage/count changes never reposition
        channels automatically. Replaces the old ephemeral visited-flags, which
        forgot across app restarts and false-tripped on a mere Inputs-tab visit. */
    void setMapTabVisited()
    {
        parameters.getValueTreeState().markPositionsUserOwned();
    }

    /** Session load: drop any reposition prompts that referred to the previous
        session's geometry. Ownership itself now travels inside the session file. */
    void onSessionLoaded()
    {
        hideStageRepositionButtons();
        hideAllOriginShiftButtons();
        rebuildBinauralOutputSelector();   // the pair, against this show's own patch
    }

    void setStatusBar(StatusBar* bar)
    {
        statusBar = bar;
        setupHelpText();
        setupMouseListeners();
    }

    void setProcessingCallback(ProcessingCallback callback)
    {
        onProcessingChanged = callback;
    }

    void setChannelCountCallback(ChannelCountCallback callback)
    {
        onChannelCountChanged = callback;
    }

    /** The GPU algorithm the show asks for could not run and its CPU twin does. */
    void setAlgorithmRunsOnCpu (bool onCpu)
    {
        if (algorithmRunsOnCpu == onCpu)
            return;
        algorithmRunsOnCpu = onCpu;
        selectStoredAlgorithm();
#if WFS_GPU_NATIVE
        updateGpuDepthVisibility();
#endif
    }

    /** Show the renderer's source total next to the input-channel count when
        stereo-pair channels claim derived slice slots (doc §6). Called by
        MainComponent whenever the render-source map is rebuilt. */
    void setRenderSourceTotal(int visibleChannels, int totalRenderSources)
    {
        if (totalRenderSources > visibleChannels)
            renderSourceTotalLabel.setText(
                LocalizationManager::getInstance().get("systemConfig.labels.renderSourceTotal",
                    {{"count", juce::String(totalRenderSources)}}),
                juce::dontSendNotification);
        else
            renderSourceTotalLabel.setText({}, juce::dontSendNotification);
    }

    void setAlgorithmChangedCallback(AlgorithmCallback callback)
    {
        onAlgorithmChanged = callback;
    }

    void setGpuDepthChangedCallback(GpuDepthCallback callback)
    {
        onGpuDepthChanged = callback;
    }

    void setAudioInterfaceCallback(AudioInterfaceCallback callback)
    {
        onAudioInterfaceWindowRequested = callback;
    }


    void setConfigReloadedCallback(ConfigReloadedCallback callback)
    {
        onConfigReloaded = callback;
    }

    /** Shown next to the version label when UpdateChecker reports a newer release.
        The link opens the release URL in the default browser. Calling with an empty
        version string hides the link again. */
    void setUpdateAvailable (const juce::String& newVersion, const juce::String& releaseUrl)
    {
        if (newVersion.isEmpty() || releaseUrl.isEmpty())
        {
            updateAvailableLink.setVisible (false);
        }
        else
        {
            updateAvailableLink.setButtonText (LocalizationManager::getInstance().get (
                "systemConfig.labels.updateAvailable", {{"version", newVersion}}));
            updateAvailableLink.setURL (juce::URL (releaseUrl));
            updateAvailableLink.setVisible (true);
        }
        resized();
    }

    void setDialsAndButtonsCallback (DialsAndButtonsCallback callback)
    {
        onDialsAndButtonsChanged = callback;
    }

    void setPositionControlCallback (PositionControlCallback callback)
    {
        onPositionControlChanged = callback;
    }

    /** Reload the dials & buttons combobox from saved parameters (e.g. after cancel). */
    void reloadDialsAndButtonsSelector()
    {
        int dbDevice = (int) parameters.getConfigParam ("DialsAndButtonsDevice");
        dialsAndButtonsSelector.setSelectedId (dbDevice + 1, juce::dontSendNotification);
    }

    /** Reload the position control combobox from saved parameters (e.g. after cancel). */
    void reloadPositionControlSelector()
    {
        int pcDevice = (int) parameters.getConfigParam ("PositionControlDevice");
        positionControlSelector.setSelectedId (pcDevice + 1, juce::dontSendNotification);
    }

    void setSamplerCallback (SamplerCallback callback)
    {
        onSamplerEnabledChanged = callback;
    }

    void setLightpadSplitCallback(LightpadSplitCallback callback)
    {
        onLightpadSplitChanged = callback;
    }

    void setBinauralCallback(BinauralCallback callback)
    {
        onBinauralChanged = callback;
    }

    /** Provider for the head-tracker dropdown: list of (stable id, display
        name) pairs. Set by MainComponent, backed by HeadTrackerManager. */
    using HeadTrackerListProvider = std::function<std::vector<std::pair<juce::String, juce::String>>()>;
    void setHeadTrackerListProvider(HeadTrackerListProvider provider)
    {
        headTrackerListProvider = std::move(provider);
        rebuildBinauralTrackerList();
    }

    /** "Set Zero" button action: calibrate the active head tracker while the
        user looks at the stage. Set by MainComponent → HeadTrackerManager. */
    void setHeadTrackerSetZeroCallback(std::function<void()> callback)
    {
        onHeadTrackerSetZero = std::move(callback);
    }

    /** "Set up boards..." in the head-tracker dropdown. Set by MainComponent,
        which owns the window. */
    void setHeadTrackerSetUpBoardsCallback(std::function<void()> callback)
    {
        onHeadTrackerSetUpBoards = std::move(callback);
        rebuildBinauralTrackerList();
    }

    /** Live attitude for the tracker readout: fills yaw/pitch/roll (radians)
        and returns whether the tracker currently sees anything. Set by
        MainComponent, backed by the active HeadOrientationSource. */
    using HeadTrackerAttitudeProvider = std::function<bool(float&, float&, float&)>;
    void setHeadTrackerAttitudeProvider(HeadTrackerAttitudeProvider provider)
    {
        headTrackerAttitudeProvider = std::move(provider);
    }

    void setGettingStartedCallback(GettingStartedCallback callback)
    {
        onGettingStartedRequested = callback;
    }

    /** Show the system overview card if the user hasn't dismissed it permanently */
    void showOverviewIfNeeded()
    {
        juce::PropertiesFile::Options options;
        options.applicationName = "WFS-DIY";
        options.filenameSuffix = ".settings";
        options.osxLibrarySubFolder = "Application Support";
        juce::ApplicationProperties appProps;
        appProps.setStorageParameters(options);
        bool dontShow = false;
        if (auto* props = appProps.getUserSettings())
            dontShow = props->getBoolValue("OverviewDontShow", false);

        if (!dontShow)
        {
            overviewHelpCard.show();
            overviewDontShowToggle.setVisible(true);
        }
    }

    //==============================================================================
    // Bounds accessors for GettingStartedWizard spotlight targeting.
    // Each returns the component bounds in this tab's coordinate space.

    juce::Rectangle<int> getProjectFolderButtonBounds() const
    {
        return selectProjectFolderButton.getBounds();
    }

    juce::Rectangle<int> getInputChannelsBounds() const
    {
        // Both count rows, the Arrange button and the render-source total
        return inputChannelsLabel.getBounds().getUnion(inputChannelsEditor.getBounds())
                                             .getUnion(editChannelsButton.getBounds())
                                             .getUnion(stereoChannelsLabel.getBounds())
                                             .getUnion(stereoChannelsEditor.getBounds())
                                             .getUnion(renderSourceTotalLabel.getBounds());
    }

    juce::Rectangle<int> getOutputChannelsBounds() const
    {
        return outputChannelsLabel.getBounds().getUnion(outputChannelsEditor.getBounds());
    }

    juce::Rectangle<int> getReverbChannelsBounds() const
    {
        return reverbChannelsLabel.getBounds().getUnion(reverbChannelsEditor.getBounds());
    }

    juce::Rectangle<int> getStageSectionBounds() const
    {
        // Union of all visible stage fields from shape selector to height
        auto bounds = stageShapeLabel.getBounds().getUnion(stageShapeSelector.getBounds());
        if (stageWidthLabel.isVisible())
            bounds = bounds.getUnion(stageWidthLabel.getBounds()).getUnion(stageWidthEditor.getBounds()).getUnion(stageWidthUnitLabel.getBounds());
        if (stageDiameterLabel.isVisible())
            bounds = bounds.getUnion(stageDiameterLabel.getBounds()).getUnion(stageDiameterEditor.getBounds()).getUnion(stageDiameterUnitLabel.getBounds());
        if (stageDepthLabel.isVisible())
            bounds = bounds.getUnion(stageDepthLabel.getBounds()).getUnion(stageDepthEditor.getBounds()).getUnion(stageDepthUnitLabel.getBounds());
        if (domeElevationLabel.isVisible())
            bounds = bounds.getUnion(domeElevationLabel.getBounds()).getUnion(domeElevationEditor.getBounds()).getUnion(domeElevationUnitLabel.getBounds());
        if (stageHeightLabel.isVisible())
            bounds = bounds.getUnion(stageHeightLabel.getBounds()).getUnion(stageHeightEditor.getBounds()).getUnion(stageHeightUnitLabel.getBounds());
        return bounds;
    }

    juce::Rectangle<int> getOriginSectionBounds() const
    {
        auto bounds = stageOriginWidthLabel.getBounds()
            .getUnion(stageOriginWidthEditor.getBounds())
            .getUnion(originFrontButton.getBounds())
            .getUnion(stageOriginDepthLabel.getBounds())
            .getUnion(stageOriginDepthEditor.getBounds())
            .getUnion(originCenterGroundButton.getBounds())
            .getUnion(stageOriginHeightLabel.getBounds())
            .getUnion(stageOriginHeightEditor.getBounds())
            .getUnion(originCenterButton.getBounds());
        return bounds;
    }

    juce::Rectangle<int> getAudioPatchingButtonBounds() const
    {
        return audioPatchingButton.getBounds();
    }

    juce::Rectangle<int> getProcessingButtonBounds() const
    {
        return processingButton.getBounds();
    }

    /** Returns the full Column 3 area (processing + binaural) so wizard card positions to the left. */
    juce::Rectangle<int> getColumn3Bounds() const
    {
        return audioPatchingButton.getBounds()
            .getUnion(processingButton.getBounds())
            .getUnion(soloModeButton.getBounds());
    }

    /** Grab focus when this tab becomes visible to prevent auto-focus on first TextEditor */
    void visibilityChanged() override
    {
        // Only grab focus if we're actually on screen (isShowing checks for peer)
        if (isShowing())
            grabKeyboardFocus();
    }

    /** Grab focus when clicking on background (not on a child component) */
    void mouseDown(const juce::MouseEvent& e) override
    {
        // Only grab focus if clicking directly on this component (not a child)
        if (e.eventComponent == this)
            grabKeyboardFocus();
    }

    /** Programmatically toggle processing on/off (for Stream Deck sync). */
    void requestToggleProcessing()       { toggleProcessing(); }

    /** Programmatically toggle binaural renderer on/off (for Stream Deck sync). */
    void requestToggleBinaural()         { toggleBinauralProcessing(); }

    /** Start processing only if currently OFF (for Stream Deck start-only button). */
    void requestStartProcessing()        { if (! processingEnabled) toggleProcessing(); }

    /** The same for a stop: the other processor of a pair stopped (Network/Pair/, stage R6). */
    void requestStopProcessing()         { if (processingEnabled) toggleProcessing(); }

    /** Start binaural only if currently OFF (for Stream Deck start-only button). */
    void requestStartBinaural()          { if (! parameters.getValueTreeState().getBinauralEnabled()) toggleBinauralProcessing(); }

    /** Programmatically open the audio interface window (for Stream Deck). */
    void requestOpenAudioInterfaceWindow()
    {
        if (onAudioInterfaceWindowRequested)
            onAudioInterfaceWindowRequested();
    }

    //==========================================================================
    // Custom keyboard focus traversal — 3 column circuits that wrap independently
    //==========================================================================

    std::unique_ptr<juce::ComponentTraverser> createKeyboardFocusTraverser() override
    {
        return std::make_unique<ColumnCircuitTraverser>(std::vector<std::vector<juce::Component*>>{
            // Column 1: Show
            { &showNameEditor, &showLocationEditor },
            // Column 2: I/O
            { &inputChannelsEditor, &stereoChannelsEditor, &outputChannelsEditor, &reverbChannelsEditor,
              &effectChannelsEditor },
            // Column 3: Stage (invisible fields skipped automatically per shape)
            { &stageWidthEditor, &stageDepthEditor,
              &stageDiameterEditor, &domeElevationEditor, &stageHeightEditor,
              &stageOriginWidthEditor, &stageOriginDepthEditor, &stageOriginHeightEditor,
              &speedOfSoundEditor, &temperatureEditor },
            // Column 4: Master
            { &masterLevelEditor, &systemLatencyEditor, &haasEffectEditor },
            // Column 5: Binaural Renderer
            { &binauralDistanceEditor, &binauralOrbitEditor,
              &binauralAttenEditor, &binauralDelayEditor }
        });
    }

    std::vector<HelpCardButton*> getVisibleHelpButtons() override
    {
        return { &overviewHelpButton, &shortcutsHelpButton, &binauralHelpButton,
                 &sessionDataHelpButton, &diagnosticsHelpButton };
    }

private:
    float layoutScale = 1.0f;  // Proportional scaling factor (1.0 = 1080p reference)
    int columnDividerX1 = 0;
    int columnDividerX2 = 0;

    /** Scale a reference pixel value by layoutScale with a 65% minimum floor */
    int scaled(int ref) const { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * layoutScale)); }

public:
    // Typed-field self-test (re-audit F8)
    juce::TextEditor& getMasterLevelEditorForTest() { return masterLevelEditor; }
    void typeIntoForTest (juce::TextEditor& editor, const juce::String& text)
    {
        editor.setText ({}, false);
        editor.insertTextAtCaret (text);   // applies the input filter, as typing does
    }
    void closeFieldForTest (juce::TextEditor& editor) { validateAndClampValue (editor); }

private:
    //==============================================================================
    // Helper methods

    void setupNumericEditors()
    {
        auto setupNumericEditor = [](juce::TextEditor& editor, bool allowNegative, bool allowDecimal) {
            juce::String allowedChars = "0123456789";
            if (allowNegative) allowedChars += "-";
            if (allowDecimal) allowedChars += ".,";   // a comma is a decimal point (re-audit F8)
            editor.setInputFilter(new juce::TextEditor::LengthAndCharacterRestriction(10, allowedChars), true);
            editor.setPopupMenuEnabled(false);
            editor.setSelectAllWhenFocused(true);
        };

        // Stage Section - floats, no negatives (take absolute value)
        setupNumericEditor(stageWidthEditor, false, true);  // 0.0 to 100.0
        setupNumericEditor(stageDepthEditor, false, true);  // 0.0 to 100.0
        setupNumericEditor(stageHeightEditor, false, true);  // 0.0 to 100.0

        // Cylinder diameter and dome elevation had no filter at all
        setupNumericEditor(stageDiameterEditor, false, true);   // 0.1 to 100.0
        setupNumericEditor(domeElevationEditor, false, true);   // 1 to 360

        // Stage Origin - floats, allows negatives
        setupNumericEditor(stageOriginWidthEditor, true, true);  // -100.0 to 200.0
        setupNumericEditor(stageOriginDepthEditor, true, true);  // -100.0 to 200.0
        setupNumericEditor(stageOriginHeightEditor, true, true);  // -100.0 to 200.0

        // Speed of Sound - float, no negative (take absolute value)
        setupNumericEditor(speedOfSoundEditor, false, true);  // 319.2 to 367.7

        // Temperature - float, allows negative
        setupNumericEditor(temperatureEditor, true, true);  // -20.0 to 60.0

        // Master Section
        setupNumericEditor(masterLevelEditor, true, true);  // -92.0 to 0.0 (allows negative)
        setupNumericEditor(systemLatencyEditor, false, true);  // 0.0 to 10.0 (no negative)
        setupNumericEditor(haasEffectEditor, false, true);  // 0.0 to 10.0 (no negative)

        // I/O Section - integers only
        setupNumericEditor(inputChannelsEditor, false, false);
        setupNumericEditor(stereoChannelsEditor, false, false);
        setupNumericEditor(outputChannelsEditor, false, false);
        setupNumericEditor(reverbChannelsEditor, false, false);
        setupNumericEditor(effectChannelsEditor, false, false);

        // Binaural Section
        setupNumericEditor(binauralDistanceEditor, false, true);  // 0.0 to 10.0
        setupNumericEditor(binauralOrbitEditor, true, true);      // -180 to 180, rounded on commit
        setupNumericEditor(binauralAttenEditor, true, true);      // -40.0 to 0.0
        setupNumericEditor(binauralDelayEditor, false, true);     // 0.0 to 100.0

        // The Listener Geometry panel's editors were never given this treatment,
        // so they had no input filter and no select-all-on-focus: clicking a
        // Yaw field showing "0" and typing "45" produced "450", which then
        // clamped to 180 — a half-turn from a keystroke that looked correct.
        setupNumericEditor(binauralListenerXEditor, true, true);  // -10.0 to 10.0
        setupNumericEditor(binauralHeightEditor, false, true);    // 0.5 to 3.0
        setupNumericEditor(binauralHeadRadiusEditor, false, true);// 6.0 to 12.0 cm
        // Whole degrees, but a decimal point is typed, not dropped: an integer
        // filter turned "45.5" into "455", which clamped to a half-turn.
        setupNumericEditor(binauralYawEditor, true, true);        // -180 to 180, rounded on commit
        setupNumericEditor(binauralPitchEditor, true, true);      // -89 to 89
        setupNumericEditor(binauralRollEditor, true, true);       // -90 to 90
    }

    //==============================================================================
    // TextEditor::Listener callbacks

    void textEditorTextChanged(juce::TextEditor& editor) override
    {
        // Don't update parameters during typing - only on Enter or focus lost
        typedInto = &editor;
    }

    void textEditorReturnKeyPressed(juce::TextEditor& editor) override
    {
        // Set flag to prevent textEditorFocusLost from re-validating
        isValidatingFromReturnKey = true;
        typedInto = nullptr;
        validateAndClampValue(editor);
        editor.giveAwayKeyboardFocus();
        isValidatingFromReturnKey = false;
    }

    void textEditorEscapeKeyPressed(juce::TextEditor& editor) override
    {
        // Every field back to what is stored, this one too: losing the focus
        // writes whatever text is in it.
        typedInto = nullptr;
        loadParametersToUI();
        editor.giveAwayKeyboardFocus();
    }

    void textEditorFocusLost(juce::TextEditor& editor) override
    {
        typedInto = nullptr;

        // Skip if we just validated via Return key (prevents double dialog)
        if (isValidatingFromReturnKey)
            return;
        validateAndClampValue(editor);
    }

    //==============================================================================
    // ValueTree::Listener callbacks

    void valueTreePropertyChanged(juce::ValueTree&, const juce::Identifier& property) override
    {
        // Rebuild binaural selector when output patches change, or how many
        // outputs the interface has
        if (property == WFSParameterIDs::patchData || property == WFSParameterIDs::cols)
            rebuildBinauralOutputSelector();

        // A cue or a dial that moves another value must not erase the text
        // being typed in a field.
        if (auto* editor = typedInto.getComponent())
        {
            const auto text = editor->getText();
            const auto selection = editor->getHighlightedRegion();
            const auto caret = editor->getCaretPosition();
            loadParametersToUI();
            editor->setText(text, false);
            editor->setCaretPosition(caret);
            if (! selection.isEmpty())
                editor->setHighlightedRegion(selection);
        }
        else
            loadParametersToUI();

        // The sampler controller written from MCP: what the selector's onChange
        // does - SamplerEnabled follows the mode, then the sampler UI, the
        // Lightpad manager and the remote's pad configuration are applied. A
        // write by tree alone used to set the mode and nothing else, and a
        // reload then forced it back to Off because SamplerEnabled stayed false.
        // The Remote pad layout written from MCP: resend the pad configuration
        // to the tablet, as the layout overlay does.
        if (property == WFSParameterIDs::remotePadGridLayout
            && WFSNetwork::getCurrentOriginTag() == WFSNetwork::OriginTag::MCP)
        {
            juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<SystemConfigTab> (this)]
            {
                if (safe != nullptr && safe->onSamplerControllerModeChanged
                    && static_cast<int> (safe->parameters.getConfigParam ("SamplerControllerMode")) == 2)
                    safe->onSamplerControllerModeChanged (2);
            });
        }

        if (property == WFSParameterIDs::samplerControllerMode
            && WFSNetwork::getCurrentOriginTag() == WFSNetwork::OriginTag::MCP)
        {
            juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<SystemConfigTab> (this)]
            {
                if (safe == nullptr)
                    return;
                const int mode = static_cast<int> (safe->parameters.getConfigParam ("SamplerControllerMode"));
                const bool enabled = mode > 0;
                safe->parameters.setConfigParam ("SamplerEnabled", enabled);
                safe->updateControllerSetupButton();
                if (safe->onSamplerEnabledChanged)
                    safe->onSamplerEnabledChanged (enabled);
                if (safe->onSamplerControllerModeChanged)
                    safe->onSamplerControllerModeChanged (mode);
                safe->resized();
            });
        }
    }

    //==============================================================================
    // Parameter management

    void loadParametersToUI()
    {
        isLoadingParameters = true;

        // String values
        showNameEditor.setText(parameters.getConfigParam("ShowName").toString(), false);
        showLocationEditor.setText(parameters.getConfigParam("ShowLocation").toString(), false);

        // Channel counts - use dedicated getters for reliable values. The
        // input field shows the MONO count; the stereo field the pairs
        // (both derived from the per-channel types; order is free).
        {
            const int totalIn  = parameters.getNumInputChannels();
            const int stereoIn = parameters.getValueTreeState().getNumStereoInputChannels();
            inputChannelsEditor.setText(juce::String(totalIn - stereoIn), false);
            stereoChannelsEditor.setText(juce::String(stereoIn), false);
        }
        outputChannelsEditor.setText(juce::String(parameters.getNumOutputChannels()), false);
        reverbChannelsEditor.setText(juce::String(parameters.getNumReverbChannels()), false);
        effectChannelsEditor.setText(juce::String(parameters.getNumEffectChannels()), false);

        // Stage shape selector
        int shapeId = (int)parameters.getConfigParam("StageShape");
        stageShapeSelector.setSelectedId(shapeId + 1, juce::dontSendNotification);  // +1 because ComboBox IDs start at 1

        // Float values - format with 2 decimal places to avoid precision issues
        stageWidthEditor.setText(juce::String((float)parameters.getConfigParam("StageWidth"), 2), false);
        stageDepthEditor.setText(juce::String((float)parameters.getConfigParam("StageDepth"), 2), false);
        stageHeightEditor.setText(juce::String((float)parameters.getConfigParam("StageHeight"), 2), false);
        stageDiameterEditor.setText(juce::String((float)parameters.getConfigParam("StageDiameter"), 2), false);
        domeElevationEditor.setText(juce::String((float)parameters.getConfigParam("DomeElevation"), 0), false);
        stageOriginWidthEditor.setText(juce::String((float)parameters.getConfigParam("StageOriginWidth"), 2), false);
        stageOriginDepthEditor.setText(juce::String((float)parameters.getConfigParam("StageOriginDepth"), 2), false);
        stageOriginHeightEditor.setText(juce::String((float)parameters.getConfigParam("StageOriginHeight"), 2), false);
        speedOfSoundEditor.setText(juce::String((float)parameters.getConfigParam("SpeedOfSound"), 2), false);
        temperatureEditor.setText(juce::String((float)parameters.getConfigParam("Temperature"), 2), false);

        // Update visibility based on shape
        updateStageParameterVisibility();
        masterLevelEditor.setText(juce::String((float)parameters.getConfigParam("MasterLevel"), 2), false);
        systemLatencyEditor.setText(juce::String((float)parameters.getConfigParam("SystemLatency"), 2), false);
        haasEffectEditor.setText(juce::String((float)parameters.getConfigParam("HaasEffect"), 2), false);

        selectStoredAlgorithm();

#if WFS_GPU_NATIVE
        {
            int gpuDepth = (int)parameters.getConfigParam("GpuPipelineDepth");
            if (gpuDepth < 1 || gpuDepth > 8)
                gpuDepth = 4;
            gpuDepthSelector.setSelectedId(gpuDepth, juce::dontSendNotification);
            updateGpuDepthVisibility();
        }
#endif

        // Color scheme selector - update UI and apply the theme
        int colorSchemeId = (int)parameters.getConfigParam("ColorScheme");
        colorSchemeSelector.setSelectedId(colorSchemeId + 1, juce::dontSendNotification);  // +1 for ComboBox
        ColorScheme::Manager::getInstance().setTheme(colorSchemeId);  // Actually apply the theme

        // Processing button state
        processingEnabled = (bool)parameters.getConfigParam("ProcessingEnabled");
        processingButton.setButtonText(processingEnabled ? LOC("systemConfig.buttons.processingOn") : LOC("systemConfig.buttons.processingOff"));
        gettingStartedButton.setVisible(!processingEnabled);

        // Dials and Buttons device selector
        {
            int dbDevice = (int) parameters.getConfigParam ("DialsAndButtonsDevice");
            dialsAndButtonsSelector.setSelectedId (dbDevice + 1, juce::dontSendNotification);
        }

        // Position Control device selector
        {
            int pcDevice = (int) parameters.getConfigParam ("PositionControlDevice");
            positionControlSelector.setSelectedId (pcDevice + 1, juce::dontSendNotification);
        }

        // Sampler controller mode (fused selector)
        {
            int ctrlMode = static_cast<int> (parameters.getConfigParam ("SamplerControllerMode"));
            controllerModeSelector.setSelectedId (ctrlMode + 1, juce::dontSendNotification);
            updateControllerSetupButton();
        }

        // Lightpad split state restored from ValueTree on topology change

        // Solo mode button
        updateSoloModeButtonText();

        // Binaural section
        auto& vts = parameters.getValueTreeState();
        auto binauralState = vts.getBinauralState();

        // Enable button
        bool binauralEnabled = (bool)binauralState.getProperty(WFSParameterIDs::binauralEnabled,
                                                                WFSParameterDefaults::binauralEnabledDefault);
        binauralEnableButton.setButtonText(binauralEnabled ? LOC("systemConfig.buttons.binauralOn")
                                                            : LOC("systemConfig.buttons.binauralOff"));

        int binauralChannel = (int)binauralState.getProperty(WFSParameterIDs::binauralOutputChannel,
                                                              WFSParameterDefaults::binauralOutputChannelDefault);
        int selectedId = (binauralChannel == -1) ? 1 : (binauralChannel / 2 + 2);
        binauralOutputSelector.setSelectedId(selectedId, juce::dontSendNotification);

        // Render mode
        int renderMode = juce::jlimit(WFSParameterDefaults::binauralRenderModeMin,
                                      WFSParameterDefaults::binauralRenderModeMax,
                                      (int)binauralState.getProperty(WFSParameterIDs::binauralRenderMode,
                                                                     WFSParameterDefaults::binauralRenderModeDefault));
        binauralModeSelector.setSelectedId(renderMode + 1, juce::dontSendNotification);
        updateBinauralModeControlsVisibility();

        // HRTF listener geometry + manual orientation
        binauralListenerXEditor.setText(juce::String((float)binauralState.getProperty(
            WFSParameterIDs::binauralListenerX, WFSParameterDefaults::binauralListenerXDefault), 2), juce::dontSendNotification);
        binauralHeightEditor.setText(juce::String((float)binauralState.getProperty(
            WFSParameterIDs::binauralListenerHeight, WFSParameterDefaults::binauralListenerHeightDefault), 2), juce::dontSendNotification);
        binauralHeadRadiusEditor.setText(juce::String((float)binauralState.getProperty(
            WFSParameterIDs::binauralHeadRadius, WFSParameterDefaults::binauralHeadRadiusDefault) * 100.0f, 2), juce::dontSendNotification);
        {
            const float yawDeg = juce::jlimit(WFSParameterDefaults::binauralListenerYawMin,
                                              WFSParameterDefaults::binauralListenerYawMax,
                                              (float)binauralState.getProperty(
                WFSParameterIDs::binauralListenerYaw, WFSParameterDefaults::binauralListenerYawDefault));
            binauralYawEditor.setText(juce::String(yawDeg, 0), juce::dontSendNotification);
            binauralYawValueLabel.setText(juce::String(juce::roundToInt(yawDeg)), juce::dontSendNotification);
            binauralYawDial.setAngle(yawDeg);   // isLoadingParameters gates the write-back
        }
        binauralPitchEditor.setText(juce::String((float)binauralState.getProperty(
            WFSParameterIDs::binauralListenerPitch, WFSParameterDefaults::binauralListenerPitchDefault), 0), juce::dontSendNotification);
        binauralRollEditor.setText(juce::String((float)binauralState.getProperty(
            WFSParameterIDs::binauralListenerRoll, WFSParameterDefaults::binauralListenerRollDefault), 0), juce::dontSendNotification);

        // Distance
        float distance = (float)binauralState.getProperty(WFSParameterIDs::binauralListenerDistance,
                                                           WFSParameterDefaults::binauralListenerDistanceDefault);
        binauralDistanceSlider.setValue(distance / WFSParameterDefaults::binauralListenerDistanceMax);
        binauralDistanceEditor.setText(juce::String(distance, 1), juce::dontSendNotification);

        // Angle
        int angle = (int)binauralState.getProperty(WFSParameterIDs::binauralListenerAngle,
                                                    WFSParameterDefaults::binauralListenerAngleDefault);
        binauralOrbitDial.setAngle((float)angle);
        binauralOrbitEditor.setText(juce::String(angle), juce::dontSendNotification);

        // Attenuation
        float attenDb = (float)binauralState.getProperty(WFSParameterIDs::binauralAttenuation,
                                                          WFSParameterDefaults::binauralAttenuationDefault);
        float attenSliderVal = (attenDb - WFSParameterDefaults::binauralAttenuationMin) /
                               (WFSParameterDefaults::binauralAttenuationMax - WFSParameterDefaults::binauralAttenuationMin);
        binauralAttenSlider.setValue(attenSliderVal);
        binauralAttenEditor.setText(juce::String(attenDb, 1), juce::dontSendNotification);

        // Delay
        float delayMs = (float)binauralState.getProperty(WFSParameterIDs::binauralDelay,
                                                          WFSParameterDefaults::binauralDelayDefault);
        binauralDelaySlider.setValue(delayMs / WFSParameterDefaults::binauralDelayMax);
        binauralDelayEditor.setText(juce::String(delayMs, 1), juce::dontSendNotification);

        // Update I/O controls enabled state based on processing state
        updateIOControlsEnabledState();

        // Update binaural controls enabled state based on output selection
        updateBinauralControlsEnabledState();

        isLoadingParameters = false;
    }

    void updateParameterFromEditor(juce::TextEditor& editor)
    {
        auto text = editor.getText();

        if (&editor == &showNameEditor)
            parameters.setConfigParam("ShowName", text);
        else if (&editor == &showLocationEditor)
            parameters.setConfigParam("ShowLocation", text);
        else if (&editor == &inputChannelsEditor || &editor == &stereoChannelsEditor)
        {
            // Global composition counts (stable-number model): raising a
            // count APPENDS channels after the last one; lowering it removes
            // the LAST channel(s) of that type in DISPLAY order — the bottom of
            // the Arrange list, which the operator can see. Numbers never shift
            // and removals leave permanent gaps. Arrangement (mono/stereo
            // interleaving) is done by drag in the channel-order dialog; a
            // channel's type is fixed at creation.
            const bool editingStereo = (&editor == &stereoChannelsEditor);
            auto& vts = parameters.getValueTreeState();
            const int currentTotal  = parameters.getNumInputChannels();
            const int currentStereo = vts.getNumStereoInputChannels();
            const int currentMono   = currentTotal - currentStereo;

            int newMono   = currentMono;
            int newStereo = currentStereo;
            if (editingStereo)
                newStereo = juce::jlimit(0, juce::jmin(WFSParameterDefaults::maxStereoChannels,
                                                       WFSParameterDefaults::maxInputChannels - currentMono),
                                         text.getIntValue());
            else
                newMono = juce::jlimit(1, WFSParameterDefaults::maxInputChannels - currentStereo,
                                       text.getIntValue());

            const int newTotal = newMono + newStereo;

            auto apply = [this, newMono, newStereo]()
            {
                WFSLogger::getInstance().logInfo("Input counts applied: "
                    + juce::String(newMono) + " mono + " + juce::String(newStereo) + " stereo");
                parameters.getValueTreeState().setInputChannelCounts(newMono, newStereo);
                notifyChannelCountChanged();
                loadParametersToUI();   // both fields re-read (clamps may have adjusted the entry)
            };

            if (newTotal < currentTotal)
            {
                // Prevent multiple dialogs from appearing
                if (isShowingChannelReductionDialog)
                {
                    editor.setText(juce::String(editingStereo ? currentStereo : currentMono), false);
                    return;
                }
                isShowingChannelReductionDialog = true;

                // Name what will go — by name, number and type — captured by
                // SLOT before anything mutates, from the very walk
                // setInputChannelCounts runs: the last of that type in display
                // order. This used to predict by highest NUMBER, which on a
                // latched list that has been dragged is a different channel:
                // the dialog promised #12 and the code removed #9.
                juce::StringArray rows;
                for (const auto& victim : vts.predictInputChannelReduction(newMono, newStereo))
                    rows.add(LOC("systemConfig.dialogs.reduceInputChannels.row")
                                 .replace("{channel}", describeInputChannel(victim)));

                auto options = juce::MessageBoxOptions()
                    .withIconType(juce::MessageBoxIconType::WarningIcon)
                    .withTitle(LOC("systemConfig.dialogs.reduceInputChannels.title"))
                    .withMessage(LOC("systemConfig.dialogs.reduceInputChannels.messageList")
                                     .replace("{rows}", rows.joinIntoString("\n")))
                    .withButton(LOC("systemConfig.dialogs.reduce"), 1)
                    .withButton(juce::MessageBoxButtonOptions(LOC("common.cancel"), 0).withRole(juce::MessageBoxButtonRole::cancel))
                    .withAssociatedComponent(this);

                MessageBoxes::showAsync(options,
                    [this, apply, currentMono, currentStereo](int result) {
                    isShowingChannelReductionDialog = false;
                    if (result == 1)  // Reduce pressed
                        apply();
                    else  // Cancel pressed - restore original values
                    {
                        inputChannelsEditor.setText(juce::String(currentMono), false);
                        stereoChannelsEditor.setText(juce::String(currentStereo), false);
                    }
                });
            }
            else
            {
                apply();
            }
        }
        else if (&editor == &outputChannelsEditor)
        {
            int newOutputs = text.getIntValue();
            int currentOutputs = parameters.getNumOutputChannels();
            if (newOutputs < currentOutputs)
            {
                // Prevent multiple dialogs from appearing
                if (isShowingChannelReductionDialog)
                {
                    outputChannelsEditor.setText(juce::String(currentOutputs), false);
                    return;
                }
                isShowingChannelReductionDialog = true;

                // Show JUCE AlertWindow confirmation dialog for reducing channels
                auto options = juce::MessageBoxOptions()
                    .withIconType(juce::MessageBoxIconType::WarningIcon)
                    .withTitle(LOC("systemConfig.dialogs.reduceOutputChannels.title"))
                    .withMessage(LocalizationManager::getInstance().get(
                        "systemConfig.dialogs.reduceOutputChannels.message",
                        {{"current", juce::String(currentOutputs)},
                         {"new", juce::String(newOutputs)},
                         {"channels", numbersFromSlot(newOutputs, currentOutputs, [this](int slot)
                              { return parameters.getValueTreeState().getOutputChannelNumber(slot); })}}))
                    .withButton(LOC("systemConfig.dialogs.reduce"), 1)
                    .withButton(juce::MessageBoxButtonOptions(LOC("common.cancel"), 0).withRole(juce::MessageBoxButtonRole::cancel))
                    .withAssociatedComponent(this);

                MessageBoxes::showAsync(options, [this, newOutputs, currentOutputs](int result) {
                    isShowingChannelReductionDialog = false;
                    if (result == 1)  // Reduce pressed
                    {
                        parameters.setNumOutputChannels(newOutputs);
                        notifyChannelCountChanged();
                    }
                    else  // Cancel pressed - restore original value
                    {
                        outputChannelsEditor.setText(juce::String(currentOutputs), false);
                    }
                });
            }
            else
            {
                parameters.setNumOutputChannels(newOutputs);
                notifyChannelCountChanged();
            }
        }
        else if (&editor == &reverbChannelsEditor)
        {
            int newReverbs = text.getIntValue();
            int currentReverbs = parameters.getNumReverbChannels();
            if (newReverbs < currentReverbs)
            {
                // Prevent multiple dialogs from appearing
                if (isShowingChannelReductionDialog)
                {
                    reverbChannelsEditor.setText(juce::String(currentReverbs), false);
                    return;
                }
                isShowingChannelReductionDialog = true;

                // Show JUCE AlertWindow confirmation dialog for reducing channels
                auto options = juce::MessageBoxOptions()
                    .withIconType(juce::MessageBoxIconType::WarningIcon)
                    .withTitle(LOC("systemConfig.dialogs.reduceReverbChannels.title"))
                    .withMessage(LocalizationManager::getInstance().get(
                        "systemConfig.dialogs.reduceReverbChannels.message",
                        {{"current", juce::String(currentReverbs)},
                         {"new", juce::String(newReverbs)},
                         {"start", juce::String(newReverbs + 1)},
                         {"end", juce::String(currentReverbs)}}))
                    .withButton(LOC("systemConfig.dialogs.reduce"), 1)
                    .withButton(juce::MessageBoxButtonOptions(LOC("common.cancel"), 0).withRole(juce::MessageBoxButtonRole::cancel))
                    .withAssociatedComponent(this);

                MessageBoxes::showAsync(options, [this, newReverbs, currentReverbs](int result) {
                    isShowingChannelReductionDialog = false;
                    if (result == 1)  // Reduce pressed
                    {
                        parameters.setNumReverbChannels(newReverbs);
                        notifyChannelCountChanged();
                    }
                    else  // Cancel pressed - restore original value
                    {
                        reverbChannelsEditor.setText(juce::String(currentReverbs), false);
                    }
                });
            }
            else
            {
                parameters.setNumReverbChannels(newReverbs);
                notifyChannelCountChanged();
            }
        }
        else if (&editor == &effectChannelsEditor)
        {
            int newEffects = juce::jlimit(0, WFSParameterDefaults::maxEffectChannels, text.getIntValue());
            int currentEffects = parameters.getNumEffectChannels();

            // Clamp visibly rather than silently: setNumEffectChannels would
            // answer "set 40" with a quiet 32, and the operator would be left
            // believing in eight channels that are not there.
            if (newEffects != text.getIntValue())
                effectChannelsEditor.setText(juce::String(newEffects), false);

            if (newEffects < currentEffects)
            {
                if (isShowingChannelReductionDialog)
                {
                    effectChannelsEditor.setText(juce::String(currentEffects), false);
                    return;
                }
                isShowingChannelReductionDialog = true;

                auto options = juce::MessageBoxOptions()
                    .withIconType(juce::MessageBoxIconType::WarningIcon)
                    .withTitle(LOC("systemConfig.dialogs.reduceEffectChannels.title"))
                    .withMessage(LocalizationManager::getInstance().get(
                        "systemConfig.dialogs.reduceEffectChannels.message",
                        {{"current", juce::String(currentEffects)},
                         {"new", juce::String(newEffects)},
                         {"channels", numbersFromSlot(newEffects, currentEffects, [this](int slot)
                              { return parameters.getValueTreeState().getEffectChannelNumber(slot); })}}))
                    .withButton(LOC("systemConfig.dialogs.reduce"), 1)
                    .withButton(juce::MessageBoxButtonOptions(LOC("common.cancel"), 0).withRole(juce::MessageBoxButtonRole::cancel))
                    .withAssociatedComponent(this);

                MessageBoxes::showAsync(options, [this, newEffects, currentEffects](int result) {
                    isShowingChannelReductionDialog = false;
                    if (result == 1)
                    {
                        parameters.setNumEffectChannels(newEffects);
                        notifyChannelCountChanged();
                    }
                    else
                    {
                        effectChannelsEditor.setText(juce::String(currentEffects), false);
                    }
                });
            }
            else if (newEffects != currentEffects)
            {
                parameters.setNumEffectChannels(newEffects);
                notifyChannelCountChanged();
            }
        }
        else if (&editor == &stageWidthEditor)
        {
            parameters.setConfigParam("StageWidth", text.getFloatValue());
            onStageDimensionsChanged();
        }
        else if (&editor == &stageDepthEditor)
        {
            parameters.setConfigParam("StageDepth", text.getFloatValue());
            onStageDimensionsChanged();
        }
        else if (&editor == &stageHeightEditor)
        {
            parameters.setConfigParam("StageHeight", text.getFloatValue());
            onStageDimensionsChanged();
        }
        else if (&editor == &stageDiameterEditor)
        {
            parameters.setConfigParam("StageDiameter", text.getFloatValue());
            onStageDimensionsChanged();
        }
        else if (&editor == &domeElevationEditor)
            parameters.setConfigParam("DomeElevation", text.getFloatValue());
        else if (&editor == &stageOriginWidthEditor)
        {
            parameters.setConfigParam("StageOriginWidth", text.getFloatValue());
            onOriginChanged();
        }
        else if (&editor == &stageOriginDepthEditor)
        {
            parameters.setConfigParam("StageOriginDepth", text.getFloatValue());
            onOriginChanged();
        }
        else if (&editor == &stageOriginHeightEditor)
        {
            parameters.setConfigParam("StageOriginHeight", text.getFloatValue());
            onOriginChanged();
        }
        else if (&editor == &speedOfSoundEditor)
        {
            float speedOfSound = text.getFloatValue();
            parameters.setConfigParam("SpeedOfSound", speedOfSound);
            // Calculate and update temperature: T = (c - 331.3) / 0.606
            float temperature = (speedOfSound - 331.3f) / 0.606f;
            temperature = juce::jlimit(-20.0f, 60.0f, temperature);
            parameters.setConfigParam("Temperature", temperature);
        }
        else if (&editor == &temperatureEditor)
        {
            float temperature = text.getFloatValue();
            parameters.setConfigParam("Temperature", temperature);
            // Calculate and update speed of sound: c = 331.3 + 0.606 * T
            float speedOfSound = 331.3f + 0.606f * temperature;
            speedOfSound = juce::jlimit(319.2f, 367.7f, speedOfSound);
            parameters.setConfigParam("SpeedOfSound", speedOfSound);
        }
        else if (&editor == &masterLevelEditor)
            parameters.setConfigParam("MasterLevel", text.getFloatValue());
        else if (&editor == &systemLatencyEditor)
            parameters.setConfigParam("SystemLatency", text.getFloatValue());
        else if (&editor == &haasEffectEditor)
            parameters.setConfigParam("HaasEffect", text.getFloatValue());
        // Binaural editors
        else if (&editor == &binauralDistanceEditor)
        {
            float distance = text.getFloatValue();
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralListenerDistance, distance, nullptr);
            binauralDistanceSlider.setValue(distance / WFSParameterDefaults::binauralListenerDistanceMax);
        }
        else if (&editor == &binauralOrbitEditor)
        {
            int angle = text.getIntValue();
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralListenerAngle, angle, nullptr);
            binauralOrbitDial.setAngle((float)angle);
        }
        else if (&editor == &binauralAttenEditor)
        {
            float attenDb = text.getFloatValue();
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralAttenuation, attenDb, nullptr);
            float sliderVal = (attenDb - WFSParameterDefaults::binauralAttenuationMin) /
                              (WFSParameterDefaults::binauralAttenuationMax - WFSParameterDefaults::binauralAttenuationMin);
            binauralAttenSlider.setValue(sliderVal);
        }
        else if (&editor == &binauralDelayEditor)
        {
            float delayMs = text.getFloatValue();
            auto& vts = parameters.getValueTreeState();
            vts.getBinauralState().setProperty(WFSParameterIDs::binauralDelay, delayMs, nullptr);
            binauralDelaySlider.setValue(delayMs / WFSParameterDefaults::binauralDelayMax);
        }
        else if (&editor == &binauralListenerXEditor)
            parameters.getValueTreeState().getBinauralState().setProperty(
                WFSParameterIDs::binauralListenerX, text.getFloatValue(), nullptr);
        else if (&editor == &binauralHeightEditor)
            parameters.getValueTreeState().getBinauralState().setProperty(
                WFSParameterIDs::binauralListenerHeight, text.getFloatValue(), nullptr);
        else if (&editor == &binauralHeadRadiusEditor)
            parameters.getValueTreeState().getBinauralState().setProperty(
                WFSParameterIDs::binauralHeadRadius, text.getFloatValue() / 100.0f, nullptr);  // cm → m
        else if (&editor == &binauralYawEditor)
        {
            const float yawDeg = text.getFloatValue();
            parameters.getValueTreeState().getBinauralState().setProperty(
                WFSParameterIDs::binauralListenerYaw, yawDeg, nullptr);
            // Same parameter, two views: keep the dial and its readout with the
            // typed value. Suppressed so the dial's in-setter callback does not
            // write the value straight back.
            const juce::ScopedValueSetter<bool> guard(isSuppressingYawWrite, true);
            binauralYawDial.setAngle(yawDeg);
            binauralYawValueLabel.setText(juce::String(juce::roundToInt(yawDeg)), juce::dontSendNotification);
        }
        else if (&editor == &binauralPitchEditor)
            parameters.getValueTreeState().getBinauralState().setProperty(
                WFSParameterIDs::binauralListenerPitch, text.getFloatValue(), nullptr);
        else if (&editor == &binauralRollEditor)
            parameters.getValueTreeState().getBinauralState().setProperty(
                WFSParameterIDs::binauralListenerRoll, text.getFloatValue(), nullptr);
    }

    void validateAndClampValue(juce::TextEditor& editor)
    {
        // A focus/return event arriving while loadParametersToUI() is
        // rewriting the editors (ValueTree listeners fire synchronously
        // during channel-count writes) must not re-enter the write path with
        // half-updated state.
        if (isLoadingParameters)
            return;

        auto text = editor.getText();

        // String fields - just update parameter, no validation needed
        if (&editor == &showNameEditor || &editor == &showLocationEditor)
        {
            updateParameterFromEditor(editor);
            return;
        }

        // If empty, restore default
        if (text.isEmpty())
        {
            loadParametersToUI();
            return;
        }

        // Read as typed (comma decimals, units ignored); text with no number in
        // it - "-", ".", a stray letter - restores like empty text, where it
        // used to write 0 (a master level of 0 dB) (re-audit F8).
        const auto typed = TypedTextField::parse(text);
        if (! typed)
        {
            loadParametersToUI();
            return;
        }
        float value = *typed;

        // Validate and clamp based on CSV specifications
        // Take absolute value for fields that don't allow negatives
        if (&editor == &stageWidthEditor)
            value = juce::jlimit(0.0f, 100.0f, std::abs(value));
        else if (&editor == &stageDepthEditor)
            value = juce::jlimit(0.0f, 100.0f, std::abs(value));
        else if (&editor == &stageHeightEditor)
            value = juce::jlimit(0.0f, 100.0f, std::abs(value));
        else if (&editor == &stageDiameterEditor)
            value = juce::jlimit(0.1f, 100.0f, std::abs(value));  // Min 0.1m, max 100m
        else if (&editor == &domeElevationEditor)
            value = juce::jlimit(1.0f, 360.0f, std::abs(value));  // Min 1°, max 360°
        else if (&editor == &stageOriginWidthEditor)
            value = juce::jlimit(-100.0f, 200.0f, value);  // Allows negative
        else if (&editor == &stageOriginDepthEditor)
            value = juce::jlimit(-100.0f, 200.0f, value);  // Allows negative
        else if (&editor == &stageOriginHeightEditor)
            value = juce::jlimit(-100.0f, 200.0f, value);  // Allows negative
        else if (&editor == &speedOfSoundEditor)
            value = juce::jlimit(319.2f, 367.7f, std::abs(value));
        else if (&editor == &temperatureEditor)
            value = juce::jlimit(-20.0f, 60.0f, value);  // Allows negative
        else if (&editor == &masterLevelEditor)
            value = juce::jlimit(-92.0f, 0.0f, value);  // Allows negative
        else if (&editor == &systemLatencyEditor)
            value = juce::jlimit(0.0f, 10.0f, std::abs(value));
        else if (&editor == &haasEffectEditor)
            value = juce::jlimit(0.0f, 10.0f, std::abs(value));
        // Binaural editors
        else if (&editor == &binauralDistanceEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralListenerDistanceMin,
                                 WFSParameterDefaults::binauralListenerDistanceMax, std::abs(value));
        else if (&editor == &binauralOrbitEditor)
            value = juce::jlimit((float)WFSParameterDefaults::binauralListenerAngleMin,
                                 (float)WFSParameterDefaults::binauralListenerAngleMax, value);
        else if (&editor == &binauralAttenEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralAttenuationMin,
                                 WFSParameterDefaults::binauralAttenuationMax, value);
        else if (&editor == &binauralDelayEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralDelayMin,
                                 WFSParameterDefaults::binauralDelayMax, std::abs(value));
        else if (&editor == &binauralListenerXEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralListenerXMin,
                                 WFSParameterDefaults::binauralListenerXMax, value);
        else if (&editor == &binauralHeightEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralListenerHeightMin,
                                 WFSParameterDefaults::binauralListenerHeightMax, std::abs(value));
        else if (&editor == &binauralHeadRadiusEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralHeadRadiusMin * 100.0f,
                                 WFSParameterDefaults::binauralHeadRadiusMax * 100.0f, std::abs(value));  // cm
        else if (&editor == &binauralYawEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralListenerYawMin,
                                 WFSParameterDefaults::binauralListenerYawMax, value);
        else if (&editor == &binauralPitchEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralListenerPitchMin,
                                 WFSParameterDefaults::binauralListenerPitchMax, value);
        else if (&editor == &binauralRollEditor)
            value = juce::jlimit(WFSParameterDefaults::binauralListenerRollMin,
                                 WFSParameterDefaults::binauralListenerRollMax, value);
        else if (&editor == &reverbChannelsEditor)
            value = juce::jlimit(0.0f, (float)WFSParameterDefaults::maxReverbChannels, std::abs(value));
        else if (&editor == &effectChannelsEditor)
            value = juce::jlimit(0.0f, (float)WFSParameterDefaults::maxEffectChannels, std::abs(value));
        else if (&editor == &stereoChannelsEditor)
            value = juce::jlimit(0.0f, (float)WFSParameterDefaults::maxStereoChannels, std::abs(value));

        // Update display with clamped value
        if (&editor == &inputChannelsEditor || &editor == &stereoChannelsEditor ||
            &editor == &outputChannelsEditor ||
            &editor == &reverbChannelsEditor || &editor == &effectChannelsEditor ||
            &editor == &binauralOrbitEditor)
        {
            // A channel count is a whole number of channels. Left out of this
            // list an editor falls through to the two-decimal branch below and
            // reads "3.00", which is not a count of anything. The orbit angle
            // is rounded, not truncated.
            editor.setText(juce::String(juce::roundToInt(value)), false);
        }
        else if (&editor == &binauralDistanceEditor || &editor == &binauralAttenEditor ||
                 &editor == &binauralDelayEditor)
        {
            editor.setText(juce::String(value, 1), false);  // 1 decimal place for binaural
        }
        else if (&editor == &binauralYawEditor || &editor == &binauralPitchEditor ||
                 &editor == &binauralRollEditor)
        {
            editor.setText(juce::String(value, 0), false);  // whole degrees
        }
        else
        {
            editor.setText(juce::String(value, 2), false);
        }

        // Update parameter
        updateParameterFromEditor(editor);
    }

    //==============================================================================
    // Processing toggle

    void toggleProcessing()
    {
        processingEnabled = !processingEnabled;
        processingButton.setButtonText(processingEnabled ? LOC("systemConfig.buttons.processingOn") : LOC("systemConfig.buttons.processingOff"));
        gettingStartedButton.setVisible(!processingEnabled);
        parameters.setConfigParam("ProcessingEnabled", processingEnabled);

        // Lock/unlock I/O controls based on processing state
        updateIOControlsEnabledState();

        // Notify MainComponent of processing state change
        if (onProcessingChanged)
            onProcessingChanged(processingEnabled);
    }

    void toggleBinauralProcessing()
    {
        // Don't allow enabling if no output is selected
        if (binauralOutputSelector.getSelectedId() == 1)
            return;

        auto& vts = parameters.getValueTreeState();
        bool currentState = vts.getBinauralEnabled();
        bool newState = !currentState;
        vts.setBinauralEnabled(newState);
        binauralEnableButton.setButtonText(newState ? LOC("systemConfig.buttons.binauralOn")
                                                     : LOC("systemConfig.buttons.binauralOff"));
        updateBinauralControlsEnabledState();

        if (onBinauralChanged)
            onBinauralChanged(newState);
    }

    // Toggle functions removed — combobox onChange callbacks handle state changes directly

public:
    //==============================================================================
    // Lightpad mini-map: visual representation of detected Lightpad topology
    //==============================================================================
    void updateLightpadLayout (const std::vector<PadLayoutInfo>& pads)
    {
        lightpadPadLayouts = pads;

        // Restore split state from ValueTree
        auto config = parameters.getValueTreeState().getConfigState();
        auto ui = config.getChildWithName (WFSParameterIDs::UI);
        if (ui.isValid())
        {
            const juce::Identifier splitIds[3] = {
                WFSParameterIDs::lightpadPad0Split,
                WFSParameterIDs::lightpadPad1Split,
                WFSParameterIDs::lightpadPad2Split
            };
            for (auto& pl : lightpadPadLayouts)
                if (pl.padIndex >= 0 && pl.padIndex < 3)
                    pl.isSplit = static_cast<int> (ui.getProperty (splitIds[pl.padIndex], 0)) != 0;
        }

        resized();
        repaint();
    }

    void updateControllerSetupButton()
    {
        int mode = controllerModeSelector.getSelectedId() - 1;

        lightpadArrangementButton.setVisible (mode == 1);
        lightpadArrangementButton.setEnabled (! lightpadPadLayouts.empty());

        remotePadSetupButton.setVisible (mode == 2);
    }

    void showRemotePadSetupOverlay()
    {
        auto* parent = getTopLevelComponent();
        if (parent == nullptr) return;

        int currentLayout = static_cast<int> (parameters.getConfigParam ("RemotePadGridLayout"));

        // Create an overlay component with two visual grid options
        class RemoteGridOverlay : public juce::Component
        {
        public:
            RemoteGridOverlay (int current, std::function<void (int)> onSelect,
                               std::function<void()> onDismiss)
                : selectedLayout (current), selectCallback (std::move (onSelect)),
                  dismissCallback (std::move (onDismiss))
            {
            }

            void paint (juce::Graphics& g) override
            {
                // Scrim behind the dialog stays a translucent black regardless of theme,
                // so the modal focus is clear on both light and dark backgrounds.
                g.fillAll (juce::Colour (0xCC000000));

                auto area = getLocalBounds().reduced (40).withSizeKeepingCentre (360, 220);
                g.setColour (ColorScheme::get().surfaceCard);
                g.fillRoundedRectangle (area.toFloat(), 8.0f);
                g.setColour (ColorScheme::get().buttonBorder);
                g.drawRoundedRectangle (area.toFloat(), 8.0f, 1.0f);

                g.setColour (ColorScheme::get().textPrimary);
                g.setFont (juce::FontOptions (14.0f));
                g.drawText (LOC ("sampler.remote.gridLayout"), area.removeFromTop (30),
                            juce::Justification::centred);

                auto gridsArea = area.reduced (20, 10);
                int halfW = gridsArea.getWidth() / 2 - 10;

                // Draw 3×2 grid
                auto grid3x2 = gridsArea.removeFromLeft (halfW);
                drawGrid (g, grid3x2, 3, 2, selectedLayout == 0);

                gridsArea.removeFromLeft (20);

                // Draw 5×3 grid
                auto grid5x3 = gridsArea.removeFromLeft (halfW);
                drawGrid (g, grid5x3, 5, 3, selectedLayout == 1);

                grid3x2Bounds = grid3x2;
                grid5x3Bounds = grid5x3;
            }

            void drawGrid (juce::Graphics& g, juce::Rectangle<int> area,
                           int cols, int rows, bool selected)
            {
                if (selected)
                {
                    g.setColour (juce::Colour (0xFF338C33).withAlpha (0.3f));
                    g.fillRoundedRectangle (area.toFloat().expanded (4), 4.0f);
                    g.setColour (juce::Colour (0xFF338C33));
                    g.drawRoundedRectangle (area.toFloat().expanded (4), 4.0f, 2.0f);
                }

                int pad = 2;
                float cellW = static_cast<float> (area.getWidth() - (cols - 1) * pad) / cols;
                float cellH = static_cast<float> (area.getHeight() - 20 - (rows - 1) * pad) / rows;
                float startY = static_cast<float> (area.getY());

                for (int r = 0; r < rows; ++r)
                {
                    for (int c = 0; c < cols; ++c)
                    {
                        float cx = area.getX() + c * (cellW + pad);
                        float cy = startY + r * (cellH + pad);
                        auto cell = juce::Rectangle<float> (cx, cy, cellW, cellH);
                        g.setColour (ColorScheme::get().buttonNormal);
                        g.fillRoundedRectangle (cell, 2.0f);
                        g.setColour (ColorScheme::get().buttonBorder);
                        g.drawRoundedRectangle (cell, 2.0f, 1.0f);

                        g.setColour (ColorScheme::get().textSecondary);
                        g.setFont (juce::FontOptions (juce::jmin (cellW * 0.4f, 10.0f)));
                        g.drawText (juce::String (r * cols + c + 1), cell,
                                    juce::Justification::centred);
                    }
                }

                // Label below
                g.setColour (ColorScheme::get().textPrimary);
                g.setFont (juce::FontOptions (12.0f));
                g.drawText (juce::String (cols) + "x" + juce::String (rows),
                            area.getX(), area.getBottom() - 18, area.getWidth(), 18,
                            juce::Justification::centred);
            }

            void mouseDown (const juce::MouseEvent& e) override
            {
                if (grid3x2Bounds.contains (e.getPosition()))
                {
                    if (selectCallback) selectCallback (0);
                    if (dismissCallback) dismissCallback();
                }
                else if (grid5x3Bounds.contains (e.getPosition()))
                {
                    if (selectCallback) selectCallback (1);
                    if (dismissCallback) dismissCallback();
                }
                else
                {
                    if (dismissCallback) dismissCallback();
                }
            }

        private:
            int selectedLayout;
            std::function<void (int)> selectCallback;
            std::function<void()> dismissCallback;
            juce::Rectangle<int> grid3x2Bounds, grid5x3Bounds;
        };

        auto* overlay = new RemoteGridOverlay (currentLayout,
            [this] (int layout)
            {
                parameters.setConfigParam ("RemotePadGridLayout", layout);
                if (onSamplerControllerModeChanged)
                    onSamplerControllerModeChanged (2);
            },
            [parent] ()
            {
                for (int i = parent->getNumChildComponents() - 1; i >= 0; --i)
                {
                    auto* child = parent->getChildComponent (i);
                    if (dynamic_cast<RemoteGridOverlay*> (child))
                    {
                        parent->removeChildComponent (child);
                        delete child;
                        break;
                    }
                }
            });

        overlay->setBounds (parent->getLocalBounds());
        parent->addAndMakeVisible (overlay);
    }

    void showLightpadArrangementOverlay()
    {
        auto* parent = getTopLevelComponent();
        if (parent == nullptr || lightpadPadLayouts.empty()) return;

        juce::Component::SafePointer<juce::Component> safeParent = parent;
        juce::Component::SafePointer<SystemConfigTab> safeThis = this;

        auto removeOverlay = [safeParent, safeThis]()
        {
            juce::MessageManager::callAsync ([safeParent, safeThis]()
            {
                if (safeParent == nullptr) return;

                auto* p = safeParent.getComponent();
                for (int i = p->getNumChildComponents() - 1; i >= 0; --i)
                {
                    auto* child = p->getChildComponent (i);
                    if (dynamic_cast<LightpadArrangementOverlay*> (child) ||
                        dynamic_cast<LightpadZoneBackdrop*> (child))
                    {
                        p->removeChildComponent (child);
                        delete child;
                    }
                }

                if (safeThis != nullptr)
                    safeThis->repaint();
            });
        };

        // Split toggle callback
        auto onSplit = [safeThis] (int padIndex, bool split)
        {
            if (safeThis == nullptr) return;

            // Update local layout state
            for (auto& pl : safeThis->lightpadPadLayouts)
                if (pl.padIndex == padIndex)
                    pl.isSplit = split;

            // Save to ValueTree
            const juce::Identifier splitIds[3] = {
                WFSParameterIDs::lightpadPad0Split,
                WFSParameterIDs::lightpadPad1Split,
                WFSParameterIDs::lightpadPad2Split
            };
            if (padIndex >= 0 && padIndex < 3)
            {
                auto config = safeThis->parameters.getValueTreeState().getConfigState();
                auto ui = config.getChildWithName (WFSParameterIDs::UI);
                if (ui.isValid())
                    ui.setProperty (splitIds[padIndex], split ? 1 : 0, nullptr);
            }

            // Notify manager
            if (safeThis->onLightpadSplitChanged)
                safeThis->onLightpadSplitChanged (padIndex, split);
        };

        // Backdrop
        auto backdrop = std::make_unique<LightpadZoneBackdrop> (removeOverlay);
        backdrop->setBounds (parent->getLocalBounds());
        parent->addAndMakeVisible (backdrop.release());

        // Overlay
        auto overlay = std::make_unique<LightpadArrangementOverlay> (
            lightpadPadLayouts, onSplit, removeOverlay);

        auto requiredSize = overlay->getRequiredSize();
        auto btnBoundsInParent = parent->getLocalArea (&lightpadArrangementButton,
                                                        lightpadArrangementButton.getLocalBounds());

        int popupX = btnBoundsInParent.getX();
        int popupY = btnBoundsInParent.getBottom() + 4;

        auto parentBounds = parent->getLocalBounds();
        if (popupX + requiredSize.x > parentBounds.getRight())
            popupX = parentBounds.getRight() - requiredSize.x;
        if (popupX < 0) popupX = 0;
        if (popupY + requiredSize.y > parentBounds.getBottom())
            popupY = btnBoundsInParent.getY() - requiredSize.y - 4;
        if (popupY < 0) popupY = 0;

        overlay->setBounds (popupX, popupY, requiredSize.x, requiredSize.y);
        parent->addAndMakeVisible (overlay.release());
    }

private:
    // (mini-map compute methods removed — overlay handles its own layout)
public:

    void updateIOControlsEnabledState()
    {
        // When processing is ON, disable I/O controls to prevent changes
        bool enabled = !processingEnabled;

        inputChannelsEditor.setEnabled(enabled);
        stereoChannelsEditor.setEnabled(enabled);
        editChannelsButton.setEnabled(enabled);
        outputChannelsEditor.setEnabled(enabled);
        editOutputsButton.setEnabled(enabled);
        reverbChannelsEditor.setEnabled(enabled);
        // Stopped-only like every other count: an accepted write reaches
        // handleChannelCountChange, which stops processing to rebuild the
        // shared rings the effects engine reads.
        effectChannelsEditor.setEnabled(enabled);
        editEffectsButton.setEnabled(enabled);
        audioPatchingButton.setEnabled(enabled);
        algorithmSelector.setEnabled(enabled);
#if WFS_GPU_NATIVE
        gpuDepthSelector.setEnabled(true); // applies live - stays operable while processing
#endif

        // Visual feedback - dim disabled controls using theme colors
        auto disabledColour = ColorScheme::get().textDisabled;
        auto enabledColour = ColorScheme::get().textPrimary;

        outputChannelsEditor.setColour(juce::TextEditor::textColourId, enabled ? enabledColour : disabledColour);
        reverbChannelsEditor.setColour(juce::TextEditor::textColourId, enabled ? enabledColour : disabledColour);
    }

    /** Rebuild the binaural output selector ComboBox based on which channels are used by output patches */
    void rebuildBinauralOutputSelector()
    {
        int currentChannel = parameters.getValueTreeState().getBinauralOutputChannel();

        // Parse patchData to find used hardware channels
        std::set<int> usedChannels;
        juce::String patchData = outputPatchTree.getProperty(WFSParameterIDs::patchData).toString();
        auto rows = juce::StringArray::fromTokens(patchData, ";", "");
        for (int r = 0; r < rows.size(); ++r)
        {
            auto cols = juce::StringArray::fromTokens(rows[r], ",", "");
            for (int c = 0; c < cols.size(); ++c)
                if (cols[c].getIntValue() == 1)
                    usedChannels.insert(c);  // 0-based
        }

        // Rebuild ComboBox
        binauralOutputSelector.clear(juce::dontSendNotification);
        binauralOutputSelector.addItem(LOC("systemConfig.binauralOutput.select"), 1);  // No output selected by default

        const int hardwareOutputs = juce::jlimit(64, WFSParameterDefaults::binauralOutputChannelMax + 2,
                                                 juce::jmax(static_cast<int>(outputPatchTree.getProperty(WFSParameterIDs::cols, 64)),
                                                            currentChannel + 2));
        for (int i = 1; i < hardwareOutputs; i += 2)
        {
            // Check if either channel in pair (0-based: i-1, i) is used by output patches
            if (usedChannels.count(i - 1) == 0 && usedChannels.count(i) == 0)
                binauralOutputSelector.addItem(juce::String(i) + "-" + juce::String(i + 1), (i / 2) + 2);
        }

        // Restore or reset selection
        int selectedId = (currentChannel == -1) ? 1 : (currentChannel / 2 + 2);
        if (binauralOutputSelector.indexOfItemId(selectedId) >= 0)
            binauralOutputSelector.setSelectedId(selectedId, juce::dontSendNotification);
        else
        {
            // Current selection is no longer valid (channel pair now used by patches).
            // Not while a show loads: the pair is in and the patch is still the
            // last show's. onSessionLoaded checks it when both are.
            binauralOutputSelector.setSelectedId(1, juce::dontSendNotification);
            if (WFSNetwork::getCurrentOriginTag() != WFSNetwork::OriginTag::Snapshot)
                parameters.getValueTreeState().setBinauralOutputChannel(-1);
        }
    }

    /** Rebuild the head-tracker combo from the provider ("Manual orientation"
        + whatever trackers the receiver currently reports). Selection follows
        the persisted stable id; a missing device displays as manual without
        overwriting the stored id, so the tracker re-engages when it returns. */
    void rebuildBinauralTrackerList()
    {
        auto binauralState = parameters.getValueTreeState().getBinauralState();
        const juce::String persisted = binauralState.isValid()
            ? binauralState.getProperty(WFSParameterIDs::binauralHeadTrackerSource, "manual").toString()
            : juce::String("manual");

        binauralTrackerSelector.clear(juce::dontSendNotification);
        binauralTrackerIds.clear();

        binauralTrackerIds.add("manual");
        binauralTrackerSelector.addItem(LOC("systemConfig.binauralTracker.manual"), 1);
        int selectedId = 1;

        if (headTrackerListProvider)
        {
            int itemId = 2;
            for (const auto& [id, name] : headTrackerListProvider())
            {
                if (id == "manual")
                    continue;
                binauralTrackerIds.add(id);
                binauralTrackerSelector.addItem(name, itemId);
                if (id == persisted)
                    selectedId = itemId;
                ++itemId;
            }
        }

        // Not a source: opens the window that makes new boards into head trackers
        if (onHeadTrackerSetUpBoards)
        {
            binauralTrackerSelector.addSeparator();
            binauralTrackerSelector.addItem(LOC("headTrackerSetup.menuItem"), setUpBoardsItemId);
        }

        binauralTrackerSelector.setSelectedId(selectedId, juce::dontSendNotification);
        updateBinauralSetZeroVisibility();
    }

    /** Low-rate UI refresh of the live tracker attitude. The readout is the
        only visual proof head tracking is alive, and it drives the Head Yaw
        dial's needle so the panel shows tracking at a glance. Tracker attitude
        bypasses the parameter system, so nothing here may write it back. */
    void timerCallback() override
    {
        if (! binauralAttitudeLabel.isVisible() || ! headTrackerAttitudeProvider)
            return;

        float yaw = 0, pitch = 0, roll = 0;
        juce::String text;
        const bool tracking = headTrackerAttitudeProvider(yaw, pitch, roll);
        if (tracking)
        {
            constexpr float toDeg = 180.0f / juce::MathConstants<float>::pi;
            text = "yaw " + juce::String(juce::roundToInt(yaw * toDeg))
                 + juce::String::fromUTF8("\xc2\xb0   pitch ") + juce::String(juce::roundToInt(pitch * toDeg))
                 + juce::String::fromUTF8("\xc2\xb0   roll ") + juce::String(juce::roundToInt(roll * toDeg))
                 + juce::String::fromUTF8("\xc2\xb0");
        }
        else
        {
            text = LOC("systemConfig.labels.binauralNoTracking");
        }
        binauralAttitudeLabel.setText(text, juce::dontSendNotification);

        // Mirror the tracked yaw onto the dial. DISPLAY ONLY: setAngle fires
        // onAngleChanged from inside the setter, so without the suppression
        // flag this would overwrite the user's manual yaw four times a second.
        //
        // Only while tracking is LIVE. On a dropout the dial holds its last
        // reading, which is exactly what the renderer does with the attitude
        // itself (BinauralProcessor's lastGood hold) — the needle should not
        // claim a movement the ears are not getting.
        if (tracking && binauralYawDial.isVisible())
        {
            const juce::ScopedValueSetter<bool> guard(isSuppressingYawWrite, true);
            binauralYawDial.setAngle(juce::radiansToDegrees(yaw));
            binauralYawValueLabel.setText(juce::String(juce::roundToInt(juce::radiansToDegrees(yaw))),
                                          juce::dontSendNotification);
        }
    }

    /** Set Zero and the live attitude readout only make sense when a real
        tracker is selected AND the tracker row itself is showing (HRTF modes). */
    void updateBinauralSetZeroVisibility()
    {
        const int idx = binauralTrackerSelector.getSelectedId() - 1;
        const bool trackerActive = idx >= 0 && idx < binauralTrackerIds.size()
                                && binauralTrackerIds[idx] != "manual";
        const bool show = binauralTrackerSelector.isVisible() && trackerActive;
        binauralSetZeroButton.setVisible(show);

        // A tracker REPLACES the manual yaw rather than offsetting it, so the
        // Head Yaw dial becomes a readout while one is selected. Leaving it
        // draggable would let the user fight a control that cannot win — every
        // drag would be overwritten by the next tracker sample.
        binauralYawDial.setEnabled(! trackerActive);
        if (binauralAttitudeLabel.isVisible() != show)
        {
            binauralAttitudeLabel.setVisible(show);
            resized();
        }
    }

    /** Rebuild the SOFA file combo: built-in set, project sofa/ files, Import. */
    void refreshBinauralSofaList()
    {
        auto binauralState = parameters.getValueTreeState().getBinauralState();
        const juce::String currentFile = binauralState.isValid()
            ? binauralState.getProperty(WFSParameterIDs::binauralSofaFile, "").toString()
            : juce::String();

        binauralSofaSelector.clear(juce::dontSendNotification);
        binauralSofaSelector.addItem(LOC("systemConfig.binauralSofa.builtin"), 1);

        int itemId = 2;
        int selectedId = 1;
        auto& fileManager = parameters.getFileManager();
        if (fileManager.hasValidProjectFolder())
        {
            auto sofaFolder = fileManager.getSofaFolder();
            if (sofaFolder.isDirectory())
            {
                juce::StringArray sofaFiles;
                for (const auto& entry : juce::RangedDirectoryIterator(sofaFolder, false, "*.sofa", juce::File::findFiles))
                    sofaFiles.add(entry.getFile().getFileName());
                sofaFiles.sort(true);
                for (const auto& fileName : sofaFiles)
                {
                    binauralSofaSelector.addItem(fileName, itemId);
                    if (fileName == currentFile)
                        selectedId = itemId;
                    ++itemId;
                }
            }
        }

        binauralSofaSelector.addSeparator();
        binauralSofaSelector.addItem(LOC("systemConfig.binauralSofa.import"), itemId);
        binauralSofaSelector.setSelectedId(selectedId, juce::dontSendNotification);
    }

    void handleBinauralSofaSelection()
    {
        if (isLoadingParameters)
            return;

        const int selectedId = binauralSofaSelector.getSelectedId();
        const int numItems = binauralSofaSelector.getNumItems();

        if (selectedId == binauralSofaSelector.getItemId(numItems - 1))   // "Import SOFA..."
        {
            importBinauralSofaFile();
            return;
        }

        auto& vts = parameters.getValueTreeState();
        vts.getBinauralState().setProperty(WFSParameterIDs::binauralSofaFile,
            selectedId == 1 ? juce::String() : binauralSofaSelector.getText(), nullptr);
    }

    void importBinauralSofaFile()
    {
        auto& fileManager = parameters.getFileManager();
        if (!fileManager.hasValidProjectFolder())
        {
            refreshBinauralSofaList();   // reset combobox selection
            return;
        }

        sofaFileChooser = std::make_shared<juce::FileChooser>(
            LOC("systemConfig.binauralSofa.import"),
            AppSettings::getLastFolder("lastSofaFolder"),
            "*.sofa");

        sofaFileChooser->launchAsync(
            juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
            [this](const juce::FileChooser& fc)
            {
                auto result = fc.getResult();
                if (!result.existsAsFile())
                {
                    refreshBinauralSofaList();
                    return;
                }

                AppSettings::setLastFolder("lastSofaFolder", result.getParentDirectory());
                auto sofaFolder = parameters.getFileManager().getSofaFolder();
                sofaFolder.createDirectory();

                const auto imported = SamplerFileOps::importSampleToProject(result, sofaFolder);
                if (imported.isEmpty())
                    showImportFailed(result, sofaFolder, this);
                else
                    parameters.getValueTreeState().getBinauralState().setProperty(
                        WFSParameterIDs::binauralSofaFile, imported, nullptr);
                refreshBinauralSofaList();
            });
    }

    /** Show/hide the HRTF-mode rows (listener X/height, head radius, manual
        orientation) based on the render-mode selection, then relayout. */
    void updateBinauralModeControlsVisibility()
    {
        const int mode = binauralModeSelector.getSelectedId() - 1;
        const bool hrtf = mode != 0;
        const bool structural = mode == 1;
        const bool sofaMode = mode == 2;

        binauralSofaLabel.setVisible(sofaMode);
        binauralSofaSelector.setVisible(sofaMode);
        if (sofaMode)
            refreshBinauralSofaList();

        binauralTrackerLabel.setVisible(hrtf);
        binauralTrackerSelector.setVisible(hrtf);
        if (hrtf)
            rebuildBinauralTrackerList();       // also updates Set Zero visibility
        else
        {
            binauralSetZeroButton.setVisible(false);
            binauralAttitudeLabel.setVisible(false);
        }

        // The listener-geometry extras live in the Advanced overlay so the
        // main column keeps its legacy height (they used to overflow into
        // the file buttons). Visible only while the panel is open.
        binauralAdvancedButton.setVisible(hrtf);
        if (! hrtf)
            binauralAdvancedOpen = false;

        const bool panel = hrtf && binauralAdvancedOpen;
        binauralAdvancedCard.setVisible(panel);
        binauralListenerXLabel.setVisible(panel);
        binauralListenerXEditor.setVisible(panel);
        binauralListenerXUnitLabel.setVisible(panel);
        binauralHeightLabel.setVisible(panel);
        binauralHeightEditor.setVisible(panel);
        binauralHeightUnitLabel.setVisible(panel);
        binauralHeadRadiusLabel.setVisible(panel && structural);
        binauralHeadRadiusEditor.setVisible(panel && structural);
        binauralHeadRadiusUnitLabel.setVisible(panel && structural);
        binauralOrientationLabel.setVisible(panel);
        binauralYawEditor.setVisible(panel);
        binauralPitchEditor.setVisible(panel);
        binauralRollEditor.setVisible(panel);
        binauralOrientationUnitLabel.setVisible(panel);

        // Head Yaw sits beside Orbit in the overlay. Hidden in ORTF legacy for
        // the same reason the rest of the orientation controls are: that mode's
        // renderer never reads head orientation at all.
        binauralYawLabel.setVisible(panel);
        binauralYawDial.setVisible(panel);
        binauralYawValueLabel.setVisible(panel);
        binauralYawUnitLabel.setVisible(panel);

        // Orbit: a placement parameter — main column in legacy mode (where it
        // is the only binaural geometry there is), inside the geometry panel
        // beside Head Yaw in the HRTF modes.
        const bool angleVisible = ! hrtf || panel;
        binauralOrbitLabel.setVisible(angleVisible);
        binauralOrbitDial.setVisible(angleVisible);
        binauralOrbitEditor.setVisible(angleVisible);
        binauralOrbitUnitLabel.setVisible(angleVisible);


        if (panel)
        {
            // Draw the card above the section, and the controls above the card.
            binauralAdvancedCard.toFront(false);
            for (auto* c : std::initializer_list<juce::Component*> {
                     &binauralListenerXLabel, &binauralListenerXEditor, &binauralListenerXUnitLabel,
                     &binauralHeightLabel, &binauralHeightEditor, &binauralHeightUnitLabel,
                     &binauralHeadRadiusLabel, &binauralHeadRadiusEditor, &binauralHeadRadiusUnitLabel,
                     &binauralOrientationLabel, &binauralYawEditor, &binauralPitchEditor,
                     &binauralRollEditor, &binauralOrientationUnitLabel,
                     &binauralOrbitLabel, &binauralOrbitDial,
                     &binauralOrbitEditor, &binauralOrbitUnitLabel,
                     &binauralYawLabel, &binauralYawDial,
                     &binauralYawValueLabel, &binauralYawUnitLabel })
                c->toFront(false);
        }

        // resized() measures every help card's text: tens of milliseconds.
        // loadParametersToUI() ends here on every property change, so without
        // this check each step of a dial drag (an Orbit write per touch report)
        // paid for a relayout that changed nothing, and the tab fell behind the
        // finger until it froze. Relayout when any control was shown or hidden
        // - here or by the stage, GPU and Getting Started updates before it,
        // which rely on this call to reflow.
        std::vector<bool> visibility;
        visibility.reserve((size_t) getNumChildComponents());
        for (auto* c : getChildren())
            visibility.push_back(c->isVisible());
        if (visibility == lastLaidOutVisibility)
            return;
        lastLaidOutVisibility = std::move(visibility);

        resized();
    }

    void updateBinauralControlsEnabledState()
    {
        // When binaural output is not selected (selectedId == 1), disable/dim all binaural controls
        bool outputSelected = (binauralOutputSelector.getSelectedId() != 1);

        // If output is deselected, turn off binaural processing
        if (!outputSelected)
        {
            auto& vts = parameters.getValueTreeState();
            if (vts.getBinauralEnabled())
            {
                vts.setBinauralEnabled(false);
                binauralEnableButton.setButtonText(LOC("systemConfig.buttons.binauralOff"));
            }
        }

        // Enable/disable the on/off toggle based on output selection
        binauralEnableButton.setEnabled(outputSelected);
        binauralEnableButton.setAlpha(outputSelected ? 1.0f : 0.5f);

        // Parameter controls dim when output unpatched OR toggle is off
        bool binauralActive = outputSelected && parameters.getValueTreeState().getBinauralEnabled();

        // Visual feedback - dim disabled controls using theme colors
        auto disabledColour = ColorScheme::get().textDisabled;
        auto enabledColour = ColorScheme::get().textPrimary;
        // Labels (mode/SOFA/tracker labels handled below — always enabled)
        binauralDistanceLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralDistanceUnitLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralOrbitLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralOrbitUnitLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralAttenLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralAttenUnitLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralDelayLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralDelayUnitLabel.setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);

        // Text editors
        binauralDistanceEditor.setColour(juce::TextEditor::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralOrbitEditor.setColour(juce::TextEditor::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralAttenEditor.setColour(juce::TextEditor::textColourId, binauralActive ? enabledColour : disabledColour);
        binauralDelayEditor.setColour(juce::TextEditor::textColourId, binauralActive ? enabledColour : disabledColour);

        // HRTF-mode rows
        for (auto* lbl : { &binauralListenerXLabel, &binauralListenerXUnitLabel,
                           &binauralHeightLabel, &binauralHeightUnitLabel,
                           &binauralHeadRadiusLabel, &binauralHeadRadiusUnitLabel,
                           &binauralOrientationLabel, &binauralOrientationUnitLabel })
            lbl->setColour(juce::Label::textColourId, binauralActive ? enabledColour : disabledColour);
        for (auto* ed : { &binauralListenerXEditor, &binauralHeightEditor, &binauralHeadRadiusEditor,
                          &binauralYawEditor, &binauralPitchEditor, &binauralRollEditor })
            ed->setColour(juce::TextEditor::textColourId, binauralActive ? enabledColour : disabledColour);

        // Configuration selectors (render mode, SOFA set, head-tracking source,
        // Set Zero) stay ENABLED while binaural is off: the model and tracker
        // are meant to be chosen — and the tracker zeroed — before activating
        // the rendering. Selecting the webcam source starts the camera right
        // away, so tracking can be verified silently first.
        binauralModeSelector.setEnabled(true);
        binauralSofaSelector.setEnabled(true);
        binauralTrackerSelector.setEnabled(true);
        binauralSetZeroButton.setEnabled(true);
        binauralAdvancedButton.setEnabled(true);
        binauralModeLabel.setColour(juce::Label::textColourId, enabledColour);
        binauralSofaLabel.setColour(juce::Label::textColourId, enabledColour);
        binauralTrackerLabel.setColour(juce::Label::textColourId, enabledColour);

        // Sliders - setEnabled drives the isEnabled() check in paintSlider
        // (dim only: WfsSliderBase stays draggable, so values can be set up
        // before binaural goes on). The Orbit dial must match - its
        // setEnabled(false) would refuse input, so it is dimmed instead.
        binauralDistanceSlider.setEnabled(binauralActive);
        binauralAttenSlider.setEnabled(binauralActive);
        binauralDelaySlider.setEnabled(binauralActive);
        binauralOrbitDial.setDimmed(! binauralActive);

        // Solo mode button - visually dim when binaural inactive
        soloModeButton.setColour(juce::TextButton::textColourOffId, binauralActive ? enabledColour : disabledColour);
        soloModeButton.setColour(juce::TextButton::textColourOnId, binauralActive ? enabledColour : disabledColour);
    }

    //==============================================================================
    // Solo mode toggle

    void toggleSoloMode()
    {
        auto& vts = parameters.getValueTreeState();
        int currentMode = vts.getBinauralSoloMode();
        int newMode = (currentMode == 0) ? 1 : 0;  // Toggle between Single (0) and Multi (1)
        vts.setBinauralSoloMode(newMode);
        updateSoloModeButtonText();
    }

    void updateSoloModeButtonText()
    {
        auto& vts = parameters.getValueTreeState();
        int mode = vts.getBinauralSoloMode();
        if (mode == 0)
            soloModeButton.setButtonText(LOC("systemConfig.buttons.soloModeSingle"));
        else
            soloModeButton.setButtonText(LOC("systemConfig.buttons.soloModeMulti"));
    }

    //==============================================================================
    // Stage shape methods

    void onStageShapeChanged()
    {
        int shapeId = stageShapeSelector.getSelectedId() - 1;  // Convert to 0-based
        parameters.setConfigParam("StageShape", shapeId);

        // Don't reset dimensions - preserve user-edited values when switching shapes
        // The origin is recalculated based on current dimensions for the new shape

        // Recalculate origin for the new shape using current dimensions
        setOriginToCenterGround();

        // The placement layout is shape-dependent (grid bounds; reverb
        // semi-ellipse vs full ring), so a shape switch is a placement event
        // even when no dimension editor was touched.
        onStageDimensionsChanged();

        // Update UI visibility and refresh values
        loadParametersToUI();
    }

    // The WFS Processor combo: 2 CPU algorithms + (per detected GPU device) an
    // Input Buffer and an Output Buffer entry. The combo id is internal; each
    // entry maps to a stable (algoId 1-4, deviceId) pair persisted in config.
    struct AlgoEntry { int comboId; int algoId; juce::String deviceId; };
    std::vector<AlgoEntry> algorithmEntries;

    const AlgoEntry* findAlgoEntry (int comboId) const
    {
        for (const auto& e : algorithmEntries) if (e.comboId == comboId) return &e;
        return nullptr;
    }

    void populateAlgorithmSelector()
    {
        algorithmSelector.clear (juce::dontSendNotification);
        algorithmEntries.clear();

        auto add = [this] (int comboId, int algoId, const juce::String& deviceId, const juce::String& text)
        {
            algorithmSelector.addItem (text, comboId);
            algorithmEntries.push_back ({ comboId, algoId, deviceId });
        };

        add (1, 1, "cpu", LOC("systemConfig.algorithms.inputBuffer")  + " (CPU)");
        add (2, 2, "cpu", LOC("systemConfig.algorithms.outputBuffer") + " (CPU)");

#if WFS_GPU_NATIVE
        int g = 0;
        for (const auto& d : GpuDeviceManager::instance().devices())
        {
            if (d.isCpu()) continue;
            const juce::String name (d.name);
            add (10 + g * 2, 3, juce::String (d.id), LOC("systemConfig.algorithms.inputBuffer")  + " (" + name + ")");
            add (11 + g * 2, 4, juce::String (d.id), LOC("systemConfig.algorithms.outputBuffer") + " (" + name + ")");
            ++g;
        }
#endif
        algorithmSelector.setSelectedId (1, juce::dontSendNotification);
    }

#if WFS_GPU_NATIVE
    void updateGpuDepthVisibility()
    {
        if (algorithmRunsOnCpu)
            return;   // the menu shows a note, not an entry
        const AlgoEntry* e = findAlgoEntry (algorithmSelector.getSelectedId());
        const bool gpuSelected = (e != nullptr && (e->algoId == 3 || e->algoId == 4));
        gpuDepthLabel.setVisible(gpuSelected);
        gpuDepthSelector.setVisible(gpuSelected);
    }
#endif

    /** Show the stored algorithm, by (algoId, deviceId). Devices can differ between
        sessions, so the pair is matched against the live entries (falls back to CPU
        if the stored GPU device is gone). */
    void selectStoredAlgorithm()
    {
        const int algoId = (int) parameters.getConfigParam("ProcessingAlgorithm");
        juce::String devId = parameters.getConfigParam("ProcessingAlgorithmDevice").toString();
#if WFS_GPU_NATIVE
        if (algoId >= 3 && devId.isEmpty())
            devId = juce::String (GpuDeviceManager::instance().firstGpuId());  // migrate legacy GPU selection
#endif
        int comboId = (algoId == 2) ? 2 : 1;
        for (const auto& e : algorithmEntries)
            if (e.algoId == algoId && (algoId <= 2 || e.deviceId == devId))
                { comboId = e.comboId; break; }
        algorithmSelector.setSelectedId (comboId, juce::dontSendNotification);
        showAlgorithmFallback();
    }

    /** Say in the menu that the chosen GPU algorithm runs on the CPU for now. A
        text that is no entry also makes the entry selectable again, to retry it. */
    void showAlgorithmFallback()
    {
        // Named by the show's choice: the menu may have no entry for its device
        const bool output = (int) parameters.getConfigParam("ProcessingAlgorithm") == 4;
        if (algorithmRunsOnCpu)
            algorithmSelector.setText (LOC ("systemConfig.algorithms.runsOnCpu")
                                           .replace ("{name}", output ? LOC ("systemConfig.algorithms.nativeGpuOutput")
                                                                      : LOC ("systemConfig.algorithms.nativeGpu")),
                                       juce::dontSendNotification);
    }

    void updateStageParameterVisibility()
    {
        int shapeId = stageShapeSelector.getSelectedId() - 1;  // 0=box, 1=cylinder, 2=dome

        // Box: show width, depth, height
        bool isBox = (shapeId == 0);
        stageWidthLabel.setVisible(isBox);
        stageWidthEditor.setVisible(isBox);
        stageWidthUnitLabel.setVisible(isBox);
        stageDepthLabel.setVisible(isBox);
        stageDepthEditor.setVisible(isBox);
        stageDepthUnitLabel.setVisible(isBox);

        // Cylinder/Dome: show diameter
        bool isCircular = (shapeId != 0);
        stageDiameterLabel.setVisible(isCircular);
        stageDiameterEditor.setVisible(isCircular);
        stageDiameterUnitLabel.setVisible(isCircular);

        // Box/Cylinder: show height
        bool hasHeight = (shapeId == 0 || shapeId == 1);
        stageHeightLabel.setVisible(hasHeight);
        stageHeightEditor.setVisible(hasHeight);
        stageHeightUnitLabel.setVisible(hasHeight);

        // Dome: show elevation
        bool isDome = (shapeId == 2);
        domeElevationLabel.setVisible(isDome);
        domeElevationEditor.setVisible(isDome);
        domeElevationUnitLabel.setVisible(isDome);
    }

    //==============================================================================
    // Origin preset methods

    void setOriginToFront()
    {
        // Front-center of stage: X = center, Y = front edge, Z = floor
        int shapeId = stageShapeSelector.getSelectedId() - 1;
        float frontOffset = 0.0f;

        if (shapeId == 0)  // Box
            frontOffset = -((float)parameters.getConfigParam("StageDepth")) * 0.5f;
        else  // Cylinder/Dome
            frontOffset = -((float)parameters.getConfigParam("StageDiameter")) * 0.5f;

        parameters.setConfigParam("StageOriginWidth", 0.0f);
        parameters.setConfigParam("StageOriginDepth", frontOffset);
        parameters.setConfigParam("StageOriginHeight", 0.0f);
        onOriginChanged();
    }

    void setOriginToCenterGround()
    {
        // Center at ground level: all offsets zero (center-referenced)
        parameters.setConfigParam("StageOriginWidth", 0.0f);
        parameters.setConfigParam("StageOriginDepth", 0.0f);
        parameters.setConfigParam("StageOriginHeight", 0.0f);
        onOriginChanged();
    }

    void setOriginToCenter()
    {
        // Center of stage cube/cylinder/dome: X = center, Y = center, Z = half height
        int shapeId = stageShapeSelector.getSelectedId() - 1;
        float halfHeight = 0.0f;

        if (shapeId == 2)  // Dome - use diameter for spherical center
            halfHeight = ((float)parameters.getConfigParam("StageDiameter")) * 0.5f;
        else  // Box/Cylinder
            halfHeight = ((float)parameters.getConfigParam("StageHeight")) * 0.5f;

        parameters.setConfigParam("StageOriginWidth", 0.0f);
        parameters.setConfigParam("StageOriginDepth", 0.0f);
        parameters.setConfigParam("StageOriginHeight", halfHeight);
        onOriginChanged();
    }

    //==============================================================================
    // Stage reposition helpers

    void snapshotStageDimensions()
    {
        prevStageWidth  = (float) parameters.getConfigParam ("StageWidth");
        prevStageDepth  = (float) parameters.getConfigParam ("StageDepth");
        prevStageHeight = (float) parameters.getConfigParam ("StageHeight");
        stageOrigin     = currentOrigin();
    }

    /** Everything is where the stage and origin say: a load, or a change that was
        applied to all of it. */
    void snapshotStageAndOrigins()
    {
        snapshotStageDimensions();
        for (auto& origin : shiftOrigin)
            origin = currentOrigin();
    }

    struct Origin { float w = 0.0f, d = 0.0f, h = 0.0f; };

    Origin currentOrigin() const
    {
        return { (float) parameters.getConfigParam ("StageOriginWidth"),
                 (float) parameters.getConfigParam ("StageOriginDepth"),
                 (float) parameters.getConfigParam ("StageOriginHeight") };
    }

    Origin originMovedSince (const Origin& before) const
    {
        const auto now = currentOrigin();
        return { now.w - before.w, now.d - before.d, now.h - before.h };
    }

    void showStageRepositionButtons()
    {
        stageRepositionButtonsVisible = true;
        stageScaleButton.setVisible (true);
        stageFitButton.setVisible (true);
        stageDismissButton.setVisible (true);
    }

    void hideStageRepositionButtons()
    {
        stageRepositionButtonsVisible = false;
        stageScaleButton.setVisible (false);
        stageFitButton.setVisible (false);
        stageDismissButton.setVisible (false);
        // Update snapshot to current values for next change
        snapshotStageDimensions();
    }

    // type: 0=inputs, 1=outputs, 2=reverbs
    void showOriginShiftButtons (int type)
    {
        auto& shiftBtn   = (type == 0) ? inputShiftButton   : (type == 1) ? outputShiftButton   : reverbShiftButton;
        auto& dismissBtn = (type == 0) ? inputShiftDismissButton : (type == 1) ? outputShiftDismissButton : reverbShiftDismissButton;
        auto& flag       = (type == 0) ? inputShiftVisible  : (type == 1) ? outputShiftVisible  : reverbShiftVisible;
        flag = true;
        shiftBtn.setVisible (true);
        dismissBtn.setVisible (true);
    }

    void hideOriginShiftButtons (int type)
    {
        auto& shiftBtn   = (type == 0) ? inputShiftButton   : (type == 1) ? outputShiftButton   : reverbShiftButton;
        auto& dismissBtn = (type == 0) ? inputShiftDismissButton : (type == 1) ? outputShiftDismissButton : reverbShiftDismissButton;
        auto& flag       = (type == 0) ? inputShiftVisible  : (type == 1) ? outputShiftVisible  : reverbShiftVisible;
        flag = false;
        shiftBtn.setVisible (false);
        dismissBtn.setVisible (false);

        // This family is done with the origin as it is now, whatever the others
        // still have to do. A later stage scale moves the inputs from here.
        shiftOrigin[type] = currentOrigin();
        if (type == 0)
            stageOrigin = currentOrigin();
    }

    void hideAllOriginShiftButtons()
    {
        for (int i = 0; i < 3; ++i)
            hideOriginShiftButtons (i);
        snapshotStageAndOrigins();
    }

    void onStageDimensionsChanged()
    {
        // Ownership rule: while positions are engine-owned (user has neither
        // opened the Map tab nor manually edited any position — persisted with
        // the session), stage changes silently re-run the initial placement for
        // inputs AND reverb nodes. Once user-owned, nothing moves automatically;
        // the explicit scale/fit buttons are offered instead.
        if (! parameters.getValueTreeState().arePositionsUserOwned())
        {
            parameters.getValueTreeState().redistributeAllInputPositions();
            parameters.getValueTreeState().redistributeAllReverbPositions();
            snapshotStageAndOrigins();
        }
        else if (! stageRepositionButtonsVisible)
        {
            showStageRepositionButtons();
        }
    }

    void onOriginChanged()
    {
        const auto needsShift = [this] (int type)
        {
            const auto moved = originMovedSince (shiftOrigin[type]);
            return std::abs (moved.w) >= 0.0001f || std::abs (moved.d) >= 0.0001f || std::abs (moved.h) >= 0.0001f;
        };

        if (! parameters.getValueTreeState().arePositionsUserOwned())
        {
            // Silently shift all channel types. For engine-owned nodes a shift
            // by the origin delta IS the initial placement re-expressed in the
            // new coordinates (both the input grid and the reverb arc are
            // stage-anchored), and outputs are physical so world-position must
            // be preserved — shifting covers all three uniformly.
            auto& vts = parameters.getValueTreeState();
            const auto in = originMovedSince (shiftOrigin[0]), out = originMovedSince (shiftOrigin[1]), rev = originMovedSince (shiftOrigin[2]);
            if (needsShift (0)) vts.shiftAllInputPositions  (-in.w,  -in.d,  -in.h);
            if (needsShift (1)) vts.shiftAllOutputPositions (-out.w, -out.d, -out.h);
            if (needsShift (2)) vts.shiftAllReverbPositions (-rev.w, -rev.d, -rev.h);
            snapshotStageAndOrigins();
        }
        else
        {
            // Shift + dismiss buttons for each family the origin has moved for,
            // and none for one it has moved back to
            const bool visible[] = { inputShiftVisible, outputShiftVisible, reverbShiftVisible };
            for (int type = 0; type < 3; ++type)
            {
                const bool wanted = needsShift (type) && (type != 2 || parameters.getNumReverbChannels() > 0);
                if (wanted && ! visible[type])
                    showOriginShiftButtons (type);
                else if (! wanted && visible[type])
                    hideOriginShiftButtons (type);
            }
        }
    }

    //==============================================================================
    // Store/Reload methods

    void selectProjectFolder()
    {
        auto chooser = std::make_shared<juce::FileChooser>(LOC("systemConfig.dialogs.selectProjectFolder"), projectFolder);
        auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories;

        chooser->launchAsync(chooserFlags, [this, chooser](const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (! result.isDirectory())
                return;

            ShowFilesCopy::offer (*this, parameters.getFileManager(), result,
                                  [this, result]
                                  {
                                      projectFolder = result;
                                      parameters.setConfigParam("ProjectFolder", projectFolder.getFullPathName());
                                      parameters.getFileManager().setProjectFolder(projectFolder);
                                      parameters.getFileManager().createProjectFolderStructure();
                                      AppSettings::setLastFolder ("lastProjectFolder", projectFolder);
                                  },
                                  [this] (const juce::String& message) { showStatusMessage (message, 6000); });
        });
    }

    void storeCompleteConfiguration()
    {
        auto& fileManager = parameters.getFileManager();

        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("systemConfig.messages.selectFolderFirst"));
            return;
        }

        // Backup is created automatically by file manager before overwrite
        StoreGuard::storeOrAsk (*this, fileManager, [this, &fileManager]
        {
            if (fileManager.saveCompleteConfig())
                showStatusMessage(LOC("systemConfig.messages.configSaved"));
            else
                showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fileManager.getLastError()}}));
        });
    }

    /** The identity gate's view of this tab. Every lambda goes through a
        SafePointer: the dialogs are async and the modal manager may fire them
        after a teardown that closed the dialog on the way out. */
    ChannelIdentityGate::Context makeChannelIdentityContext()
    {
        juce::Component::SafePointer<SystemConfigTab> safe (this);
        ChannelIdentityGate::Context ctx;
        ctx.parent     = this;
        ctx.parameters = &parameters;
        ctx.afterStructuralChange = [safe]
        {
            if (safe == nullptr) return;
            safe->notifyChannelCountChanged();
            safe->loadParametersToUI();
        };
        ctx.showStatus = [safe] (const juce::String& text)
        {
            if (safe != nullptr) safe->showStatusMessage (text);
        };
        return ctx;
    }

    void reloadCompleteConfiguration()
    {
        auto& fileManager = parameters.getFileManager();

        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("systemConfig.messages.selectFolderFirst"));
            return;
        }

        // A file that cannot be read stops it here, with nothing changed.
        if (! fileManager.areSectionFilesReadable (fileManager.getProjectFolder()))
        {
            showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fileManager.getLastError()}}));
            return;
        }

        // The pair (system.xml vs inputs.xml) is checked BEFORE anything is
        // applied. The dirty-tracker suppression lives inside the load so it
        // can never stay armed across the async dialog.
        ChannelIdentityGate::confirmThenLoadProject (makeChannelIdentityContext(),
            fileManager.getSystemConfigFile(), fileManager.getInputConfigFile(),
            [safe = juce::Component::SafePointer<SystemConfigTab> (this)]
            {
                if (safe == nullptr) return;
                auto& fm = safe->parameters.getFileManager();

                // Load complete config from individual files (system.xml, network.xml, inputs.xml, outputs.xml, reverbs.xml, effects.xml)
                safe->parameters.getDirtyTracker().beginSuppression();
                bool success = fm.loadCompleteConfig();

                if (success && fm.getLoadNotes().isNotEmpty())
                    safe->showStatusMessage(fm.getLoadNotes());
                else if (success)
                    safe->showStatusMessage(LOC("systemConfig.messages.configLoaded"));
                else
                    safe->showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.partialLoad", {{"error", fm.getLastError()}}));

                // Always refresh UI and trigger recalculation, even on partial load
                // Some files may have loaded successfully (e.g., system and outputs but not reverbs)
                safe->notifyChannelCountChanged();
                safe->loadParametersToUI();
                if (safe->onConfigReloaded)
                    safe->onConfigReloaded();
                safe->parameters.getDirtyTracker().endSuppressionAndClear();
            });
    }

    void reloadCompleteConfigBackup()
    {
        auto& fileManager = parameters.getFileManager();

        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("systemConfig.messages.selectFolderFirst"));
            return;
        }

        const auto backups = fileManager.getCompleteBackups();
        if (backups.isEmpty())
        {
            showStatusMessage(LOC("systemConfig.messages.noBackupFilesFound"));
            return;
        }
        const int index = fileManager.newestReadableBackup();
        if (index < 0)
        {
            showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fileManager.getLastError()}}));
            return;
        }

        const auto taken = backups[index];
        if (index > 0)
            WFSLogger::getInstance().logWarning ("Reload from backup: " + backups[0].system.getFileName()
                                                 + " and its set cannot be read, " + taken.system.getFileName() + " is the newest that can");

        ChannelIdentityGate::confirmThenLoadProject (makeChannelIdentityContext(), taken.system, taken.inputs,
            [safe = juce::Component::SafePointer<SystemConfigTab> (this), file = taken.system, index, time = WFSFileManager::describeBackupTime (taken)]
            {
                if (safe == nullptr) return;
                auto& fm = safe->parameters.getFileManager();

                // A store while the question was open puts a set before the one it
                // was about; -1, cleared away since, is refused below
                const int now = fm.indexOfCompleteBackup (file);

                safe->parameters.getDirtyTracker().beginSuppression();
                bool success = fm.loadCompleteConfigBackup(now);

                if (success && index > 0)
                    safe->showStatusMessage(LOC("systemConfig.messages.configLoadedFromOlderBackup").replace("{time}", time));
                else if (success)
                    safe->showStatusMessage(LOC("systemConfig.messages.configLoadedFromBackup"));
                else
                    safe->showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.partialLoadFromBackup", {{"error", fm.getLastError()}}));

                // Always refresh UI and trigger recalculation, even on partial load
                safe->notifyChannelCountChanged();
                safe->loadParametersToUI();
                if (safe->onConfigReloaded)
                    safe->onConfigReloaded();
                safe->parameters.getDirtyTracker().endSuppressionAndClear();
            });
    }

    void storeSystemConfiguration()
    {
        auto& fileManager = parameters.getFileManager();

        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("systemConfig.messages.selectFolderFirst"));
            return;
        }

        // Backup is created automatically by file manager before overwrite
        StoreGuard::storeOrAsk (*this, fileManager, [this, &fileManager]
        {
            if (! fileManager.saveSystemConfig())
                showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fileManager.getLastError()}}));
            else if (fileManager.didLastStoreKeepFileLists())
                showStatusMessage(LOC("systemConfig.messages.systemConfigSavedWithoutList"));
            else
                showStatusMessage(LOC("systemConfig.messages.systemConfigSaved"));
        });
    }

    void reloadSystemConfiguration()
    {
        auto& fileManager = parameters.getFileManager();

        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("systemConfig.messages.selectFolderFirst"));
            return;
        }

        auto configFile = fileManager.getSystemConfigFile();
        if (!configFile.existsAsFile())
        {
            showStatusMessage(LOC("systemConfig.messages.systemConfigFileNotFound"));
            return;
        }

        // This is the load that crossed a hand-rebuilt arrangement: a system
        // config on its own rebuilds the channel list BY NUMBER. Ask first.
        ChannelIdentityGate::confirmThenLoad (makeChannelIdentityContext(), configFile,
            WFSFileManager::LoadKind::systemConfig,
            [safe = juce::Component::SafePointer<SystemConfigTab> (this)]
            {
                if (safe == nullptr) return;
                auto& fm = safe->parameters.getFileManager();
                if (fm.loadSystemConfig())
                {
                    safe->showStatusMessage(LOC("systemConfig.messages.systemConfigLoaded"));
                    safe->loadParametersToUI();
                    if (safe->onConfigReloaded)
                        safe->onConfigReloaded();
                }
                else
                    safe->showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fm.getLastError()}}));
            });
    }

    void reloadSystemConfigBackup()
    {
        auto& fileManager = parameters.getFileManager();

        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("systemConfig.messages.selectFolderFirst"));
            return;
        }

        auto backups = fileManager.getBackups("system");
        if (backups.isEmpty())
        {
            showStatusMessage(LOC("systemConfig.messages.noBackupFilesFound"));
            return;
        }

        ChannelIdentityGate::confirmThenLoad (makeChannelIdentityContext(), backups[0],
            WFSFileManager::LoadKind::systemConfig,
            [safe = juce::Component::SafePointer<SystemConfigTab> (this)]
            {
                if (safe == nullptr) return;
                auto& fm = safe->parameters.getFileManager();
                if (fm.loadSystemConfigBackup(0))
                {
                    safe->showStatusMessage(LOC("systemConfig.messages.systemConfigLoadedFromBackup"));
                    safe->loadParametersToUI();
                    if (safe->onConfigReloaded)
                        safe->onConfigReloaded();
                }
                else
                    safe->showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fm.getLastError()}}));
            });
    }

    void importSystemConfiguration()
    {
        auto chooser = std::make_shared<juce::FileChooser>(LOC("systemConfig.dialogs.importSystemConfig"),
            AppSettings::getLastFolder("lastXmlFolder"),
            "*.xml");
        auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

        chooser->launchAsync(chooserFlags, [this, chooser](const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (result.existsAsFile())
            {
                AppSettings::setLastFolder("lastXmlFolder", result.getParentDirectory());

                // An arbitrary file from anywhere on disk: no sibling inputs.xml
                // is trusted for it, so a pre-inventory file reads as "no
                // identity" and gets the count-only warning.
                // Named local, not an init-capture: inside a lambda nested in the
                // chooser callback MSVC binds `this` in an init-capture to the
                // enclosing closure, not to the tab.
                juce::Component::SafePointer<SystemConfigTab> safe (this);
                ChannelIdentityGate::confirmThenLoad (makeChannelIdentityContext(), result,
                    WFSFileManager::LoadKind::systemConfig,
                    [safe, result]
                    {
                        if (safe == nullptr) return;
                        auto& fm = safe->parameters.getFileManager();
                        if (fm.importSystemConfig(result))
                        {
                            safe->showStatusMessage(LOC("systemConfig.messages.systemConfigImported"));
                            safe->loadParametersToUI();
                            if (safe->onConfigReloaded)
                                safe->onConfigReloaded();
                        }
                        else
                            safe->showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fm.getLastError()}}));
                    });
            }
        });
    }

    void exportSystemConfiguration()
    {
        auto chooser = std::make_shared<juce::FileChooser>(LOC("systemConfig.dialogs.exportSystemConfig"),
            AppSettings::getLastFolder("lastXmlFolder"),
            "*.xml");
        chooser->launchAsync(exportChooserFlags, [this, chooser](const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (result != juce::File())
            {
                exportAsXml(result, this, [this](const juce::File& file)
                {
                    AppSettings::setLastFolder("lastXmlFolder", file.getParentDirectory());
                    auto& fileManager = parameters.getFileManager();
                    if (fileManager.exportSystemConfig(file))
                        showStatusMessage(LOC("systemConfig.messages.systemConfigExported"));
                    else
                        showStatusMessage(LocalizationManager::getInstance().get("systemConfig.messages.error", {{"error", fileManager.getLastError()}}));
                });
            }
        });
    }

    //==============================================================================
    // Language selector helper

    void populateLanguageSelector()
    {
        languageSelector.clear();
        availableLanguages.clear();

        // Get available languages from LocalizationManager
        auto& locMgr = LocalizationManager::getInstance();
        availableLanguages = locMgr.getAvailableLanguages();

        // If no language files found, add English as default
        if (availableLanguages.isEmpty())
            availableLanguages.add("en");

        // Map locale codes to native language names (using Unicode escapes for safety)
        std::map<juce::String, juce::String> languageNames = {
            {"en", "English"},
            {"fr", juce::String::fromUTF8("Fran\xc3\xa7" "ais")},      // Français
            {"de", "Deutsch"},
            {"es", juce::String::fromUTF8("Espa\xc3\xb1" "ol")},       // Español
            {"it", "Italiano"},
            {"pt", juce::String::fromUTF8("Portugu\xc3\xaa" "s")},     // Português
            {"ja", juce::String::fromUTF8("\xe6\x97\xa5\xe6\x9c\xac\xe8\xaa\x9e")},  // 日本語
            {"zh", juce::String::fromUTF8("\xe4\xb8\xad\xe6\x96\x87")},              // 中文
            {"ko", juce::String::fromUTF8("\xed\x95\x9c\xea\xb5\xad\xec\x96\xb4")}   // 한국어
        };

        // Populate ComboBox
        int selectedId = 1;
        for (int i = 0; i < availableLanguages.size(); ++i)
        {
            const auto& locale = availableLanguages[i];
            juce::String displayName = languageNames.count(locale) > 0
                ? languageNames.at(locale)
                : locale.toUpperCase();
            languageSelector.addItem(displayName, i + 1);

            if (locale == locMgr.getCurrentLocale())
                selectedId = i + 1;
        }

        languageSelector.setSelectedId(selectedId, juce::dontSendNotification);
    }

    // Enable the translation-tier selector only for non-English locales
    // (the tier is a no-op for English, which is the base of both tiers).
    void updateTranslationTierEnabled()
    {
        translationTierSelector.setEnabled(LocalizationManager::getInstance().getCurrentLocale() != "en");
    }

    // The tier's choices, like its help line, come from the Full-tier file
    // whatever tier is selected: its help quotes them by name, so they must
    // read the same, in the language just chosen, before any restart.
    void updateTranslationTierTexts()
    {
        auto& locMgr = LocalizationManager::getInstance();
        translationTierSelector.changeItemText(1, locMgr.getFullTier("systemConfig.translationTiers.minimal"));
        translationTierSelector.changeItemText(2, locMgr.getFullTier("systemConfig.translationTiers.full"));
        // changeItemText() leaves the shown text alone; re-selecting refreshes it.
        // Take the id from the tier: getSelectedId() reads 0 as soon as the shown
        // text no longer matches its item's, which left the box blank.
        translationTierSelector.setSelectedId(
            locMgr.getCurrentTier() == LocalizationManager::TranslationTier::Full ? 2 : 1,
            juce::dontSendNotification);
    }

    //==============================================================================
    // Diagnostics helper methods

    void setAudioDeviceManager (juce::AudioDeviceManager* mgr)
    {
        audioDeviceManagerPtr = mgr;
    }

    void updateDiagnosticsVisibility()
    {
        exportLogsButton.setVisible (diagnosticsExpanded);
        openLogFolderButton.setVisible (diagnosticsExpanded);
        copySystemInfoButton.setVisible (diagnosticsExpanded);
        githubIssueButton.setVisible (diagnosticsExpanded);

        diagnosticsToggleButton.setButtonText (
            LOC (diagnosticsExpanded ? "systemConfig.buttons.diagnosticsExpanded"
                                     : "systemConfig.buttons.diagnosticsCollapsed"));
    }

    void exportDiagnosticLogs()
    {
        auto chooser = std::make_shared<juce::FileChooser> (
            LOC ("systemConfig.messages.selectLogExportFolder"),
            AppSettings::getLastFolder ("lastLogExportFolder"));

        auto flags = juce::FileBrowserComponent::openMode
                   | juce::FileBrowserComponent::canSelectDirectories;

        chooser->launchAsync (flags, [this, chooser] (const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (result == juce::File())
                return;

            AppSettings::setLastFolder ("lastLogExportFolder", result);

            if (WFSLogger::getInstance().exportLogs (result))
                showStatusMessage (LocalizationManager::getInstance().get (
                    "systemConfig.messages.logsExported", {{"path", result.getFullPathName()}}));
            else
                showStatusMessage (LOC ("systemConfig.messages.logsExportFailed"));
        });
    }

    void copySystemInfo()
    {
        juce::StringArray info;
        info.add (juce::String ("App: ") + ProjectInfo::projectName
                  + " v" + ProjectInfo::versionString);
        info.add ("OS: " + juce::SystemStats::getOperatingSystemName());
        info.add (juce::String ("CPU: ") + juce::SystemStats::getCpuModel()
                  + " (" + juce::String (juce::SystemStats::getNumCpus()) + " cores)");

        if (audioDeviceManagerPtr != nullptr)
        {
            if (auto* device = audioDeviceManagerPtr->getCurrentAudioDevice())
            {
                info.add ("Audio Device: " + device->getName());
                info.add ("Audio Type: " + device->getTypeName());
                info.add ("Sample Rate: " + juce::String (device->getCurrentSampleRate()) + " Hz");
                info.add ("Buffer Size: " + juce::String (device->getCurrentBufferSizeSamples()) + " samples");
                info.add ("Input Channels: " + juce::String (device->getActiveInputChannels().countNumberOfSetBits()));
                info.add ("Output Channels: " + juce::String (device->getActiveOutputChannels().countNumberOfSetBits()));
            }
            else
            {
                info.add ("Audio Device: None");
            }
        }

        juce::SystemClipboard::copyTextToClipboard (info.joinIntoString ("\n"));
        showStatusMessage (LOC ("systemConfig.messages.systemInfoCopied"));
    }

    //==============================================================================
    // Status bar helper methods

    void showStatusMessage(const juce::String& message, int durationMs = 3000)
    {
        if (statusBar != nullptr)
            statusBar->showTemporaryMessage(message, durationMs);
    }

    void setupHelpText()
    {
        // Help text from localization
        helpTextMap[&showNameEditor] = LOC("systemConfig.help.showName");
        helpTextMap[&showLocationEditor] = LOC("systemConfig.help.showLocation");
        helpTextMap[&inputChannelsEditor] = LOC("systemConfig.help.inputChannels");
        helpTextMap[&stereoChannelsEditor] = LOC("systemConfig.help.stereoInputChannels");
        helpTextMap[&editChannelsButton] = LOC("systemConfig.help.editChannels");
        helpTextMap[&outputChannelsEditor] = LOC("systemConfig.help.outputChannels");
        helpTextMap[&editOutputsButton] = LOC("systemConfig.help.editOutputs");
        helpTextMap[&editEffectsButton] = LOC("systemConfig.help.editEffects");
        helpTextMap[&reverbChannelsEditor] = LOC("systemConfig.help.reverbChannels");
        helpTextMap[&gettingStartedButton] = LOC("wizard.buttons.gettingStartedHelp");
        helpTextMap[&audioPatchingButton] = LOC("systemConfig.help.audioPatch");
        helpTextMap[&algorithmSelector] = LOC("systemConfig.help.algorithm");
#if WFS_GPU_NATIVE
        helpTextMap[&gpuDepthSelector] = LOC("systemConfig.help.gpuPipelineDepth");
#endif
        helpTextMap[&processingButton] = LOC("systemConfig.help.processing");
        helpTextMap[&soloModeButton] = LOC("systemConfig.help.soloMode");
        helpTextMap[&stageShapeSelector] = LOC("systemConfig.help.stageShape");
        helpTextMap[&stageWidthEditor] = LOC("systemConfig.help.stageWidth");
        helpTextMap[&stageDepthEditor] = LOC("systemConfig.help.stageDepth");
        helpTextMap[&stageHeightEditor] = LOC("systemConfig.help.stageHeight");
        helpTextMap[&stageDiameterEditor] = LOC("systemConfig.help.stageDiameter");
        helpTextMap[&domeElevationEditor] = LOC("systemConfig.help.domeElevation");
        helpTextMap[&stageOriginWidthEditor] = LOC("systemConfig.help.originWidth");
        helpTextMap[&stageOriginDepthEditor] = LOC("systemConfig.help.originDepth");
        helpTextMap[&stageOriginHeightEditor] = LOC("systemConfig.help.originHeight");
        helpTextMap[&originFrontButton] = LOC("systemConfig.help.originFront");
        helpTextMap[&originCenterGroundButton] = LOC("systemConfig.help.originCenterGround");
        helpTextMap[&originCenterButton] = LOC("systemConfig.help.originCenter");
        helpTextMap[&stageScaleButton] = LOC("systemConfig.help.stageScale");
        helpTextMap[&stageFitButton] = LOC("systemConfig.help.stageFit");
        helpTextMap[&stageDismissButton] = LOC("systemConfig.help.stageDismiss");
        helpTextMap[&inputShiftButton] = LOC("systemConfig.help.originShiftInputs");
        helpTextMap[&inputShiftDismissButton] = LOC("systemConfig.help.originDismissInputs");
        helpTextMap[&outputShiftButton] = LOC("systemConfig.help.originShiftOutputs");
        helpTextMap[&outputShiftDismissButton] = LOC("systemConfig.help.originDismissOutputs");
        helpTextMap[&reverbShiftButton] = LOC("systemConfig.help.originShiftReverbs");
        helpTextMap[&reverbShiftDismissButton] = LOC("systemConfig.help.originDismissReverbs");
        helpTextMap[&speedOfSoundEditor] = LOC("systemConfig.help.speedOfSound");
        helpTextMap[&temperatureEditor] = LOC("systemConfig.help.temperature");
        helpTextMap[&masterLevelEditor] = LOC("systemConfig.help.masterLevel");
        helpTextMap[&systemLatencyEditor] = LOC("systemConfig.help.systemLatency");
        helpTextMap[&haasEffectEditor] = LOC("systemConfig.help.haasEffect");
        helpTextMap[&colorSchemeSelector] = LOC("systemConfig.help.colorScheme");
        helpTextMap[&quickLongPressLabel] = LOC("systemConfig.help.quickLongPress");
        helpTextMap[&quickLongPressToggle] = LOC("systemConfig.help.quickLongPress");
        helpTextMap[&screenRenderingLabel] = LOC("systemConfig.help.screenRendering");
        helpTextMap[&screenRenderingToggle] = LOC("systemConfig.help.screenRendering");
       #if JUCE_MAC
        helpTextMap[&touchScreensLabel] = LOC("systemConfig.help.touchScreens");
        helpTextMap[&touchScreensButton] = LOC("systemConfig.help.touchScreens");
       #endif
        helpTextMap[&languageSelector] = LOC("systemConfig.help.language");
        helpTextMap[&translationTierSelector] = {};  // looked up when shown, see helpTextFor()
        helpTextMap[&dialsAndButtonsSelector] = LOC("systemConfig.help.dialsAndButtons");
        helpTextMap[&positionControlSelector] = LOC("systemConfig.help.positionControl");
        helpTextMap[&controllerModeSelector] = LOC("systemConfig.help.sampler");
        helpTextMap[&binauralEnableButton] = LOC("systemConfig.help.binauralEnable");
        helpTextMap[&binauralOutputSelector] = LOC("systemConfig.help.binauralOutput");
        helpTextMap[&binauralModeSelector] = LOC("systemConfig.help.binauralMode");
        helpTextMap[&binauralSofaSelector] = LOC("systemConfig.help.binauralSofa");
        helpTextMap[&binauralTrackerSelector] = LOC("systemConfig.help.binauralTracker");
        helpTextMap[&binauralSetZeroButton] = LOC("systemConfig.help.binauralSetZero");
        helpTextMap[&binauralAttitudeLabel] = LOC("systemConfig.help.binauralAttitude");
        helpTextMap[&binauralAdvancedButton] = LOC("systemConfig.help.binauralAdvanced");
        helpTextMap[&binauralAdvancedCloseButton] = LOC("systemConfig.help.binauralAdvancedClose");
        helpTextMap[&binauralListenerXEditor] = LOC("systemConfig.help.binauralListenerX");
        helpTextMap[&binauralHeightEditor] = LOC("systemConfig.help.binauralHeight");
        helpTextMap[&binauralHeadRadiusEditor] = LOC("systemConfig.help.binauralHeadRadius");
        helpTextMap[&binauralYawEditor] = LOC("systemConfig.help.binauralOrientation");
        helpTextMap[&binauralPitchEditor] = LOC("systemConfig.help.binauralOrientation");
        helpTextMap[&binauralRollEditor] = LOC("systemConfig.help.binauralOrientation");
        helpTextMap[&binauralDistanceSlider] = LOC("systemConfig.help.binauralDistance");
        helpTextMap[&binauralDistanceEditor] = LOC("systemConfig.help.binauralDistance");
        helpTextMap[&binauralOrbitDial] = LOC("systemConfig.help.binauralAngle");
        helpTextMap[&binauralOrbitEditor] = LOC("systemConfig.help.binauralAngle");
        helpTextMap[&binauralAttenSlider] = LOC("systemConfig.help.binauralAtten");
        helpTextMap[&binauralAttenEditor] = LOC("systemConfig.help.binauralAtten");
        helpTextMap[&binauralDelaySlider] = LOC("systemConfig.help.binauralDelay");
        helpTextMap[&binauralDelayEditor] = LOC("systemConfig.help.binauralDelay");
        helpTextMap[&lightpadArrangementButton] = LOC("systemConfig.help.lightpadSetup");
        helpTextMap[&remotePadSetupButton] = LOC("systemConfig.help.remoteSetup");
        helpTextMap[&overviewHelpButton] = LOC("help.overview.title");
        helpTextMap[&binauralHelpButton] = LOC("help.binaural.title");
        helpTextMap[&sessionDataHelpButton] = LOC("help.sessionData.title");
        helpTextMap[&shortcutsHelpButton] = LOC("help.shortcuts.title");
        helpTextMap[&diagnosticsHelpButton] = LOC("help.diagnostics.title");
        helpTextMap[&selectProjectFolderButton] = LOC("systemConfig.help.selectProjectFolder");
        helpTextMap[&storeCompleteConfigButton] = LOC("systemConfig.help.storeComplete");
        helpTextMap[&reloadCompleteConfigButton] = LOC("systemConfig.help.reloadComplete");
        helpTextMap[&reloadCompleteConfigBackupButton] = LOC("systemConfig.help.reloadCompleteBackup");
        helpTextMap[&storeSystemConfigButton] = LOC("systemConfig.help.storeSystem");
        helpTextMap[&reloadSystemConfigButton] = LOC("systemConfig.help.reloadSystem");
        helpTextMap[&reloadSystemConfigBackupButton] = LOC("systemConfig.help.reloadSystemBackup");
        helpTextMap[&importSystemConfigButton] = LOC("systemConfig.help.importSystem");
        helpTextMap[&exportSystemConfigButton] = LOC("systemConfig.help.exportSystem");
        helpTextMap[&diagnosticsToggleButton] = LOC("systemConfig.help.diagnosticsToggle");
        helpTextMap[&exportLogsButton] = LOC("systemConfig.help.exportLogs");
        helpTextMap[&openLogFolderButton] = LOC("systemConfig.help.openLogFolder");
        helpTextMap[&copySystemInfoButton] = LOC("systemConfig.help.copySystemInfo");
        helpTextMap[&githubIssueButton] = LOC("systemConfig.help.reportIssue");
    }

    void setupMouseListeners()
    {
        // Enable mouse enter/exit events for all components with help text
        for (auto& pair : helpTextMap)
        {
            pair.first->setMouseCursor(juce::MouseCursor::PointingHandCursor);
            // Use true for ComboBoxes to receive events from their internal child components
            bool wantsEventsFromChildren = (dynamic_cast<juce::ComboBox*>(pair.first) != nullptr);
            pair.first->addMouseListener(this, wantsEventsFromChildren);
        }
    }

    void mouseEnter(const juce::MouseEvent& event) override
    {
        if (statusBar == nullptr) return;

        // Walk up parent chain to find a registered component (needed for ComboBox children)
        juce::Component* component = event.eventComponent;
        while (component != nullptr)
        {
            if (helpTextMap.find(component) != helpTextMap.end())
            {
                const auto helpText = helpTextFor(component);
                statusBar->setHelpText(helpText);

                // TTS: Announce parameter name and current value for accessibility
                juce::String paramName = TTSManager::extractParameterName(helpText);
                juce::String currentValue = TTSManager::getComponentValue(component);
                TTSManager::getInstance().onComponentEnter(paramName, currentValue, helpText);
                return;
            }
            component = component->getParentComponent();
        }
    }

    // The help line for a registered component. The translation tier's is read
    // at each hover, from the Full-tier file: it has to be readable in the
    // language just chosen, before a tier is picked and without a restart.
    juce::String helpTextFor(juce::Component* component)
    {
        if (component == &translationTierSelector)
            return LocalizationManager::getInstance().getFullTier("systemConfig.help.translationTier");

        return helpTextMap[component];
    }

    void mouseExit(const juce::MouseEvent&) override
    {
        if (statusBar != nullptr)
            statusBar->clearText();

        // TTS: Cancel any pending announcements
        TTSManager::getInstance().onComponentExit();
    }

    //==============================================================================
    // Layout calculation helper

    struct LayoutMetrics {
        int col1X, col2X, col3X;
        int colWidth;
        int labelWidth, editorWidth;
        int unitWidth = 40;
        int rowHeight = 30;
        int spacing = 5;
    };

    LayoutMetrics calculateLayout() const
    {
        LayoutMetrics m;
        const int margin = scaled(20);
        const int columnGap = scaled(50);  // Increased gap between columns
        const int totalWidth = getWidth() - margin * 2;

        m.unitWidth = scaled(40);
        m.rowHeight = scaled(30);
        m.spacing = scaled(5);
        m.colWidth = (totalWidth - columnGap * 2) / 3;
        m.col1X = margin;
        m.col2X = m.col1X + m.colWidth + columnGap;
        m.col3X = m.col2X + m.colWidth + columnGap;
        m.labelWidth = juce::jmax(scaled(100), m.colWidth * 40 / 100);
        // Editor width accounts for: label + editor + spacing + unit label + spacing + button
        // colWidth = labelWidth + editorWidth + spacing(5) + unitWidth(40) + buffer
        m.editorWidth = juce::jmin(scaled(120), m.colWidth - m.labelWidth - m.unitWidth - m.spacing * 2);

        return m;
    }

    //==============================================================================
    // Member variables

    WfsParameters& parameters;
    juce::ValueTree configTree;  // Store for safe listener removal in destructor
    StatusBar* statusBar = nullptr;
    std::map<juce::Component*, juce::String> helpTextMap;
    bool processingEnabled = false;
    bool isLoadingParameters = false;

    /** Set while the tracker readout drives binauralYawDial for display, so
        WfsRotationDial::setAngle's in-setter callback cannot write the tracked
        yaw back into the parameter. */
    bool isSuppressingYawWrite = false;
    bool isValidatingFromReturnKey = false;  // Prevents double validation when Enter triggers both ReturnKey and FocusLost
    juce::Component::SafePointer<juce::TextEditor> typedInto;   // has text that was not entered yet
    bool isShowingChannelReductionDialog = false;  // Prevents multiple dialogs from appearing

    // Show Section
    juce::Label showNameLabel;
    juce::TextEditor showNameEditor;
    juce::Label showLocationLabel;
    juce::TextEditor showLocationEditor;

    // I/O Section — mono/stereo counts (composition) + arrange dialog button
    // (order/removal; stable channel numbers, see InputChannelListEditor)
    juce::Label inputChannelsLabel;
    juce::Label renderSourceTotalLabel;
    juce::TextEditor inputChannelsEditor;
    juce::Label stereoChannelsLabel;
    juce::TextEditor stereoChannelsEditor;
    juce::TextButton editChannelsButton;
    juce::Label outputChannelsLabel;
    juce::TextEditor outputChannelsEditor;
    juce::TextButton editOutputsButton;
    juce::Label reverbChannelsLabel;
    juce::TextEditor reverbChannelsEditor;
    juce::Label effectChannelsLabel;
    juce::TextEditor effectChannelsEditor;
    juce::TextButton editEffectsButton;
    juce::TextButton gettingStartedButton;
    juce::TextButton audioPatchingButton;
    juce::Label algorithmLabel;
    juce::ComboBox algorithmSelector;
#if WFS_GPU_NATIVE
    juce::Label gpuDepthLabel;
    juce::ComboBox gpuDepthSelector;
#endif
    LongPressButton processingButton { 800 };
    juce::TextButton soloModeButton;

    // Stage Section
    juce::Label stageShapeLabel;
    juce::ComboBox stageShapeSelector;
    juce::Label stageWidthLabel;
    juce::TextEditor stageWidthEditor;
    juce::Label stageWidthUnitLabel;
    juce::Label stageDepthLabel;
    juce::TextEditor stageDepthEditor;
    juce::Label stageDepthUnitLabel;
    juce::Label stageHeightLabel;
    juce::TextEditor stageHeightEditor;
    juce::Label stageHeightUnitLabel;
    juce::Label stageDiameterLabel;
    juce::TextEditor stageDiameterEditor;
    juce::Label stageDiameterUnitLabel;
    juce::Label domeElevationLabel;
    juce::TextEditor domeElevationEditor;
    juce::Label domeElevationUnitLabel;
    juce::Label stageOriginWidthLabel;
    juce::TextEditor stageOriginWidthEditor;
    juce::Label stageOriginWidthUnitLabel;
    juce::Label stageOriginDepthLabel;
    juce::TextEditor stageOriginDepthEditor;
    juce::Label stageOriginDepthUnitLabel;
    juce::Label stageOriginHeightLabel;
    juce::TextEditor stageOriginHeightEditor;
    juce::Label stageOriginHeightUnitLabel;
    OriginFrontButton originFrontButton;
    OriginCenterGroundButton originCenterGroundButton;
    OriginCenterButton originCenterButton;
    StageScaleButton stageScaleButton;
    StageFitButton stageFitButton;
    StageDismissButton stageDismissButton;
    bool stageRepositionButtonsVisible = false;
    float prevStageWidth = 0.0f, prevStageDepth = 0.0f, prevStageHeight = 0.0f;
    Origin stageOrigin;          // the inputs' origin for a stage scale
    Origin shiftOrigin[3];       // the origin inputs, outputs and reverbs were last settled for
    // Origin shift buttons (next to I/O channel counts)
    OriginShiftButton inputShiftButton, outputShiftButton, reverbShiftButton;
    StageDismissButton inputShiftDismissButton, outputShiftDismissButton, reverbShiftDismissButton;
    bool inputShiftVisible = false, outputShiftVisible = false, reverbShiftVisible = false;
    juce::Label speedOfSoundLabel;
    juce::TextEditor speedOfSoundEditor;
    juce::Label speedOfSoundUnitLabel;
    juce::Label temperatureLabel;
    juce::TextEditor temperatureEditor;
    juce::Label temperatureUnitLabel;

    // Master Section
    juce::Label masterLevelLabel;
    juce::TextEditor masterLevelEditor;
    juce::Label masterLevelUnitLabel;
    juce::Label systemLatencyLabel;
    juce::TextEditor systemLatencyEditor;
    juce::Label systemLatencyUnitLabel;
    juce::Label haasEffectLabel;
    juce::TextEditor haasEffectEditor;
    juce::Label haasEffectUnitLabel;

    // Diagnostics Section
    LongPressButton diagnosticsToggleButton { 500 };
    juce::TextButton exportLogsButton;
    juce::TextButton openLogFolderButton;
    juce::TextButton copySystemInfoButton;
    juce::TextButton githubIssueButton;
    bool diagnosticsExpanded = false;
    juce::AudioDeviceManager* audioDeviceManagerPtr = nullptr;

    // Version display + optional update-available link (shown when a newer release is detected)
    juce::Label versionLabel;
    juce::HyperlinkButton updateAvailableLink { {}, juce::URL() };

    // UI Section
    juce::Label colorSchemeLabel;
    juce::ComboBox colorSchemeSelector;
    juce::Label quickLongPressLabel;
    juce::TextButton quickLongPressToggle;
    juce::Label screenRenderingLabel;
    juce::TextButton screenRenderingToggle;
   #if JUCE_MAC
    juce::Label touchScreensLabel;
    juce::TextButton touchScreensButton;
   #endif
    juce::Label languageLabel;
    juce::ComboBox languageSelector;
    juce::StringArray availableLanguages;
    HelpCard languageRestartCard;
    juce::Label translationTierLabel;
    juce::ComboBox translationTierSelector;
    juce::Label dialsAndButtonsLabel;
    juce::ComboBox dialsAndButtonsSelector;
    juce::Label positionControlLabel;
    juce::ComboBox positionControlSelector;
    juce::Label samplerLabel;
    juce::ComboBox controllerModeSelector;

    // Lightpad state
    std::vector<PadLayoutInfo> lightpadPadLayouts;
    juce::TextButton lightpadArrangementButton;
    juce::TextButton remotePadSetupButton;
    juce::Rectangle<int> lightpadNoPadBounds;  // for "No Lightpad detected" text

    // Binaural Section
    LongPressButton binauralEnableButton { 800 };
    juce::Label binauralOutputLabel;
    juce::ComboBox binauralOutputSelector;
    juce::Label binauralModeLabel;
    juce::ComboBox binauralModeSelector;
    juce::Label binauralSofaLabel;
    juce::ComboBox binauralSofaSelector;
    std::shared_ptr<juce::FileChooser> sofaFileChooser;
    juce::Label binauralTrackerLabel;
    RefreshableComboBox binauralTrackerSelector;
    juce::StringArray binauralTrackerIds;   // combo item index → stable source id
    static constexpr int setUpBoardsItemId = 10000;   // the last entry, which is no source
    std::function<void()> onHeadTrackerSetUpBoards;
    HeadTrackerListProvider headTrackerListProvider;
    juce::TextButton binauralSetZeroButton;
    std::function<void()> onHeadTrackerSetZero;
    juce::Label binauralAttitudeLabel;                    // live tracker readout (timerCallback)
    HeadTrackerAttitudeProvider headTrackerAttitudeProvider;
    /** Head-silhouette glyph button opening the listener-geometry panel.
        Same approach as the app's text buttons: the LnF background (which
        trims cornerSize=6 px off each side), then the content laid out
        against that same trimmed rect with breathing room — DrawableButton
        can't do this because it re-fits the drawable's bounding box. */
    struct HeadGlyphButton : public juce::Button
    {
        HeadGlyphButton() : juce::Button("listenerGeometry")
        {
            // Head in side profile, facing right, drawn as an OUTLINE
            // (strokePath below) in a unit box. Second open subpath = ear.
            glyph.startNewSubPath(0.38f, 0.96f);                          // nape, bottom
            glyph.lineTo(0.36f, 0.70f);                                   // back of neck
            glyph.cubicTo(0.22f, 0.62f, 0.20f, 0.38f, 0.32f, 0.22f);     // back of skull
            glyph.cubicTo(0.42f, 0.08f, 0.62f, 0.05f, 0.71f, 0.16f);     // crown
            glyph.cubicTo(0.77f, 0.24f, 0.79f, 0.34f, 0.79f, 0.42f);     // forehead, high nose bridge
            glyph.lineTo(0.87f, 0.51f);                                   // nose tip (pointy)
            glyph.lineTo(0.71f, 0.55f);                                   // under the nose
            glyph.cubicTo(0.77f, 0.60f, 0.77f, 0.63f, 0.71f, 0.66f);     // lips
            glyph.cubicTo(0.77f, 0.71f, 0.75f, 0.79f, 0.66f, 0.81f);     // chin
            glyph.cubicTo(0.62f, 0.87f, 0.58f, 0.92f, 0.57f, 0.96f);     // jaw to throat
            glyph.closeSubPath();

            // Stylised ear: helix bulges toward the back of the head,
            // opening toward the face.
            glyph.startNewSubPath(0.60f, 0.44f);
            glyph.cubicTo(0.52f, 0.42f, 0.50f, 0.55f, 0.60f, 0.58f);
        }

        void paintButton(juce::Graphics& g, bool highlighted, bool down) override
        {
            getLookAndFeel().drawButtonBackground(g, *this,
                findColour(juce::TextButton::buttonColourId), highlighted, down);

            // Mirror drawButtonBackground's geometry (cornerSize = 6 trimmed
            // left/right), then pad the glyph inside the visible surface.
            auto r = getLocalBounds().toFloat();
            r.removeFromLeft(6.0f);
            r.removeFromRight(6.0f);
            r = r.reduced(4.0f);

            g.setColour(ColorScheme::get().textPrimary
                            .withAlpha(isEnabled() ? 1.0f : 0.5f));
            juce::Path scaled(glyph);
            scaled.applyTransform(glyph.getTransformToScaleToFit(r, true));
            g.strokePath(scaled, juce::PathStrokeType(juce::jmax(1.2f, r.getHeight() * 0.06f),
                                                      juce::PathStrokeType::curved,
                                                      juce::PathStrokeType::rounded));
        }

        juce::Path glyph;
    } binauralAdvancedButton;

    juce::TextButton binauralAdvancedCloseButton;   // child of the card
    bool binauralAdvancedOpen = false;

    /** Card behind the Advanced listener-geometry rows (which remain children
        of the tab, brought in front of this). */
    struct BinauralAdvancedCard : public juce::Component
    {
        void paint(juce::Graphics& g) override
        {
            auto area = getLocalBounds().toFloat();
            g.setColour(ColorScheme::get().surfaceCard);
            g.fillRoundedRectangle(area, 8.0f);
            g.setColour(ColorScheme::get().buttonBorder);
            g.drawRoundedRectangle(area.reduced(0.5f), 8.0f, 1.0f);
            g.setColour(ColorScheme::get().textPrimary);
            g.setFont(juce::FontOptions(13.0f));
            g.drawText(LOC("systemConfig.labels.binauralAdvancedTitle"),
                       getLocalBounds().removeFromTop(28), juce::Justification::centred);
        }
    } binauralAdvancedCard;
    juce::Label binauralListenerXLabel;
    juce::TextEditor binauralListenerXEditor;
    juce::Label binauralListenerXUnitLabel;
    juce::Label binauralHeightLabel;
    juce::TextEditor binauralHeightEditor;
    juce::Label binauralHeightUnitLabel;
    juce::Label binauralHeadRadiusLabel;
    juce::TextEditor binauralHeadRadiusEditor;
    juce::Label binauralHeadRadiusUnitLabel;
    juce::Label binauralOrientationLabel;
    juce::TextEditor binauralYawEditor;
    juce::TextEditor binauralPitchEditor;
    juce::TextEditor binauralRollEditor;
    juce::Label binauralOrientationUnitLabel;
    juce::ValueTree outputPatchTree;  // For listening to patch changes
    juce::Label binauralDistanceLabel;
    WfsStandardSlider binauralDistanceSlider;
    juce::TextEditor binauralDistanceEditor;
    juce::Label binauralDistanceUnitLabel;
    juce::Label binauralOrbitLabel;
    WfsRotationDial binauralOrbitDial;
    juce::TextEditor binauralOrbitEditor;
    juce::Label binauralOrbitUnitLabel;

    // Head Yaw: the head-rotation counterpart to Orbit's seat placement.
    // Read-only while a tracker is active, where it mirrors the tracked yaw.
    juce::Label binauralYawLabel;
    WfsRotationDial binauralYawDial;
    std::vector<bool> lastLaidOutVisibility;   // see updateBinauralModeControlsVisibility
    juce::Label binauralYawValueLabel;
    juce::Label binauralYawUnitLabel;
    juce::Label binauralAttenLabel;
    WfsStandardSlider binauralAttenSlider;
    juce::TextEditor binauralAttenEditor;
    juce::Label binauralAttenUnitLabel;
    juce::Label binauralDelayLabel;
    WfsStandardSlider binauralDelaySlider;
    juce::TextEditor binauralDelayEditor;
    juce::Label binauralDelayUnitLabel;
    HelpCardButton binauralHelpButton;
    HelpCard binauralHelpCard;
    HelpCardButton sessionDataHelpButton;
    HelpCard sessionDataHelpCard;
    HelpCardButton overviewHelpButton;
    HelpCard overviewHelpCard;
    HelpCardButton shortcutsHelpButton;
    ScrollableHelpCard shortcutsHelpCard;
    HelpCardButton diagnosticsHelpButton;
    HelpCard diagnosticsHelpCard;
    juce::ToggleButton overviewDontShowToggle;

    // Store/Reload Section
    LongPressButton selectProjectFolderButton { 1 };
    LongPressButton storeCompleteConfigButton;
    LongPressButton reloadCompleteConfigButton;
    LongPressButton reloadCompleteConfigBackupButton;
    LongPressButton storeSystemConfigButton;
    LongPressButton reloadSystemConfigButton;
    LongPressButton reloadSystemConfigBackupButton;
    LongPressButton importSystemConfigButton;
    LongPressButton exportSystemConfigButton;
    juce::File projectFolder;

    // Callbacks for notifying MainComponent
    ProcessingCallback onProcessingChanged;
    ChannelCountCallback onChannelCountChanged;
    AlgorithmCallback onAlgorithmChanged;
    bool algorithmRunsOnCpu = false;
    GpuDepthCallback onGpuDepthChanged;
    AudioInterfaceCallback onAudioInterfaceWindowRequested;
    ConfigReloadedCallback onConfigReloaded;
    DialsAndButtonsCallback onDialsAndButtonsChanged;
    PositionControlCallback onPositionControlChanged;
    SamplerCallback onSamplerEnabledChanged;
    std::function<void (int mode)> onSamplerControllerModeChanged;
    LightpadSplitCallback onLightpadSplitChanged;
    BinauralCallback onBinauralChanged;
    GettingStartedCallback onGettingStartedRequested;
    std::function<void(bool)> onQuickLongPressChanged;

    void updateQuickLongPressText()
    {
        bool on = quickLongPressToggle.getToggleState();
        quickLongPressToggle.setButtonText(on ? LOC("systemConfig.buttons.quickLongPressOn")
                                               : LOC("systemConfig.buttons.quickLongPressOff"));
    }

    void updateScreenRenderingText()
    {
        bool on = screenRenderingToggle.getToggleState();
        screenRenderingToggle.setButtonText(on ? LOC("systemConfig.buttons.screenRenderingCompatible")
                                              : LOC("systemConfig.buttons.screenRenderingAccelerated"));
    }

    /** Reference-pixel height of the platform row in the UI section (rowHeight
        30 + spacing 5): Screen Rendering on Windows, Touch Screens on macOS. */
    static constexpr int screenRenderingRowRef()
    {
       #if JUCE_MAC
        return 35;
       #else
        return ScreenShareRendering::isSupported() ? 35 : 0;
       #endif
    }

    /** Wired by MainComponent on macOS: opens the Touch Screens window. */
    std::function<void()> onTouchScreensRequested;

    // Channel order dialog (stable-number model): drag to arrange the
    // mono/stereo interleaving, per-row delete (number retires as a gap).
    // Composition is edited through the count fields. Stopped-only via
    // editChannelsButton's enable state (same gate as the count fields).
    void openChannelListEditor()
    {
        auto* content = new InputChannelListEditor(parameters,
            [this]
            {
                notifyChannelCountChanged();
                loadParametersToUI();
            });

        if (auto* dialog = showListEditor(content, LOC("systemConfig.channelList.title")))
        {
            // Arranging is itself the act that renumbers a fresh session, so the
            // per-type default names are resequenced once, when the user is done
            // dragging — not on every intermediate drop. Ownership is NOT
            // latched here; that would freeze the very numbers this dialog
            // exists to rearrange. The tab outlives the dialog in practice, but
            // the callback fires from the modal manager, so it must survive a
            // teardown that closes the dialog on the way out.
            juce::Component::SafePointer<SystemConfigTab> safeThis (this);
            juce::ModalComponentManager::getInstance()->attachCallback (dialog,
                juce::ModalCallbackFunction::create ([safeThis] (int)
                {
                    if (safeThis == nullptr)
                        return;

                    auto& vts = safeThis->parameters.getValueTreeState();
                    if (vts.areChannelNumbersUserOwned())
                        return;

                    vts.resequenceDefaultInputNames();
                    safeThis->notifyChannelCountChanged();
                    safeThis->loadParametersToUI();
                }));
        }
    }

    /** Open one of the Arrange windows, which it owns. */
    juce::DialogWindow* showListEditor(juce::Component* content, const juce::String& title)
    {
        juce::DialogWindow::LaunchOptions options;
        options.content.setOwned(content);
        options.dialogTitle = title;
        options.dialogBackgroundColour = getLookAndFeel().findColour(juce::ResizableWindow::backgroundColourId);
        options.escapeKeyTriggersCloseButton = true;
        options.useNativeTitleBar = false;
        options.resizable = false;

        // launchAsync() without the show, so Compatible rendering applies before it
        auto* dialog = options.create();
        ScreenShareRendering::apply(*dialog);
        dialog->enterModalState(true, nullptr, true);
        return dialog;
    }

public:
    /** What the Arrange window of the outputs works on; for the self-test's pictures too. */
    ChannelOrderListEditor::Family outputFamily()
    {
        auto& vts = parameters.getValueTreeState();
        ChannelOrderListEditor::Family f;
        f.texts    = "systemConfig.outputList";
        f.most     = WFSParameterDefaults::maxOutputChannels;
        f.count    = [&vts] { return vts.getNumOutputChannels(); };
        f.numberOf = [&vts](int slot) { return vts.getOutputChannelNumber(slot); };
        f.name     = [&vts](int slot) { return vts.getOutputParameter(slot, WFSParameterIDs::outputName).toString(); };

        const auto arrayOf = [&vts](int slot) { return static_cast<int>(vts.getOutputParameter(slot, WFSParameterIDs::outputArray)); };
        f.detail = [arrayOf](int slot)
        {
            const int array = arrayOf(slot);
            return array == 0 ? LOC("outputs.arrayModes.single") : LOC("outputs.arrayModes.array") + " " + juce::String(array);
        };
        f.colour = [arrayOf](int slot)
        {
            const int array = arrayOf(slot);
            return array == 0 ? ColorScheme::get().textSecondary : WfsColorUtilities::getArrayColor(array);
        };
        f.arrange  = [&vts](const std::vector<int>& numbers) { return vts.rearrangeOutputs(numbers); };
        f.add      = [&vts] { return vts.addOutputChannel(); };
        f.remove   = [&vts](int number) { return vts.removeOutputChannel(number); };
        f.numbersArePermanent = [&vts] { return vts.areChannelNumbersUserOwned(); };
        f.isOn     = [&vts](int slot) { return vts.isOutputEnabled(slot); };
        f.setOn    = [&vts](const std::vector<int>& slots, bool on)
        {
            // One undo step for the whole selection, in the outputs' history
            WFSValueTreeState::ScopedUndoDomain scope(vts, UndoDomain::Output);
            vts.beginUndoTransaction("Outputs on/off");
            for (const int slot : slots)
                vts.setOutputEnabled(slot, on);
        };
        f.onChange = afterListChange();
        return f;
    }

    ChannelOrderListEditor::Family effectFamily()
    {
        auto& vts = parameters.getValueTreeState();
        ChannelOrderListEditor::Family f;
        f.texts    = "systemConfig.effectList";
        f.fewest   = 0;
        f.most     = WFSParameterDefaults::maxEffectChannels;
        f.count    = [&vts] { return vts.getNumEffectChannels(); };
        f.numberOf = [&vts](int slot) { return vts.getEffectChannelNumber(slot); };
        f.name     = [&vts](int slot) { return vts.getEffectParameter(slot, WFSParameterIDs::effectName).toString(); };
        f.detail   = [&vts](int slot)
        {
            const int group = vts.getEffectLinkGroup(slot);
            return group == 0 ? juce::String() : LOC("effects.link.group") + " " + juce::String(group);
        };
        f.colour   = [](int) { return ColorScheme::get().textSecondary; };
        f.arrange  = [&vts](const std::vector<int>& numbers) { return vts.rearrangeEffects(numbers); };
        f.add      = [&vts] { return vts.addEffectChannel(); };
        f.remove   = [&vts](int number) { return vts.removeEffectChannel(number); };
        f.numbersArePermanent = [&vts] { return vts.areChannelNumbersUserOwned(); };
        f.onChange = afterListChange();
        return f;
    }

private:
    std::function<void()> afterListChange()
    {
        return [safeThis = juce::Component::SafePointer<SystemConfigTab>(this)]
        {
            if (safeThis == nullptr)
                return;
            safeThis->notifyChannelCountChanged();
            safeThis->loadParametersToUI();
        };
    }

    /** The numbers of the channels from one place in a list to its end: "33-40", "3, 7". */
    static juce::String numbersFromSlot(int first, int end, const std::function<int(int)>& numberOf)
    {
        juce::StringArray runs;
        for (int slot = juce::jmax(0, first); slot < end; ++slot)
        {
            const int from = numberOf(slot);
            int to = from;
            while (slot + 1 < end && numberOf(slot + 1) == to + 1)
            {
                ++slot;
                ++to;
            }
            runs.add(from == to ? juce::String(from) : juce::String(from) + "-" + juce::String(to));
        }
        return runs.joinIntoString(", ");
    }

    // Helper to notify MainComponent of any channel count change
    void notifyChannelCountChanged()
    {
        if (onChannelCountChanged)
            onChannelCountChanged();
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SystemConfigTab)
};
