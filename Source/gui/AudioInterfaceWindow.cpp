#include "AudioInterfaceWindow.h"
#include "../WFSLogger.h"
#include "ColorScheme.h"
#include "WfsLookAndFeel.h"
#include "WindowUtils.h"
#include "ScreenShareRendering.h"
#include "../Localization/LocalizationManager.h"
#include "../MidiSnapshotTrigger.h"
#include "MessageBoxes.h"

//==============================================================================
// DeviceInfoBar Implementation
//==============================================================================

DeviceInfoBar::DeviceInfoBar(juce::AudioDeviceManager& devManager)
    : deviceManager(devManager)
{
    updateDeviceInfo();
    startTimer(1000);  // Update every second
}

DeviceInfoBar::~DeviceInfoBar()
{
    stopTimer();
}

void DeviceInfoBar::paint(juce::Graphics& g)
{
    g.fillAll(ColorScheme::get().backgroundAlt);

    // Draw border
    g.setColour(ColorScheme::get().chromeDivider);
    g.drawRect(getLocalBounds(), 1);

    // Draw device info
    auto bounds = getLocalBounds().reduced(10);

    g.setColour(ColorScheme::get().textPrimary);
    g.setFont(juce::jmax(10.0f, 14.0f * WfsLookAndFeel::uiScale));

    // Line 1: Device type and name
    juce::String line1 = deviceType + ": " + deviceName;
    g.drawText(line1, bounds.removeFromTop(20), juce::Justification::centredLeft);

    bounds.removeFromTop(5);

    // Line 2: Sample rate and buffer size
    juce::String line2 = juce::String(sampleRate, 0) + " Hz, " +
                        juce::String(bufferSize) + " samples";
    g.setFont(juce::jmax(8.0f, 12.0f * WfsLookAndFeel::uiScale));
    g.setColour(ColorScheme::get().textSecondary);
    g.drawText(line2, bounds.removeFromTop(16), juce::Justification::centredLeft);
}

void DeviceInfoBar::resized()
{
    // Fixed height component
}

void DeviceInfoBar::timerCallback()
{
    updateDeviceInfo();
}

void DeviceInfoBar::updateDeviceInfo()
{
    auto* device = deviceManager.getCurrentAudioDevice();

    if (device != nullptr)
    {
        deviceType = device->getTypeName();
        deviceName = device->getName();
        sampleRate = device->getCurrentSampleRate();
        bufferSize = device->getCurrentBufferSizeSamples();
    }
    else
    {
        deviceType = LOC("audioPatch.deviceSettings.noDevice");
        deviceName = LOC("audioPatch.deviceSettings.notConfigured");
        sampleRate = 0.0;
        bufferSize = 0;
    }

    repaint();
}

//==============================================================================
// DeviceSettingsPanel Implementation
//==============================================================================

