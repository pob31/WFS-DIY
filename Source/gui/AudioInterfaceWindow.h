#pragma once

#include <JuceHeader.h>
#include "AudioPatchTab.h"
#include "WindowUtils.h"
#include "../WfsParameters.h"
#include "../DSP/TestSignalGenerator.h"
#include "../../spatcore/io/DeviceHost.h"
#include "../Localization/LocalizationManager.h"
#include "HelpCardSVG.h"
#include "../MidiSnapshotTrigger.h"

/**
 * DeviceInfoBar
 *
 * Shows current audio device information at the top of the window.
 * Displays: device type, device name, sample rate, buffer size.
 * Read-only display - device selection must be done externally before opening this window.
 */
class DeviceInfoBar : public juce::Component,
                      private juce::Timer
{
public:
    DeviceInfoBar(juce::AudioDeviceManager& deviceManager);
    ~DeviceInfoBar() override;

    void paint(juce::Graphics& g) override;
    void resized() override;

private:
    void timerCallback() override;
    void updateDeviceInfo();

    juce::AudioDeviceManager& deviceManager;

    juce::String deviceType;
    juce::String deviceName;
    double sampleRate = 0.0;
    int bufferSize = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeviceInfoBar)
};

/**
 * DeviceSettingsPanel
 *
 * Custom device settings panel that shows only device type, device, sample rate,
 * and buffer size. Does NOT show channel selection - all available channels are
 * automatically enabled when a device is selected.
 */
class DeviceSettingsPanel : public juce::Component,
                            private juce::ChangeListener,
                            private ColorScheme::Manager::Listener,
                            private MidiSnapshotTrigger::Listener
{
public:
    DeviceSettingsPanel(juce::AudioDeviceManager& deviceManager,
                        MidiSnapshotTrigger* midiTrigger = nullptr);
    ~DeviceSettingsPanel() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    /** Enable/disable the panel (disabled during processing) */
    void setEnabled(bool shouldBeEnabled);

    /** Just before another device, or another type of device, is opened by hand */
    std::function<void()> onDeviceChoice;

private:
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;
    void midiPortStateChanged() override { updateMidiInputs(); }

    void updateDeviceTypes();
    void updateDevices();
    void updateSampleRates();
    void updateBufferSizes();
    void updateMidiInputs();
    void updateAllControls();

    void deviceTypeChanged();
    void deviceChanged();
    void sampleRateChanged();
    void bufferSizeChanged();
    void midiInputChanged();

    void enableAllChannels();

    juce::AudioDeviceManager& deviceManager;

    // Device open policy. Writing a channel mask is not enough on its own:
    // AudioDeviceManager throws it away and substitutes range(0, channels
    // needed) unless useDefaultInput/OutputChannels are cleared, which is what
    // DeviceHost does on every mutation.
    spatcore::io::DeviceHost deviceHost { deviceManager, WFSValueTreeState::maxHardwarePatchChannels };

    // UI Components
    juce::Label deviceTypeLabel;
    juce::ComboBox deviceTypeCombo;

    juce::Label deviceLabel;
    juce::ComboBox deviceCombo;

    juce::Label sampleRateLabel;
    juce::ComboBox sampleRateCombo;

    juce::Label bufferSizeLabel;
    juce::ComboBox bufferSizeCombo;

    // MIDI input feeding snapshot note recall. The port itself is owned by
    // MainComponent's MidiSnapshotTrigger (this window is stopped-only and
    // lazily constructed, so a listener living here would be absent in a show);
    // this panel only picks the device.
    juce::Label midiInputLabel;
    juce::ComboBox midiInputCombo;
    juce::StringArray midiDeviceIds;      // parallel to combo ids (index = id - 1)
    juce::StringArray midiDeviceNames;    // ditto -- NEVER persist getText(), which
                                          // may carry the "(not connected)" suffix
    juce::MidiDeviceListConnection midiListConnection;
    MidiSnapshotTrigger* midiTrigger = nullptr;   // owned by MainComponent, which destroys
                                                  // this window before the trigger

    juce::TextButton controlPanelButton;
    juce::TextButton resetDeviceButton;

    // Track current state to avoid recursive updates
    bool isUpdating = false;

    void colorSchemeChanged() override;

    // Signal flow diagram
    std::unique_ptr<juce::Drawable> signalFlowDrawable;
    std::unique_ptr<juce::Drawable> mapPinDrawable;
    juce::Rectangle<int> signalFlowArea;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(DeviceSettingsPanel)
};

/**
 * PatchTabbedComponent
 *
 * Custom TabbedComponent that gives focus to patch matrices when their tabs are selected.
 */
