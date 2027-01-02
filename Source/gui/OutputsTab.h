#pragma once

#include <JuceHeader.h>
#include "../WfsParameters.h"
#include "StoreGuard.h"
#include "../Parameters/WFSParameterIDs.h"
#include "../Accessibility/TTSManager.h"
#include "ChannelSelector.h"
#include "ColorUtilities.h"
#include "ColorScheme.h"
#include "PressLinks.h"
#include "SliderUIComponents.h"
#include "DialUIComponents.h"
#include "StatusBar.h"
#include "OutputArrayHelperWindow.h"
#include "SystemImportWindow.h"
#include "EQDisplayComponent.h"
#include "ColouredIndexComboBox.h"
#include "../Helpers/CoordinateConverter.h"
#include "../Helpers/ExportFile.h"
#include "../Localization/LocalizationManager.h"
#include "../Helpers/TypedValue.h"
#include "TypedTextField.h"
#include "buttons/LongPressButton.h"
#include "buttons/EQBandToggle.h"
#include "ColumnFocusTraverser.h"
#include "../AppSettings.h"
#include "HelpCard.h"
#include "HelpCardSVG.h"

/**
 * Small colored indicator to show that a parameter is linked across an array.
 * Uses the array color from WfsColorUtilities.
 * - Filled disk for ABSOLUTE mode
 * - Outline circle for RELATIVE mode
 */
class ArrayLinkIndicator : public juce::Component
{
public:
    ArrayLinkIndicator() { setInterceptsMouseClicks(false, false); }

    void setArrayNumber(int arrayNum)
    {
        if (arrayNumber != arrayNum)
        {
            arrayNumber = arrayNum;
            repaint();
        }
    }

    void setFilled(bool shouldBeFilled)
    {
        if (filled != shouldBeFilled)
        {
            filled = shouldBeFilled;
            repaint();
        }
    }

    void setActive(bool shouldBeActive)
    {
        if (active != shouldBeActive)
        {
            active = shouldBeActive;
            repaint();
        }
    }

    bool isActive() const { return active; }

    void paint(juce::Graphics& g) override
    {
        if (!active || arrayNumber < 1)
            return;

        auto colour = WfsColorUtilities::getArrayColor(arrayNumber);
        auto bounds = getLocalBounds().toFloat().reduced(0.5f);
        float size = juce::jmin(bounds.getWidth(), bounds.getHeight());
        auto dotBounds = bounds.withSizeKeepingCentre(size, size);

        if (filled)
        {
            // ABSOLUTE mode: filled disk
            g.setColour(colour);
            g.fillEllipse(dotBounds);
        }
        else
        {
            // RELATIVE mode: outline circle
            g.setColour(colour);
            g.drawEllipse(dotBounds.reduced(0.5f), 1.0f);
        }
    }

private:
    int arrayNumber = 0;
    bool active = false;
    bool filled = true;  // true = ABSOLUTE (disk), false = RELATIVE (circle)
};

/**
 * Outputs Tab Component
 * Configuration for output channels with sub-tabs for different parameter groups.
 *
 * Structure:
 * - Header: Channel selector + Name editor + Array settings (always visible)
 * - Sub-tabs: Output Parameters (two-column layout), Output EQ
 * - Footer: Store/Reload buttons (always visible)
 */
class OutputsTab : public juce::Component,
                   public PressLinks,
                   private juce::TextEditor::Listener,
                   private juce::ChangeListener,
                   private juce::Label::Listener,
                   private juce::ValueTree::Listener,
                   private juce::KeyListener,
                   private ArrayMuteState::Listener,
                   public ColorScheme::Manager::Listener,
                   public HelpCardProvider
{
public:
    OutputsTab(WfsParameters& params)
        : parameters(params),
          outputsTree(params.getOutputTree()),
          configTree(params.getConfigTree()),
          ioTree(params.getConfigTree().getChildWithName(WFSParameterIDs::IO)),
          binauralTree(params.getValueTreeState().getBinauralState())
    {
        // Enable keyboard focus so we can receive focus back after text editing
        setWantsKeyboardFocus(true);
        setFocusContainerType(FocusContainerType::keyboardFocusContainer);

        // Add listener to outputs tree, config tree, IO tree, and binaural tree (for solo state changes)
        outputsTree.addListener(this);
        configTree.addListener(this);
        if (ioTree.isValid())
            ioTree.addListener(this);
        if (binauralTree.isValid())
            binauralTree.addListener(this);
        ColorScheme::Manager::getInstance().addListener(this);

        // Announce Ctrl/Cmd bypassed edits (change limited to this output,
        // array propagation skipped) in the status bar, once per gesture.
        parameters.getArrayEdit().onBypassStarted = [this](int arrayId) {
            showStatusMessage(LocalizationManager::getInstance().get(
                "outputs.messages.arrayEditSingle",
                {{"array", juce::String(arrayId)}}));
        };

        // ==================== HEADER SECTION ====================
        // Channel Selector - the live outputs by number, in the order of the list
        channelSelector.setChannelIds(liveOutputNumbers());
        channelSelector.onChannelChanged = [this](int channel) {
            loadChannelParameters(channel);
            if (onChannelSelected)
                onChannelSelected (channel);
        };
        // Set color provider to match array colors from Map tab
        channelSelector.setChannelColorProvider([this](int channelId) -> juce::Colour {
            // Get the array assignment for this output (0 = Single, 1-10 = Array 1-10)
            int array = static_cast<int>(parameters.getOutputParam(slotOf(channelId), "outputArray"));
            if (array == 0)
                return juce::Colour(0xFF2A2A2A);  // Dark gray for "Single" outputs
            else
                return WfsColorUtilities::getArrayColor(array);
        });
        // Set name provider to show output names on selector tiles
        channelSelector.setChannelNameProvider([this](int channelId) -> juce::String {
            juce::String name = parameters.getOutputParam(slotOf(channelId), "outputName").toString();
            return name.isEmpty() ? juce::String() : name;
        });
        // Set text color provider - white for "Single" outputs, black for array outputs
        channelSelector.setTextColorProvider([this](int channelId) -> juce::Colour {
            int array = static_cast<int>(parameters.getOutputParam(slotOf(channelId), "outputArray"));
            return (array == 0) ? juce::Colours::white : juce::Colours::black;
        });
        addAndMakeVisible(channelSelector);

        // Output Name
        addAndMakeVisible(nameLabel);
        nameLabel.setText(LOC("outputs.labels.name"), juce::dontSendNotification);
        addAndMakeVisible(nameEditor);
        nameEditor.addListener(this);
        nameEditor.addKeyListener(this);

        // Array selector
        addAndMakeVisible(arrayLabel);
        arrayLabel.setText(LOC("outputs.labels.array"), juce::dontSendNotification);
        addAndMakeVisible(arraySelector);
        // Same ten hues the output tiles and the map's speaker membranes use, so the
        // selector says which colour the assignment will paint this output.
        WfsColouredCombo::populate(arraySelector,
                                   LOC("outputs.arrayModes.single"),
                                   LOC("outputs.arrayModes.array"));
        arraySelector.setSelectedId(1, juce::dontSendNotification);
        arraySelector.onChange = [this]() {
            updateArrayParameter();
            // TTS: Announce selection change
            TTSManager::getInstance().announceValueChange("Array", arraySelector.getText());
        };

        // Array mute: silences every output of this output's array. Session state
        // (ArrayMuteState), not a parameter, so the button's toggle is driven from
        // that state rather than toggled by the click; the tablet can flip it too.
        addAndMakeVisible(arrayMuteButton);
        arrayMuteButton.setButtonText(LOC("outputs.buttons.muteArray"));
        arrayMuteButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFFFF5722));  // Mute orange, as the Inputs mute grid
        arrayMuteButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
        arrayMuteButton.onClick = [this]() { toggleArrayMute(); };
        arrayMuteState = &parameters.getValueTreeState().getArrayMutes();
        arrayMuteState->addListener(this);

        // Apply to Array selector
        addAndMakeVisible(applyToArrayLabel);
        applyToArrayLabel.setText(LOC("outputs.labels.applyToArray"), juce::dontSendNotification);
        addAndMakeVisible(applyToArraySelector);
        applyToArraySelector.addItem(LOC("outputs.arrayModes.off"), 1);
        applyToArraySelector.addItem(LOC("outputs.arrayModes.absolute"), 2);
        applyToArraySelector.addItem(LOC("outputs.arrayModes.relative"), 3);
        applyToArraySelector.setSelectedId(2, juce::dontSendNotification);
        applyToArraySelector.onChange = [this]() {
            updateApplyToArrayParameter();
            // TTS: Announce selection change
            TTSManager::getInstance().announceValueChange("Apply to Array", applyToArraySelector.getText());
        };

        // Map visibility toggle button
        addAndMakeVisible(mapVisibilityButton);
        mapVisibilityButton.setButtonText(LOC("outputs.buttons.speakerVisible"));
        mapVisibilityButton.onClick = [this]() { toggleMapVisibility(); };

        // Output on / off for the whole show (lit while it is off)
        addAndMakeVisible(outputOnButton);
        outputOnButton.setButtonText(LOC("outputs.buttons.outputOn"));
        outputOnButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFFB71C1C));
        outputOnButton.setColour(juce::TextButton::textColourOnId, juce::Colours::white);
        outputOnButton.onClick = [this]() {
            const bool nowOn = ! parameters.getValueTreeState().isOutputEnabled(channelSlot());
            saveOutputParam(WFSParameterIDs::outputEnabled, nowOn ? 1 : 0);
            updateOutputOnButtonState();
            TTSManager::getInstance().announceValueChange("Output", outputOnButton.getButtonText());
        };

        // Level Meter button
        addAndMakeVisible(levelMeterButton);
        levelMeterButton.setButtonText(LOC("systemConfig.buttons.levelMeter"));
        levelMeterButton.onClick = [this]() {
            if (onLevelMeterWindowRequested)
                onLevelMeterWindowRequested();
        };

        // Wizard of OutZ button (array position helper)
        addAndMakeVisible(arrayPositionHelperButton);
        arrayPositionHelperButton.setButtonText(LOC("outputs.buttons.wizardOfOutZ"));
        arrayPositionHelperButton.onClick = [this]() { openArrayPositionHelper(); };

        // ==================== SUB-TABS ====================
        addAndMakeVisible(subTabBar);
        subTabBar.addTab(LOC("outputs.tabs.parameters"), juce::Colour(0xFF2A2A2A), -1);
        subTabBar.addTab(LOC("outputs.tabs.eq"), juce::Colour(0xFF2A2A2A), -1);
        subTabBar.setCurrentTabIndex(0);
        subTabBar.addChangeListener(static_cast<juce::ChangeListener*>(this));

        // Speaker systems of other makers (d&b ArrayCalc, Soundvision, Holophonix), at the free end of the sub-tab row
        addAndMakeVisible(systemImportButton);
        systemImportButton.setButtonText(LOC("outputs.buttons.systemImport"));
        systemImportButton.onClick = [this]() { openSystemImport(); };

        // ==================== OUTPUT PROPERTIES SUB-TAB ====================
        setupOutputPropertiesTab();

        // ==================== POSITION SUB-TAB ====================
        setupPositionTab();

        // ==================== EQ SUB-TAB ====================
        setupEqTab();

        // ==================== FOOTER - STORE/RELOAD BUTTONS ====================
        addAndMakeVisible(storeButton);
        storeButton.setButtonText(LOC("outputs.buttons.storeConfig"));
        storeButton.setBaseColour(juce::Colour(0xFF8C3333));  // Reddish
        storeButton.onLongPress = [this]() { storeOutputConfiguration(); };

        addAndMakeVisible(reloadButton);
        reloadButton.setButtonText(LOC("outputs.buttons.reloadConfig"));
        reloadButton.setBaseColour(juce::Colour(0xFF338C33));  // Greenish
        reloadButton.onLongPress = [this]() { reloadOutputConfiguration(); };

        addAndMakeVisible(reloadBackupButton);
        reloadBackupButton.setButtonText(LOC("outputs.buttons.reloadBackup"));
        reloadBackupButton.setBaseColour(juce::Colour(0xFF266626));  // Darker green
        reloadBackupButton.onLongPress = [this]() { reloadOutputConfigBackup(); };

        addAndMakeVisible(importButton);
        importButton.setButtonText(LOC("outputs.buttons.import"));
        importButton.setBaseColour(juce::Colour(0xFF338C33));  // Greenish
        importButton.onLongPress = [this]() { importOutputConfiguration(); };

        addAndMakeVisible(exportButton);
        exportButton.setButtonText(LOC("outputs.buttons.export"));
        exportButton.setBaseColour(juce::Colour(0xFF8C3333));  // Reddish
        exportButton.onLongPress = [this]() { exportOutputConfiguration(); };

        // Output help card (WFS Array Design)
        addAndMakeVisible(outputHelpButton);
        addChildComponent(outputHelpCard);
        outputHelpCard.setContent(LOC("help.outputs.title"), LOC("help.outputs.body"));
        outputHelpButton.setCard(&outputHelpCard);

        // Parallax help card
        addAndMakeVisible(parallaxHelpButton);
        addChildComponent(parallaxHelpCard);
        buildParallaxHelpContent();
        parallaxHelpButton.setCard(&parallaxHelpCard);

        // Advanced Parameters help card
        addAndMakeVisible(advancedHelpButton);
        addChildComponent(advancedHelpCard);
        advancedHelpCard.setContent(LOC("help.outputAdvanced.title"), LOC("help.outputAdvanced.body"));
        advancedHelpButton.setCard(&advancedHelpCard);

        // System Tuning help card
        addAndMakeVisible(tuningHelpButton);
        addChildComponent(tuningHelpCard);
        buildTuningHelpContent();
        tuningHelpCard.setScrollBarVisible(false);
        tuningHelpButton.setCard(&tuningHelpCard);

        // Load initial channel parameters
        loadChannelParameters(1);
    }

    ~OutputsTab() override
    {
        parameters.getArrayEdit().onBypassStarted = nullptr;
        // Weak, in case the mute state goes before this tab.
        if (auto* mutes = arrayMuteState.get())
            mutes->removeListener(this);
        ColorScheme::Manager::getInstance().removeListener(this);
        outputsTree.removeListener(this);
        configTree.removeListener(this);
        if (ioTree.isValid())
            ioTree.removeListener(this);
        if (binauralTree.isValid())
            binauralTree.removeListener(this);
    }

    /** ColorScheme::Manager::Listener callback - refresh colors when theme changes */
    void colorSchemeChanged() override
    {
        // Update TextEditor colors - JUCE TextEditors cache colors internally
        const auto& colors = ColorScheme::get();
        auto updateTextEditor = [&colors](juce::TextEditor& editor) {
            editor.setColour(juce::TextEditor::textColourId, colors.textPrimary);
            editor.setColour(juce::TextEditor::backgroundColourId, colors.surfaceCard);
            editor.setColour(juce::TextEditor::outlineColourId, colors.buttonBorder);
            editor.applyFontToAllText(editor.getFont(), true);
        };

        updateTextEditor(nameEditor);
        updateTextEditor(posXEditor);
        updateTextEditor(posYEditor);
        updateTextEditor(posZEditor);
        updateTextEditor(hParallaxEditor);
        updateTextEditor(vParallaxEditor);

        repaint();
    }

    /** Get the currently selected channel (1-based) */
    int getCurrentChannel() const { return currentChannel; }
    int getCurrentSubTab() const { return subTabBar.getCurrentTabIndex(); }
    juce::TextEditor& getHParallaxEditorForTest() { return hParallaxEditor; }

    // Typed-field self-test (re-audit F8): keys and focus cannot be injected
    // from a test shell, so it types and closes fields through these.
    void typeIntoForTest (juce::TextEditor& editor, const juce::String& text)
    {
        editor.setText ({}, false);
        editor.insertTextAtCaret (text);   // applies the input filter, as typing does
        typedEdits.markEditedForTest (editor);
    }
    void closeFieldForTest (juce::TextEditor& editor)  { textEditorFocusLost (editor); }
    void escapeFieldForTest (juce::TextEditor& editor) { textEditorEscapeKeyPressed (editor); }

    /** Select a specific output, by number. Triggers UI update.
     *  Uses programmatic selection to prevent keyboard Enter from triggering overlay.
     */
    void selectChannel(int channel)
    {
        channelSelector.setSelectedChannelProgrammatically(channel);
    }

    /** Get the total number of output channels */
    int getNumChannels() const { return parameters.getNumOutputChannels(); }

    /** Refresh UI from ValueTree - call after config reload */
    void refreshFromValueTree()
    {
        // Re-acquire ioTree reference in case config was replaced (e.g., copyPropertiesAndChildrenFrom)
        auto newIOTree = parameters.getConfigTree().getChildWithName(WFSParameterIDs::IO);
        if (newIOTree != ioTree)
        {
            if (ioTree.isValid())
                ioTree.removeListener(this);
            ioTree = newIOTree;
            if (ioTree.isValid())
                ioTree.addListener(this);
        }

        // Update channel selector list; it moves off an output that is gone
        channelSelector.setChannelIds(liveOutputNumbers());
        currentChannel = channelSelector.getSelectedChannel();

        loadChannelParameters(currentChannel);

        // It stays open while the outputs are rearranged
        if (arrayHelperWindow != nullptr)
            arrayHelperWindow->refreshOutputChannels();
        if (systemImportWindow != nullptr)
            systemImportWindow->refreshOutputs();
    }

    /** Callback when more outputs are needed for an imported speaker system:
        makes the show have so many, engine and tabs included */
    std::function<void(int total)> onOutputsNeeded;

    /** Callback when output config is reloaded - for triggering DSP recalculation */
    std::function<void()> onConfigReloaded;

    /** Callback when Level Meter window is requested */
    std::function<void()> onLevelMeterWindowRequested;

    /** Callback when the array position helper (Wizard of OutZ) is opened */
    std::function<void()> onArrayHelperOpened;

    /** Callback when output channel selection changes (the output's number). */
    std::function<void(int)> onChannelSelected;

    /** Callback when the subtab changes (0=Parameters, 1=EQ). */
    std::function<void(int)> onSubTabChanged;

    /** Programmatically switch the active subtab (for Stream Deck navigation). */
    void setSubTabIndex (int index) { subTabBar.setCurrentTabIndex (index); }

    /** For the press layer: a band moved on the EQ graph shows in that band's
        frequency slider and gain dial, or in its Q dial (PressLinks). */
    void addControlsChangedBy (juce::Component& pressed, int fingers, std::vector<juce::Component*>& controls) override
    {
        if (eqDisplay == nullptr || &pressed != eqDisplay.get())
            return;

        const int band = eqDisplay->getSelectedBand();

        if (band >= 0 && band < numEqBands)
            addEqBandControls (fingers, &eqBandFreqSlider[band], &eqBandGainDial[band], &eqBandQDial[band], controls);
    }

    EQDisplayComponent* getEqDisplayForTest()                     { return eqDisplay.get(); }
    juce::Component& getEqBandControlForTest (int band, int which)
    {
        return which == 0 ? static_cast<juce::Component&> (eqBandFreqSlider[band])
                          : (which == 1 ? static_cast<juce::Component&> (eqBandGainDial[band]) : eqBandQDial[band]);
    }

    /** Programmatically select a band on the EQ display (for Stream Deck sync). */
    void selectEqBand (int bandIndex)
    {
        if (eqDisplay)
            eqDisplay->setSelectedBand (bandIndex);
    }

    /** Cycle to next/previous channel. delta=1 for next, delta=-1 for previous. Wraps around. */
    void cycleChannel(int delta)
    {
        if (delta != 0)
            selectChannel(channelSelector.adjacentChannel(delta));
    }

    /** Set array assignment for current output. 0=Single, 1-10=Array 1-10. */
    void setArray(int array)
    {
        array = juce::jlimit(0, 10, array);
        arraySelector.setSelectedId(array + 1, juce::sendNotification);
        if (statusBar != nullptr)
        {
            if (array == 0)
                statusBar->showTemporaryMessage(LOC("outputs.messages.setToSingle").replace("{num}", juce::String(currentChannel)), 2000);
            else
                statusBar->showTemporaryMessage(LOC("outputs.messages.assignedToArray").replace("{num}", juce::String(currentChannel)).replace("{array}", juce::String(array)), 2000);
        }
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(ColorScheme::get().background);

        // Header background
        g.setColour(ColorScheme::get().chromeSurface);
        g.fillRect(0, 0, getWidth(), headerHeight);

        // Footer background
        g.setColour(ColorScheme::get().chromeSurface);
        g.fillRect(0, getHeight() - footerHeight, getWidth(), footerHeight);

        // Section dividers
        g.setColour(ColorScheme::get().chromeDivider);
        g.drawLine(0.0f, (float)headerHeight, (float)getWidth(), (float)headerHeight, 1.0f);
        g.drawLine(0.0f, (float)(getHeight() - footerHeight), (float)getWidth(), (float)(getHeight() - footerHeight), 1.0f);

        // Vertical column divider
        if (columnDividerX > 0)
        {
            float topY = static_cast<float>(subTabContentArea.getY());
            float botY = static_cast<float>(subTabContentArea.getBottom());
            g.drawVerticalLine(columnDividerX, topY, botY);
        }
    }

    void resized() override
    {
        layoutScale = static_cast<float>(getHeight()) / 932.0f;
        headerHeight = scaled(60);
        footerHeight = scaled(30) + 2 * scaled(10);
        auto bounds = getLocalBounds();
        const int padding = scaled(10);
        const int rowHeight = scaled(30);
        const int spacing = scaled(5);

        // ==================== HEADER ====================
        auto headerArea = bounds.removeFromTop(headerHeight).reduced(padding, padding);

        // First row: Channel selector and Name
        auto row1 = headerArea.removeFromTop(rowHeight);
        channelSelector.setBounds(row1.removeFromLeft(scaled(150)));
        row1.removeFromLeft(spacing * 2);
        nameLabel.setBounds(row1.removeFromLeft(scaled(50)));
        nameEditor.setBounds(row1.removeFromLeft(scaled(200)));
        row1.removeFromLeft(spacing * 4);

        // Array and Apply to Array in same row
        arrayLabel.setBounds(row1.removeFromLeft(scaled(50)));
        arraySelector.setBounds(row1.removeFromLeft(scaled(100)));
        row1.removeFromLeft(spacing);
        arrayMuteButton.setBounds(row1.removeFromLeft(scaled(110)));
        row1.removeFromLeft(spacing * 2);
        applyToArrayLabel.setBounds(row1.removeFromLeft(scaled(100)));
        applyToArraySelector.setBounds(row1.removeFromLeft(scaled(100)));
        row1.removeFromLeft(spacing * 2);
        mapVisibilityButton.setBounds(row1.removeFromLeft(scaled(180)));
        row1.removeFromLeft(spacing * 2);
        outputOnButton.setBounds(row1.removeFromLeft(scaled(150)));   // "Sortie désactivée"

        // Right-aligned buttons (from right to left)
        arrayPositionHelperButton.setBounds(row1.removeFromRight(scaled(130)));
        row1.removeFromRight(spacing);
        levelMeterButton.setBounds(row1.removeFromRight(scaled(100)));

        // ==================== FOOTER ====================
        auto footerArea = bounds.removeFromBottom(footerHeight).reduced(padding, padding);
        const int buttonWidth = (footerArea.getWidth() - spacing * 4) / 5;

        storeButton.setBounds(footerArea.removeFromLeft(buttonWidth));
        footerArea.removeFromLeft(spacing);
        reloadButton.setBounds(footerArea.removeFromLeft(buttonWidth));
        footerArea.removeFromLeft(spacing);
        reloadBackupButton.setBounds(footerArea.removeFromLeft(buttonWidth));
        footerArea.removeFromLeft(spacing);
        importButton.setBounds(footerArea.removeFromLeft(buttonWidth));
        footerArea.removeFromLeft(spacing);
        exportButton.setBounds(footerArea.removeFromLeft(buttonWidth));

        // ==================== SUB-TABS AREA ====================
        auto tabBarArea = bounds.removeFromTop(scaled(32));  // No left padding for tab bar
        subTabBar.setBounds(tabBarArea);
        systemImportButton.setBounds(tabBarArea.withTrimmedRight(padding).removeFromRight(scaled(170)).reduced(0, scaled(2)));

        // Content area for sub-tabs (with padding)
        auto contentArea = bounds.reduced(padding, 0);
        subTabContentArea = contentArea.reduced(0, padding);

        // Layout sub-tab content based on current tab
        layoutCurrentSubTab();
        WfsLookAndFeel::scaleTextEditorFonts(*this, layoutScale);
    }

    void setStatusBar(StatusBar* bar)
    {
        statusBar = bar;
        setupHelpText();
        setupOscMethods();
        setupMouseListeners();
    }

    juce::Rectangle<int> getArrayHelperButtonBounds() const
    {
        return arrayPositionHelperButton.getBounds();
    }

    /** Open the Wizard of OutZ (output array helper window) — public entry point. */
    void requestOpenArrayHelper()
    {
        openArrayPositionHelper();
    }

    /** Get the array helper window pointer (may be null if not yet opened). */
    OutputArrayHelperWindow* getArrayHelperWindow() { return arrayHelperWindow.get(); }

    //==========================================================================
    // KeyListener — Tab on nameEditor cycles to next/prev channel
    //==========================================================================

    bool keyPressed(const juce::KeyPress& key, juce::Component* originatingComponent) override
    {
        if (originatingComponent == &nameEditor && key.getKeyCode() == juce::KeyPress::tabKey)
        {
            if (channelSelector.getNumChannels() <= 1) return true;

            textEditorFocusLost(nameEditor);  // Save current name before switching

            // In the order of the list, whose numbers may have gaps
            const int next = channelSelector.adjacentChannel(key.getModifiers().isShiftDown() ? -1 : 1);
            channelSelector.setSelectedChannelProgrammatically(next);
            nameEditor.grabKeyboardFocus();
            nameEditor.selectAll();
            return true;
        }
        return false;
    }

    //==========================================================================
    // Custom keyboard focus traversal — column circuits
    //==========================================================================

    std::unique_ptr<juce::ComponentTraverser> createKeyboardFocusTraverser() override
    {
        return std::make_unique<ColumnCircuitTraverser>(outputParamCircuits);
    }

    std::vector<HelpCardButton*> getVisibleHelpButtons() override
    {
        if (subTabBar.getCurrentTabIndex() == 0)
            return { &outputHelpButton, &advancedHelpButton, &parallaxHelpButton, &tuningHelpButton };
        return {};
    }