DeviceSettingsPanel::DeviceSettingsPanel(juce::AudioDeviceManager& devManager,
                                         MidiSnapshotTrigger* trigger)
    : deviceManager(devManager), midiTrigger(trigger)
{
    // Setup labels with localized text
    addAndMakeVisible(deviceTypeLabel);
    deviceTypeLabel.setText(LOC("audioPatch.deviceSettings.labels.deviceType"), juce::dontSendNotification);
    deviceTypeLabel.setJustificationType(juce::Justification::centredRight);

    addAndMakeVisible(deviceLabel);
    deviceLabel.setText(LOC("audioPatch.deviceSettings.labels.device"), juce::dontSendNotification);
    deviceLabel.setJustificationType(juce::Justification::centredRight);

    addAndMakeVisible(sampleRateLabel);
    sampleRateLabel.setText(LOC("audioPatch.deviceSettings.labels.sampleRate"), juce::dontSendNotification);
    sampleRateLabel.setJustificationType(juce::Justification::centredRight);

    addAndMakeVisible(bufferSizeLabel);
    bufferSizeLabel.setText(LOC("audioPatch.deviceSettings.labels.bufferSize"), juce::dontSendNotification);
    bufferSizeLabel.setJustificationType(juce::Justification::centredRight);

    // Setup combo boxes
    addAndMakeVisible(deviceTypeCombo);
    deviceTypeCombo.onChange = [this]() { deviceTypeChanged(); };

    addAndMakeVisible(deviceCombo);
    deviceCombo.onChange = [this]() { deviceChanged(); };

    addAndMakeVisible(sampleRateCombo);
    sampleRateCombo.onChange = [this]() { sampleRateChanged(); };

    addAndMakeVisible(bufferSizeCombo);
    bufferSizeCombo.onChange = [this]() { bufferSizeChanged(); };

    addAndMakeVisible(midiInputLabel);
    midiInputLabel.setText(LOC("audioPatch.deviceSettings.labels.midiInput"), juce::dontSendNotification);
    midiInputLabel.setJustificationType(juce::Justification::centredRight);

    addAndMakeVisible(midiInputCombo);
    midiInputCombo.setTooltip(LOC("audioPatch.deviceSettings.midiTooltip"));
    midiInputCombo.onChange = [this]() { midiInputChanged(); };

    // We own the MIDI port (not AudioDeviceManager), so this panel needs its own
    // device-list notification. JUCE delivers it on the message thread. The
    // trigger's own notice covers what the list cannot show: a listed port
    // that refused to open, or came back.
    midiListConnection = juce::MidiDeviceListConnection::make([this]() { updateMidiInputs(); });
    if (midiTrigger != nullptr)
        midiTrigger->addListener(this);

    // Setup buttons with localized text
    addAndMakeVisible(controlPanelButton);
    controlPanelButton.setButtonText(LOC("audioPatch.deviceSettings.buttons.controlPanel"));
    controlPanelButton.onClick = [this]()
    {
        if (auto* device = deviceManager.getCurrentAudioDevice())
        {
            device->showControlPanel();
        }
    };

    addAndMakeVisible(resetDeviceButton);
    resetDeviceButton.setButtonText(LOC("audioPatch.deviceSettings.buttons.resetDevice"));
    resetDeviceButton.onClick = [this]()
    {
        // Save the current setup before closing (closeAudioDevice clears the names)
        auto savedSetup = deviceManager.getAudioDeviceSetup();

        // Close the device first to release any stuck ASIO connections
        deviceManager.closeAudioDevice();

        // Small delay to allow the driver to fully release
        juce::Thread::sleep(100);

        // Try to reopen with the saved configuration
        if (savedSetup.outputDeviceName.isNotEmpty() || savedSetup.inputDeviceName.isNotEmpty())
        {
            auto error = spatcore::io::DeviceHost::changeFormat(deviceManager, savedSetup);
            if (error.isNotEmpty())
            {
                DBG("Reset audio device failed: " + error);
                // Device couldn't be restarted - user will need to select manually
            }
        }
    };

    // Listen for device manager changes
    deviceManager.addChangeListener(this);

    // Initialize all controls
    updateAllControls();

    // Signal flow diagram
    signalFlowDrawable = HelpCardSVG::parseSignalFlow(HelpCardSVG::get_signalFlowSVG());

    ColorScheme::Manager::getInstance().addListener(this);
}

DeviceSettingsPanel::~DeviceSettingsPanel()
{
    if (midiTrigger != nullptr)
        midiTrigger->removeListener(this);
    ColorScheme::Manager::getInstance().removeListener(this);
    deviceManager.removeChangeListener(this);
}

void DeviceSettingsPanel::colorSchemeChanged()
{
    // Re-parse SVGs with new theme colors
    signalFlowDrawable = HelpCardSVG::parseSignalFlow(HelpCardSVG::get_signalFlowSVG());
    mapPinDrawable = HelpCardSVG::parseMapPin();
    repaint();
}