class PatchTabbedComponent : public juce::TabbedComponent
{
public:
    PatchTabbedComponent()
        : juce::TabbedComponent(juce::TabbedButtonBar::TabsAtTop) {}

    std::function<void(int)> onTabChanged;

    void currentTabChanged(int newCurrentTabIndex, const juce::String&) override
    {
        if (onTabChanged)
            onTabChanged(newCurrentTabIndex);
    }
};

/**
 * AudioInterfaceContent
 *
 * Main content component for the Audio Interface window.
 * Contains device info bar and tabbed interface for input/output patching.
 */
class AudioInterfaceContent : public juce::Component
{
public:
    AudioInterfaceContent(juce::AudioDeviceManager& deviceManager,
                          WFSValueTreeState& valueTreeState,
                          TestSignalGenerator* testSignalGen,
                          MidiSnapshotTrigger* midiTrigger = nullptr);
    ~AudioInterfaceContent() override;

    void resized() override;
    void paint(juce::Graphics& g) override;

    /** Notify that processing state changed */
    void setProcessingStateChanged(bool isProcessing);

    /** Reset all tab modes to scrolling */
    void resetAllModes();

    /** Get the input patch tab (for Stream Deck integration). */
    InputPatchTab* getInputPatchTab() { return inputPatchTab; }

    /** Get the output patch tab (for Stream Deck integration). */
    OutputPatchTab* getOutputPatchTab() { return outputPatchTab; }

    /** Get the tabbed component (for Stream Deck tab switching). */
    PatchTabbedComponent& getTabbedComponent() { return tabbedComponent; }

    /** Set callback for tab changes (bidirectional StreamDeck+ sync). */
    void setOnTabChanged(std::function<void(int)> callback) { externalTabChangedCallback = std::move(callback); }
    void setOnDeviceChoice(std::function<void()> callback) { deviceSettingsPanel->onDeviceChoice = std::move(callback); }

private:
    juce::AudioDeviceManager& deviceManager;
    WFSValueTreeState& parameters;
    TestSignalGenerator* testSignalGenerator;

    // Components
    std::unique_ptr<DeviceInfoBar> deviceInfoBar;
    PatchTabbedComponent tabbedComponent;

    // Custom device settings panel (replaces AudioDeviceSelectorComponent)
    std::unique_ptr<DeviceSettingsPanel> deviceSettingsPanel;

    // Tabs (owned by TabbedComponent)
    InputPatchTab* inputPatchTab = nullptr;
    OutputPatchTab* outputPatchTab = nullptr;

    // External callback for tab changes (StreamDeck+ sync)
    std::function<void(int)> externalTabChangedCallback;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioInterfaceContent)
};

/**
 * AudioInterfaceWindow
 *
 * Floating window for audio interface patching configuration.
 * Provides visual patching interface for routing WFS channels to hardware I/O.
 * Includes test signal generation for output testing.
 *
 * Note: Audio device selection (driver type, device, sample rate) must be done
 * before opening this window, as those settings require stopping audio processing.
 */
class AudioInterfaceWindow : public juce::DocumentWindow
{
public:
    AudioInterfaceWindow(juce::AudioDeviceManager& deviceManager,
                         WFSValueTreeState& valueTreeState,
                         TestSignalGenerator* testSignalGen,
                         MidiSnapshotTrigger* midiTrigger = nullptr);

    ~AudioInterfaceWindow() override = default;

    void moved() override
    {
        DocumentWindow::moved();
        WindowUtils::fitResizeLimitsToDisplay(*this);   // limits follow the display it is on
    }

    void closeButtonPressed() override;

    /** Hide the window and stop what it had going, a held test signal included.
        Use this, not setVisible(false), wherever the window is put away. */
    void hide();

    /** Notify that processing state changed */
    void setProcessingStateChanged(bool isProcessing);

    /** Get the content component (for Stream Deck integration). */
    AudioInterfaceContent* getContent() { return content; }

    /** Called by JUCE when window becomes active/inactive. */
    void activeWindowStatusChanged() override
    {
        if (isActiveWindow())
        {
            if (onWindowFocused)
                onWindowFocused();
        }
        else
        {
            if (onWindowUnfocused)
                onWindowUnfocused();
        }
    }

    /** Callback when this window gains focus. */
    std::function<void()> onWindowFocused;

    /** Callback when this window loses focus. */
    std::function<void()> onWindowUnfocused;

    /** Callback when window is closed via the close button. */
    std::function<void()> onWindowClosed;

    /** Get the content component for external overlay use. */
    juce::Component* getContentComp() { return getContentComponent(); }

private:
    TestSignalGenerator* testSignalGenerator;
    AudioInterfaceContent* content = nullptr;  // Owned by DocumentWindow

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(AudioInterfaceWindow)
};