private:
    // ==================== CHANGE LISTENER ====================

    void changeListenerCallback(juce::ChangeBroadcaster*) override
    {
        layoutCurrentSubTab();
        repaint();

        if (onSubTabChanged)
            onSubTabChanged (subTabBar.getCurrentTabIndex());

        // TTS: Announce subtab change for accessibility
        int tabIndex = subTabBar.getCurrentTabIndex();
        if (tabIndex >= 0 && tabIndex < subTabBar.getNumTabs())
        {
            juce::String tabName = subTabBar.getTabButton(tabIndex)->getButtonText();
            TTSManager::getInstance().announceImmediate(tabName + " tab",
                juce::AccessibilityHandler::AnnouncementPriority::medium);
        }
    }

    // ==================== SETUP METHODS ====================

    void setupOutputPropertiesTab()
    {
        // Attenuation slider (-92 to 0 dB)
        addAndMakeVisible(attenuationLabel);
        attenuationLabel.setText(LOC("outputs.labels.attenuation"), juce::dontSendNotification);

        attenuationSlider.setTrackColours(juce::Colour(0xFF2D2D2D), juce::Colour(0xFF4A90D9));
        attenuationSlider.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output Attenuation");
        };
        attenuationSlider.onValueChanged = [this](float v) {
            // Convert 0-1 to -92 to 0 dB with logarithmic scaling
            float dB = 20.0f * std::log10(std::pow(10.0f, -92.0f / 20.0f) +
                       ((1.0f - std::pow(10.0f, -92.0f / 20.0f)) * v * v));
            attenuationValueLabel.setText(juce::String(dB, 1) + " dB", juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputAttenuation, dB);  // Save real dB value
        };
        addAndMakeVisible(attenuationSlider);

        addAndMakeVisible(attenuationValueLabel);
        attenuationValueLabel.setText("0.0 dB", juce::dontSendNotification);
        setupEditableValueLabel(attenuationValueLabel);

        // Delay/Latency slider (-100 to 100 ms)
        addAndMakeVisible(delayLatencyLabel);
        delayLatencyLabel.setText(LOC("outputs.labels.delayLatency"), juce::dontSendNotification);

        delayLatencySlider.setTrackColours(juce::Colour(0xFF1E1E1E), juce::Colour(0xFFD4A017));
        delayLatencySlider.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output Delay/Latency");
        };
        delayLatencySlider.onValueChanged = [this](float v) {
            // Slider range is -1 to 1, map to -100ms to 100ms
            float ms = v * 100.0f;
            juce::String label = (ms < 0) ? LOC("outputs.labels.latency") : LOC("outputs.labels.delay");
            delayLatencyValueLabel.setText(label + " " + juce::String(std::abs(ms), 1) + " " + LOC("outputs.units.ms"), juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputDelayLatency, ms);  // Save real ms value
        };
        addAndMakeVisible(delayLatencySlider);

        addAndMakeVisible(delayLatencyValueLabel);
        delayLatencyValueLabel.setText(LOC("outputs.labels.delay") + " 0.0 " + LOC("outputs.units.ms"), juce::dontSendNotification);
        setupEditableValueLabel(delayLatencyValueLabel);

        // Min Latency Enable button
        addAndMakeVisible(minLatencyEnableButton);
        minLatencyEnableButton.setButtonText(LOC("outputs.toggles.minLatencyOn"));
        minLatencyEnableButton.setClickingTogglesState(true);
        minLatencyEnableButton.setToggleState(true, juce::dontSendNotification);
        minLatencyEnableButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFFD4A017));  // Yellow (time)
        minLatencyEnableButton.setColour(juce::TextButton::textColourOnId, juce::Colours::black);  // Black text reads clearly on the yellow active background
        minLatencyEnableButton.onClick = [this]() {
            bool enabled = minLatencyEnableButton.getToggleState();
            minLatencyEnableButton.setButtonText(enabled ? LOC("outputs.toggles.minLatencyOn") : LOC("outputs.toggles.minLatencyOff"));
            saveOutputParam(WFSParameterIDs::outputMiniLatencyEnable, enabled ? 1 : 0);
        };

        // Live Source Enable button
        addAndMakeVisible(liveSourceEnableButton);
        liveSourceEnableButton.setButtonText(LOC("outputs.toggles.liveSourceOn"));
        liveSourceEnableButton.setClickingTogglesState(true);
        liveSourceEnableButton.setToggleState(true, juce::dontSendNotification);
        liveSourceEnableButton.setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFF4A90D9));  // Blue (level)
        liveSourceEnableButton.onClick = [this]() {
            bool enabled = liveSourceEnableButton.getToggleState();
            liveSourceEnableButton.setButtonText(enabled ? LOC("outputs.toggles.liveSourceOn") : LOC("outputs.toggles.liveSourceOff"));
            saveOutputParam(WFSParameterIDs::outputLSattenEnable, enabled ? 1 : 0);
        };

        // Floor Reflections Enable button
        addAndMakeVisible(floorReflectionsEnableButton);
        floorReflectionsEnableButton.setButtonText(LOC("outputs.toggles.floorReflectionsOn"));
        floorReflectionsEnableButton.setClickingTogglesState(true);
        floorReflectionsEnableButton.setToggleState(true, juce::dontSendNotification);
        floorReflectionsEnableButton.onClick = [this]() {
            bool enabled = floorReflectionsEnableButton.getToggleState();
            floorReflectionsEnableButton.setButtonText(enabled ? LOC("outputs.toggles.floorReflectionsOn") : LOC("outputs.toggles.floorReflectionsOff"));
            // Array propagation is now handled automatically by setOutputParam
            saveOutputParam(WFSParameterIDs::outputFRenable, enabled ? 1 : 0);
        };

        // Distance Attenuation % slider (0-200%, default 100% in center)
        addAndMakeVisible(distanceAttenLabel);
        distanceAttenLabel.setText(LOC("outputs.labels.distanceAtten"), juce::dontSendNotification);

        distanceAttenSlider.setTrackColours(juce::Colour(0xFF2D2D2D), juce::Colour(0xFF4A90D9));
        // Bidirectional slider: center (0) = 100%, no need to set initial value
        distanceAttenSlider.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output Distance Attenuation");
        };
        distanceAttenSlider.onValueChanged = [this](float v) {
            // Slider range is -1 to 1, map to 0% to 200% (center = 100%)
            int percent = juce::roundToInt((v + 1.0f) * 100.0f);
            distanceAttenValueLabel.setText(juce::String(percent) + " %", juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputDistanceAttenPercent, percent);
        };
        addAndMakeVisible(distanceAttenSlider);

        addAndMakeVisible(distanceAttenValueLabel);
        distanceAttenValueLabel.setText("100 %", juce::dontSendNotification);
        setupEditableValueLabel(distanceAttenValueLabel);

        // Horizontal Parallax
        addAndMakeVisible(hParallaxLabel);
        hParallaxLabel.setText(LOC("outputs.labels.hParallax"), juce::dontSendNotification);
        addAndMakeVisible(hParallaxEditor);
        hParallaxEditor.setText("0.00", juce::dontSendNotification);
        setupNumericEditor(hParallaxEditor, false, true);
        addAndMakeVisible(hParallaxUnitLabel);
        hParallaxUnitLabel.setText(LOC("outputs.units.meters"), juce::dontSendNotification);

        // Vertical Parallax
        addAndMakeVisible(vParallaxLabel);
        vParallaxLabel.setText(LOC("outputs.labels.vParallax"), juce::dontSendNotification);
        addAndMakeVisible(vParallaxEditor);
        vParallaxEditor.setText("0.00", juce::dontSendNotification);
        setupNumericEditor(vParallaxEditor, true, true);
        addAndMakeVisible(vParallaxUnitLabel);
        vParallaxUnitLabel.setText(LOC("outputs.units.meters"), juce::dontSendNotification);

        // Initialize array link indicators (all hidden by default)
        addAndMakeVisible(attenuationIndicator);
        addAndMakeVisible(delayLatencyIndicator);
        addAndMakeVisible(minLatencyIndicator);
        addAndMakeVisible(liveSourceIndicator);
        addAndMakeVisible(floorReflectionsIndicator);
        addAndMakeVisible(distanceAttenIndicator);
        addAndMakeVisible(hParallaxIndicator);
        addAndMakeVisible(vParallaxIndicator);
        addAndMakeVisible(orientationIndicator);
        addAndMakeVisible(angleOnIndicator);
        addAndMakeVisible(angleOffIndicator);
        addAndMakeVisible(pitchIndicator);
        addAndMakeVisible(hfDampingIndicator);
    }

    void setupPositionTab()
    {
        // Coordinate Mode selector
        addAndMakeVisible(coordModeLabel);
        coordModeLabel.setText(LOC("outputs.labels.coordinates"), juce::dontSendNotification);
        addAndMakeVisible(coordModeSelector);
        coordModeSelector.addItem(LOC("outputs.coordModes.xyz"), 1);
        coordModeSelector.addItem(juce::String(juce::CharPointer_UTF8("r \xce\xb8 Z")), 2);    // r θ Z
        coordModeSelector.addItem(juce::String(juce::CharPointer_UTF8("r \xce\xb8 \xcf\x86")), 3);  // r θ φ
        coordModeSelector.setSelectedId(1, juce::dontSendNotification);
        coordModeSelector.onChange = [this]() {
            int mode = coordModeSelector.getSelectedId() - 1;
            saveOutputParam(WFSParameterIDs::outputCoordinateMode, mode);
            updatePositionLabelsAndValues();
            // TTS: Announce selection change
            TTSManager::getInstance().announceValueChange("Coordinate Mode", coordModeSelector.getText());
        };

        // Position X
        addAndMakeVisible(posXLabel);
        posXLabel.setText(LOC("outputs.labels.positionX"), juce::dontSendNotification);
        addAndMakeVisible(posXEditor);
        posXEditor.setText("0.00", juce::dontSendNotification);
        setupNumericEditor(posXEditor, true, true);
        addAndMakeVisible(posXUnitLabel);
        posXUnitLabel.setText(LOC("outputs.units.meters"), juce::dontSendNotification);

        // Position Y
        addAndMakeVisible(posYLabel);
        posYLabel.setText(LOC("outputs.labels.positionY"), juce::dontSendNotification);
        addAndMakeVisible(posYEditor);
        posYEditor.setText("0.00", juce::dontSendNotification);
        setupNumericEditor(posYEditor, true, true);
        addAndMakeVisible(posYUnitLabel);
        posYUnitLabel.setText(LOC("outputs.units.meters"), juce::dontSendNotification);

        // Position Z
        addAndMakeVisible(posZLabel);
        posZLabel.setText(LOC("outputs.labels.positionZ"), juce::dontSendNotification);
        addAndMakeVisible(posZEditor);
        posZEditor.setText("0.00", juce::dontSendNotification);
        setupNumericEditor(posZEditor, true, true);
        addAndMakeVisible(posZUnitLabel);
        posZUnitLabel.setText(LOC("outputs.units.meters"), juce::dontSendNotification);

        // Directional dial (orientation + angle on/off visualization)
        addAndMakeVisible(orientationLabel);
        orientationLabel.setText(LOC("outputs.labels.orientation"), juce::dontSendNotification);

        directionalDial.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output Orientation");
        };
        directionalDial.onOrientationChanged = [this](float angle) {
            orientationValueLabel.setText(juce::String(static_cast<int>(angle)), juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputOrientation, angle);
        };
        directionalDial.onAngleOnChanged = [this](int degrees) {
            int angleOff = directionalDial.getAngleOff();
            // Enforce constraint: angleOn + angleOff <= 180
            if (degrees + angleOff > 180)
            {
                angleOff = 180 - degrees;
                directionalDial.setAngleOff(angleOff);
                angleOffSlider.setValue(angleOff / 179.0f);
                angleOffValueLabel.setText(juce::String(angleOff) + juce::String::fromUTF8("°"), juce::dontSendNotification);
                saveOutputParam(WFSParameterIDs::outputAngleOff, angleOff);
            }
            angleOnSlider.setValue((degrees - 1.0f) / 179.0f);
            angleOnValueLabel.setText(juce::String(degrees) + juce::String::fromUTF8("°"), juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputAngleOn, degrees);
        };
        directionalDial.onAngleOffChanged = [this](int degrees) {
            int angleOn = directionalDial.getAngleOn();
            // Enforce constraint: angleOn + angleOff <= 180
            if (angleOn + degrees > 180)
            {
                angleOn = 180 - degrees;
                directionalDial.setAngleOn(angleOn);
                angleOnSlider.setValue((angleOn - 1.0f) / 179.0f);
                angleOnValueLabel.setText(juce::String(angleOn) + juce::String::fromUTF8("°"), juce::dontSendNotification);
                saveOutputParam(WFSParameterIDs::outputAngleOn, angleOn);
            }
            angleOffSlider.setValue(degrees / 179.0f);
            angleOffValueLabel.setText(juce::String(degrees) + juce::String::fromUTF8("°"), juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputAngleOff, degrees);
        };
        addAndMakeVisible(directionalDial);
        addAndMakeVisible(orientationValueLabel);
        orientationValueLabel.setText("0", juce::dontSendNotification);
        orientationValueLabel.setJustificationType(juce::Justification::right);
        setupEditableValueLabel(orientationValueLabel);
        addAndMakeVisible(orientationUnitLabel);
        orientationUnitLabel.setText(juce::String::fromUTF8("°"), juce::dontSendNotification);
        orientationUnitLabel.setJustificationType(juce::Justification::left);
        orientationUnitLabel.setMinimumHorizontalScale(1.0f);

        // Angle On slider (1-180°)
        addAndMakeVisible(angleOnLabel);
        angleOnLabel.setText(LOC("outputs.labels.angleOn"), juce::dontSendNotification);

        angleOnSlider.setTrackColours(juce::Colour(0xFF1E1E1E), juce::Colour(0xFF4CAF50));  // Green
        angleOnSlider.setValue(0.47f);  // ~86°
        angleOnSlider.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output Angle On");
        };
        angleOnSlider.onValueChanged = [this](float v) {
            int angleOn = juce::roundToInt(v * 179.0f + 1.0f);
            int angleOff = juce::roundToInt(angleOffSlider.getValue() * 179.0f);

            // Enforce constraint: angleOn + angleOff <= 180
            if (angleOn + angleOff > 180)
            {
                angleOff = 180 - angleOn;
                angleOffSlider.setValue(angleOff / 179.0f);
                angleOffValueLabel.setText(juce::String(angleOff) + juce::String::fromUTF8("°"), juce::dontSendNotification);
                saveOutputParam(WFSParameterIDs::outputAngleOff, angleOff);
                directionalDial.setAngleOff(angleOff);
            }

            angleOnValueLabel.setText(juce::String(angleOn) + juce::String::fromUTF8("°"), juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputAngleOn, angleOn);
            directionalDial.setAngleOn(angleOn);
        };
        addAndMakeVisible(angleOnSlider);
        addAndMakeVisible(angleOnValueLabel);
        angleOnValueLabel.setText(juce::String::fromUTF8("86°"), juce::dontSendNotification);
        setupEditableValueLabel(angleOnValueLabel);

        // Angle Off slider (0-179°)
        addAndMakeVisible(angleOffLabel);
        angleOffLabel.setText(LOC("outputs.labels.angleOff"), juce::dontSendNotification);

        angleOffSlider.setTrackColours(juce::Colour(0xFF1E1E1E), juce::Colour(0xFFE53935));  // Red
        angleOffSlider.setValue(0.5f);  // ~90°
        angleOffSlider.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output Angle Off");
        };
        angleOffSlider.onValueChanged = [this](float v) {
            int angleOff = juce::roundToInt(v * 179.0f);
            int angleOn = juce::roundToInt(angleOnSlider.getValue() * 179.0f + 1.0f);

            // Enforce constraint: angleOn + angleOff <= 180
            if (angleOn + angleOff > 180)
            {
                angleOn = 180 - angleOff;
                angleOnSlider.setValue((angleOn - 1.0f) / 179.0f);
                angleOnValueLabel.setText(juce::String(angleOn) + juce::String::fromUTF8("°"), juce::dontSendNotification);
                saveOutputParam(WFSParameterIDs::outputAngleOn, angleOn);
                directionalDial.setAngleOn(angleOn);
            }

            angleOffValueLabel.setText(juce::String(angleOff) + juce::String::fromUTF8("°"), juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputAngleOff, angleOff);
            directionalDial.setAngleOff(angleOff);
        };
        addAndMakeVisible(angleOffSlider);
        addAndMakeVisible(angleOffValueLabel);
        angleOffValueLabel.setText(juce::String::fromUTF8("90°"), juce::dontSendNotification);
        setupEditableValueLabel(angleOffValueLabel);

        // Pitch slider (-90 to 90°)
        addAndMakeVisible(pitchLabel);
        pitchLabel.setText(LOC("outputs.labels.pitch"), juce::dontSendNotification);

        pitchSlider.setTrackColours(juce::Colour(0xFF1E1E1E), juce::Colour(0xFF26A69A));
        pitchSlider.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output Pitch");
        };
        pitchSlider.onValueChanged = [this](float v) {
            // Slider range is -1 to 1, map to -90° to 90°
            int degrees = juce::roundToInt(v * 90.0f);
            pitchValueLabel.setText(juce::String(degrees) + juce::String::fromUTF8("°"), juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputPitch, degrees);
        };
        addAndMakeVisible(pitchSlider);
        addAndMakeVisible(pitchValueLabel);
        pitchValueLabel.setText(juce::String::fromUTF8("0°"), juce::dontSendNotification);
        setupEditableValueLabel(pitchValueLabel);

        // HF Damping slider (-6 to 0 dB/m)
        addAndMakeVisible(hfDampingLabel);
        hfDampingLabel.setText(LOC("outputs.labels.hfDamping"), juce::dontSendNotification);

        hfDampingSlider.setTrackColours(juce::Colour(0xFF2D2D2D), juce::Colour(0xFFE07878));
        hfDampingSlider.setValue(1.0f);  // 0 dB/m
        hfDampingSlider.onGestureStart = [this]() {
            parameters.getValueTreeState().beginUndoTransaction ("Output HF Damping");
        };
        hfDampingSlider.onValueChanged = [this](float v) {
            float dBm = v * 6.0f - 6.0f;
            hfDampingValueLabel.setText(juce::String(dBm, 1) + " dB/m", juce::dontSendNotification);
            saveOutputParam(WFSParameterIDs::outputHFdamping, dBm);
        };
        addAndMakeVisible(hfDampingSlider);
        addAndMakeVisible(hfDampingValueLabel);
        hfDampingValueLabel.setText("0.0 dB/m", juce::dontSendNotification);
        setupEditableValueLabel(hfDampingValueLabel);

        // Initialise output-parameter Tab circuits (one loop per column)
        outputParamCircuits = {
            // Left column value labels
            { &attenuationValueLabel, &delayLatencyValueLabel, &distanceAttenValueLabel },
            // Coordinate position editors
            { &posXEditor, &posYEditor, &posZEditor },
            // Right column controls
            { &angleOnValueLabel, &angleOffValueLabel, &orientationValueLabel,
              &pitchValueLabel, &hfDampingValueLabel },
            // Parallax editors
            { &hParallaxEditor, &vParallaxEditor }
        };
        circuitTabHandler.circuits = &outputParamCircuits;
    }

    void setupEqTab()
    {
        // Global EQ Enable button
        addAndMakeVisible(eqEnableButton);
        eqEnableButton.setButtonText(LOC("eq.status.on"));
        eqEnableButton.setClickingTogglesState(true);
        eqEnableButton.setToggleState(true, juce::dontSendNotification);
        eqEnableButton.onClick = [this]() {
            bool enabled = eqEnableButton.getToggleState();
            eqEnableButton.setButtonText(enabled ? LOC("eq.status.on") : LOC("eq.status.off"));
            for (int i = 0; i < numEqBands; ++i)
                updateEqBandAppearance(i);
            if (eqDisplay != nullptr)
                eqDisplay->setEQEnabled(enabled);
            saveOutputParam(WFSParameterIDs::outputEQenabled, enabled ? 1 : 0);
        };

        // Flatten EQ long-press button
        addAndMakeVisible(eqFlattenButton);
        eqFlattenButton.setButtonText(LOC("eq.buttons.flattenEQ"));
        eqFlattenButton.onLongPress = [this]() {
            for (int i = 0; i < numEqBands; ++i)
                resetEqBand(i);
        };

        // 6 EQ Bands
        for (int i = 0; i < numEqBands; ++i)
        {
            // Band label - colored to match EQ display markers
            addAndMakeVisible(eqBandLabel[i]);
            eqBandLabel[i].setText(LOC("eq.labels.band") + " " + juce::String(i + 1), juce::dontSendNotification);
            eqBandLabel[i].setColour(juce::Label::textColourId, EQDisplayComponent::getBandColour(i));
            eqBandLabel[i].setJustificationType(juce::Justification::centredLeft);

            // Band on/off toggle indicator
            addAndMakeVisible(eqBandToggle[i]);
            eqBandToggle[i].setBandColour(EQDisplayComponent::getBandColour(i));
            eqBandToggle[i].setToggleState(false, juce::dontSendNotification);
            eqBandToggle[i].onClick = [this, i]() {
                bool on = eqBandToggle[i].getToggleState();
                auto& vts = parameters.getValueTreeState();
                const auto band = vts.getOutputEQBand(channelSlot(), i);
                if (! on)
                    vts.noteEqShape(band, WFSParameterIDs::eqShape);
                int shape = on ? vts.getEqShapeBeforeOff(band, WFSParameterIDs::eqShape, eqBandShapeSelector[i].getSelectedId()) : 0;
                if (on)
                    eqBandShapeSelector[i].setSelectedId(shape, juce::dontSendNotification);
                saveEqBandParam(i, WFSParameterIDs::eqShape, shape);
                updateEqBandAppearance(i);
            };

            // Reset band long-press button
            addAndMakeVisible(eqBandResetButton[i]);
            eqBandResetButton[i].setButtonText(LOC("eq.buttons.resetBand"));
            eqBandResetButton[i].onLongPress = [this, i]() { resetEqBand(i); };

            // Shape dropdown (no "Off" - toggle handles on/off)
            addAndMakeVisible(eqBandShapeSelector[i]);
            eqBandShapeSelector[i].addItem(LOC("eq.filterTypes.lowCut"), 1);
            eqBandShapeSelector[i].addItem(LOC("eq.filterTypes.lowShelf"), 2);
            eqBandShapeSelector[i].addItem(LOC("eq.filterTypes.peakNotch"), 3);
            eqBandShapeSelector[i].addItem(LOC("eq.filterTypes.bandPass"), 4);
            eqBandShapeSelector[i].addItem(LOC("eq.filterTypes.allPass"), 7);
            eqBandShapeSelector[i].addItem(LOC("eq.filterTypes.highShelf"), 5);
            eqBandShapeSelector[i].addItem(LOC("eq.filterTypes.highCut"), 6);
            eqBandShapeSelector[i].setSelectedId(WFSParameterDefaults::eqBandComboDefaults[i], juce::dontSendNotification);

            // Shape change handler - only save if band is ON
            eqBandShapeSelector[i].onChange = [this, i]() {
                if (eqBandToggle[i].getToggleState())
                {
                    int shape = eqBandShapeSelector[i].getSelectedId();
                    saveEqBandParam(i, WFSParameterIDs::eqShape, shape);
                }
                updateEqBandAppearance(i);
                TTSManager::getInstance().announceValueChange("EQ Band " + juce::String(i + 1) + " Shape", eqBandShapeSelector[i].getText());
            };

            // Frequency slider - colored to match band
            addAndMakeVisible(eqBandFreqLabel[i]);
            eqBandFreqLabel[i].setText(LOC("eq.labels.freq"), juce::dontSendNotification);
            eqBandFreqLabel[i].setColour(juce::Label::textColourId, ColorScheme::get().textSecondary);

            juce::Colour bandColour = EQDisplayComponent::getBandColour(i);
            eqBandFreqSlider[i].setTrackColours(juce::Colour(0xFF2D2D2D), bandColour);
            eqBandFreqSlider[i].onGestureStart = [this, i]() {
                parameters.getValueTreeState().beginUndoTransaction ("Output EQ Freq Band " + juce::String(i + 1));
            };
            eqBandFreqSlider[i].onValueChanged = [this, i](float v) {
                int freq = juce::roundToInt(20.0f * std::pow(10.0f, 3.0f * v));
                eqBandFreqValueLabel[i].setText(formatFrequency(freq), juce::dontSendNotification);
                saveEqBandParam(i, WFSParameterIDs::eqFrequency, freq);
            };
            addAndMakeVisible(eqBandFreqSlider[i]);

            addAndMakeVisible(eqBandFreqValueLabel[i]);
            eqBandFreqValueLabel[i].setText("1000 Hz", juce::dontSendNotification);
            setupEditableValueLabel(eqBandFreqValueLabel[i]);

            // Gain dial - colored to match band
            addAndMakeVisible(eqBandGainLabel[i]);
            eqBandGainLabel[i].setText(LOC("eq.labels.gain"), juce::dontSendNotification);
            eqBandGainLabel[i].setColour(juce::Label::textColourId, ColorScheme::get().textSecondary);
            eqBandGainLabel[i].setJustificationType(juce::Justification::centred);

            eqBandGainDial[i].setTrackColours(juce::Colour(0xFF2D2D2D), bandColour);
            eqBandGainDial[i].setBipolar(true);  // 0 dB centre — arc grows from 12 o'clock
            eqBandGainDial[i].onGestureStart = [this, i]() {
                parameters.getValueTreeState().beginUndoTransaction ("Output EQ Gain Band " + juce::String(i + 1));
            };
            eqBandGainDial[i].onValueChanged = [this, i](float v) {
                float gain = v * 48.0f - 24.0f;  // -24 to +24 dB
                eqBandGainValueLabel[i].setText(juce::String(gain, 1) + " dB", juce::dontSendNotification);
                saveEqBandParam(i, WFSParameterIDs::eqGain, gain);
            };
            addAndMakeVisible(eqBandGainDial[i]);

            addAndMakeVisible(eqBandGainValueLabel[i]);
            eqBandGainValueLabel[i].setText("0.0 dB", juce::dontSendNotification);
            eqBandGainValueLabel[i].setEditable(true, false);
            eqBandGainValueLabel[i].addListener(this);
            eqBandGainValueLabel[i].setJustificationType(juce::Justification::centred);

            // Q dial - colored to match band
            addAndMakeVisible(eqBandQLabel[i]);
            eqBandQLabel[i].setText(LOC("eq.labels.q"), juce::dontSendNotification);
            eqBandQLabel[i].setColour(juce::Label::textColourId, ColorScheme::get().textSecondary);
            eqBandQLabel[i].setJustificationType(juce::Justification::centred);

            eqBandQDial[i].setTrackColours(juce::Colour(0xFF2D2D2D), bandColour);
            eqBandQDial[i].onGestureStart = [this, i]() {
                parameters.getValueTreeState().beginUndoTransaction ("Output EQ Q Band " + juce::String(i + 1));
            };
            eqBandQDial[i].onValueChanged = [this, i](float v) {
                float q = 0.1f + 0.099f * (std::pow(100.0f, v) - 1.0f);  // 0.1-10.0
                eqBandQValueLabel[i].setText(juce::String(q, 2), juce::dontSendNotification);
                saveEqBandParam(i, WFSParameterIDs::eqQ, q);
            };
            addAndMakeVisible(eqBandQDial[i]);

            addAndMakeVisible(eqBandQValueLabel[i]);
            eqBandQValueLabel[i].setText("0.70", juce::dontSendNotification);
            eqBandQValueLabel[i].setEditable(true, false);
            eqBandQValueLabel[i].addListener(this);
            eqBandQValueLabel[i].setJustificationType(juce::Justification::centred);

            // Initialize appearance (greyed out since default is OFF)
            updateEqBandAppearance(i);
        }

        // EQ array link indicator
        addAndMakeVisible(eqIndicator);
    }

    void updateEqBandAppearance(int bandIndex)
    {
        bool eqEnabled = eqEnableButton.getToggleState();
        bool bandIsOff = !eqBandToggle[bandIndex].getToggleState();

        // Determine if this is a cut, bandpass, or allpass filter (no gain control)
        // Output EQ shapes: 1=LowCut, 2=LowShelf, 3=Peak, 4=BandPass, 5=HighShelf, 6=HighCut, 7=AllPass
        int shapeId = eqBandShapeSelector[bandIndex].getSelectedId();
        bool isCutOrBandPass = (shapeId == 1 || shapeId == 4 || shapeId == 6 || shapeId == 7);
        bool showGain = !isCutOrBandPass;

        // Grey out entire band if global EQ is off
        // Grey out band parameters (except shape/toggle) if band is off but EQ is on
        float bandLabelAlpha = eqEnabled ? 1.0f : 0.4f;
        float toggleAlpha = eqEnabled ? 1.0f : 0.4f;
        float shapeAlpha = eqEnabled ? 1.0f : 0.4f;
        float paramAlpha = (eqEnabled && !bandIsOff) ? 1.0f : 0.4f;

        // Band label, toggle, shape dropdown, and reset button follow global EQ state
        eqBandLabel[bandIndex].setAlpha(bandLabelAlpha);
        eqBandToggle[bandIndex].setAlpha(toggleAlpha);
        eqBandShapeSelector[bandIndex].setAlpha(bandIsOff ? 0.4f : shapeAlpha);
        eqBandResetButton[bandIndex].setAlpha(bandLabelAlpha);

        // Only update visibility if EQ tab is currently selected
        bool eqTabSelected = (subTabBar.getCurrentTabIndex() == 1);

        // Parameters follow both global EQ and band off state
        if (eqTabSelected)
        {
            eqBandFreqLabel[bandIndex].setVisible(true);
            eqBandFreqSlider[bandIndex].setVisible(true);
            eqBandFreqValueLabel[bandIndex].setVisible(true);
        }
        eqBandFreqLabel[bandIndex].setAlpha(paramAlpha);
        eqBandFreqSlider[bandIndex].setAlpha(paramAlpha);
        eqBandFreqValueLabel[bandIndex].setAlpha(paramAlpha);

        if (eqTabSelected)
        {
            eqBandQLabel[bandIndex].setVisible(true);
            eqBandQDial[bandIndex].setVisible(true);
            eqBandQValueLabel[bandIndex].setVisible(true);
        }
        eqBandQLabel[bandIndex].setAlpha(paramAlpha);
        eqBandQDial[bandIndex].setAlpha(paramAlpha);
        eqBandQValueLabel[bandIndex].setAlpha(paramAlpha);

        // Gain controls - hide for cut/bandpass filters, only show if EQ tab selected
        bool showGainVisible = showGain && eqTabSelected;
        eqBandGainLabel[bandIndex].setVisible(showGainVisible);
        eqBandGainDial[bandIndex].setVisible(showGainVisible);
        eqBandGainValueLabel[bandIndex].setVisible(showGainVisible);
        if (showGain)
        {
            eqBandGainLabel[bandIndex].setAlpha(paramAlpha);
            eqBandGainDial[bandIndex].setAlpha(paramAlpha);
            eqBandGainValueLabel[bandIndex].setAlpha(paramAlpha);
        }
    }

    void resetEqBand(int i)
    {
        using namespace WFSParameterDefaults;
        isLoadingParameters = true;

        int defaultShape = eqBandShapes[i];
        float defaultFreq = eqBandFrequencies[i];

        // Set toggle state based on default shape
        eqBandToggle[i].setToggleState(defaultShape != 0, juce::dontSendNotification);

        // Combobox: show per-band combo default
        eqBandShapeSelector[i].setSelectedId(eqBandComboDefaults[i], juce::dontSendNotification);

        // Frequency
        float freqSlider = std::log10(defaultFreq / 20.0f) / 3.0f;
        eqBandFreqSlider[i].setValue(juce::jlimit(0.0f, 1.0f, freqSlider));
        eqBandFreqValueLabel[i].setText(formatFrequency(static_cast<int>(defaultFreq)), juce::dontSendNotification);

        // Gain: 0 dB = 0.5 dial value
        eqBandGainDial[i].setValue(0.5f);
        eqBandGainValueLabel[i].setText("0.0 dB", juce::dontSendNotification);

        // Q: 0.7 default - inverse mapping: log((0.7 - 0.1) / 0.099 + 1) / log(100)
        float qSlider = std::log((eqQDefault - 0.1f) / 0.099f + 1.0f) / std::log(100.0f);
        eqBandQDial[i].setValue(juce::jlimit(0.0f, 1.0f, qSlider));
        eqBandQValueLabel[i].setText("0.70", juce::dontSendNotification);

        isLoadingParameters = false;

        // Save all values
        saveEqBandParam(i, WFSParameterIDs::eqShape, defaultShape);
        saveEqBandParam(i, WFSParameterIDs::eqFrequency, static_cast<int>(defaultFreq));
        saveEqBandParam(i, WFSParameterIDs::eqGain, 0.0f);
        saveEqBandParam(i, WFSParameterIDs::eqQ, eqQDefault);

        updateEqBandAppearance(i);
    }

    void setupNumericEditor(juce::TextEditor& editor, bool /*allowNegative*/, bool /*allowDecimal*/)
    {
        // No input restrictions - allow free typing, read on commit (Enter/focus
        // lost) through TypedTextField: a comma is a decimal point, text with no
        // number puts the stored value back, an untouched field writes nothing.
        editor.addListener(this);
        typedEdits.watch(editor);
    }

    void setupEditableValueLabel(juce::Label& label)
    {
        label.setEditable(true, false);  // Single click to edit
        label.setJustificationType(juce::Justification::right);
        label.addListener(this);
    }

    /** Update all array link indicators based on current array and applyToArray settings */
    void updateArrayLinkIndicators()
    {
        // Get array number (0=Single, 1-10=Array 1-10)
        int arrayNum = arraySelector.getSelectedId() - 1;
        // Get apply mode (0=OFF, 1=ABSOLUTE, 2=RELATIVE)
        int applyMode = applyToArraySelector.getSelectedId() - 1;

        // Active when in an array (arrayNum > 0) and apply mode is not OFF (applyMode > 0)
        bool active = (arrayNum > 0) && (applyMode > 0);
        // Filled disk for ABSOLUTE (1), outline circle for RELATIVE (2)
        bool filled = (applyMode == 1);

        // Helper to update an indicator
        auto updateIndicator = [arrayNum, active, filled](ArrayLinkIndicator& ind) {
            ind.setArrayNumber(arrayNum);
            ind.setActive(active);
            ind.setFilled(filled);
        };

        // Update all indicators
        updateIndicator(attenuationIndicator);
        updateIndicator(delayLatencyIndicator);
        updateIndicator(minLatencyIndicator);
        updateIndicator(liveSourceIndicator);
        updateIndicator(floorReflectionsIndicator);
        updateIndicator(distanceAttenIndicator);
        updateIndicator(hParallaxIndicator);
        updateIndicator(vParallaxIndicator);
        updateIndicator(orientationIndicator);
        updateIndicator(angleOnIndicator);
        updateIndicator(angleOffIndicator);
        updateIndicator(pitchIndicator);
        updateIndicator(hfDampingIndicator);
        updateIndicator(eqIndicator);

        // Update visibility based on current tab
        bool onOutputParamsTab = (subTabBar.getCurrentTabIndex() == 0);
        bool onEqTab = (subTabBar.getCurrentTabIndex() == 1);

        attenuationIndicator.setVisible(onOutputParamsTab && active);
        delayLatencyIndicator.setVisible(onOutputParamsTab && active);
        minLatencyIndicator.setVisible(onOutputParamsTab && active);
        liveSourceIndicator.setVisible(onOutputParamsTab && active);
        floorReflectionsIndicator.setVisible(onOutputParamsTab && active);
        distanceAttenIndicator.setVisible(onOutputParamsTab && active);
        hParallaxIndicator.setVisible(onOutputParamsTab && active);
        vParallaxIndicator.setVisible(onOutputParamsTab && active);
        orientationIndicator.setVisible(onOutputParamsTab && active);
        angleOnIndicator.setVisible(onOutputParamsTab && active);
        angleOffIndicator.setVisible(onOutputParamsTab && active);
        pitchIndicator.setVisible(onOutputParamsTab && active);
        hfDampingIndicator.setVisible(onOutputParamsTab && active);
        eqIndicator.setVisible(onEqTab && active);
    }

    // ==================== LAYOUT METHODS ====================

    void layoutCurrentSubTab()
    {
        int tabIndex = subTabBar.getCurrentTabIndex();
        columnDividerX = 0;  // Reset — only set by tabs that need it

        // Hide all components first
        setOutputParametersVisible(false);
        setEqVisible(false);
        outputHelpButton.setVisible(false);
        outputHelpCard.hide();
        parallaxHelpButton.setVisible(false);
        parallaxHelpCard.hide();
        tuningHelpButton.setVisible(false);
        tuningHelpCard.hide();
        advancedHelpButton.setVisible(false);
        advancedHelpCard.hide();

        // Show and layout current tab
        if (tabIndex == 0)
        {
            setOutputParametersVisible(true);
            outputHelpButton.setVisible(true);
            parallaxHelpButton.setVisible(true);
            tuningHelpButton.setVisible(true);
            advancedHelpButton.setVisible(true);
            layoutOutputParametersTab();
        }
        else if (tabIndex == 1)
        {
            setEqVisible(true);
            layoutEqTab();
        }
    }

    void setOutputParametersVisible(bool visible)
    {
        // Level & Timing components (left column)
        attenuationLabel.setVisible(visible);
        attenuationSlider.setVisible(visible);
        attenuationValueLabel.setVisible(visible);
        delayLatencyLabel.setVisible(visible);
        delayLatencySlider.setVisible(visible);
        delayLatencyValueLabel.setVisible(visible);
        minLatencyEnableButton.setVisible(visible);
        liveSourceEnableButton.setVisible(visible);
        floorReflectionsEnableButton.setVisible(visible);
        distanceAttenLabel.setVisible(visible);
        distanceAttenSlider.setVisible(visible);
        distanceAttenValueLabel.setVisible(visible);
        hParallaxLabel.setVisible(visible);
        hParallaxEditor.setVisible(visible);
        hParallaxUnitLabel.setVisible(visible);
        vParallaxLabel.setVisible(visible);
        vParallaxEditor.setVisible(visible);
        vParallaxUnitLabel.setVisible(visible);

        // Position & Directivity components (right column)
        coordModeLabel.setVisible(visible);
        coordModeSelector.setVisible(visible);
        posXLabel.setVisible(visible);
        posXEditor.setVisible(visible);
        posXUnitLabel.setVisible(visible);
        posYLabel.setVisible(visible);
        posYEditor.setVisible(visible);
        posYUnitLabel.setVisible(visible);
        posZLabel.setVisible(visible);
        posZEditor.setVisible(visible);
        posZUnitLabel.setVisible(visible);
        orientationLabel.setVisible(visible);
        directionalDial.setVisible(visible);
        orientationValueLabel.setVisible(visible);
        orientationUnitLabel.setVisible(visible);
        angleOnLabel.setVisible(visible);
        angleOnSlider.setVisible(visible);
        angleOnValueLabel.setVisible(visible);
        angleOffLabel.setVisible(visible);
        angleOffSlider.setVisible(visible);
        angleOffValueLabel.setVisible(visible);
        pitchLabel.setVisible(visible);
        pitchSlider.setVisible(visible);
        pitchValueLabel.setVisible(visible);
        hfDampingLabel.setVisible(visible);
        hfDampingSlider.setVisible(visible);
        hfDampingValueLabel.setVisible(visible);

        // Array link indicators - only show if visible AND active
        bool showIndicators = visible && attenuationIndicator.isActive();
        attenuationIndicator.setVisible(showIndicators);
        delayLatencyIndicator.setVisible(showIndicators);
        minLatencyIndicator.setVisible(showIndicators);
        liveSourceIndicator.setVisible(showIndicators);
        floorReflectionsIndicator.setVisible(showIndicators);
        distanceAttenIndicator.setVisible(showIndicators);
        hParallaxIndicator.setVisible(showIndicators);
        vParallaxIndicator.setVisible(showIndicators);
        orientationIndicator.setVisible(showIndicators);
        angleOnIndicator.setVisible(showIndicators);
        angleOffIndicator.setVisible(showIndicators);
        pitchIndicator.setVisible(showIndicators);
        hfDampingIndicator.setVisible(showIndicators);
    }

    void setEqVisible(bool visible)
    {
        // Global EQ Enable + Flatten buttons
        eqEnableButton.setVisible(visible);
        eqFlattenButton.setVisible(visible);

        // EQ Display
        if (eqDisplay)
            eqDisplay->setVisible(visible);

        // 6 EQ Bands
        for (int i = 0; i < numEqBands; ++i)
        {
            eqBandLabel[i].setVisible(visible);
            eqBandToggle[i].setVisible(visible);
            eqBandShapeSelector[i].setVisible(visible);
            eqBandResetButton[i].setVisible(visible);
            eqBandFreqLabel[i].setVisible(visible);
            eqBandFreqSlider[i].setVisible(visible);
            eqBandFreqValueLabel[i].setVisible(visible);
            eqBandQLabel[i].setVisible(visible);
            eqBandQDial[i].setVisible(visible);
            eqBandQValueLabel[i].setVisible(visible);

            // Show/hide gain based on filter shape (hide for cut/bandpass filters)
            if (visible)
                updateEqBandAppearance(i);
            else
            {
                eqBandGainLabel[i].setVisible(false);
                eqBandGainDial[i].setVisible(false);
                eqBandGainValueLabel[i].setVisible(false);
            }
        }

        // EQ array link indicator - only show if visible AND active
        eqIndicator.setVisible(visible && eqIndicator.isActive());
    }

    void layoutOutputParametersTab()
    {
        auto area = subTabContentArea;
        const int rowHeight = scaled(30);
        const int sliderHeight = scaled(40);
        const int spacing = scaled(8);
        const int labelWidth = scaled(115);
        const int valueWidth = scaled(60);  // Tight value width like LFO section
        const int indicatorSize = scaled(6);

        // Helper to position indicator as superscript after label text (like a footnote marker)
        auto positionIndicatorForLabel = [indicatorSize](ArrayLinkIndicator& indicator, const juce::Label& label) {
            auto labelBounds = label.getBounds();
            // Get the actual text width for consistent positioning using GlyphArrangement
            juce::GlyphArrangement glyphs;
            glyphs.addLineOfText(label.getFont(), label.getText(), 0.0f, 0.0f);
            int textWidth = static_cast<int>(std::ceil(glyphs.getBoundingBox(0, -1, true).getWidth()));
            int labelX = labelBounds.getX();
            // Position as superscript: after text, at top of label (like Orientation)
            indicator.setBounds(labelX + textWidth + 1,
                               labelBounds.getY(),
                               indicatorSize, indicatorSize);
        };

        // Helper to position indicator in top-right corner of button (inside the curve)
        auto positionIndicatorForButton = [indicatorSize](ArrayLinkIndicator& indicator, const juce::Button& button) {
            auto buttonBounds = button.getBounds();
            // Position in top-right corner, inset to match button curve
            indicator.setBounds(buttonBounds.getRight() - indicatorSize - 6,
                               buttonBounds.getY() + 4,
                               indicatorSize, indicatorSize);
        };

        // ==================== LEFT COLUMN (Position & Directivity) ====================
        auto leftCol = area.removeFromLeft(area.getWidth() / 2).reduced(10, 10);
        columnDividerX = area.getX();

        // ==================== RIGHT COLUMN (Level & Timing) ====================
        auto rightCol = area.reduced(10, 10);
        auto rightColBounds = rightCol; // save for parallax card positioning

        // Attenuation + tuning help button
        auto row = rightCol.removeFromTop(rowHeight);
        {
            const int btnSize = scaled(20);
            tuningHelpButton.setBounds(row.removeFromRight(btnSize).withHeight(btnSize));
            row.removeFromRight(spacing);
            int cardH = juce::jmin(rightColBounds.getHeight(),
                                   tuningHelpCard.getPreferredHeight(rightColBounds.getWidth()));
            tuningHelpCard.setBounds(rightColBounds.getX(), rightColBounds.getBottom() - cardH,
                                      rightColBounds.getWidth(), cardH);
        }
        attenuationLabel.setBounds(row.removeFromLeft(labelWidth));
        positionIndicatorForLabel(attenuationIndicator, attenuationLabel);
        attenuationValueLabel.setBounds(row.removeFromRight(valueWidth));
        attenuationSlider.setBounds(rightCol.removeFromTop(sliderHeight));
        rightCol.removeFromTop(spacing);

        // Delay/Latency
        row = rightCol.removeFromTop(rowHeight);
        delayLatencyLabel.setBounds(row.removeFromLeft(labelWidth));
        positionIndicatorForLabel(delayLatencyIndicator, delayLatencyLabel);
        delayLatencyValueLabel.setBounds(row.removeFromRight(scaled(130)));  // Wider for "Latency: 100.0 ms"
        delayLatencySlider.setBounds(rightCol.removeFromTop(sliderHeight));
        rightCol.removeFromTop(spacing * 2);

        // Distance Attenuation
        row = rightCol.removeFromTop(rowHeight);
        distanceAttenLabel.setBounds(row.removeFromLeft(labelWidth));
        positionIndicatorForLabel(distanceAttenIndicator, distanceAttenLabel);
        distanceAttenValueLabel.setBounds(row.removeFromRight(valueWidth));
        distanceAttenSlider.setBounds(rightCol.removeFromTop(sliderHeight));
        rightCol.removeFromTop(spacing * 4);  // Extra space before buttons

        // Enable buttons - all three on a single row, aligned with sliders above
        row = rightCol.removeFromTop(rowHeight);
        const int buttonSpacing = scaled(15);  // Spacing between buttons
        const int buttonWidth = (row.getWidth() - buttonSpacing * 2) / 3;
        minLatencyEnableButton.setBounds(row.removeFromLeft(buttonWidth));
        positionIndicatorForButton(minLatencyIndicator, minLatencyEnableButton);
        row.removeFromLeft(buttonSpacing);
        liveSourceEnableButton.setBounds(row.removeFromLeft(buttonWidth));
        positionIndicatorForButton(liveSourceIndicator, liveSourceEnableButton);
        row.removeFromLeft(buttonSpacing);
        floorReflectionsEnableButton.setBounds(row);  // Use remaining space to align with slider right edge
        positionIndicatorForButton(floorReflectionsIndicator, floorReflectionsEnableButton);

        // Position & Directivity now in the LEFT column

        // Help button — top-right of left column
        const int helpBtnX = leftCol.getRight() - scaled(20); // save X for all left-column buttons
        {
            const int btnSize = scaled(20);
            outputHelpButton.setBounds(helpBtnX, leftCol.getY(), btnSize, btnSize);
            // Help card over the right column, bottom-aligned
            int cardH = rightColBounds.getHeight() * 3 / 5;
            outputHelpCard.setBounds(rightColBounds.getX(), rightColBounds.getBottom() - cardH,
                                      rightColBounds.getWidth(), cardH);
        }

        // Coordinate mode and position row - distribute evenly across full width
        row = leftCol.removeFromTop(rowHeight);
        const int coordLabelWidth = scaled(85);
        const int coordSelectorWidth = scaled(80);
        const int posLabelWidth = scaled(75);  // Fits "Position X:", "Azimuth:", "Elevation:"
        const int posEditorWidth = scaled(65);
        const int posUnitWidth = scaled(25);
        const int coordSpacing = scaled(15);  // Spacing between coordinate groups

        coordModeLabel.setBounds(row.removeFromLeft(coordLabelWidth));
        coordModeSelector.setBounds(row.removeFromLeft(coordSelectorWidth));
        row.removeFromLeft(coordSpacing);
        posXLabel.setBounds(row.removeFromLeft(posLabelWidth));
        posXEditor.setBounds(row.removeFromLeft(posEditorWidth));
        row.removeFromLeft(4);
        posXUnitLabel.setBounds(row.removeFromLeft(posUnitWidth));
        row.removeFromLeft(coordSpacing);
        posYLabel.setBounds(row.removeFromLeft(posLabelWidth));
        posYEditor.setBounds(row.removeFromLeft(posEditorWidth));
        row.removeFromLeft(4);
        posYUnitLabel.setBounds(row.removeFromLeft(posUnitWidth));
        row.removeFromLeft(coordSpacing);
        posZLabel.setBounds(row.removeFromLeft(posLabelWidth));
        posZEditor.setBounds(row.removeFromLeft(posEditorWidth));
        row.removeFromLeft(4);
        posZUnitLabel.setBounds(row.removeFromLeft(posUnitWidth));
        leftCol.removeFromTop(spacing * 6);  // Extra space before directivity group

        // Calculate heights for vertical centering of dial with slider group
        const int dialSize = juce::jmax(60, static_cast<int>(100.0f * layoutScale));
        const int dialMargin = scaled(40);
        const int sliderGroupHeight = 3 * (rowHeight + sliderHeight) + 2 * spacing;  // 3 directivity sliders (Angle On/Off, Pitch)
        const int dialGroupHeight = rowHeight + dialSize + rowHeight;  // label + dial + value
        const int dialTopOffset = (sliderGroupHeight - dialGroupHeight) / 2;

        // Orientation dial on the right side, vertically centered with slider group
        auto dialColumn = leftCol.removeFromRight(dialSize + dialMargin);

        // Advanced help button — aligned with other left-column buttons
        {
            const int btnSize = scaled(20);
            advancedHelpButton.setBounds(helpBtnX, dialColumn.getY(), btnSize, btnSize);
            int cardH = rightColBounds.getHeight() * 3 / 5;
            advancedHelpCard.setBounds(rightColBounds.getX(), rightColBounds.getBottom() - cardH,
                                        rightColBounds.getWidth(), cardH);
        }

        dialColumn.removeFromTop(dialTopOffset);  // Center dial with slider group
        auto orientLabelArea = dialColumn.removeFromTop(rowHeight);
        orientationLabel.setBounds(orientLabelArea);
        orientationLabel.setJustificationType(juce::Justification::centred);
        // Position indicator as superscript relative to centered text
        {
            juce::GlyphArrangement glyphs;
            glyphs.addLineOfText(orientationLabel.getFont(), orientationLabel.getText(), 0.0f, 0.0f);
            int textWidth = static_cast<int>(std::ceil(glyphs.getBoundingBox(0, -1, true).getWidth()));
            int centerX = orientLabelArea.getCentreX();
            orientationIndicator.setBounds(centerX + textWidth / 2 + 1,
                                          orientLabelArea.getY(),
                                          indicatorSize, indicatorSize);
        }
        auto dialArea = dialColumn.removeFromTop(dialSize);
        int orientDialCenterX = dialArea.getCentreX();
        directionalDial.setBounds(dialArea.withSizeKeepingCentre(dialSize, dialSize));
        auto orientValueRow = dialColumn.removeFromTop(rowHeight);
        // Value and unit adjacent, centered as a pair under dial (with overlap to reduce font padding gap)
        const int orientValW = scaled(40), orientUnitW = scaled(30), overlap = scaled(7);
        int orientStartX = orientDialCenterX - (orientValW + orientUnitW - overlap) / 2;
        orientationValueLabel.setBounds(orientStartX, orientValueRow.getY(), orientValW, rowHeight);
        orientationValueLabel.setJustificationType(juce::Justification::right);
        orientationUnitLabel.setBounds(orientStartX + orientValW - overlap, orientValueRow.getY(), orientUnitW, rowHeight);
        orientationUnitLabel.setJustificationType(juce::Justification::left);

        // Angle On
        row = leftCol.removeFromTop(rowHeight);
        angleOnLabel.setBounds(row.removeFromLeft(labelWidth));
        positionIndicatorForLabel(angleOnIndicator, angleOnLabel);
        angleOnValueLabel.setBounds(row.removeFromRight(valueWidth));
        angleOnSlider.setBounds(leftCol.removeFromTop(sliderHeight));
        leftCol.removeFromTop(spacing);

        // Angle Off
        row = leftCol.removeFromTop(rowHeight);
        angleOffLabel.setBounds(row.removeFromLeft(labelWidth));
        positionIndicatorForLabel(angleOffIndicator, angleOffLabel);
        angleOffValueLabel.setBounds(row.removeFromRight(valueWidth));
        angleOffSlider.setBounds(leftCol.removeFromTop(sliderHeight));
        leftCol.removeFromTop(spacing);

        // Pitch
        row = leftCol.removeFromTop(rowHeight);
        pitchLabel.setBounds(row.removeFromLeft(labelWidth));
        positionIndicatorForLabel(pitchIndicator, pitchLabel);
        pitchValueLabel.setBounds(row.removeFromRight(valueWidth));
        pitchSlider.setBounds(leftCol.removeFromTop(sliderHeight));
        leftCol.removeFromTop(spacing * 4);

        // HF Damping
        row = leftCol.removeFromTop(rowHeight);
        hfDampingLabel.setBounds(row.removeFromLeft(labelWidth));
        positionIndicatorForLabel(hfDampingIndicator, hfDampingLabel);
        hfDampingValueLabel.setBounds(row.removeFromRight(valueWidth));
        hfDampingSlider.setBounds(leftCol.removeFromTop(sliderHeight));
        leftCol.removeFromTop(spacing * 6);  // Extra space before parallax

        // Parallax editors (both on same row, V Parallax starts at center)
        row = leftCol.removeFromTop(rowHeight);
        const int parallaxEditorWidth = scaled(60);
        const int parallaxUnitWidth = scaled(20);
        const int labelToEditorGap = scaled(10);  // Gap between label and editor

        // Horizontal Parallax - left half
        auto hArea = row.removeFromLeft(row.getWidth() / 2);
        hParallaxLabel.setBounds(hArea.removeFromLeft(scaled(130)));
        positionIndicatorForLabel(hParallaxIndicator, hParallaxLabel);
        hArea.removeFromLeft(labelToEditorGap);
        hParallaxEditor.setBounds(hArea.removeFromLeft(parallaxEditorWidth));
        hArea.removeFromLeft(4);
        hParallaxUnitLabel.setBounds(hArea.removeFromLeft(parallaxUnitWidth));

        // Vertical Parallax - starts at center of column
        vParallaxLabel.setBounds(row.removeFromLeft(scaled(120)));
        positionIndicatorForLabel(vParallaxIndicator, vParallaxLabel);
        row.removeFromLeft(labelToEditorGap);
        vParallaxEditor.setBounds(row.removeFromLeft(parallaxEditorWidth));
        row.removeFromLeft(4);
        vParallaxUnitLabel.setBounds(row.removeFromLeft(parallaxUnitWidth));

        // Parallax help button — right end of parallax row
        {
            const int btnSize = scaled(20);
            parallaxHelpButton.setBounds(helpBtnX,
                                          vParallaxLabel.getY(), btnSize, btnSize);
            // Parallax help card — bottom of right column, sized to content
            int cardH = juce::jmin(rightColBounds.getHeight(),
                                   parallaxHelpCard.getPreferredHeight(rightColBounds.getWidth()));
            parallaxHelpCard.setBounds(rightColBounds.getX(), rightColBounds.getBottom() - cardH,
                                        rightColBounds.getWidth(), cardH);
        }
    }

    void layoutEqTab()
    {
        auto area = subTabContentArea;
        const int buttonHeight = scaled(30);
        const int bandWidth = area.getWidth() / numEqBands;
        const int dialSize = juce::jmax(40, static_cast<int>(65.0f * layoutScale));
        const int sliderHeight = scaled(35);
        const int labelHeight = scaled(20);
        const int spacing = scaled(5);
        const int indicatorSize = scaled(6);
        const int toggleSize = scaled(18);

        // Top row: EQ Enable button (left) + Flatten EQ button (right)
        auto topRow = area.removeFromTop(buttonHeight);
        eqEnableButton.setBounds(topRow.removeFromLeft(scaled(100)));
        auto eqBtnBounds = eqEnableButton.getBounds();
        eqIndicator.setBounds(eqBtnBounds.getRight() - indicatorSize - 6,
                             eqBtnBounds.getY() + 4,
                             indicatorSize, indicatorSize);
        eqFlattenButton.setBounds(topRow.removeFromRight(scaled(100)));
        area.removeFromTop(spacing * 2);

        // EQ Display component (takes upper portion, min 200px, target ~40% of remaining height)
        if (eqDisplay)
        {
            int displayHeight = juce::jmax(200, area.getHeight() * 2 / 5);
            eqDisplay->setBounds(area.removeFromTop(displayHeight));
            area.removeFromTop(spacing);
        }

        // Layout bands horizontally
        for (int i = 0; i < numEqBands; ++i)
        {
            auto bandArea = area.removeFromLeft(bandWidth).reduced(5, 0);

            // Row 1: Band label
            eqBandLabel[i].setBounds(bandArea.removeFromTop(labelHeight));

            // Row 2: Toggle + Shape combobox + Reset button
            auto shapeRow = bandArea.removeFromTop(buttonHeight);
            eqBandToggle[i].setBounds(shapeRow.removeFromLeft(toggleSize).withSizeKeepingCentre(toggleSize, toggleSize));
            shapeRow.removeFromLeft(scaled(4));  // gap
            eqBandResetButton[i].setBounds(shapeRow.removeFromRight(scaled(50)));
            eqBandShapeSelector[i].setBounds(shapeRow);
            bandArea.removeFromTop(spacing);

            // Frequency slider
            eqBandFreqLabel[i].setBounds(bandArea.removeFromTop(labelHeight));
            eqBandFreqSlider[i].setBounds(bandArea.removeFromTop(sliderHeight));
            eqBandFreqValueLabel[i].setBounds(bandArea.removeFromTop(labelHeight));
            bandArea.removeFromTop(spacing);

            // Gain and Q dials in a row
            auto dialRow = bandArea.removeFromTop(dialSize + labelHeight * 2);
            int dialSpacing = (dialRow.getWidth() - dialSize * 2) / 3;

            auto gainArea = dialRow.removeFromLeft(dialSize + dialSpacing).reduced(dialSpacing / 2, 0);
            eqBandGainLabel[i].setBounds(gainArea.removeFromTop(labelHeight));
            eqBandGainDial[i].setBounds(gainArea.removeFromTop(dialSize).withSizeKeepingCentre(dialSize, dialSize));
            eqBandGainValueLabel[i].setBounds(gainArea.removeFromTop(labelHeight));

            auto qArea = dialRow.removeFromLeft(dialSize + dialSpacing).reduced(dialSpacing / 2, 0);
            eqBandQLabel[i].setBounds(qArea.removeFromTop(labelHeight));
            eqBandQDial[i].setBounds(qArea.removeFromTop(dialSize).withSizeKeepingCentre(dialSize, dialSize));
            eqBandQValueLabel[i].setBounds(qArea.removeFromTop(labelHeight));
        }
    }

    // ==================== COORDINATE MODE HANDLING ====================

    void updatePositionLabelsAndValues()
    {
        // Get current coordinate mode
        int mode = static_cast<int>(parameters.getOutputParam(channelSlot(), "outputCoordinateMode"));
        auto coordMode = static_cast<WFSCoordinates::Mode>(mode);

        // Update selector to match (in case called from loadChannelParameters)
        coordModeSelector.setSelectedId(mode + 1, juce::dontSendNotification);

        // Get labels and units for this mode
        juce::String label1, label2, label3, unit1, unit2, unit3;
        WFSCoordinates::getCoordinateLabels(coordMode, label1, label2, label3, unit1, unit2, unit3);

        // Update labels and units
        posXLabel.setText(label1, juce::dontSendNotification);
        posYLabel.setText(label2, juce::dontSendNotification);
        posZLabel.setText(label3, juce::dontSendNotification);
        posXUnitLabel.setText(unit1, juce::dontSendNotification);
        posYUnitLabel.setText(unit2, juce::dontSendNotification);
        posZUnitLabel.setText(unit3, juce::dontSendNotification);

        // Update help text to match coordinate mode
        juce::String n1 = label1.trimCharactersAtEnd(":"), n2 = label2.trimCharactersAtEnd(":"), n3 = label3.trimCharactersAtEnd(":");
        helpTextMap[&posXEditor] = LOC("outputs.help.position1").replace("{name}", n1).replace("{unit}", unit1);
        helpTextMap[&posYEditor] = LOC("outputs.help.position2").replace("{name}", n2).replace("{unit}", unit2);
        helpTextMap[&posZEditor] = LOC("outputs.help.position3").replace("{name}", n3).replace("{unit}", unit3);

        // Get Cartesian values from storage
        float x = static_cast<float>(parameters.getOutputParam(channelSlot(), "outputPositionX"));
        float y = static_cast<float>(parameters.getOutputParam(channelSlot(), "outputPositionY"));
        float z = static_cast<float>(parameters.getOutputParam(channelSlot(), "outputPositionZ"));

        // Convert to display coordinates
        float v1, v2, v3;
        WFSCoordinates::cartesianToDisplay(coordMode, x, y, z, v1, v2, v3);

        // Update editors with appropriate precision
        // Distance in meters: 2 decimals, angles in degrees: 1 decimal
        if (coordMode == WFSCoordinates::Mode::Cartesian)
        {
            posXEditor.setText(juce::String(v1, 2), juce::dontSendNotification);
            posYEditor.setText(juce::String(v2, 2), juce::dontSendNotification);
            posZEditor.setText(juce::String(v3, 2), juce::dontSendNotification);
        }
        else if (coordMode == WFSCoordinates::Mode::Cylindrical)
        {
            posXEditor.setText(juce::String(v1, 2), juce::dontSendNotification);  // radius
            posYEditor.setText(juce::String(v2, 1), juce::dontSendNotification);  // theta
            posZEditor.setText(juce::String(v3, 2), juce::dontSendNotification);  // height
        }
        else  // Spherical
        {
            posXEditor.setText(juce::String(v1, 2), juce::dontSendNotification);  // radius
            posYEditor.setText(juce::String(v2, 1), juce::dontSendNotification);  // theta
            posZEditor.setText(juce::String(v3, 1), juce::dontSendNotification);  // phi
        }
    }

    // ==================== PARAMETER MANAGEMENT ====================

    void loadChannelParameters(int channel)
    {
        currentChannel = channel;
        isLoadingParameters = true;  // Prevent saving while loading

        // Helper functions for getting parameters with defaults
        auto getParam = [this, channel](const juce::String& paramName) -> juce::var {
            return parameters.getOutputParam(slotOf(channel), paramName);
        };

        auto getFloatParam = [&getParam](const juce::String& paramName, float defaultVal) -> float {
            auto val = getParam(paramName);
            return val.isVoid() ? defaultVal : static_cast<float>(val);
        };

        auto getIntParam = [&getParam](const juce::String& paramName, int defaultVal) -> int {
            auto val = getParam(paramName);
            return val.isVoid() ? defaultVal : static_cast<int>(val);
        };

        auto getStringParam = [&getParam](const juce::String& paramName) -> juce::String {
            return getParam(paramName).toString();
        };

        // Load name
        juce::String name = getStringParam("outputName");
        nameEditor.setText(name.isEmpty() ? "Output " + juce::String(channel) : name, juce::dontSendNotification);

        // Load array settings
        int array = getIntParam("outputArray", 0);
        arraySelector.setSelectedId(array + 1, juce::dontSendNotification);
        int applyToArray = getIntParam("outputApplyToArray", 0);
        applyToArraySelector.setSelectedId(applyToArray + 1, juce::dontSendNotification);

        // Output Properties - attenuation stored as dB (-92 to 0), default 0dB
        float attenDB = getFloatParam("outputAttenuation", 0.0f);
        attenDB = juce::jlimit(-92.0f, 0.0f, attenDB);
        // Convert dB to slider value (0-1) using inverse of logarithmic formula
        float minLinear = std::pow(10.0f, -92.0f / 20.0f);
        float targetLinear = std::pow(10.0f, attenDB / 20.0f);
        float attenSliderVal = std::sqrt((targetLinear - minLinear) / (1.0f - minLinear));
        attenuationSlider.setValue(juce::jlimit(0.0f, 1.0f, attenSliderVal));
        attenuationValueLabel.setText(juce::String(attenDB, 1) + " dB", juce::dontSendNotification);

        // Delay/Latency stored as ms (-100 to 100), default 0ms
        float delayMs = getFloatParam("outputDelayLatency", 0.0f);
        delayMs = juce::jlimit(-100.0f, 100.0f, delayMs);
        delayLatencySlider.setValue(delayMs / 100.0f);  // Convert ms to slider value (-1 to 1)
        juce::String delayLabel = (delayMs < 0) ? LOC("outputs.labels.latency") : LOC("outputs.labels.delay");
        delayLatencyValueLabel.setText(delayLabel + " " + juce::String(std::abs(delayMs), 1) + " " + LOC("outputs.units.ms"), juce::dontSendNotification);

        bool minLatency = getIntParam("outputMiniLatencyEnable", 1) != 0;  // Default ON
        minLatencyEnableButton.setToggleState(minLatency, juce::dontSendNotification);
        minLatencyEnableButton.setButtonText(minLatency ? LOC("outputs.toggles.minLatencyOn") : LOC("outputs.toggles.minLatencyOff"));

        bool lsAtten = getIntParam("outputLSattenEnable", 1) != 0;  // Default ON
        liveSourceEnableButton.setToggleState(lsAtten, juce::dontSendNotification);
        liveSourceEnableButton.setButtonText(lsAtten ? LOC("outputs.toggles.liveSourceOn") : LOC("outputs.toggles.liveSourceOff"));

        bool frEnable = getIntParam("outputFRenable", 1) != 0;  // Default ON
        floorReflectionsEnableButton.setToggleState(frEnable, juce::dontSendNotification);
        floorReflectionsEnableButton.setButtonText(frEnable ? LOC("outputs.toggles.floorReflectionsOn") : LOC("outputs.toggles.floorReflectionsOff"));

        int distAtten = getIntParam("outputDistanceAttenPercent", 100);  // Default 100%
        distanceAttenSlider.setValue((distAtten / 100.0f) - 1.0f);
        distanceAttenValueLabel.setText(juce::String(distAtten) + " %", juce::dontSendNotification);

        float hParallax = getFloatParam("outputHparallax", 0.0f);
        hParallaxEditor.setText(juce::String(hParallax, 2), false);

        float vParallax = getFloatParam("outputVparallax", 0.0f);
        vParallaxEditor.setText(juce::String(vParallax, 2), false);

        // Position - update coordinate mode selector and position editors (handles coordinate conversion)
        updatePositionLabelsAndValues();

        float orientation = getFloatParam("outputOrientation", 0.0f);
        directionalDial.setOrientation(orientation);
        orientationValueLabel.setText(juce::String(static_cast<int>(orientation)), juce::dontSendNotification);

        int angleOn = getIntParam("outputAngleOn", 86);  // Default 86°
        angleOnSlider.setValue((angleOn - 1.0f) / 179.0f);
        angleOnValueLabel.setText(juce::String(angleOn) + juce::String::fromUTF8("°"), juce::dontSendNotification);
        directionalDial.setAngleOn(angleOn);

        int angleOff = getIntParam("outputAngleOff", 90);  // Default 90°
        angleOffSlider.setValue(angleOff / 179.0f);
        angleOffValueLabel.setText(juce::String(angleOff) + juce::String::fromUTF8("°"), juce::dontSendNotification);
        directionalDial.setAngleOff(angleOff);

        int pitch = getIntParam("outputPitch", 0);  // Default 0°
        pitchSlider.setValue(pitch / 90.0f);
        pitchValueLabel.setText(juce::String(pitch) + juce::String::fromUTF8("°"), juce::dontSendNotification);

        float hfDamping = getFloatParam("outputHFdamping", 0.0f);  // Default 0 dB/m
        hfDampingSlider.setValue((hfDamping + 6.0f) / 6.0f);
        hfDampingValueLabel.setText(juce::String(hfDamping, 1) + " dB/m", juce::dontSendNotification);

        // EQ
        bool eqEnabled = getIntParam("outputEQenabled", 1) != 0;  // Default ON
        eqEnableButton.setToggleState(eqEnabled, juce::dontSendNotification);
        eqEnableButton.setButtonText(eqEnabled ? LOC("eq.status.on") : LOC("eq.status.off"));

        // Load EQ band parameters
        auto eqTree = parameters.getValueTreeState().getOutputEQSection(slotOf(channel));
        if (eqTree.isValid())
        {
            for (int i = 0; i < numEqBands; ++i)
                refreshEqBandControls(i);

            // Create EQ display component only if it is bound to another node or
            // doesn't exist: never mid-drag, when ValueTree changes trigger reload.
            // By the node, not the number: a fresh session gives a number to
            // another output when the list is rearranged.
            if (eqDisplay == nullptr || eqDisplayTree != eqTree)
            {
                eqDisplay = std::make_unique<EQDisplayComponent>(eqTree, numEqBands, EQDisplayConfig::forOutputEQ());
                addAndMakeVisible(*eqDisplay);
                eqDisplay->setUndoManager(parameters.getUndoManagerForDomain(UndoDomain::Output));
                eqDisplayTree = eqTree;

                // Set up callback for array propagation when interacting with the EQ graph
                eqDisplay->onParameterChanged = [this](int bandIndex, const juce::Identifier& paramId, const juce::var& value) {
                    if (isLoadingParameters)
                        return;
                    saveEqBandParam(bandIndex, paramId, value);
                    // saveEqBandParam writes under the isSelfWriting gate, so
                    // valueTreePropertyChanged skips the reload that normally
                    // refreshes the band controls — push this band's new state
                    // onto its dials, sliders and labels here instead.
                    refreshEqBandControls(bandIndex);
                };
                // Persist EQ-graph edits through saveEqBandParam (which does array
                // propagation) instead of EQDisplayComponent writing the ValueTree
                // directly — otherwise relative-mode array sharing sees a zero delta
                // and the change doesn't reach the other array members.
                eqDisplay->ownerPersistsValue = true;
            }
            // Update EQ display enabled state
            eqDisplay->setEQEnabled(eqEnabled);
            // Update visibility based on current tab
            bool eqTabVisible = (subTabBar.getCurrentTabIndex() == 1);
            eqDisplay->setVisible(eqTabVisible);
            if (eqTabVisible)
                layoutEqTab();
        }
        else
        {
            eqDisplay.reset();      // it would go on showing an output that is gone
            eqDisplayTree = {};
            for (int i = 0; i < numEqBands; ++i)
                updateEqBandAppearance(i);
        }

        isLoadingParameters = false;
        updateApplyToArrayEnabledState();
        updateMapVisibilityButtonState();
        updateOutputOnButtonState();
        updateArrayLinkIndicators();
        updateArrayColours();
    }

    void saveOutputParam(const juce::Identifier& paramId, const juce::var& value)
    {
        if (isLoadingParameters) return;
        // Routes through the array-bypass gate: Ctrl/Cmd limits the edit to
        // this output, otherwise normal array propagation applies.
        // isSelfWriting stops valueTreePropertyChanged from scheduling a full
        // loadChannelParameters for our own (synchronous) write, including the
        // array-propagated member writes — one reload per drag event floods
        // the message queue.
        const juce::ScopedValueSetter<bool> selfWriteScope(isSelfWriting, true);
        parameters.getValueTreeState().beginEditStep("Output " + juce::String(currentChannel) + " " + paramId.toString());
        parameters.getArrayEdit().write(channelSlot(), paramId, value);
    }

    void saveEqBandParam(int bandIndex, const juce::Identifier& paramId, const juce::var& value)
    {
        if (isLoadingParameters) return;
        const juce::ScopedValueSetter<bool> selfWriteScope(isSelfWriting, true);
        parameters.getValueTreeState().beginEditStep("Output " + juce::String(currentChannel) + " EQ");
        parameters.getArrayEdit().writeEQ(channelSlot(), bandIndex, paramId, value);
    }

    /** Pushes one EQ band's stored state onto its toggle, shape box, sliders,
        dials and value labels. Reads the ValueTree rather than trusting a
        caller-supplied value so array-relative writes are reflected exactly.
        Runs under isLoadingParameters so the controls' own change callbacks
        don't write straight back.
    */
    void refreshEqBandControls(int bandIndex)
    {
        if (bandIndex < 0 || bandIndex >= numEqBands || currentChannel <= 0)
            return;

        auto eqTree = parameters.getValueTreeState().getOutputEQSection(channelSlot());
        if (!eqTree.isValid()) return;

        auto band = eqTree.getChild(bandIndex);
        if (!band.isValid()) return;

        const juce::ScopedValueSetter<bool> loadScope(isLoadingParameters, true);

        int shape = band.getProperty(WFSParameterIDs::eqShape, 0);
        bool bandOn = (shape != 0);
        eqBandToggle[bandIndex].setToggleState(bandOn, juce::dontSendNotification);

        // Combobox: only update when band is on (preserve user's selection when off)
        if (bandOn)
            eqBandShapeSelector[bandIndex].setSelectedId(shape, juce::dontSendNotification);

        int freq = band.getProperty(WFSParameterIDs::eqFrequency, 1000);
        float freqSlider = std::log10(freq / 20.0f) / 3.0f;
        eqBandFreqSlider[bandIndex].setValue(juce::jlimit(0.0f, 1.0f, freqSlider));
        eqBandFreqValueLabel[bandIndex].setText(formatFrequency(freq), juce::dontSendNotification);

        float gain = band.getProperty(WFSParameterIDs::eqGain, 0.0f);
        eqBandGainDial[bandIndex].setValue((gain + 24.0f) / 48.0f);
        eqBandGainValueLabel[bandIndex].setText(juce::String(gain, 1) + " dB", juce::dontSendNotification);

        float q = band.getProperty(WFSParameterIDs::eqQ, 0.7f);
        float qSlider = std::log((q - 0.1f) / 0.099f + 1.0f) / std::log(100.0f);
        eqBandQDial[bandIndex].setValue(juce::jlimit(0.0f, 1.0f, qSlider));
        eqBandQValueLabel[bandIndex].setText(juce::String(q, 2), juce::dontSendNotification);

        updateEqBandAppearance(bandIndex);
    }

    juce::String formatFrequency(int freq)
    {
        if (freq >= 1000)
            return juce::String(freq / 1000.0f, 1) + " kHz";
        else
            return juce::String(freq) + " Hz";
    }

    void updateArrayParameter()
    {
        updateApplyToArrayEnabledState();
        updateMapVisibilityButtonState();
        updateArrayLinkIndicators();
        saveOutputParam(WFSParameterIDs::outputArray, arraySelector.getSelectedId() - 1);
        // AFTER the write, not before: the channel button's colour provider reads
        // outputArray back out of the tree, so colouring first would repaint the
        // button from the value we are about to replace — leaving the button on the
        // old array's colour beside a combobox already showing the new one.
        updateArrayColours();
    }

    /** Repaints the Array selector and the channel button in the current output's
        array colour ("Single" clears both back to the theme), and the tiles of the
        channel picker when it is open.

        Called from BOTH edit paths on purpose: saveOutputParam writes under the
        isSelfWriting gate, which suppresses the listener reload, so the tab's own
        combobox edit would otherwise not refresh its own tint. External writes
        (OSC, MCP, the Array Helper, a project load, undo) arrive through
        valueTreePropertyChanged -> loadChannelParameters, which also lands here;
        that path is for the current output only, so an array given to any OTHER
        output refreshes the picker through scheduleChannelColourRefresh().
        "Apply to array" is NOT among them: outputArray is not an array-linked
        parameter (WFSValueTreeState::isArrayLinkedParameter), so no other output
        can ever reassign this one's array.
    */
    void updateArrayColours()
    {
        WfsColouredCombo::applyTint(arraySelector, arraySelector.getSelectedId() - 1);
        channelSelector.refreshChannelColours();
    }

    /** One recolouring of the channel picker for a whole burst of array changes
        (the Wizard of OutZ and a project load write outputArray once per output). */
    void scheduleChannelColourRefresh()
    {
        if (channelColourRefreshPending)
            return;

        channelColourRefreshPending = true;
        juce::MessageManager::callAsync([safe = juce::Component::SafePointer<OutputsTab>(this)]()
        {
            if (safe == nullptr)
                return;
            safe->channelColourRefreshPending = false;
            safe->channelSelector.refreshChannelColours();
        });
    }

    void updateApplyToArrayParameter()
    {
        updateArrayLinkIndicators();
        saveOutputParam(WFSParameterIDs::outputApplyToArray, applyToArraySelector.getSelectedId() - 1);
    }

    void updateApplyToArrayEnabledState()
    {
        bool isPartOfArray = arraySelector.getSelectedId() > 1;
        applyToArraySelector.setEnabled(isPartOfArray);
        applyToArrayLabel.setAlpha(isPartOfArray ? 1.0f : 0.5f);
        updateArrayMuteButtonState();
    }

    /** Array of the selected output (1-10), or 0 for Single. */
    int getSelectedOutputArray() const { return arraySelector.getSelectedId() - 1; }

    void toggleArrayMute()
    {
        const int array = getSelectedOutputArray();
        if (! ArrayMuteState::isValidArray(array))
            return;

        auto& mutes = parameters.getValueTreeState().getArrayMutes();
        const bool mute = ! mutes.isMuted(array);
        mutes.setMuted(array, mute);   // arrayMuteChanged() refreshes the button

        showStatusMessage(LocalizationManager::getInstance().get(
            mute ? "outputs.messages.arrayMuted" : "outputs.messages.arrayUnmuted",
            {{"array", juce::String(array)}}));
        TTSManager::getInstance().announceValueChange("Array " + juce::String(array),
                                                      mute ? "Muted" : "Unmuted");
    }

    void updateArrayMuteButtonState()
    {
        const int array = getSelectedOutputArray();
        const bool isPartOfArray = ArrayMuteState::isValidArray(array);
        const bool muted = isPartOfArray && parameters.getValueTreeState().getArrayMutes().isMuted(array);
        arrayMuteButton.setEnabled(isPartOfArray);
        arrayMuteButton.setToggleState(muted, juce::dontSendNotification);
        arrayMuteButton.setButtonText(muted ? LOC("outputs.buttons.arrayMuted")
                                            : LOC("outputs.buttons.muteArray"));
    }

    /** ArrayMuteState::Listener — any source (this tab, the tablet, a load). */
    void arrayMuteChanged(int, bool) override { updateArrayMuteButtonState(); }

    void toggleMapVisibility()
    {
        bool isPartOfArray = arraySelector.getSelectedId() > 1;

        if (isPartOfArray)
        {
            // Toggle array visibility for all outputs in the same array
            int array = arraySelector.getSelectedId() - 1;

            // Get current visibility state
            auto currentVal = parameters.getOutputParam(channelSlot(), "outputArrayMapVisible");
            bool currentlyVisible = currentVal.isVoid() || static_cast<int>(currentVal) != 0;
            bool newVisible = !currentlyVisible;

            // Apply to all outputs in this array
            int numOutputs = parameters.getNumOutputChannels();
            for (int i = 0; i < numOutputs; ++i)
            {
                int outputArray = static_cast<int>(parameters.getOutputParam(i, "outputArray"));
                if (outputArray == array)
                {
                    parameters.setOutputParam(i, "outputArrayMapVisible", newVisible ? 1 : 0);
                }
            }

            updateMapVisibilityButtonState();
        }
        else
        {
            // Toggle individual speaker visibility
            auto currentVal = parameters.getOutputParam(channelSlot(), "outputMapVisible");
            bool currentlyVisible = currentVal.isVoid() || static_cast<int>(currentVal) != 0;
            bool newVisible = !currentlyVisible;

            saveOutputParam(WFSParameterIDs::outputMapVisible, newVisible ? 1 : 0);
            updateMapVisibilityButtonState();
        }
    }

    void updateMapVisibilityButtonState()
    {
        bool isPartOfArray = arraySelector.getSelectedId() > 1;

        if (isPartOfArray)
        {
            auto val = parameters.getOutputParam(channelSlot(), "outputArrayMapVisible");
            bool visible = val.isVoid() || static_cast<int>(val) != 0;
            mapVisibilityButton.setButtonText(visible ? LOC("outputs.buttons.arrayVisible") : LOC("outputs.buttons.arrayHidden"));
        }
        else
        {
            auto val = parameters.getOutputParam(channelSlot(), "outputMapVisible");
            bool visible = val.isVoid() || static_cast<int>(val) != 0;
            mapVisibilityButton.setButtonText(visible ? LOC("outputs.buttons.speakerVisible") : LOC("outputs.buttons.speakerHidden"));
        }
    }

    /** Lit, and saying so, while the output is switched off for the show. */
    void updateOutputOnButtonState()
    {
        const bool on = parameters.getValueTreeState().isOutputEnabled(channelSlot());
        outputOnButton.setToggleState(! on, juce::dontSendNotification);
        outputOnButton.setButtonText(on ? LOC("outputs.buttons.outputOn") : LOC("outputs.buttons.outputOff"));
    }

    // ==================== TEXT EDITOR LISTENER ====================

    void textEditorReturnKeyPressed(juce::TextEditor& editor) override
    {
        editor.giveAwayKeyboardFocus();
        grabKeyboardFocus();  // Grab focus back so keyboard shortcuts work
    }

    void textEditorEscapeKeyPressed(juce::TextEditor& editor) override
    {
        // Revert to stored value and release focus. The edit is forgotten
        // first, so the focus loss that follows writes nothing.
        typedEdits.forget(editor);
        if (&editor == &nameEditor)
            editor.setText(parameters.getOutputParam(channelSlot(), "outputName").toString(), false);
        else if (&editor == &posXEditor || &editor == &posYEditor || &editor == &posZEditor)
            updatePositionLabelsAndValues();  // Restores display-coordinate values for current mode
        else if (&editor == &hParallaxEditor)
            editor.setText(juce::String((float)parameters.getOutputParam(channelSlot(), "outputHparallax"), 2), false);
        else if (&editor == &vParallaxEditor)
            editor.setText(juce::String((float)parameters.getOutputParam(channelSlot(), "outputVparallax"), 2), false);

        editor.giveAwayKeyboardFocus();
        grabKeyboardFocus();  // Grab focus back so keyboard shortcuts work
    }

    void textEditorFocusLost(juce::TextEditor& editor) override
    {
        if (isLoadingParameters) return;

        // Save text editor values to parameters
        if (&editor == &nameEditor)
            saveOutputParam(WFSParameterIDs::outputName, nameEditor.getText());
        else if (&editor == &posXEditor || &editor == &posYEditor || &editor == &posZEditor)
        {
            if (! typedEdits.take(editor))
                return;   // clicked in and out: nothing typed, nothing rounded through the display

            // The stored position in this mode's display terms, with the one
            // axis typed into replaced (re-audit F8).
            const int slot = channelSlot();
            int mode = static_cast<int>(parameters.getOutputParam(slot, "outputCoordinateMode"));
            auto coordMode = static_cast<WFSCoordinates::Mode>(mode);
            float v[3];
            WFSCoordinates::cartesianToDisplay(coordMode,
                static_cast<float>(parameters.getOutputParam(slot, "outputPositionX")),
                static_cast<float>(parameters.getOutputParam(slot, "outputPositionY")),
                static_cast<float>(parameters.getOutputParam(slot, "outputPositionZ")),
                v[0], v[1], v[2]);

            const auto typed = TypedTextField::parse(editor.getText());
            if (! typed)
            {
                updatePositionLabelsAndValues();   // no number: show the stored position again
                return;
            }
            v[&editor == &posXEditor ? 0 : (&editor == &posYEditor ? 1 : 2)] = *typed;
            auto cart = WFSCoordinates::displayToCartesian(coordMode, v[0], v[1], v[2]);

            // Save Cartesian values
            saveOutputParam(WFSParameterIDs::outputPositionX, cart.x);
            saveOutputParam(WFSParameterIDs::outputPositionY, cart.y);
            saveOutputParam(WFSParameterIDs::outputPositionZ, cart.z);

            // Update display with values (converted back to display coords)
            updatePositionLabelsAndValues();
        }
        else if (&editor == &hParallaxEditor || &editor == &vParallaxEditor)
        {
            if (! typedEdits.take(editor))
                return;

            const bool isH = &editor == &hParallaxEditor;
            const float stored = static_cast<float>(parameters.getOutputParam(channelSlot(),
                                                                             isH ? "outputHparallax" : "outputVparallax"));
            const auto typed = TypedTextField::read(editor, juce::String(stored, 2));
            if (! typed)
                return;

            const float value = isH ? juce::jlimit(WFSParameterDefaults::outputHparallaxMin, WFSParameterDefaults::outputHparallaxMax, *typed)
                                    : juce::jlimit(WFSParameterDefaults::outputVparallaxMin, WFSParameterDefaults::outputVparallaxMax, *typed);
            saveOutputParam(isH ? WFSParameterIDs::outputHparallax : WFSParameterIDs::outputVparallax, value);
            editor.setText(juce::String(value, 2), false);
        }
    }

    // ==================== LABEL LISTENER ====================

    void editorShown (juce::Label* label, juce::TextEditor& editor) override
    {
        labelTextBeforeEdit = label->getText();

        // The label names the sign with a word ("Latency" / "Delay"); the
        // field opens on the signed number instead, negative for a latency,
        // so editing it cannot flip one into the other
        if (label == &delayLatencyValueLabel)
        {
            editor.setText (juce::String (static_cast<float> (parameters.getOutputParam (channelSlot(), "outputDelayLatency")), 1), false);
            editor.selectAll();
        }

        for (auto& col : outputParamCircuits)
            if (std::find (col.begin(), col.end(), label) != col.end())
            {
                editor.addKeyListener (&circuitTabHandler);
                break;
            }
    }

    void labelTextChanged(juce::Label* label) override
    {
        if (isLoadingParameters) return;

        juce::String text = label->getText();

        // Read as the label shows it (TypedValue): units ignored, "2.5 kHz" is
        // 2500. Text with no number in it puts the label back.
        const auto typed = TypedValue::number (text);
        if (! typed.has_value())
        {
            label->setText (labelTextBeforeEdit, juce::dontSendNotification);
            return;
        }
        float value = *typed;

        if (label == &attenuationValueLabel)
        {
            // Attenuation: -92 to 0 dB, need to convert to 0-1 slider value
            // Using inverse of: dB = 20 * log10(10^(-92/20) + ((1 - 10^(-92/20)) * v^2))
            float dB = juce::jlimit(-92.0f, 0.0f, value);
            float minLinear = std::pow(10.0f, -92.0f / 20.0f);
            float targetLinear = std::pow(10.0f, dB / 20.0f);
            float v = std::sqrt((targetLinear - minLinear) / (1.0f - minLinear));
            attenuationSlider.setValue(juce::jlimit(0.0f, 1.0f, v));
            // Force label update
            attenuationValueLabel.setText(juce::String(dB, 1) + " dB", juce::dontSendNotification);
        }
        else if (label == &delayLatencyValueLabel)
        {
            // Delay/Latency: -100 to 100 ms, maps to slider -1 to 1
            float ms = juce::jlimit(-100.0f, 100.0f, value);
            delayLatencySlider.setValue(ms / 100.0f);
            // Force label update
            juce::String labelText = (ms < 0) ? LOC("outputs.labels.latency") : LOC("outputs.labels.delay");
            delayLatencyValueLabel.setText(labelText + " " + juce::String(std::abs(ms), 1) + " " + LOC("outputs.units.ms"), juce::dontSendNotification);
        }
        else if (label == &distanceAttenValueLabel)
        {
            // Distance Attenuation: 0% to 200%, slider -1 to 1
            int percent = juce::jlimit(0, 200, static_cast<int>(value));
            distanceAttenSlider.setValue((percent / 100.0f) - 1.0f);
            // Force label update
            distanceAttenValueLabel.setText(juce::String(percent) + " %", juce::dontSendNotification);
        }
        else if (label == &orientationValueLabel)
        {
            // Orientation: -180 to 180 degrees (dial normalizes automatically)
            int degrees = static_cast<int>(value);
            while (degrees > 180) degrees -= 360;
            while (degrees < -179) degrees += 360;
            directionalDial.setOrientation(static_cast<float>(degrees));
            // Force label update (unit label is separate)
            orientationValueLabel.setText(juce::String(degrees), juce::dontSendNotification);
        }
        else if (label == &angleOnValueLabel)
        {
            // Angle On: 1-180°, slider 0-1 maps to 1-180
            int degrees = juce::jlimit(1, 180, static_cast<int>(value));
            angleOnSlider.setValue((degrees - 1.0f) / 179.0f);
            // Force label update
            angleOnValueLabel.setText(juce::String(degrees) + juce::String::fromUTF8("°"), juce::dontSendNotification);
        }
        else if (label == &angleOffValueLabel)
        {
            // Angle Off: 0-179°, slider 0-1 maps to 0-179
            int degrees = juce::jlimit(0, 179, static_cast<int>(value));
            angleOffSlider.setValue(degrees / 179.0f);
            // Force label update
            angleOffValueLabel.setText(juce::String(degrees) + juce::String::fromUTF8("°"), juce::dontSendNotification);
        }
        else if (label == &pitchValueLabel)
        {
            // Pitch: -90 to 90°, slider -1 to 1
            int degrees = juce::jlimit(-90, 90, static_cast<int>(value));
            pitchSlider.setValue(degrees / 90.0f);
            // Force label update
            pitchValueLabel.setText(juce::String(degrees) + juce::String::fromUTF8("°"), juce::dontSendNotification);
        }
        else if (label == &hfDampingValueLabel)
        {
            // HF Damping: -6 to 0 dB/m, slider 0-1 maps to -6 to 0
            float dBm = juce::jlimit(-6.0f, 0.0f, value);
            hfDampingSlider.setValue((dBm + 6.0f) / 6.0f);
            // Force label update
            hfDampingValueLabel.setText(juce::String(dBm, 1) + " dB/m", juce::dontSendNotification);
        }
        // EQ band labels
        else
        {
            for (int i = 0; i < numEqBands; ++i)
            {
                if (label == &eqBandFreqValueLabel[i])
                {
                    int freq = juce::jlimit(20, 20000, static_cast<int>(value));
                    float v = std::log10(freq / 20.0f) / 3.0f;
                    parameters.getValueTreeState().beginUndoTransaction ("Output EQ Freq Band " + juce::String(i + 1));
                    eqBandFreqSlider[i].setValue(juce::jlimit(0.0f, 1.0f, v));
                    eqBandFreqValueLabel[i].setText(formatFrequency(freq), juce::dontSendNotification);
                    break;
                }
                else if (label == &eqBandGainValueLabel[i])
                {
                    float gain = juce::jlimit(-24.0f, 24.0f, value);
                    float v = (gain + 24.0f) / 48.0f;
                    parameters.getValueTreeState().beginUndoTransaction ("Output EQ Gain Band " + juce::String(i + 1));
                    eqBandGainDial[i].setValue(juce::jlimit(0.0f, 1.0f, v));
                    eqBandGainValueLabel[i].setText(juce::String(gain, 1) + " dB", juce::dontSendNotification);
                    break;
                }
                else if (label == &eqBandQValueLabel[i])
                {
                    float q = juce::jlimit(0.1f, 10.0f, value);
                    float v = std::log((q - 0.1f) / 0.099f + 1.0f) / std::log(100.0f);
                    parameters.getValueTreeState().beginUndoTransaction ("Output EQ Q Band " + juce::String(i + 1));
                    eqBandQDial[i].setValue(juce::jlimit(0.0f, 1.0f, v));
                    eqBandQValueLabel[i].setText(juce::String(q, 2), juce::dontSendNotification);
                    break;
                }
            }
        }
    }

    // ==================== STORE/RELOAD METHODS ====================

    void showStatusMessage(const juce::String& message)
    {
        if (statusBar != nullptr)
            statusBar->showTemporaryMessage(message, 3000);
    }

    void storeOutputConfiguration()
    {
        auto& fileManager = parameters.getFileManager();
        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("outputs.messages.selectFolderFirst"));
            return;
        }
        StoreGuard::storeOrAsk (*this, fileManager, [this, &fileManager]
        {
            if (fileManager.saveOutputConfig())
                showStatusMessage(LOC("outputs.messages.configSaved"));
            else
                showStatusMessage(LOC("outputs.messages.error").replace("{error}", fileManager.getLastError()));
        });
    }

    void reloadOutputConfiguration()
    {
        auto& fileManager = parameters.getFileManager();
        if (!fileManager.hasValidProjectFolder())
        {
            showStatusMessage(LOC("outputs.messages.selectFolderFirst"));
            return;
        }
        if (fileManager.loadOutputConfig())
        {
            loadChannelParameters(currentChannel);
            showStatusMessage(LOC("outputs.messages.configLoaded"));

            // Trigger DSP recalculation via callback to MainComponent
            if (onConfigReloaded)
                onConfigReloaded();
        }
        else
            showStatusMessage(LOC("outputs.messages.error").replace("{error}", fileManager.getLastError()));
    }

    void reloadOutputConfigBackup()
    {
        auto& fileManager = parameters.getFileManager();
        if (fileManager.loadOutputConfigBackup(0))
        {
            loadChannelParameters(currentChannel);
            showStatusMessage(LOC("outputs.messages.backupLoaded"));

            // Trigger DSP recalculation via callback to MainComponent
            if (onConfigReloaded)
                onConfigReloaded();
        }
        else
            showStatusMessage(LOC("outputs.messages.error").replace("{error}", fileManager.getLastError()));
    }

    void importOutputConfiguration()
    {
        auto chooser = std::make_shared<juce::FileChooser>(LOC("outputs.dialogs.import"),
            AppSettings::getLastFolder("lastXmlFolder"),
            "*.xml");
        auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

        chooser->launchAsync(chooserFlags, [this, chooser](const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (result.existsAsFile())
            {
                AppSettings::setLastFolder("lastXmlFolder", result.getParentDirectory());
                auto& fileManager = parameters.getFileManager();
                if (fileManager.importOutputConfig(result))
                {
                    loadChannelParameters(currentChannel);
                    showStatusMessage(LOC("outputs.messages.configImported"));

                    // Trigger DSP recalculation via callback to MainComponent
                    if (onConfigReloaded)
                        onConfigReloaded();
                }
                else
                    showStatusMessage(LOC("outputs.messages.error").replace("{error}", fileManager.getLastError()));
            }
        });
    }

    void exportOutputConfiguration()
    {
        auto chooser = std::make_shared<juce::FileChooser>(LOC("outputs.dialogs.export"),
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
                    if (fileManager.exportOutputConfig(file))
                        showStatusMessage(LOC("outputs.messages.configExported"));
                    else
                        showStatusMessage(LOC("outputs.messages.error").replace("{error}", fileManager.getLastError()));
                });
            }
        });
    }

    void openArrayPositionHelper()
    {
        if (arrayHelperWindow == nullptr)
            arrayHelperWindow = std::make_unique<OutputArrayHelperWindow>(parameters);
        else
            arrayHelperWindow->refreshOutputChannels();  // Reflect channel-count edits since last open

        arrayHelperWindow->setVisible(true);
        arrayHelperWindow->toFront(true);

        if (onArrayHelperOpened)
            onArrayHelperOpened();
    }

    void openSystemImport()
    {
        if (systemImportWindow == nullptr)
            systemImportWindow = std::make_unique<SystemImportWindow>(parameters, [this](int total)
            {
                if (onOutputsNeeded)
                    onOutputsNeeded(total);
            });
        systemImportWindow->open();
    }

    //==============================================================================
    // Status bar helper methods

    void setupHelpText()
    {
        // Based on WFS-UI_output.csv help text column
        helpTextMap[&channelSelector] = LOC("outputs.help.channelSelector");
        helpTextMap[&nameEditor] = LOC("outputs.help.nameEditor");
        helpTextMap[&arraySelector] = LOC("outputs.help.arraySelector");
        helpTextMap[&applyToArraySelector] = LOC("outputs.help.applyToArray");
        helpTextMap[&attenuationSlider] = LOC("outputs.help.attenuation");
        helpTextMap[&delayLatencySlider] = LOC("outputs.help.delayLatency");
        helpTextMap[&minLatencyEnableButton] = LOC("outputs.help.minLatency");
        helpTextMap[&liveSourceEnableButton] = LOC("outputs.help.liveSource");
        helpTextMap[&floorReflectionsEnableButton] = LOC("outputs.help.floorReflections");
        helpTextMap[&distanceAttenSlider] = LOC("outputs.help.distanceAtten");
        helpTextMap[&hParallaxEditor] = LOC("outputs.help.hParallax");
        helpTextMap[&vParallaxEditor] = LOC("outputs.help.vParallax");
        helpTextMap[&coordModeSelector] = LOC("outputs.help.coordMode");
        // Position help text set dynamically in updatePositionLabelsAndValues()
        helpTextMap[&directionalDial] = LOC("outputs.help.directional");
        helpTextMap[&angleOnSlider] = LOC("outputs.help.angleOn");
        helpTextMap[&angleOffSlider] = LOC("outputs.help.angleOff");
        helpTextMap[&pitchSlider] = LOC("outputs.help.pitch");
        helpTextMap[&hfDampingSlider] = LOC("outputs.help.hfDamping");
        helpTextMap[&arrayPositionHelperButton] = LOC("outputs.help.wizardOfOutZ");
        helpTextMap[&systemImportButton] = LOC("outputs.help.systemImport");
        helpTextMap[&outputHelpButton] = LOC("help.outputs.title");
        helpTextMap[&parallaxHelpButton] = LOC("help.parallax.title");
        helpTextMap[&tuningHelpButton] = LOC("help.tuning.title");
        helpTextMap[&advancedHelpButton] = LOC("help.outputAdvanced.title");
        helpTextMap[&mapVisibilityButton] = LOC("outputs.help.mapVisibility");
        helpTextMap[&arrayMuteButton] = LOC("outputs.help.arrayMute");
        helpTextMap[&outputOnButton] = LOC("outputs.help.outputOn");
        // EQ controls
        helpTextMap[&eqEnableButton] = LOC("outputs.help.eqEnable");
        helpTextMap[&eqFlattenButton] = LOC("outputs.help.eqFlatten");
        for (int i = 0; i < numEqBands; ++i)
        {
            helpTextMap[&eqBandToggle[i]] = LOC("outputs.help.eqBandToggle").replace("{band}", juce::String(i + 1));
            helpTextMap[&eqBandShapeSelector[i]] = LOC("outputs.help.eqShape").replace("{band}", juce::String(i + 1));
            helpTextMap[&eqBandFreqSlider[i]] = LOC("outputs.help.eqFreq").replace("{band}", juce::String(i + 1));
            helpTextMap[&eqBandGainDial[i]] = LOC("outputs.help.eqGain").replace("{band}", juce::String(i + 1));
            helpTextMap[&eqBandQDial[i]] = LOC("outputs.help.eqQ").replace("{band}", juce::String(i + 1));
            helpTextMap[&eqBandResetButton[i]] = LOC("outputs.help.eqResetBand").replace("{band}", juce::String(i + 1));
        }
        helpTextMap[&storeButton] = LOC("outputs.help.storeConfig");
        helpTextMap[&reloadButton] = LOC("outputs.help.reloadConfig");
        helpTextMap[&reloadBackupButton] = LOC("outputs.help.reloadBackup");
        helpTextMap[&importButton] = LOC("outputs.help.importConfig");
        helpTextMap[&exportButton] = LOC("outputs.help.exportConfig");
    }

    void setupOscMethods()
    {
        // Based on WFS-UI_output.csv OSC path column
        oscMethodMap[&nameEditor] = "/wfs/output/name <ID> <value>";
        oscMethodMap[&arraySelector] = "/wfs/output/array <ID> <value>";
        oscMethodMap[&arrayMuteButton] = "/arrayAdjust/mute <array ID> <0/1>";
        oscMethodMap[&outputOnButton] = "/wfs/output/enabled <ID> <0/1>";
        oscMethodMap[&applyToArraySelector] = "/wfs/output/applyToArray <ID> <value>";
        oscMethodMap[&attenuationSlider] = "/wfs/output/attenuation <ID> <value>";
        oscMethodMap[&delayLatencySlider] = "/wfs/output/delayLatency <ID> <value>";
        oscMethodMap[&minLatencyEnableButton] = "/wfs/output/miniLatencyEnable <ID> <value>";
        oscMethodMap[&liveSourceEnableButton] = "/wfs/output/LSenable <ID> <value>";
        oscMethodMap[&floorReflectionsEnableButton] = "/wfs/output/FRenable <channel> <0/1>";
        oscMethodMap[&distanceAttenSlider] = "/wfs/output/DistanceAttenPercent <ID> <value>";
        oscMethodMap[&hParallaxEditor] = "/wfs/output/Hparallax <ID> <value>";
        oscMethodMap[&vParallaxEditor] = "/wfs/output/Vparallax <ID> <value>";
        oscMethodMap[&posXEditor] = "/wfs/output/positionX <ID> <value>";
        oscMethodMap[&posYEditor] = "/wfs/output/positionY <ID> <value>";
        oscMethodMap[&posZEditor] = "/wfs/output/positionZ <ID> <value>";
        oscMethodMap[&directionalDial] = "/wfs/output/orientation <ID> <value>";
        oscMethodMap[&angleOnSlider] = "/wfs/output/angleOn <ID> <value>";
        oscMethodMap[&angleOffSlider] = "/wfs/output/angleOff <ID> <value>";
        oscMethodMap[&pitchSlider] = "/wfs/output/pitch <ID> <value>";
        oscMethodMap[&hfDampingSlider] = "/wfs/output/HFdamping <ID> <value>";
    }

    void setupMouseListeners()
    {
        // Enable mouse enter/exit events for all components with help text
        for (auto& pair : helpTextMap)
        {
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
                const auto& helpText = helpTextMap[component];
                statusBar->setHelpText(helpText);
                if (oscMethodMap.find(component) != oscMethodMap.end())
                    statusBar->setOscMethod(oscMethodMap[component]);

                // TTS: Announce parameter name and current value for accessibility
                juce::String paramName = TTSManager::extractParameterName(helpText);
                juce::String currentValue = TTSManager::getComponentValue(component);
                TTSManager::getInstance().onComponentEnter(paramName, currentValue, helpText);
                return;
            }
            component = component->getParentComponent();
        }
    }

    void mouseExit(const juce::MouseEvent&) override
    {
        if (statusBar != nullptr)
            statusBar->clearText();

        // TTS: Cancel any pending announcements
        TTSManager::getInstance().onComponentExit();
    }

    // ==================== VALUETREE LISTENER ====================

    void valueTreePropertyChanged(juce::ValueTree& tree, const juce::Identifier& property) override
    {
        // Check if output channel count changed (stored in IO tree)
        if (tree == ioTree && property == WFSParameterIDs::outputChannels)
        {
            channelSelector.setChannelIds(liveOutputNumbers());   // moves off an output that is gone
        }

        // An array given to any output, not only the current one, recolours its tile
        // in the channel picker, which stays open beside the Wizard of OutZ
        if (property == WFSParameterIDs::outputArray)
            scheduleChannelColourRefresh();

        // Check if this is a parameter change for the current channel (e.g., from OSC)
        // Skip if we're already loading parameters (avoid recursion) or if this
        // tab made the write itself (its controls are already up to date).
        if (!isLoadingParameters && !isSelfWriting)
        {
            // Find if this tree belongs to the current channel's Output tree
            juce::ValueTree parent = tree;
            while (parent.isValid())
            {
                if (parent.getType() == WFSParameterIDs::Output)
                {
                    int channelId = parent.getProperty(WFSParameterIDs::id, -1);
                    if (channelId == currentChannel)
                    {
                        // This is a parameter change for the current channel -
                        // refresh the UI. Coalesced: high-rate external writes
                        // (OSC ramps, arrayAdjust) must not queue one full
                        // reload per write.
                        if (!channelReloadPending)
                        {
                            channelReloadPending = true;
                            juce::MessageManager::callAsync([this]()
                            {
                                channelReloadPending = false;
                                if (currentChannel > 0)
                                    loadChannelParameters(currentChannel);
                            });
                        }
                    }
                    break;
                }
                parent = parent.getParent();
            }
        }
    }

    void valueTreeChildAdded(juce::ValueTree&, juce::ValueTree&) override {}
    void valueTreeChildRemoved(juce::ValueTree&, juce::ValueTree&, int) override {}
    void valueTreeChildOrderChanged(juce::ValueTree&, int, int) override {}
    void valueTreeParentChanged(juce::ValueTree&) override {}

    // ==================== MEMBER VARIABLES ====================

    WfsParameters& parameters;
    juce::ValueTree outputsTree;
    juce::ValueTree configTree;
    juce::ValueTree ioTree;
    juce::ValueTree binauralTree;
    bool isLoadingParameters = false;
    juce::String labelTextBeforeEdit;      // what a value label showed when its editor opened
    bool isSelfWriting = false;         // True while this tab writes the tree itself (controls already up to date, skip reload)
    bool channelReloadPending = false;  // At most one queued loadChannelParameters at a time (external writes are coalesced)
    bool channelColourRefreshPending = false;  // At most one queued recolouring of the channel picker
    StatusBar* statusBar = nullptr;
    std::map<juce::Component*, juce::String> helpTextMap;
    std::map<juce::Component*, juce::String> oscMethodMap;
    int currentChannel = 1;             // the output's permanent number, not its place in the list

    int slotOf(int number) const { return parameters.getValueTreeState().getSlotForOutputNumber(number); }
    int channelSlot() const      { return slotOf(currentChannel); }

    std::vector<int> liveOutputNumbers() const
    {
        std::vector<int> numbers;
        for (int slot = 0; slot < parameters.getNumOutputChannels(); ++slot)
            numbers.push_back(parameters.getValueTreeState().getOutputChannelNumber(slot));
        return numbers;
    }

    int headerHeight = 60;
    int footerHeight = 50;
    int columnDividerX = 0;
    juce::Rectangle<int> subTabContentArea;
    float layoutScale = 1.0f;  // Proportional scaling factor (1.0 = 1080p reference)

    /** Scale a reference pixel value by layoutScale with a 65% minimum floor */
    int scaled(int ref) const { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * layoutScale)); }

    // Which numeric fields were typed into (re-audit F8). Declared before the
    // editors it listens to, so it outlives them.
    TypedTextField::EditTracker typedEdits;

    // Header components
    ChannelSelectorButton channelSelector { "Output" };
    juce::Label nameLabel;
    juce::TextEditor nameEditor;
    juce::Label arrayLabel;
    juce::ComboBox arraySelector;
    juce::TextButton arrayMuteButton;
    juce::WeakReference<ArrayMuteState> arrayMuteState;
    juce::Label applyToArrayLabel;
    juce::ComboBox applyToArraySelector;
    juce::TextButton mapVisibilityButton;
    juce::TextButton outputOnButton;
    juce::TextButton levelMeterButton;

    // Sub-tab bar
    juce::TabbedButtonBar subTabBar { juce::TabbedButtonBar::TabsAtTop };

    // Output Properties tab components
    juce::Label attenuationLabel;
    WfsStandardSlider attenuationSlider;
    juce::Label attenuationValueLabel;
    juce::Label delayLatencyLabel;
    WfsBidirectionalSlider delayLatencySlider;
    juce::Label delayLatencyValueLabel;
    juce::TextButton minLatencyEnableButton;
    juce::TextButton liveSourceEnableButton;
    juce::TextButton floorReflectionsEnableButton;
    juce::Label distanceAttenLabel;
    WfsBidirectionalSlider distanceAttenSlider;
    juce::Label distanceAttenValueLabel;
    juce::Label hParallaxLabel;
    juce::TextEditor hParallaxEditor;
    juce::Label hParallaxUnitLabel;
    juce::Label vParallaxLabel;
    juce::TextEditor vParallaxEditor;
    juce::Label vParallaxUnitLabel;

    // Position tab components
    juce::Label coordModeLabel;
    juce::ComboBox coordModeSelector;
    juce::Label posXLabel;
    juce::TextEditor posXEditor;
    juce::Label posXUnitLabel;
    juce::Label posYLabel;
    juce::TextEditor posYEditor;
    juce::Label posYUnitLabel;
    juce::Label posZLabel;
    juce::TextEditor posZEditor;
    juce::Label posZUnitLabel;
    juce::Label orientationLabel;
    WfsDirectionalDial directionalDial;
    juce::Label orientationValueLabel;
    juce::Label orientationUnitLabel;
    juce::Label angleOnLabel;
    WfsWidthExpansionSlider angleOnSlider;
    juce::Label angleOnValueLabel;
    juce::Label angleOffLabel;
    WfsWidthExpansionSlider angleOffSlider;
    juce::Label angleOffValueLabel;
    juce::Label pitchLabel;
    WfsBidirectionalSlider pitchSlider;
    juce::Label pitchValueLabel;
    juce::Label hfDampingLabel;
    WfsStandardSlider hfDampingSlider;
    juce::Label hfDampingValueLabel;
    juce::TextButton arrayPositionHelperButton;
    juce::TextButton systemImportButton;

    // EQ tab components
    static constexpr int numEqBands = 6;

    // Global EQ Enable + Flatten
    juce::TextButton eqEnableButton;
    LongPressButton eqFlattenButton;

    // 6 EQ Bands - each with Toggle, Shape, Frequency, Gain, Q, Reset
    juce::Label eqBandLabel[numEqBands];
    EQBandToggle eqBandToggle[numEqBands];
    juce::ComboBox eqBandShapeSelector[numEqBands];
    LongPressButton eqBandResetButton[numEqBands];
    juce::Label eqBandFreqLabel[numEqBands];
    WfsStandardSlider eqBandFreqSlider[numEqBands];
    juce::Label eqBandFreqValueLabel[numEqBands];
    juce::Label eqBandGainLabel[numEqBands];
    WfsBasicDial eqBandGainDial[numEqBands];
    juce::Label eqBandGainValueLabel[numEqBands];
    juce::Label eqBandQLabel[numEqBands];
    WfsBasicDial eqBandQDial[numEqBands];
    juce::Label eqBandQValueLabel[numEqBands];

    // EQ Display Component
    std::unique_ptr<EQDisplayComponent> eqDisplay;
    juce::ValueTree eqDisplayTree;  // the EQ node the display is bound to

    // Array link indicators - colored dots showing parameter is linked across array
    ArrayLinkIndicator attenuationIndicator;
    ArrayLinkIndicator delayLatencyIndicator;
    ArrayLinkIndicator minLatencyIndicator;
    ArrayLinkIndicator liveSourceIndicator;
    ArrayLinkIndicator floorReflectionsIndicator;
    ArrayLinkIndicator distanceAttenIndicator;
    ArrayLinkIndicator hParallaxIndicator;
    ArrayLinkIndicator vParallaxIndicator;
    ArrayLinkIndicator orientationIndicator;
    ArrayLinkIndicator angleOnIndicator;
    ArrayLinkIndicator angleOffIndicator;
    ArrayLinkIndicator pitchIndicator;
    ArrayLinkIndicator hfDampingIndicator;
    ArrayLinkIndicator eqIndicator;  // Single indicator for all EQ parameters

    // Footer buttons
    LongPressButton storeButton;
    LongPressButton reloadButton;
    LongPressButton reloadBackupButton;
    LongPressButton importButton;
    LongPressButton exportButton;

    // Array Position Helper window
    std::unique_ptr<OutputArrayHelperWindow> arrayHelperWindow;
    std::unique_ptr<SystemImportWindow> systemImportWindow;

    // Output Parameters tab circuits for Tab navigation (one loop per column)
    std::vector<std::vector<juce::Component*>> outputParamCircuits;

    // KeyListener that intercepts Tab from Label TextEditors to navigate the circuit.
    // Labels override createKeyboardFocusTraverser() unconditionally, so the normal
    // ColumnCircuitTraverser is never reached from inside a Label's editor.  This
    // handler hides the current editor (committing the value and exiting modal state)
    // and directly shows/focuses the next circuit member within the same column.
    struct CircuitTabHandler : public juce::KeyListener
    {
        std::vector<std::vector<juce::Component*>>* circuits = nullptr;

        bool keyPressed (const juce::KeyPress& key, juce::Component* originatingComponent) override
        {
            if (circuits == nullptr || ! key.isKeyCode (juce::KeyPress::tabKey))
                return false;

            auto* label = dynamic_cast<juce::Label*> (originatingComponent->getParentComponent());
            if (label == nullptr)
                return false;

            // Find which column this label belongs to
            std::vector<juce::Component*>* col = nullptr;
            int idx = -1;
            for (auto& c : *circuits)
            {
                auto it = std::find (c.begin(), c.end(), static_cast<juce::Component*> (label));
                if (it != c.end())
                {
                    col = &c;
                    idx = (int) std::distance (c.begin(), it);
                    break;
                }
            }
            if (col == nullptr)
                return false;

            bool forward = ! key.getModifiers().isShiftDown();
            int n = (int) col->size();
            int nextIdx = forward ? (idx + 1) % n : (idx + n - 1) % n;

            for (int j = 0; j < n - 1; ++j)
            {
                if ((*col)[(size_t) nextIdx]->isVisible()
                    && (*col)[(size_t) nextIdx]->isEnabled())
                    break;
                nextIdx = forward ? (nextIdx + 1) % n : (nextIdx + n - 1) % n;
            }

            auto* next = (*col)[(size_t) nextIdx];

            // Commit value + exit modal.  Destroys the TextEditor, but JUCE's
            // ComponentPeer uses a WeakReference to detect this safely.
            label->hideEditor (false);

            if (auto* nextLabel = dynamic_cast<juce::Label*> (next))
                nextLabel->showEditor();
            else
                next->grabKeyboardFocus();

            return true;
        }
    } circuitTabHandler;

    HelpCardButton outputHelpButton;
    HelpCard outputHelpCard;
    HelpCardButton parallaxHelpButton;
    ScrollableHelpCard parallaxHelpCard;
    HelpCardButton tuningHelpButton;
    ScrollableHelpCard tuningHelpCard;
    HelpCardButton advancedHelpButton;
    HelpCard advancedHelpCard;

    /** Helper: draw a speaker icon at given position with orientation in degrees */
    static void drawSpeakerIcon(juce::Graphics& g, float cx, float cy, float orientDeg, float size,
                                 juce::Colour fillColour, juce::Colour strokeColour)
    {
        float orientRad = juce::degreesToRadians(orientDeg);
        float dirX = -std::sin(orientRad);
        float dirY = -std::cos(orientRad);
        float perpX = -dirY, perpY = dirX;
        float h = size, bw = size * 0.875f, fw = size * 0.46f;

        float fcx = cx + dirX * h * 0.5f, fcy = cy + dirY * h * 0.5f;
        float bcx = cx - dirX * h * 0.5f, bcy = cy - dirY * h * 0.5f;
        float flx = fcx + perpX * fw * 0.5f, fly = fcy + perpY * fw * 0.5f;
        float frx = fcx - perpX * fw * 0.5f, fry = fcy - perpY * fw * 0.5f;
        float blx = bcx + perpX * bw * 0.5f, bly = bcy + perpY * bw * 0.5f;
        float brx = bcx - perpX * bw * 0.5f, bry = bcy - perpY * bw * 0.5f;

        juce::Path keystone;
        keystone.startNewSubPath(blx, bly);
        keystone.lineTo(flx, fly);
        keystone.lineTo(frx, fry);
        keystone.lineTo(brx, bry);
        keystone.closeSubPath();
        g.setColour(ColorScheme::get().background);
        g.fillPath(keystone);
        g.setColour(strokeColour);
        g.strokePath(keystone, juce::PathStrokeType(1.2f));

        float mh = h * 0.55f;
        float mtx = bcx + dirX * mh, mty = bcy + dirY * mh;
        juce::Path mem;
        mem.startNewSubPath(blx, bly);
        mem.lineTo(mtx, mty);
        mem.lineTo(brx, bry);
        mem.closeSubPath();
        g.setColour(fillColour);
        g.fillPath(mem);
        g.setColour(strokeColour);
        g.strokePath(mem, juce::PathStrokeType(0.8f));
    }

    /** Helper: draw a listener (simple head + shoulders silhouette) */
    static void drawListener(juce::Graphics& g, float cx, float cy, float size, juce::Colour colour)
    {
        g.setColour(colour);
        float headR = size * 0.3f;
        g.drawEllipse(cx - headR, cy - size * 0.5f, headR * 2, headR * 2, 1.5f);
        // Shoulders arc
        juce::Path shoulders;
        shoulders.addArc(cx - size * 0.5f, cy, size, size * 0.6f, 0.0f, juce::MathConstants<float>::pi, true);
        g.strokePath(shoulders, juce::PathStrokeType(1.5f));
    }

    /** Helper: draw an input source (circle with dot) */
    static void drawInputSource(juce::Graphics& g, float cx, float cy, float size, juce::Colour colour)
    {
        g.setColour(colour);
        g.fillEllipse(cx - size * 0.4f, cy - size * 0.4f, size * 0.8f, size * 0.8f);
        g.setColour(colour.brighter(0.5f));
        g.drawEllipse(cx - size * 0.5f, cy - size * 0.5f, size, size, 1.5f);
    }

    void buildParallaxHelpContent()
    {
        parallaxHelpCard.setContent(LOC("help.parallax.title"), "");
        parallaxHelpCard.clearSections();

        // Parallax text
        parallaxHelpCard.addTextSection(LOC("help.parallax.body"));

        // Side-by-side SVG illustrations: top view + cross section
        // Parse SVGs once; shared_ptr so the lambda capture is copyable
        auto topDrawable = std::shared_ptr<juce::Drawable>(HelpCardSVG::parse(HelpCardSVG::parallax1SVG).release());
        auto crossDrawable = std::shared_ptr<juce::Drawable>(HelpCardSVG::parse(HelpCardSVG::parallax2SVG).release());

        parallaxHelpCard.addIllustration(200, [topDrawable, crossDrawable](juce::Graphics& g, juce::Rectangle<int> area) {
            float halfW = (float)(area.getWidth() - 8) / 2.0f;
            auto leftArea = juce::Rectangle<float>((float)area.getX(), (float)area.getY(), halfW, (float)area.getHeight());
            auto rightArea = juce::Rectangle<float>((float)area.getX() + halfW + 8, (float)area.getY(), halfW, (float)area.getHeight());

            if (topDrawable)
                topDrawable->drawWithin(g, leftArea, juce::RectanglePlacement::centred, 1.0f);
            if (crossDrawable)
                crossDrawable->drawWithin(g, rightArea, juce::RectanglePlacement::centred, 1.0f);
        });
    }

    void buildTuningHelpContent()
    {
        tuningHelpCard.setContent(LOC("help.tuning.title"), "");
        tuningHelpCard.clearSections();

        // Tuning text
        tuningHelpCard.addTextSection(LOC("help.tuning.body"));

        // Combined tuning SVG (all 3 steps in one drawing)
        auto tuningDrawable = std::shared_ptr<juce::Drawable>(HelpCardSVG::parse(HelpCardSVG::get_tuning123SVG()).release());

        tuningHelpCard.addIllustration(140, [tuningDrawable](juce::Graphics& g, juce::Rectangle<int> area) {
            if (tuningDrawable)
                tuningDrawable->drawWithin(g, area.toFloat(), juce::RectanglePlacement::centred, 1.0f);
        });
    }

    #if 0 // Dead code — old manual parallax drawing replaced by SVG Drawable
        [[maybe_unused]] auto dummy = [](juce::Graphics&, juce::Rectangle<int>) {
            auto& cs = ColorScheme::get();
            float w = (float)area.getWidth(), h = (float)area.getHeight();
            float x0 = (float)area.getX(), y0 = (float)area.getY();
            float halfW = (w - 8) / 2.0f;

            // === Shared drawing helpers ===
            auto makeHelpers = [&](float panelX, float svgW, float svgYoff) {
                struct H {
                    float s, px, py, yoff;
                    std::function<float(float)> sx, sy;
                } h;
                h.s = halfW / svgW;
                h.px = panelX; h.py = y0; h.yoff = svgYoff;
                h.sx = [=](float v) { return panelX + v * h.s; };
                h.sy = [=](float v) { return y0 + (v - svgYoff) * h.s; };
                return h;
            };

            auto drawDashed = [&](float x1, float y1, float x2, float y2, float dashLen, float sw, juce::Colour c, float s) {
                juce::Path p; p.startNewSubPath(x1, y1); p.lineTo(x2, y2);
                juce::Path d; float ds[] = { dashLen * s, dashLen * s };
                juce::PathStrokeType(sw * s).createDashedStroke(d, p, ds, 2);
                g.setColour(c); g.strokePath(d, juce::PathStrokeType(sw * s));
            };

            auto drawSpk = [&](float /*px*/, float s, float rx, float ry, float rot,
                               float t1x, float t1y, float t2x, float t2y, float t3x, float t3y,
                               std::function<float(float)> sx, std::function<float(float)> sy) {
                juce::Colour f(0xFFCCCCCC);
                float cx = rx + 10.18f, cy = ry + 10.18f;
                auto tr = juce::AffineTransform::rotation(rot * juce::MathConstants<float>::pi / 180.0f, sx(cx), sy(cy));
                juce::Path r; r.addRectangle(sx(rx), sy(ry), 20.36f * s, 20.36f * s);
                g.setColour(f); g.fillPath(r, tr); g.setColour(cs.textPrimary); g.strokePath(r, juce::PathStrokeType(s), tr);
                juce::Path t; t.startNewSubPath(sx(t1x), sy(t1y)); t.lineTo(sx(t2x), sy(t2y)); t.lineTo(sx(t3x), sy(t3y)); t.closeSubPath();
                g.setColour(f); g.fillPath(t); g.setColour(cs.textPrimary); g.strokePath(t, juce::PathStrokeType(s));
            };

            auto drawSrc = [&](float s, float cx, float cy, std::function<float(float)> sx, std::function<float(float)> sy) {
                g.setColour(juce::Colours::blue.withAlpha(0.15f)); g.fillEllipse(sx(cx)-20*s, sy(cy)-20*s, 40*s, 40*s);
                g.setColour(juce::Colours::blue); g.fillEllipse(sx(cx)-10*s, sy(cy)-10*s, 20*s, 20*s);
                g.setColour(juce::Colours::white); g.fillEllipse(sx(cx)-5*s, sy(cy)-5*s, 10*s, 10*s);
            };

            auto drawList = [&](float s, float cx, float cy, std::function<float(float)> sx, std::function<float(float)> sy) {
                g.setColour(juce::Colours::white); g.fillEllipse(sx(cx)-6*s, sy(cy)-6*s, 12*s, 12*s);
                g.setColour(cs.textPrimary); g.drawEllipse(sx(cx)-6*s, sy(cy)-6*s, 12*s, 12*s, 1.2f*s);
                juce::Path a; a.addArc(sx(cx)-9*s, sy(cy)+1*s, 18*s, 12*s, 0, juce::MathConstants<float>::pi, true);
                g.strokePath(a, juce::PathStrokeType(1.2f*s));
            };

            // === LEFT PANEL: Top view (parallax.svg y: 0-550, viewBox width 619) ===
            {
                float s = halfW / 619.0f;
                auto sx = [&](float v) { return x0 + v * s; };
                auto sy = [&](float v) { return y0 + v * s; };

                // Stage double line
                g.setColour(juce::Colour(0xFF666666)); g.drawLine(sx(57.5f), sy(537.5f), sx(556.5f), sy(537.5f), 1.5f);
                g.drawLine(sx(57.5f), sy(541.5f), sx(556.5f), sy(541.5f), 1.5f);

                // 5 Speakers
                drawSpk(x0, s, 138.13f, 232.17f, 30.28f, 150.48f, 255.32f, 147.45f, 243.81f, 135.95f, 246.84f, sx, sy);
                drawSpk(x0, s, 218.08f, 232.29f, 0, 236.67f, 252.57f, 228.26f, 244.16f, 219.85f, 252.57f, sx, sy);
                drawSpk(x0, s, 298.08f, 232.29f, 0, 316.67f, 252.57f, 308.26f, 244.16f, 299.85f, 252.57f, sx, sy);
                drawSpk(x0, s, 378.08f, 232.29f, 0, 396.67f, 252.57f, 388.26f, 244.16f, 379.85f, 252.57f, sx, sy);
                drawSpk(x0, s, 458.1f, 232.42f, -32.04f, 480.77f, 246.71f, 469.18f, 244.04f, 466.51f, 255.63f, sx, sy);

                drawSrc(s, 360.29f, 48.29f, sx, sy);

                // Red dashed: source → speaker positions
                drawDashed(sx(335), sy(243.5f), sx(360.5f), sy(48.5f), 6, 2, juce::Colours::red, s);
                drawDashed(sx(374), sy(245), sx(360.5f), sy(48.5f), 6, 2, juce::Colours::red, s);
                drawDashed(sx(294), sy(252.6f), sx(360.5f), sy(48.5f), 6, 2, juce::Colours::red, s);
                drawDashed(sx(473.6f), sy(239.6f), sx(360.5f), sy(48.5f), 6, 2, juce::Colours::red, s);
                drawDashed(sx(178.5f), sy(263.3f), sx(360.5f), sy(48.5f), 6, 2, juce::Colours::red, s);

                // White dashed: speakers → listener positions (the correct endpoints)
                // These define where blue/red lines should meet
                struct ListenerPt { float x, y; };
                ListenerPt lpts[] = { {57.2f, 398.9f}, {228.5f, 424.0f}, {308.5f, 424.6f}, {388.5f, 425.0f}, {565.6f, 397.7f} };
                float spkEndX[] = { 134.9f, 228.5f, 308.5f, 388.5f, 483.8f };
                float spkEndY[] = { 265.7f, 269.9f, 270.4f, 270.9f, 267.0f };

                // Black dashed: speakers → listeners
                for (int i = 0; i < 5; ++i)
                    drawDashed(sx(spkEndX[i]), sy(spkEndY[i]), sx(lpts[i].x), sy(lpts[i].y), 6, 2, cs.textPrimary, s);

                // Blue dashed: from listener endpoints → speaker midpoints (same start as white line end)
                float spkMidX[] = { 178.5f, 294.0f, 335.0f, 374.0f, 473.6f };
                float spkMidY[] = { 263.3f, 252.6f, 243.5f, 245.0f, 239.6f };
                for (int i = 0; i < 5; ++i)
                    drawDashed(sx(lpts[i].x), sy(lpts[i].y), sx(spkMidX[i]), sy(spkMidY[i]), 6, 2, juce::Colours::blue, s);

                // Head icons at the intersection points (where white meets blue/red)
                for (int i = 0; i < 5; ++i)
                    drawList(s, lpts[i].x, lpts[i].y, sx, sy);

                // Label: top-left
                g.setColour(cs.textSecondary);
                g.setFont(juce::FontOptions(juce::jmax(8.0f, 10.0f)).withStyle("Bold"));
                g.drawText("Top View", (int)(x0 + 4), (int)(y0 + 2), (int)(halfW / 2), 14, juce::Justification::centredLeft);
            }

            // Divider
            g.setColour(cs.chromeDivider);
            g.drawVerticalLine((int)(x0 + halfW + 4), y0 + 8, y0 + h - 8);

            // === RIGHT PANEL: Cross section (parallax.svg y: 590-950, viewBox width 619) ===
            {
                float rx = x0 + halfW + 8;
                float s = halfW / 619.0f;
                float svgYoff = 590.0f;
                auto sx = [&](float v) { return rx + v * s; };
                auto sy = [&](float v) { return y0 + (v - svgYoff) * s; };

                drawSpk(rx, s, 275.13f, 608.17f, -64.69f, 298.04f, 615.06f, 286.84f, 619.07f, 290.85f, 630.27f, sx, sy);
                drawSpk(rx, s, 275.08f, 896.29f, -90, 295.37f, 898.05f, 286.95f, 906.46f, 295.37f, 914.88f, sx, sy);

                drawSrc(s, 77.09f, 796.09f, sx, sy);
                drawList(s, 407, 846, sx, sy);
                drawList(s, 554, 764, sx, sy);

                drawDashed(sx(295.5f), sy(622.5f), sx(542.5f), sy(756.5f), 6, 2, cs.textPrimary, s);
                drawDashed(sx(298.5f), sy(899.5f), sx(396.5f), sy(848.5f), 6, 2, cs.textPrimary, s);
                drawDashed(sx(270.48f), sy(823.04f), sx(391.5f), sy(841.5f), 6, 2, juce::Colours::blue, s);
                drawDashed(sx(540.5f), sy(760.5f), sx(250.01f), sy(781.78f), 6, 2, juce::Colours::blue, s);

                g.setColour(juce::Colours::red); g.drawLine(sx(250.01f), sy(781.78f), sx(77.5f), sy(795.5f), 2*s);
                g.drawLine(sx(77.5f), sy(795.5f), sx(270.48f), sy(823.04f), 2*s);

                drawDashed(sx(298.5f), sy(622.92f), sx(577), sy(622.92f), 6, 1.5f, cs.textPrimary, s);
                drawDashed(sx(298.5f), sy(906.5f), sx(430.5f), sy(906.5f), 6, 1.5f, cs.textPrimary, s);

                g.setColour(cs.textPrimary); g.drawLine(sx(569.5f), sy(622.92f), sx(569.5f), sy(745.15f), 2.5f*s);
                { juce::Path a; a.startNewSubPath(sx(579.47f), sy(742.23f)); a.lineTo(sx(569.5f), sy(759.5f)); a.lineTo(sx(559.53f), sy(742.23f)); a.closeSubPath();
                  g.fillPath(a); }
                g.drawLine(sx(427.5f), sy(906.5f), sx(427.5f), sy(857.35f), 2.5f*s);
                { juce::Path a; a.startNewSubPath(sx(437.47f), sy(860.27f)); a.lineTo(sx(427.5f), sy(843)); a.lineTo(sx(417.53f), sy(860.27f)); a.closeSubPath();
                  g.fillPath(a); }

                g.setColour(cs.textSecondary);
                g.setFont(juce::FontOptions(juce::jmax(7.0f, 9.0f)));
                g.setFont(juce::FontOptions(juce::jmax(8.0f, 10.0f)).withStyle("Bold"));
                g.drawText("Cross Section", (int)(rx + 4), (int)(y0 + 2), (int)(halfW / 2), 14, juce::Justification::centredLeft);
            }

            g.restoreState();
        });
    #endif // Dead code end

    #if 0 // Old scrollable output help content — replaced by simple HelpCard
    void buildOutputHelpContent()
    {
        outputHelpCard.setContent(LOC("help.outputs.title"), "");
        outputHelpCard.clearSections();

        // Section 1: Array design text
        outputHelpCard.addTextSection(
            LOC("help.outputs.body.arrays"));

        // Illustration: 3 tuning steps side by side (SVG Drawables)
        {
            auto t1 = std::shared_ptr<juce::Drawable>(HelpCardSVG::parse(HelpCardSVG::tuning1SVG).release());
            auto t2 = std::shared_ptr<juce::Drawable>(HelpCardSVG::parse(HelpCardSVG::tuning2SVG).release());
            auto t3 = std::shared_ptr<juce::Drawable>(HelpCardSVG::parse(HelpCardSVG::tuning3SVG).release());
            outputHelpCard.addIllustration(180, [t1, t2, t3](juce::Graphics& g, juce::Rectangle<int> area) {
                float w = (float)area.getWidth(), h = (float)area.getHeight();
                float gap = 4.0f;
                float panelW = (w - gap * 2) / 3.0f;
                for (int i = 0; i < 3; ++i)
                {
                    auto panelArea = juce::Rectangle<float>((float)area.getX() + i * (panelW + gap),
                                                              (float)area.getY(), panelW, h);
                    auto& d = (i == 0) ? t1 : (i == 1) ? t2 : t3;
                    if (d) d->drawWithin(g, panelArea, juce::RectanglePlacement::centred, 1.0f);
                }
            });
        }

        #if 0 // Old manual tuning drawing code — replaced by SVG Drawables
        outputHelpCard.addIllustration(220, [](juce::Graphics& g, juce::Rectangle<int> area) {
            auto& cs = ColorScheme::get();
            float totalW = (float)area.getWidth();
            float totalH = (float)area.getHeight() - 16; // room for labels
            float gap = 6.0f;
            float panelW = (totalW - gap * 2) / 3.0f;

            for (int step = 0; step < 3; ++step)
            {
                float px = (float)area.getX() + step * (panelW + gap);
                float py = (float)area.getY();
                const float s = panelW / 950.0f;
                auto sx = [&](float v) { return px + v * s; };
                auto sy = [&](float v) { return py + v * s; };
                auto drawDashed = [&](float x1, float y1, float x2, float y2, float dashLen, float sw, juce::Colour c) {
                    juce::Path p; p.startNewSubPath(sx(x1), sy(y1)); p.lineTo(sx(x2), sy(y2));
                    juce::Path d; float ds[] = { dashLen * s, dashLen * s };
                    juce::PathStrokeType(sw * s).createDashedStroke(d, p, ds, 2);
                    g.setColour(c); g.strokePath(d, juce::PathStrokeType(sw * s));
                };
                auto drawSolid = [&](float x1, float y1, float x2, float y2, float sw, juce::Colour c) {
                    g.setColour(c); g.drawLine(sx(x1), sy(y1), sx(x2), sy(y2), sw * s);
                };
                auto drawSpk = [&](float rx, float ry, float rot, float t1x, float t1y, float t2x, float t2y, float t3x, float t3y) {
                    juce::Colour f(0xFFCCCCCC);
                    float cx = rx + 10.18f, cy = ry + 10.18f;
                    juce::AffineTransform tr = juce::AffineTransform::rotation(rot * juce::MathConstants<float>::pi / 180.0f, sx(cx), sy(cy));
                    juce::Path r; r.addRectangle(sx(rx), sy(ry), 20.36f * s, 20.36f * s);
                    g.setColour(f); g.fillPath(r, tr); g.setColour(cs.textPrimary); g.strokePath(r, juce::PathStrokeType(s), tr);
                    juce::Path t; t.startNewSubPath(sx(t1x), sy(t1y)); t.lineTo(sx(t2x), sy(t2y)); t.lineTo(sx(t3x), sy(t3y)); t.closeSubPath();
                    g.setColour(f); g.fillPath(t); g.setColour(cs.textPrimary); g.strokePath(t, juce::PathStrokeType(s));
                };
                auto drawSrc = [&](float cx, float cy) {
                    g.setColour(juce::Colours::blue.withAlpha(0.15f)); g.fillEllipse(sx(cx)-20*s, sy(cy)-20*s, 40*s, 40*s);
                    g.setColour(juce::Colours::blue); g.fillEllipse(sx(cx)-10*s, sy(cy)-10*s, 20*s, 20*s);
                    g.setColour(juce::Colours::white); g.fillEllipse(sx(cx)-5*s, sy(cy)-5*s, 10*s, 10*s);
                };
                auto drawList = [&](float cx, float cy) {
                    g.setColour(juce::Colours::white); g.fillEllipse(sx(cx)-8*s, sy(cy)-8*s, 16*s, 16*s);
                    g.setColour(cs.textPrimary); g.drawEllipse(sx(cx)-8*s, sy(cy)-8*s, 16*s, 16*s, 2*s);
                };

                // Stage polyline (thick black angled line)
                { juce::Path stg; stg.startNewSubPath(sx(932), sy(338)); stg.lineTo(sx(380), sy(608)); stg.lineTo(sx(36), sy(608));
                  g.setColour(cs.textPrimary); g.strokePath(stg, juce::PathStrokeType(8 * s)); }

                // Top speaker (near-field, rotated -66.78)
                drawSpk(255.58f, 156.79f, -66.78f, 278.36f, 163.22f, 267.32f, 167.63f, 271.73f, 178.68f);
                // Bottom speaker (at stage edge, rotated -90)
                drawSpk(240.58f, 580.79f, -90, 260.87f, 582.55f, 252.45f, 590.96f, 260.87f, 599.38f);
                // Source
                drawSrc(72.59f, 470.59f);

                if (step == 0)
                {
                    // Tuning 1: green dashed near-field→listener, blue source→listener, X on top speaker
                    drawList(403.19f, 530);
                    drawDashed(264, 584, 392, 533, 8, 4, juce::Colour(0xFF009245));
                    drawDashed(385.5f, 527.5f, 89.13f, 475.54f, 8, 4, juce::Colours::blue);
                    // Cross on top speaker
                    drawSolid(305.1f, 155.1f, 322.9f, 225.9f, 8, juce::Colour(0xFF666666));
                    drawSolid(278.6f, 199.4f, 349.4f, 181.6f, 8, juce::Colour(0xFF666666));
                }
                else if (step == 1)
                {
                    // Tuning 2: red dashed top→listener(far), blue source→listener, X on bottom speaker
                    drawList(848.19f, 306);
                    drawDashed(276, 172, 837, 303, 8, 4, juce::Colours::red);
                    drawDashed(821, 310, 89.1f, 465.46f, 8, 4, juce::Colours::blue);
                    // Cross on bottom speaker
                    drawSolid(326.02f, 537.76f, 289.98f, 601.24f, 8, juce::Colour(0xFF666666));
                    drawSolid(276.26f, 551.48f, 339.74f, 587.52f, 8, juce::Colour(0xFF666666));
                }
                else
                {
                    // Tuning 3: both speakers active, red+green→listener, blue source→listener
                    drawList(568.19f, 436);
                    drawDashed(276, 172, 557, 433, 8, 4, juce::Colours::red);
                    drawDashed(264, 588, 553, 444, 8, 4, juce::Colour(0xFF009245));
                    drawDashed(89.54f, 469.08f, 548, 436, 8, 4, juce::Colours::blue);
                }

                // Step label
                g.setColour(cs.textSecondary);
                g.setFont(juce::FontOptions(juce::jmax(8.0f, 10.0f * s * 950.0f / panelW)).withStyle("Bold"));
                g.drawText(juce::String("Step ") + juce::String(step + 1),
                           (int)px, (int)((float)area.getY() + totalH), (int)panelW, 14, juce::Justification::centredTop);
            }
            g.restoreState();
        });
        #endif // Old tuning code end

        // Section 3: Tuning instructions
        outputHelpCard.addTextSection(
            LOC("help.outputs.body.tuning"));
    }
    #endif // Old scrollable output help content end


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(OutputsTab)
};