void DeviceSettingsPanel::resized()
{
    auto bounds = getLocalBounds().reduced(20);

    const int labelWidth = 150;
    const int comboWidth = 400;  // Limit combo box width
    const int rowHeight = 30;
    const int spacing = 10;

    // Device type row
    auto row = bounds.removeFromTop(rowHeight);
    deviceTypeLabel.setBounds(row.removeFromLeft(labelWidth));
    row.removeFromLeft(spacing);
    deviceTypeCombo.setBounds(row.removeFromLeft(comboWidth));

    bounds.removeFromTop(spacing);

    // Device row
    row = bounds.removeFromTop(rowHeight);
    deviceLabel.setBounds(row.removeFromLeft(labelWidth));
    row.removeFromLeft(spacing);
    deviceCombo.setBounds(row.removeFromLeft(comboWidth));

    bounds.removeFromTop(spacing);

    // Sample rate row
    row = bounds.removeFromTop(rowHeight);
    sampleRateLabel.setBounds(row.removeFromLeft(labelWidth));
    row.removeFromLeft(spacing);
    sampleRateCombo.setBounds(row.removeFromLeft(comboWidth));

    bounds.removeFromTop(spacing);

    // Buffer size row
    row = bounds.removeFromTop(rowHeight);
    bufferSizeLabel.setBounds(row.removeFromLeft(labelWidth));
    row.removeFromLeft(spacing);
    bufferSizeCombo.setBounds(row.removeFromLeft(comboWidth));

    bounds.removeFromTop(spacing);

    // MIDI input row (source for snapshot note recall)
    row = bounds.removeFromTop(rowHeight);
    midiInputLabel.setBounds(row.removeFromLeft(labelWidth));
    row.removeFromLeft(spacing);
    midiInputCombo.setBounds(row.removeFromLeft(comboWidth));

    bounds.removeFromTop(spacing * 2);

    // Buttons row
    row = bounds.removeFromTop(rowHeight);
    row.removeFromLeft(labelWidth + spacing);  // Align with combos
    controlPanelButton.setBounds(row.removeFromLeft(120));
    row.removeFromLeft(spacing);
    resetDeviceButton.setBounds(row.removeFromLeft(120));

    // Signal flow diagram — right side of panel
    int diagramLeft = labelWidth + spacing + comboWidth + 40;
    signalFlowArea = getLocalBounds().withLeft(diagramLeft).reduced(10);
}

void DeviceSettingsPanel::paint(juce::Graphics& g)
{
    g.fillAll(ColorScheme::get().background);

    // Signal flow diagram
    if (signalFlowDrawable && !signalFlowArea.isEmpty())
    {
        signalFlowDrawable->drawWithin(g, signalFlowArea.toFloat(),
                                        juce::RectanglePlacement::centred, 1.0f);

        // "You are here" map pin on the WFS processor box
        float svgW = 613.0f, svgH = 928.0f;
        float areaW = (float)signalFlowArea.getWidth();
        float areaH = (float)signalFlowArea.getHeight();
        float scale = juce::jmin(areaW / svgW, areaH / svgH);
        float renderedW = svgW * scale, renderedH = svgH * scale;
        float offsetX = (float)signalFlowArea.getX() + (areaW - renderedW) / 2.0f;
        float offsetY = (float)signalFlowArea.getY() + (areaH - renderedH) / 2.0f;

        // Pin position: top-right of WFS processor box, tip on the box
        float pinX = offsetX + 500.0f * scale;
        float pinY = offsetY + 570.0f * scale;
        float pinSize = 72.0f * scale;  // pin icon size — big for fun

        if (!mapPinDrawable)
            mapPinDrawable = HelpCardSVG::parseMapPin();
        if (mapPinDrawable)
            mapPinDrawable->drawWithin(g,
                juce::Rectangle<float>(pinX - pinSize * 0.5f, pinY - pinSize, pinSize, pinSize),
                juce::RectanglePlacement::centred, 1.0f);
    }
}

void DeviceSettingsPanel::setEnabled(bool shouldBeEnabled)
{
    deviceTypeCombo.setEnabled(shouldBeEnabled);
    deviceCombo.setEnabled(shouldBeEnabled);
    sampleRateCombo.setEnabled(shouldBeEnabled);
    bufferSizeCombo.setEnabled(shouldBeEnabled);
    controlPanelButton.setEnabled(shouldBeEnabled);
    resetDeviceButton.setEnabled(shouldBeEnabled);

    // midiInputCombo is deliberately NOT gated: choosing a control surface
    // reopens no audio device and cannot damage a rig, so it is not part of the
    // stopped-only interlock. (Moot today since the window is hidden while
    // processing runs, but the intent should be explicit if that ever changes.)
    //
    // NOTE: this method HIDES the non-virtual Component::setEnabled, so a call
    // through a Component* will not reach it.
}

void DeviceSettingsPanel::changeListenerCallback(juce::ChangeBroadcaster* source)
{
    if (source == &deviceManager)
    {
        updateAllControls();
    }
}

void DeviceSettingsPanel::updateDeviceTypes()
{
    if (isUpdating)
        return;

    isUpdating = true;

    deviceTypeCombo.clear(juce::dontSendNotification);

    const auto& types = deviceManager.getAvailableDeviceTypes();
    juce::String currentType = deviceManager.getCurrentAudioDeviceType();

    int selectedId = 0;
    int id = 1;

    for (auto* type : types)
    {
        deviceTypeCombo.addItem(type->getTypeName(), id);
        if (type->getTypeName() == currentType)
            selectedId = id;
        ++id;
    }

    if (selectedId > 0)
        deviceTypeCombo.setSelectedId(selectedId, juce::dontSendNotification);

    isUpdating = false;
}

void DeviceSettingsPanel::updateDevices()
{
    if (isUpdating)
        return;

    isUpdating = true;

    deviceCombo.clear(juce::dontSendNotification);

    auto* currentType = deviceManager.getCurrentDeviceTypeObject();
    if (currentType == nullptr)
    {
        isUpdating = false;
        return;
    }

    auto deviceNames = currentType->getDeviceNames();
    juce::String currentDevice = deviceManager.getCurrentAudioDevice()
                                    ? deviceManager.getCurrentAudioDevice()->getName()
                                    : "";

    int selectedId = 0;
    int id = 1;

    for (const auto& name : deviceNames)
    {
        deviceCombo.addItem(name, id);
        if (name == currentDevice)
            selectedId = id;
        ++id;
    }

    if (selectedId > 0)
        deviceCombo.setSelectedId(selectedId, juce::dontSendNotification);

    isUpdating = false;
}

void DeviceSettingsPanel::updateSampleRates()
{
    if (isUpdating)
        return;

    isUpdating = true;

    sampleRateCombo.clear(juce::dontSendNotification);

    auto* device = deviceManager.getCurrentAudioDevice();
    if (device == nullptr)
    {
        isUpdating = false;
        return;
    }

    auto rates = device->getAvailableSampleRates();
    double currentRate = device->getCurrentSampleRate();

    int selectedId = 0;
    int id = 1;

    for (double rate : rates)
    {
        sampleRateCombo.addItem(juce::String(static_cast<int>(rate)) + " Hz", id);
        if (std::abs(rate - currentRate) < 1.0)
            selectedId = id;
        ++id;
    }

    if (selectedId > 0)
        sampleRateCombo.setSelectedId(selectedId, juce::dontSendNotification);

    isUpdating = false;
}

void DeviceSettingsPanel::updateBufferSizes()
{
    if (isUpdating)
        return;

    isUpdating = true;

    bufferSizeCombo.clear(juce::dontSendNotification);

    auto* device = deviceManager.getCurrentAudioDevice();
    if (device == nullptr)
    {
        isUpdating = false;
        return;
    }

    auto sizes = device->getAvailableBufferSizes();
    int currentSize = device->getCurrentBufferSizeSamples();
    double sampleRate = device->getCurrentSampleRate();

    int selectedId = 0;
    int id = 1;

    for (int size : sizes)
    {
        double latencyMs = (sampleRate > 0) ? (size * 1000.0 / sampleRate) : 0.0;
        juce::String label = juce::String(size) + " samples (" +
                            juce::String(latencyMs, 1) + " ms)";
        bufferSizeCombo.addItem(label, id);
        if (size == currentSize)
            selectedId = id;
        ++id;
    }

    if (selectedId > 0)
        bufferSizeCombo.setSelectedId(selectedId, juce::dontSendNotification);

    isUpdating = false;
}

void DeviceSettingsPanel::updateMidiInputs()
{
    if (isUpdating || midiTrigger == nullptr)
        return;

    isUpdating = true;

    midiInputCombo.clear(juce::dontSendNotification);
    midiDeviceIds.clear();
    midiDeviceNames.clear();

    midiInputCombo.addItem(LOC("audioPatch.deviceSettings.midiOff"), 1);
    midiDeviceIds.add("");
    midiDeviceNames.add("");

    const auto wantedId   = midiTrigger->getSelectedIdentifier();
    const auto wantedName = midiTrigger->getSelectedName();
    const auto openId     = midiTrigger->getOpenIdentifier();
    const auto devices    = MidiSnapshotTrigger::getAvailableDevices();

    // Which listed port is the selection: the one actually open, else the
    // saved identifier, else the first with the saved name -- the order the
    // trigger itself uses, so two controllers of one name cannot swap here.
    int chosen = -1;
    for (int i = 0; i < devices.size() && wantedId.isNotEmpty(); ++i)
        if (devices[i].identifier == (openId.isNotEmpty() ? openId : wantedId)) { chosen = i; break; }
    for (int i = 0; i < devices.size() && chosen < 0 && wantedId.isNotEmpty(); ++i)
        if (devices[i].name == wantedName) { chosen = i; break; }

    int selectedId = 1;
    int id = 2;
    const bool wantedPresent = chosen >= 0;
    const bool refused = midiTrigger->getPortState() == MidiSnapshotTrigger::PortState::refused;

    for (int i = 0; i < devices.size(); ++i)
    {
        const auto& d = devices[i];

        // A listed port that refused to open (held by another application)
        // must not look armed. Display-only suffix, as for "(not connected)".
        midiInputCombo.addItem(i == chosen && refused
                                   ? d.name + " " + LOC("audioPatch.deviceSettings.midiUnavailable")
                                   : d.name,
                               id);
        midiDeviceIds.add(d.identifier);
        midiDeviceNames.add(d.name);

        if (i == chosen)
            selectedId = id;

        ++id;
    }

    // A remembered device that is not plugged in stays LISTED and SELECTED.
    // Silently showing "Off" would make the operator re-bind a port that is
    // already bound and will come back on its own. The suffix is display-only:
    // midiDeviceNames keeps the clean name, which is what gets persisted.
    if (!wantedPresent && wantedId.isNotEmpty())
    {
        midiInputCombo.addItem(wantedName + " " + LOC("audioPatch.deviceSettings.midiNotConnected"), id);
        midiDeviceIds.add(wantedId);
        midiDeviceNames.add(wantedName);
        selectedId = id;
    }

    midiInputCombo.setSelectedId(selectedId, juce::dontSendNotification);

    isUpdating = false;
}

void DeviceSettingsPanel::midiInputChanged()
{
    if (isUpdating || midiTrigger == nullptr)
        return;

    const int index = midiInputCombo.getSelectedId() - 1;
    if (index < 0 || index >= midiDeviceIds.size())
        return;

    // Persist from the parallel name array, NEVER from getText(): the
    // "(not connected)" entry's text carries a suffix, and storing that would
    // break the name fallback for good.
    // selectDevice() writes to WFS-DIY.settings immediately, so this selection
    // is not subject to saveSettings()'s flush gap.
    midiTrigger->selectDevice(midiDeviceIds[index], midiDeviceNames[index]);
}

void DeviceSettingsPanel::updateAllControls()
{
    updateDeviceTypes();
    updateDevices();
    updateSampleRates();
    updateBufferSizes();
    updateMidiInputs();

    // Show/hide control panel button based on device type (ASIO has control panel)
    bool hasControlPanel = false;
    if (auto* device = deviceManager.getCurrentAudioDevice())
    {
        hasControlPanel = device->hasControlPanel();
    }
    controlPanelButton.setVisible(hasControlPanel);
}

void DeviceSettingsPanel::deviceTypeChanged()
{
    if (isUpdating)
        return;

    int selectedId = deviceTypeCombo.getSelectedId();
    if (selectedId <= 0)
        return;

    const auto& types = deviceManager.getAvailableDeviceTypes();
    int index = selectedId - 1;

    if (index >= 0 && index < static_cast<int>(types.size()))
    {
        if (onDeviceChoice)
            onDeviceChoice();
        deviceManager.setCurrentAudioDeviceType(types[index]->getTypeName(), true);
        // After changing type, enable all channels on the new default device
        enableAllChannels();
    }
}

void DeviceSettingsPanel::deviceChanged()
{
    if (isUpdating)
        return;

    int selectedId = deviceCombo.getSelectedId();
    if (selectedId <= 0)
        return;

    auto* currentType = deviceManager.getCurrentDeviceTypeObject();
    if (currentType == nullptr)
        return;

    auto deviceNames = currentType->getDeviceNames();
    int index = selectedId - 1;

    if (index >= 0 && index < deviceNames.size())
    {
        if (onDeviceChoice)
            onDeviceChoice();

        // Opens the device with every channel enabled, at its own default
        // sample rate and buffer size.
        auto error = deviceHost.setDeviceAllChannels(deviceNames[index]);

        if (error.isNotEmpty())
        {
            WFSLogger::getInstance().logWarning ("Audio device " + deviceNames[index].quoted() + " did not open: " + error);
            MessageBoxes::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon, deviceNames[index], error);
            updateAllControls();
        }
    }
}

void DeviceSettingsPanel::sampleRateChanged()
{
    if (isUpdating)
        return;

    int selectedId = sampleRateCombo.getSelectedId();
    if (selectedId <= 0)
        return;

    auto* device = deviceManager.getCurrentAudioDevice();
    if (device == nullptr)
        return;

    auto rates = device->getAvailableSampleRates();
    int index = selectedId - 1;

    if (index >= 0 && index < static_cast<int>(rates.size()))
    {
        juce::AudioDeviceManager::AudioDeviceSetup setup;
        deviceManager.getAudioDeviceSetup(setup);
        setup.sampleRate = rates[index];

        auto error = spatcore::io::DeviceHost::changeFormat(deviceManager, setup);
        if (!error.isEmpty())
        {
            DBG("Sample rate change error: " + error);
        }
    }
}

void DeviceSettingsPanel::bufferSizeChanged()
{
    if (isUpdating)
        return;

    int selectedId = bufferSizeCombo.getSelectedId();
    if (selectedId <= 0)
        return;

    auto* device = deviceManager.getCurrentAudioDevice();
    if (device == nullptr)
        return;

    auto sizes = device->getAvailableBufferSizes();
    int index = selectedId - 1;

    if (index >= 0 && index < static_cast<int>(sizes.size()))
    {
        juce::AudioDeviceManager::AudioDeviceSetup setup;
        deviceManager.getAudioDeviceSetup(setup);
        setup.bufferSize = sizes[index];

        auto error = spatcore::io::DeviceHost::changeFormat(deviceManager, setup);
        if (!error.isEmpty())
        {
            DBG("Buffer size change error: " + error);
        }
    }
}

void DeviceSettingsPanel::enableAllChannels()
{
    auto error = deviceHost.enableAllChannels();

    if (error.isNotEmpty())
    {
        DBG("Error enabling all channels: " + error);
    }
}

//==============================================================================
// AudioInterfaceContent Implementation
//==============================================================================

AudioInterfaceContent::AudioInterfaceContent(juce::AudioDeviceManager& devManager,
                                             WFSValueTreeState& valueTreeState,
                                             TestSignalGenerator* testSignalGen,
                                             MidiSnapshotTrigger* midiTrigger)
    : deviceManager(devManager),
      parameters(valueTreeState),
      testSignalGenerator(testSignalGen)
{
    // Create device info bar
    deviceInfoBar = std::make_unique<DeviceInfoBar>(deviceManager);
    addAndMakeVisible(deviceInfoBar.get());

    // Create tabbed component
    addAndMakeVisible(tabbedComponent);
    tabbedComponent.setTabBarDepth(35);
    tabbedComponent.setOutline(0);

    // Create custom device settings panel (replaces AudioDeviceSelectorComponent)
    deviceSettingsPanel = std::make_unique<DeviceSettingsPanel>(deviceManager, midiTrigger);

    // Create patch tabs
    inputPatchTab = new InputPatchTab(parameters);
    outputPatchTab = new OutputPatchTab(parameters, testSignalGen);

    // Set accessible names for screen readers (localized)
    deviceSettingsPanel->setName(LOC("audioPatch.tabs.deviceSettings"));
    inputPatchTab->setName(LOC("audioPatch.tabs.inputPatch"));
    outputPatchTab->setName(LOC("audioPatch.tabs.outputPatch"));

    // Add tabs to tabbed component (localized)
    tabbedComponent.addTab(LOC("audioPatch.tabs.deviceSettings"), ColorScheme::get().chromeBackground, deviceSettingsPanel.get(), false);
    tabbedComponent.addTab(LOC("audioPatch.tabs.inputPatch"), ColorScheme::get().chromeBackground, inputPatchTab, true);
    tabbedComponent.addTab(LOC("audioPatch.tabs.outputPatch"), ColorScheme::get().chromeBackground, outputPatchTab, true);

    // Set up tab change callback to give focus to patch matrix and manage test audio
    tabbedComponent.onTabChanged = [this](int tabIndex)
    {
        // Stop test audio when leaving Output Patch tab (but keep settings for quick re-testing)
        if (tabIndex != 2 && outputPatchTab != nullptr)
            outputPatchTab->stopTestAudio();

        // Give focus to patch matrix for arrow key navigation
        if (tabIndex == 1 && inputPatchTab != nullptr)
            inputPatchTab->grabPatchMatrixFocus();
        else if (tabIndex == 2 && outputPatchTab != nullptr)
            outputPatchTab->grabPatchMatrixFocus();

        // Notify external listener (bidirectional StreamDeck+ sync)
        if (externalTabChangedCallback)
            externalTabChangedCallback(tabIndex);
    };
}

AudioInterfaceContent::~AudioInterfaceContent()
{
}

void AudioInterfaceContent::resized()
{
    auto bounds = getLocalBounds();

    // Device info bar at top
    deviceInfoBar->setBounds(bounds.removeFromTop(60));

    // Tabbed component fills remaining space
    tabbedComponent.setBounds(bounds);
}

void AudioInterfaceContent::paint(juce::Graphics& g)
{
    g.fillAll(ColorScheme::get().background);
}

void AudioInterfaceContent::setProcessingStateChanged(bool isProcessing)
{
    if (outputPatchTab != nullptr)
    {
        outputPatchTab->setProcessingStateChanged(isProcessing);
    }

    // Disable device settings panel when processing is active
    if (deviceSettingsPanel != nullptr)
    {
        deviceSettingsPanel->setEnabled(!isProcessing);
    }

    // Also disable test signals when processing starts
    if (isProcessing && testSignalGenerator)
    {
        testSignalGenerator->reset();
    }
}

void AudioInterfaceContent::resetAllModes()
{
    if (inputPatchTab != nullptr)
        inputPatchTab->resetMode();

    if (outputPatchTab != nullptr)
        outputPatchTab->resetMode();
}

//==============================================================================
// AudioInterfaceWindow Implementation
//==============================================================================

AudioInterfaceWindow::AudioInterfaceWindow(juce::AudioDeviceManager& deviceManager,
                                           WFSValueTreeState& valueTreeState,
                                           TestSignalGenerator* testSignalGen,
                                           MidiSnapshotTrigger* midiTrigger)
    : DocumentWindow(LOC("audioPatch.windowTitle"),
                     ColorScheme::get().background,
                     DocumentWindow::allButtons),
      testSignalGenerator(testSignalGen)
{
    setUsingNativeTitleBar(true);
    setResizable(true, true);

    // Create content
    auto* newContent = new AudioInterfaceContent(deviceManager, valueTreeState, testSignalGen, midiTrigger);
    setContentOwned(newContent, false);
    content = newContent;

    // Get display bounds
    auto& displays = juce::Desktop::getInstance().getDisplays();
    const auto* displayPtr = displays.getPrimaryDisplay();
    juce::Rectangle<int> userArea = (displayPtr != nullptr && !displayPtr->userBounds.isEmpty())
        ? displayPtr->userBounds.toNearestInt()
        : displays.getTotalBounds(true);

    // Window sizing: 80% of screen width and height (min 720px height)
    const int windowWidth = static_cast<int>(userArea.getWidth() * 0.8);
    const int windowHeight = juce::jmax(720, static_cast<int>(userArea.getHeight() * 0.8));

    setResizeLimits(600, 720, userArea.getWidth(), userArea.getHeight());

    WindowUtils::centreWithSize (*this, windowWidth, windowHeight);
    ScreenShareRendering::apply(*this);
    setVisible(true);
    WindowUtils::enableDarkTitleBar(this);
    WindowUtils::enableRawMultiTouch(this);
}

void AudioInterfaceWindow::hide()
{
    // Reset all modes to scrolling (safety measure)
    if (content != nullptr)
    {
        content->resetAllModes();
    }

    // Disable test signals when closing
    if (testSignalGenerator)
    {
        testSignalGenerator->reset();
    }

    setVisible(false);
}

void AudioInterfaceWindow::closeButtonPressed()
{
    hide();

    if (onWindowClosed)
        onWindowClosed();
}

void AudioInterfaceWindow::setProcessingStateChanged(bool isProcessing)
{
    if (content != nullptr)
    {
        content->setProcessingStateChanged(isProcessing);
    }
}
