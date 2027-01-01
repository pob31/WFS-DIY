#pragma once

#include <JuceHeader.h>
#include "EffectsTabContext.h"
#include "../StoreGuard.h"
#include "EffectsFieldEditing.h"
#include "EffectsChannelPanel.h"
#include "EffectsMovementsPanel.h"
#include "EffectsSendsPanel.h"
#include "EffectsChainPanel.h"
#include "EffectsSettingsPanel.h"
#include "../ChannelSelector.h"
#include "../ColorScheme.h"
#include "../WfsLookAndFeel.h"
#include "../HelpCard.h"
#include "../StatusBar.h"
#include "../buttons/LongPressButton.h"
#include "../snapshots/SnapshotRow.h"
#include "../../Parameters/WFSParameterIDs.h"
#include "../../Parameters/WFSParameterDefaults.h"
#include "../../Localization/LocalizationManager.h"
#include "../../Helpers/ExportFile.h"

/**
    The Effects tab: header, four sub-tabs, footer.

    DELIBERATELY NOT A MONOLITH. ReverbTab is 5859 lines in one class; this one
    keeps the header, the sub-tab switch and the configuration footer, and
    hands each sub-tab to its own panel. What the panels share - the reload
    guards, the write funnel, the hover-text maps - is EffectsTabContext, so
    there is exactly one copy of each.

    THE HEADER IS THE PART THAT IS NOT LIKE REVERB. An effects channel carries
    a link group AND a per-channel link mode (R5-5), a group-mute action rather
    than a coupling (R5-2), an emergency Clear, and two read-only indicators
    the engine drives: the loop guard, which mutes a channel's effect-to-effect
    feed when it runs away, and the feedback-cycle badge, which says this
    channel sits in an A -> B -> A loop the operator built on purpose.
*/
class EffectsTab : public juce::Component,
                   private juce::TextEditor::Listener,
                   private juce::ChangeListener,
                   private juce::ValueTree::Listener,
                   private juce::KeyListener,
                   public ColorScheme::Manager::Listener,
                   public HelpCardProvider
{
public:
    /** Sub-tab order, which several sites test against. */
    struct SubTab
    {
        static constexpr int Channel   = 0;
        static constexpr int Chain     = 1;
        static constexpr int Sends     = 2;   // shown as "Effects Matrix": who feeds whom
        static constexpr int Movements = 3;
        static constexpr int Settings  = 4;
    };

    //==========================================================================
    /** A small round indicator the engine drives. Off by default, and it draws
        nothing at all when off - an LED that is always visible reads as a
        control the operator can press. */
    class StateLed : public juce::Component
    {
    public:
        StateLed (juce::Colour onColour) : colour (onColour) {}

        void setActive (bool shouldBeActive)
        {
            if (active == shouldBeActive)
                return;

            active = shouldBeActive;
            repaint();
        }

        bool isActive() const noexcept { return active; }

        void paint (juce::Graphics& g) override
        {
            auto r = getLocalBounds().toFloat().reduced (2.0f);
            const float d = juce::jmin (r.getWidth(), r.getHeight());
            auto dot = juce::Rectangle<float> (d, d).withCentre (r.getCentre());

            g.setColour (active ? colour : ColorScheme::get().textDisabled.withAlpha (0.25f));
            g.fillEllipse (dot);

            if (active)
            {
                g.setColour (colour.brighter (0.6f));
                g.drawEllipse (dot, 1.0f);
            }
        }

    private:
        juce::Colour colour;
        bool active = false;
    };

    //==========================================================================
    EffectsTab (WfsParameters& params, SnapshotSession& snapshots)
        : ctx (params),
          effectsTree (params.getEffectTree()),
          configTree (params.getConfigTree()),
          ioTree (params.getConfigTree().getChildWithName (WFSParameterIDs::IO)),
          snapshotRow (snapshots, WFSFileManager::SnapshotFamily::Effects)
    {
        setWantsKeyboardFocus (true);
        setFocusContainerType (FocusContainerType::keyboardFocusContainer);

        if (effectsTree.isValid())
            effectsTree.addListener (this);
        configTree.addListener (this);
        if (ioTree.isValid())
            ioTree.addListener (this);
        ColorScheme::Manager::getInstance().addListener (this);

        setupHeader();
        setupSubTabs();
        setupFooter();
        setupHelpText();
        setupMouseListeners();

        noChannelsLabel.setText (LOC ("effects.noChannels"), juce::dontSendNotification);
        noChannelsLabel.setJustificationType (juce::Justification::centred);
        noChannelsLabel.setColour (juce::Label::textColourId, ColorScheme::get().textSecondary);
        addChildComponent (noChannelsLabel);

        listChannels();
        if (ctx.hasChannels())
            loadChannelParameters (channelSelector.getSelectedChannel());

        updateVisibility();
    }

    ~EffectsTab() override
    {
        if (effectsTree.isValid())
            effectsTree.removeListener (this);
        configTree.removeListener (this);
        if (ioTree.isValid())
            ioTree.removeListener (this);
        ColorScheme::Manager::getInstance().removeListener (this);
    }

    //==========================================================================
    // What MainComponent wires
    //==========================================================================

    std::function<void (int channel)> onChannelSelected;
    std::function<void (bool enabled)> onMapEditChanged;
    std::function<void (bool active)> onSoloEffectsChanged;

    /** fx = 0-based channel, or -1 for every channel. */
    std::function<void (int fx)> onClearRequested;

    std::function<void()> onConfigReloaded;
    std::function<void (int subTabIndex)> onSubTabChanged;

    void setStatusBar (StatusBar* bar) { ctx.statusBar = bar; snapshotRow.setStatusBar (bar); }

    void setOtomoProcessor (AutomOtionProcessor* p) { movementsPanel.setOtomoProcessor (p); }

    /** The output count moved: the mute grid and the array trims follow it. */
    void refreshOutputDependentControls() { channelPanel.refreshOutputDependentControls(); }

    void updateOtomoLevelIndicators (float shortPeakDb, float rmsDb)
    {
        movementsPanel.updateLevelIndicators (shortPeakDb, rmsDb);
    }

    /** 50 Hz from MainComponent, for the channel the tab shows. */
    void updateLFOIndicators (float progress, bool active, float nx, float ny, float nz)
    {
        movementsPanel.updateLFOIndicators (progress, active, nx, ny, nz);
    }

    int getCurrentChannel() const { return ctx.currentChannel; }
    int getCurrentSubTab() const { return subTabBar.getCurrentTabIndex(); }

    //==========================================================================
    // What the Stream Deck pages reach through the tab: the chain's selected
    // module and the sends matrix's selected cell.

    std::function<void (int slot)> onChainSlotSelected;
    int  getChainSlot() const noexcept       { return chainPanel.getSelectedSlot(); }
    void selectChainSlot (int slot)          { chainPanel.selectSlot (slot); }

    /** The reverb's rows now follow another model: a view that shows them
        (the deck's Chain page) must be laid out again. */
    std::function<void()> onModuleLayoutChanged;

    /** The panels, for the self-test's typed-value checks. */
    EffectsChannelPanel&   getChannelPanelForTest()   { return channelPanel; }
    EffectsChainPanel&     getChainPanelForTest()     { return chainPanel; }
    EffectsMovementsPanel& getMovementsPanelForTest() { return movementsPanel; }
    EffectsSettingsPanel&  getSettingsPanelForTest()  { return settingsPanel; }
    EffectsSendsPanel&     getSendsPanelForTest()     { return sendsPanel; }

    /** One module panel of the Chain sub-tab, for the offscreen render. */
    EffectsModulePanel& getModulePanel (int slot) { return chainPanel.getModulePanel (slot); }

    void sendsMove (int dx, int dy)          { sendsPanel.moveSelection (dx, dy); }
    void sendsToggle()                       { sendsPanel.toggleSelected(); }
    float sendsLevelDb()                     { return sendsPanel.selectedLevelDb(); }
    void sendsSetLevelDb (float db)          { sendsPanel.setSelectedLevelDb (db); }
    void sendsSetAll (bool on)               { if (ctx.hasChannels()) sendsPanel.setAllSendsForCurrent (on); }

    void selectChannel (int channel)
    {
        if (! ctx.hasChannels())
            return;

        channelSelector.setSelectedChannelProgrammatically (channel);   // or the nearest number there is
        loadChannelParameters (channelSelector.getSelectedChannel());
    }

    /** Space / Shift+Space from the main window. Wraps at both ends. */
    void cycleChannel (int delta)
    {
        if (! ctx.hasChannels())
            return;

        channelSelector.setSelectedChannelProgrammatically (channelSelector.adjacentChannel (delta));
    }

    /** The self-test types into the name field and presses Tab there: the
        key listener is private, and injected keys never reach the app. */
    juce::TextEditor& getNameEditorForTest() { return nameEditor; }
    bool pressNameKeyForTest (const juce::KeyPress& key) { return keyPressed (key, &nameEditor); }

    /** F1-F8 put the shown effect in link group 1-8 and F11 (0) takes it out:
        the Inputs tab's cluster keys, on the effects' own groups, which are
        not the input clusters. */
    void setLinkGroup (int group)
    {
        if (! ctx.hasChannels())
            return;

        group = juce::jlimit (0, WFSParameterDefaults::effectLinkGroupMax, group);
        ctx.beginGesture ("Effect Link Group");
        // The combo's own write, synchronously so it lands in this undo step
        linkGroupCombo.setSelectedId (group + 1, juce::sendNotificationSync);

        const auto channel = juce::String (ctx.currentChannel);
        ctx.showStatusMessage (group == 0
            ? LOC ("effects.messages.unlinked").replace ("{channel}", channel)
            : LOC ("effects.messages.assignedGroup").replace ("{channel}", channel)
                                                   .replace ("{group}", channelPanel.getLinkGroupName (group)));
    }

    /** Stream Deck / OSC drives these. They move the GUI without firing the
        callbacks back out, which would loop. */
    void setSoloEffectsFromExternal (bool active)
    {
        if (soloEffectsActive == active)
            return;

        soloEffectsActive = active;
        refreshSoloEffectsButton();
    }

    void setEditOnMapFromExternal (bool enabled)
    {
        if (mapEditActive == enabled)
            return;

        mapEditActive = enabled;
        if (enabled && ! effectsVisibleOnMap())   // as the button on screen does
            toggleMapVisibility();
        refreshMapEditButton();
    }

    /** Pushed at 50 Hz by MainComponent: what the engine knows and the tree
        does not. Everything here is read-only session state - the loop-guard
        trip, the feedback-cycle membership, and whether this channel is fed by
        anything at all, which is what makes it the ENTRY POINT of its bunch.
        The entry role is emergent (decision of 2026-09-22): no property names
        it, the sends grid already says who feeds whom. */
    /** The calculation engine's feedback-cycle bitmask, one bit per effect:
        the sends grid badges every column in a cycle, not just the selected one. */
    void setCycleMask (juce::uint32 mask) { sendsPanel.setCycleMask (mask); }

    void setLiveState (int fx, bool loopGuardTripped, bool inCycle, bool isEntryPoint,
                       int chainLatencySamples, double sampleRate,
                       const std::array<float, EffectsChainPanel::numSlots>& slotMetersDb)
    {
        if (fx != ctx.slot())
            return;

        loopGuardLed.setActive (loopGuardTripped);
        cycleLed.setActive (inCycle);
        entryLed.setActive (isEntryPoint);
        chainPanel.setLiveState (chainLatencySamples, sampleRate, slotMetersDb);
    }

    /** After a project load or a config reload: the trees may have been
        replaced wholesale, so re-acquire them before reading anything. */
    void refreshFromValueTree()
    {
        if (effectsTree.isValid())
            effectsTree.removeListener (this);
        configTree.removeListener (this);
        if (ioTree.isValid())
            ioTree.removeListener (this);

        effectsTree = ctx.parameters.getEffectTree();
        configTree  = ctx.parameters.getConfigTree();
        ioTree      = configTree.getChildWithName (WFSParameterIDs::IO);

        if (effectsTree.isValid())
            effectsTree.addListener (this);
        configTree.addListener (this);
        if (ioTree.isValid())
            ioTree.addListener (this);

        listChannels();
        if (ctx.hasChannels())
            loadChannelParameters (ctx.currentChannel);
        else
            sendsPanel.refresh();

        updateVisibility();
        resized();
        repaint();
    }

    //==========================================================================
    // Component
    //==========================================================================

    void paint (juce::Graphics& g) override
    {
        g.fillAll (ColorScheme::get().background);

        // Header and footer bands with their divider lines: ReverbTab::paint
        g.setColour (ColorScheme::get().chromeSurface);
        g.fillRect (0, 0, getWidth(), headerHeight);
        g.fillRect (0, getHeight() - footerHeight, getWidth(), footerHeight);

        g.setColour (ColorScheme::get().chromeDivider);
        g.drawLine (0.0f, static_cast<float> (headerHeight),
                    static_cast<float> (getWidth()), static_cast<float> (headerHeight), 1.0f);
        g.drawLine (0.0f, static_cast<float> (getHeight() - footerHeight),
                    static_cast<float> (getWidth()), static_cast<float> (getHeight() - footerHeight), 1.0f);
    }

    void resized() override
    {
        layoutScale = static_cast<float> (getHeight()) / 932.0f;
        headerHeight = scaled (60);
        // Two rows, the Inputs tab's footer geometry: the snapshot row over the
        // five config buttons.
        footerHeight = 2 * scaled (30) + 3 * scaled (10);

        // The footer is laid out FIRST, as the reverb tab does, so Import stays
        // reachable when the session has no effects channels at all.
        const int padding = scaled (10);
        layoutFooter (getLocalBounds().removeFromBottom (footerHeight).reduced (padding));
        layoutHeader (getLocalBounds().removeFromTop (headerHeight).reduced (padding, padding));

        // The Inputs / Outputs / Reverb geometry, so the header row, the
        // sub-tab strip and the content start at the same height on every
        // tab: the strip spans the full width right under the header's
        // divider, and the content is inset by the padding on all sides.
        auto area = getLocalBounds().withTrimmedTop (headerHeight).withTrimmedBottom (footerHeight);

        subTabBar.setBounds (area.removeFromTop (scaled (32)));

        subTabContentArea = area.reduced (padding, 0).reduced (0, padding);
        noChannelsLabel.setBounds (subTabContentArea);
        layoutCurrentSubTab();
    }

    void colorSchemeChanged() override
    {
        noChannelsLabel.setColour (juce::Label::textColourId, ColorScheme::get().textSecondary);
        nameEditor.setColour (juce::TextEditor::backgroundColourId, ColorScheme::get().surfaceCard);
        nameEditor.setColour (juce::TextEditor::textColourId, ColorScheme::get().textPrimary);
        refreshMapEditButton();
        refreshSoloEffectsButton();
        refreshMuteButton();
        repaint();
    }

    std::vector<HelpCardButton*> getVisibleHelpButtons() override
    {
        const int tab = subTabBar.getCurrentTabIndex();
        if (tab == SubTab::Channel)   return { &channelHelpButton };
        if (tab == SubTab::Chain)     return { &chainHelpButton };
        if (tab == SubTab::Sends)     return { &sendsHelpButton };
        if (tab == SubTab::Movements) return { &movementsHelpButton };
        if (tab == SubTab::Settings)  return { &settingsHelpButton };
        return {};
    }

private:
    //==========================================================================
    // Header
    //==========================================================================

    void setupHeader()
    {
        addAndMakeVisible (channelSelector);
        channelSelector.onChannelChanged = [this] (int channel)
        {
            loadChannelParameters (channel);
            if (onChannelSelected)
                onChannelSelected (channel);
        };

        addAndMakeVisible (nameLabel);
        nameLabel.setText (LOC ("effects.labels.name"), juce::dontSendNotification);

        addAndMakeVisible (nameEditor);
        nameEditor.addListener (this);
        nameEditor.addKeyListener (this);

        // The link group, where the Inputs tab has its cluster: it says who
        // else hears an edit on EVERY sub-tab, so it sits above them all. The
        // link mode and the group mute stay on Channel Parameters' top row.
        addAndMakeVisible (groupLabel);
        groupLabel.setText (LOC ("effects.labels.linkGroup"), juce::dontSendNotification);

        addAndMakeVisible (linkGroupCombo);
        rebuildLinkGroupItems();
        linkGroupCombo.onChange = [this]
        {
            if (ctx.isLoadingParameters || ! ctx.hasChannels())
                return;

            ctx.write (WFSParameterIDs::effectLinkGroup, linkGroupCombo.getSelectedId() - 1);

            // Our own write does not reload the tab: everything that shows the
            // group follows here (the sends grid listens for itself)
            channelPanel.refreshLinkMode();
            chainPanel.refreshLinkBadge();
            TTSManager::getInstance().announceValueChange ("Link Group", linkGroupCombo.getText());
        };

        // Per-channel mute: an instant toggle, worded and coloured like the
        // reverb tab's Mute Pre / Mute Post so the two headers read alike.
        addAndMakeVisible (muteButton);
        muteButton.setButtonText (LOC ("effects.buttons.mute"));
        muteButton.onClick = [this]
        {
            const bool next = ! (ctx.readInt (WFSParameterIDs::effectMute, 0) != 0);
            ctx.write (WFSParameterIDs::effectMute, next ? 1 : 0);
            refreshMuteButton();
        };

        addAndMakeVisible (soloButton);
        soloButton.onLongPress = [this]
        {
            const bool soloed = ctx.readInt (WFSParameterIDs::effectSolo, 0) != 0;
            ctx.write (WFSParameterIDs::effectSolo, soloed ? 0 : 1);
            refreshSoloButton();
        };

        addAndMakeVisible (mapVisibilityButton);
        mapVisibilityButton.onClick = [this] { toggleMapVisibility(); };
        refreshMapVisibilityButton();

        addAndMakeVisible (mapEditButton);
        mapEditButton.onClick = [this]
        {
            mapEditActive = ! mapEditActive;

            // Editing on a Map that is not showing the returns is a gesture
            // with nothing to grab, so turning it on turns them on.
            if (mapEditActive && ! effectsVisibleOnMap())
                toggleMapVisibility();

            refreshMapEditButton();

            if (onMapEditChanged)
                onMapEditChanged (mapEditActive);
        };
        refreshMapEditButton();

        addAndMakeVisible (soloEffectsButton);
        soloEffectsButton.onLongPress = [this]
        {
            soloEffectsActive = ! soloEffectsActive;
            refreshSoloEffectsButton();

            if (onSoloEffectsChanged)
                onSoloEffectsChanged (soloEffectsActive);
        };
        refreshSoloEffectsButton();

        // Ctrl clears EVERY chain. A tail that will not stop is the case this
        // button exists for, and hunting for the right channel while it feeds
        // back is not a thing to ask of an operator.
        addAndMakeVisible (clearButton);
        clearButton.setButtonText (LOC ("effects.buttons.clear"));
        clearButton.setBaseColour (juce::Colour (0xFF8C3333));
        clearButton.onLongPress = [this]
        {
            const bool all = juce::ModifierKeys::getCurrentModifiersRealtime().isCommandDown()
                          || juce::ModifierKeys::getCurrentModifiersRealtime().isCtrlDown();

            if (onClearRequested)
                onClearRequested (all ? -1 : ctx.slot());

            ctx.showStatusMessage (all ? LOC ("effects.messages.clearedAll")
                                       : LOC ("effects.messages.cleared"));
        };

        addAndMakeVisible (loopGuardLed);
        addAndMakeVisible (cycleLed);
        addAndMakeVisible (entryLed);
    }

    void layoutHeader (juce::Rectangle<int> area)
    {
        // ReverbTab::layoutHeader, width for width: selector, Name, the two
        // map buttons on the left; the long-press group on the right.
        const int rowHeight = scaled (30);
        const int spacing = scaled (5);

        auto row = area.removeFromTop (rowHeight);

        channelSelector.setBounds (row.removeFromLeft (scaled (150)));
        row.removeFromLeft (spacing * 2);

        nameLabel.setBounds (row.removeFromLeft (scaled (50)));
        nameEditor.setBounds (row.removeFromLeft (scaled (200)));

        // The Inputs tab's Cluster place, widened for a group's own name
        row.removeFromLeft (spacing * 4);
        groupLabel.setBounds (row.removeFromLeft (scaled (60)));
        linkGroupCombo.setBounds (row.removeFromLeft (scaled (150)));

        row.removeFromLeft (spacing * 4);
        mapVisibilityButton.setBounds (row.removeFromLeft (scaled (180)));
        row.removeFromLeft (spacing);
        mapEditButton.setBounds (row.removeFromLeft (scaled (140)));

        // The three engine indicators, after the map buttons
        row.removeFromLeft (spacing * 3);
        const int led = scaled (16);
        loopGuardLed.setBounds (row.removeFromLeft (led).withSizeKeepingCentre (led, led));
        cycleLed.setBounds (row.removeFromLeft (led).withSizeKeepingCentre (led, led));
        entryLed.setBounds (row.removeFromLeft (led).withSizeKeepingCentre (led, led));

        // Right-aligned group, as the reverb header: Solo Effects, Mute, Solo, Clear
        clearButton.setBounds (row.removeFromRight (scaled (110)));
        row.removeFromRight (spacing);
        soloButton.setBounds (row.removeFromRight (scaled (110)));
        row.removeFromRight (spacing);
        muteButton.setBounds (row.removeFromRight (scaled (110)));
        row.removeFromRight (spacing);
        soloEffectsButton.setBounds (row.removeFromRight (scaled (130)));
    }

    //==========================================================================
    // Sub-tabs
    //==========================================================================

    void setupSubTabs()
    {
        addAndMakeVisible (subTabBar);
        const auto tabColour = juce::Colour (0xFF2A2A2A);
        // THE ORDER IS THE SIGNAL PATH, not the order these were written
        // (user, 2026-09-22): where the channel sits, then what it does to the
        // sound, then who feeds it, then how it travels, then the globals.
        subTabBar.addTab (LOC ("effects.tabs.channelParams"),  tabColour, -1);   // SubTab::Channel
        subTabBar.addTab (LOC ("effects.tabs.chain"),          tabColour, -1);   // SubTab::Chain
        subTabBar.addTab (LOC ("effects.tabs.matrix"),         tabColour, -1);   // SubTab::Sends - the matrix
        subTabBar.addTab (LOC ("effects.tabs.movements"), tabColour, -1);   // SubTab::Movements
        subTabBar.addTab (LOC ("effects.tabs.settings"),  tabColour, -1);   // SubTab::Settings
        subTabBar.setMinimumTabScaleFactor (1.0);   // full text width, as the Inputs tab
        subTabBar.addChangeListener (static_cast<juce::ChangeListener*> (this));

        addChildComponent (channelPanel);
        addChildComponent (chainPanel);
        chainPanel.onSlotSelected = [this] (int slot) { if (onChainSlotSelected) onChainSlotSelected (slot); };
        chainPanel.onReverbModelShown = [this] (int) { if (onModuleLayoutChanged) onModuleLayoutChanged(); };
        addChildComponent (settingsPanel);
        addChildComponent (movementsPanel);
        addChildComponent (sendsPanel);

        // The remaining panels land in the commits that follow; until then the
        // content area names what will occupy it rather than sitting empty.
        addChildComponent (placeholderLabel);
        placeholderLabel.setJustificationType (juce::Justification::centred);
        placeholderLabel.setColour (juce::Label::textColourId, ColorScheme::get().textDisabled);

        // One help card per sub-tab, the Reverb tab's three-line wiring
        struct CardWiring { HelpCardButton* button; HelpCard* card; const char* key; };
        const CardWiring cards[] = {
            { &channelHelpButton,   &channelHelpCard,   "help.effects" },
            { &chainHelpButton,     &chainHelpCard,     "help.effectsChain" },
            { &sendsHelpButton,     &sendsHelpCard,     "help.effectsSends" },
            { &movementsHelpButton, &movementsHelpCard, "help.effectsMovements" },
            { &settingsHelpButton,  &settingsHelpCard,  "help.effectsSettings" },
        };
        for (const auto& w : cards)
        {
            addChildComponent (*w.card);
            w.card->setContent (LOC (juce::String (w.key) + ".title"), LOC (juce::String (w.key) + ".body"));
            w.button->setCard (w.card);
            addChildComponent (*w.button);
        }
    }

    void layoutCurrentSubTab()
    {
        const int index = subTabBar.getCurrentTabIndex();
        const bool has = ctx.hasChannels();

        channelPanel.setVisible (has && index == SubTab::Channel);
        channelPanel.setBounds (subTabContentArea);

        movementsPanel.setVisible (has && index == SubTab::Movements);
        movementsPanel.setBounds (subTabContentArea);

        sendsPanel.setVisible (has && index == SubTab::Sends);
        sendsPanel.setBounds (subTabContentArea);

        chainPanel.setVisible (has && index == SubTab::Chain);
        chainPanel.setBounds (subTabContentArea);

        settingsPanel.setVisible (has && index == SubTab::Settings);
        settingsPanel.setBounds (subTabContentArea);

        const bool built = index == SubTab::Channel || index == SubTab::Chain
                        || index == SubTab::Movements || index == SubTab::Sends
                        || index == SubTab::Settings;

        // The sub-tab's help button sits in the content area's top-right
        // corner, over the panel; its card is centred when shown.
        {
            HelpCardButton* buttons[] = { &channelHelpButton, &chainHelpButton, &sendsHelpButton,
                                          &movementsHelpButton, &settingsHelpButton };
            HelpCard* cards[] = { &channelHelpCard, &chainHelpCard, &sendsHelpCard,
                                  &movementsHelpCard, &settingsHelpCard };
            const int btnSize = scaled (20);
            const int cardW = juce::jmin (subTabContentArea.getWidth() - scaled (40), scaled (560));
            for (int i = 0; i < 5; ++i)
            {
                const bool shown = has && index == i;
                buttons[i]->setVisible (shown);
                if (! shown)
                    cards[i]->hide();
                buttons[i]->setBounds (subTabContentArea.getRight() - btnSize - scaled (4),
                                       subTabContentArea.getY() + scaled (4), btnSize, btnSize);
                const int cardH = cards[i]->getIdealHeight (cardW);
                cards[i]->setBounds (subTabContentArea.getCentreX() - cardW / 2,
                                     subTabContentArea.getY() + scaled (30), cardW, cardH);
                if (shown)
                    buttons[i]->toFront (false);
            }
        }
        placeholderLabel.setVisible (has && ! built);
        placeholderLabel.setBounds (subTabContentArea);
        placeholderLabel.setText (subTabBar.getCurrentTabName(), juce::dontSendNotification);
    }

    void changeListenerCallback (juce::ChangeBroadcaster*) override
    {
        layoutCurrentSubTab();
        repaint();

        if (onSubTabChanged)
            onSubTabChanged (subTabBar.getCurrentTabIndex());
    }

    //==========================================================================
    // Footer
    //==========================================================================

    void setupFooter()
    {
        // The snapshot row: the SnapshotSession's, shared with the Inputs tab
        // (one snapshot file carries the inputs AND the effects). Its Edit Scope
        // opens the Scope window on the Effects grid.
        addAndMakeVisible (snapshotRow);

        addAndMakeVisible (storeButton);
        storeButton.setButtonText (LOC ("effects.buttons.storeConfig"));
        storeButton.setBaseColour (juce::Colour (0xFF8C3333));
        storeButton.onLongPress = [this] { storeConfiguration(); };

        addAndMakeVisible (reloadButton);
        reloadButton.setButtonText (LOC ("effects.buttons.reloadConfig"));
        reloadButton.setBaseColour (juce::Colour (0xFF338C33));
        reloadButton.onLongPress = [this] { reloadConfiguration (false); };

        addAndMakeVisible (reloadBackupButton);
        reloadBackupButton.setButtonText (LOC ("effects.buttons.reloadBackup"));
        reloadBackupButton.setBaseColour (juce::Colour (0xFF266626));
        reloadBackupButton.onLongPress = [this] { reloadConfiguration (true); };

        addAndMakeVisible (importButton);
        importButton.setButtonText (LOC ("effects.buttons.import"));
        importButton.setBaseColour (juce::Colour (0xFF338C33));
        importButton.onLongPress = [this] { importConfiguration(); };

        addAndMakeVisible (exportButton);
        exportButton.setButtonText (LOC ("effects.buttons.export"));
        exportButton.setBaseColour (juce::Colour (0xFF8C3333));
        exportButton.onLongPress = [this] { exportConfiguration(); };
    }

    void layoutFooter (juce::Rectangle<int> area)
    {
        const int spacing = scaled (5);

        // Row 1: the snapshot row, laid out by itself (the Inputs tab's widths)
        snapshotRow.setSpacing (spacing);
        snapshotRow.setBounds (area.removeFromTop (scaled (30)));
        area.removeFromTop (scaled (10));

        // Row 2: the five config buttons
        const int buttonWidth = (area.getWidth() - spacing * 4) / 5;

        storeButton.setBounds (area.removeFromLeft (buttonWidth));
        area.removeFromLeft (spacing);
        reloadButton.setBounds (area.removeFromLeft (buttonWidth));
        area.removeFromLeft (spacing);
        reloadBackupButton.setBounds (area.removeFromLeft (buttonWidth));
        area.removeFromLeft (spacing);
        importButton.setBounds (area.removeFromLeft (buttonWidth));
        area.removeFromLeft (spacing);
        exportButton.setBounds (area.removeFromLeft (buttonWidth));
    }

    void storeConfiguration()
    {
        auto& fileManager = ctx.parameters.getFileManager();
        if (! fileManager.hasValidProjectFolder())
        {
            ctx.showStatusMessage (LOC ("effects.messages.selectFolderFirst"));
            return;
        }

        StoreGuard::storeOrAsk (*this, fileManager, [this, &fileManager]
        {
            if (fileManager.saveEffectsConfig())
                ctx.showStatusMessage (LOC ("effects.messages.configSaved"));
            else
                ctx.showStatusMessage (LOC ("effects.messages.error")
                                           .replace ("{error}", fileManager.getLastError()));
        });
    }

    void reloadConfiguration (bool fromBackup)
    {
        auto& fileManager = ctx.parameters.getFileManager();
        if (! fileManager.hasValidProjectFolder())
        {
            ctx.showStatusMessage (LOC ("effects.messages.selectFolderFirst"));
            return;
        }

        // Suppressed like every other config load (the Inputs tab's, System
        // Config's): what the file brings back is not an operator edit, so it
        // must not read as "modified" in the Scope window, and a reload resets
        // those marks.
        auto& tracker = ctx.parameters.getDirtyTracker();
        tracker.beginSuppression();

        const bool ok = fromBackup ? fileManager.loadEffectsConfigBackup()
                                   : fileManager.loadEffectsConfig();
        if (ok)
        {
            refreshFromValueTree();
            ctx.showStatusMessage (LOC ("effects.messages.configLoaded"));

            if (onConfigReloaded)
                onConfigReloaded();
        }
        else
        {
            ctx.showStatusMessage (LOC ("effects.messages.error")
                                       .replace ("{error}", fileManager.getLastError()));
        }

        tracker.endSuppressionAndClear();
    }

    void importConfiguration()
    {
        auto chooser = std::make_shared<juce::FileChooser> (
            LOC ("effects.dialogs.importTitle"), juce::File(), "*.xml");

        chooser->launchAsync (juce::FileBrowserComponent::openMode
                            | juce::FileBrowserComponent::canSelectFiles,
            [this, chooser] (const juce::FileChooser& fc)
            {
                const auto file = fc.getResult();
                if (file == juce::File())
                    return;

                // Suppressed as reloadConfiguration explains.
                auto& tracker = ctx.parameters.getDirtyTracker();
                tracker.beginSuppression();

                if (ctx.parameters.getFileManager().importEffectsConfig (file))
                {
                    refreshFromValueTree();
                    ctx.showStatusMessage (LOC ("effects.messages.configLoaded"));

                    if (onConfigReloaded)
                        onConfigReloaded();
                }
                else
                {
                    ctx.showStatusMessage (LOC ("effects.messages.error")
                        .replace ("{error}", ctx.parameters.getFileManager().getLastError()));
                }

                tracker.endSuppressionAndClear();
            });
    }

    void exportConfiguration()
    {
        auto chooser = std::make_shared<juce::FileChooser> (
            LOC ("effects.dialogs.exportTitle"), juce::File(), "*.xml");

        chooser->launchAsync (exportChooserFlags,
            [this, chooser] (const juce::FileChooser& fc)
            {
                const auto chosen = fc.getResult();
                if (chosen == juce::File())
                    return;

                exportAsXml (chosen, this, [this] (const juce::File& file)
                {
                    if (ctx.parameters.getFileManager().exportEffectsConfig (file))
                        ctx.showStatusMessage (LOC ("effects.messages.configSaved"));
                    else
                        ctx.showStatusMessage (LOC ("effects.messages.error")
                            .replace ("{error}", ctx.parameters.getFileManager().getLastError()));
                });
            });
    }

    //==========================================================================
    // Loading and visibility
    //==========================================================================

    /** The live effects by number, in the order of the list. The selection moves
        off one that is gone. */
    void listChannels()
    {
        auto& vts = ctx.parameters.getValueTreeState();
        std::vector<int> numbers;
        for (int slot = 0; slot < vts.getNumEffectChannels(); ++slot)
            numbers.push_back (vts.getEffectChannelNumber (slot));

        if (numbers.empty())
            channelSelector.setNumChannels (1);
        else
            channelSelector.setChannelIds (std::move (numbers));
        ctx.currentChannel = channelSelector.getSelectedChannel();
    }

    void loadChannelParameters (int channel)
    {
        if (ctx.parameters.getValueTreeState().getSlotForEffectNumber (channel) < 0)
            return;

        ctx.currentChannel = channel;

        const juce::ScopedValueSetter<bool> loadingScope (ctx.isLoadingParameters, true);

        nameEditor.setText (ctx.read (WFSParameterIDs::effectName).toString(), false);
        linkGroupCombo.setSelectedId (juce::jlimit (0, WFSParameterDefaults::effectLinkGroupMax,
                                                    ctx.readInt (WFSParameterIDs::effectLinkGroup, 0)) + 1,
                                      juce::dontSendNotification);

        refreshMuteButton();
        refreshSoloButton();

        channelPanel.loadParameters();
        chainPanel.loadParameters();
        movementsPanel.loadParameters();
        sendsPanel.refresh();
        settingsPanel.loadParameters();
    }

    void updateVisibility()
    {
        const bool has = ctx.hasChannels();

        noChannelsLabel.setVisible (! has);
        subTabBar.setVisible (has);
        layoutCurrentSubTab();

        for (auto* c : { static_cast<juce::Component*> (&channelSelector),
                         static_cast<juce::Component*> (&nameLabel),
                         static_cast<juce::Component*> (&nameEditor),
                         static_cast<juce::Component*> (&groupLabel),
                         static_cast<juce::Component*> (&linkGroupCombo),
                         static_cast<juce::Component*> (&muteButton),
                         static_cast<juce::Component*> (&soloButton),
                         static_cast<juce::Component*> (&mapVisibilityButton),
                         static_cast<juce::Component*> (&mapEditButton),
                         static_cast<juce::Component*> (&soloEffectsButton),
                         static_cast<juce::Component*> (&clearButton),
                         static_cast<juce::Component*> (&loopGuardLed),
                         static_cast<juce::Component*> (&cycleLed),
                         static_cast<juce::Component*> (&entryLed) })
            c->setVisible (has);

        // With no channels the three session toggles have nothing to act on,
        // and leaving them lit would say the show is soloed when it is not.
        if (! has)
        {
            if (soloEffectsActive)
            {
                soloEffectsActive = false;
                refreshSoloEffectsButton();

                if (onSoloEffectsChanged)
                    onSoloEffectsChanged (false);
            }

            if (mapEditActive)
            {
                mapEditActive = false;
                refreshMapEditButton();

                if (onMapEditChanged)
                    onMapEditChanged (false);
            }

        }

        // The configuration footer stays reachable at zero channels: Import is
        // how a session gets its effects back.
    }

    //==========================================================================
    // Map visibility and the header toggles
    //==========================================================================

    /** Unlinked, then the eight groups by their Settings names; the
        selection is kept across a rename. */
    void rebuildLinkGroupItems()
    {
        const int selected = linkGroupCombo.getSelectedId();
        linkGroupCombo.clear (juce::dontSendNotification);
        linkGroupCombo.addItem (LOC ("effects.link.unlinked"), 1);
        for (int g = 1; g <= WFSParameterDefaults::effectLinkGroupMax; ++g)
            linkGroupCombo.addItem (channelPanel.getLinkGroupName (g), g + 1);
        linkGroupCombo.setSelectedId (selected > 0 ? selected : 1, juce::dontSendNotification);
    }

    bool effectsVisibleOnMap() const
    {
        const auto v = ctx.parameters.getConfigParam ("effectsMapVisible");
        return v.isVoid() || static_cast<int> (v) != 0;
    }

    void toggleMapVisibility()
    {
        const bool next = ! effectsVisibleOnMap();
        {
            const juce::ScopedValueSetter<bool> selfWriteScope (ctx.isSelfWriting, true);
            ctx.parameters.setConfigParam ("effectsMapVisible", next ? 1 : 0);
        }
        refreshMapVisibilityButton();
    }

    void refreshMapVisibilityButton()
    {
        // Text-only state, as the reverb tab's "Reverbs Visible on Map"
        const bool visible = effectsVisibleOnMap();
        mapVisibilityButton.setButtonText (visible ? LOC ("effects.buttons.visibleOnMap")
                                                   : LOC ("effects.buttons.hiddenOnMap"));
    }

    void refreshMuteButton()
    {
        const bool muted = ctx.readInt (WFSParameterIDs::effectMute, 0) != 0;
        muteButton.setButtonText (muted ? LOC ("effects.buttons.muteOn") : LOC ("effects.buttons.mute"));
        muteButton.setColour (juce::TextButton::buttonColourId,
                              muted ? juce::Colour (0xFFCC8800)
                                    : getLookAndFeel().findColour (juce::TextButton::buttonColourId));
    }

    void refreshMapEditButton()
    {
        mapEditButton.setButtonText (mapEditActive ? LOC ("effects.buttons.editOnMapOn")
                                                   : LOC ("effects.buttons.editOnMap"));
        mapEditButton.setColour (juce::TextButton::buttonColourId,
                                 mapEditActive ? juce::Colour (0xFFCC8800)
                                               : getLookAndFeel().findColour (juce::TextButton::buttonColourId));
    }

    void refreshSoloEffectsButton()
    {
        soloEffectsButton.setButtonText (soloEffectsActive ? LOC ("effects.buttons.soloEffectsOn")
                                                           : LOC ("effects.buttons.soloEffects"));
        soloEffectsButton.setBaseColour (soloEffectsActive ? juce::Colour (0xFFCC8800) : juce::Colour());
    }

    void refreshSoloButton()
    {
        const bool soloed = ctx.readInt (WFSParameterIDs::effectSolo, 0) != 0;
        soloButton.setButtonText (soloed ? LOC ("effects.buttons.soloOn") : LOC ("effects.buttons.solo"));
        soloButton.setBaseColour (soloed ? juce::Colour (0xFFCC8800) : juce::Colour());
    }

    //==========================================================================
    // Listeners
    //==========================================================================

    // Enter keeps the name and closes the field; the tab takes the focus
    // back, so the keyboard shortcuts work straight away
    void textEditorReturnKeyPressed (juce::TextEditor& editor) override
    {
        if (&editor == &nameEditor)
        {
            commitName();
            EffectsFieldEditing::closeField (nameEditor);
        }
    }

    void textEditorFocusLost (juce::TextEditor& editor) override
    {
        if (&editor == &nameEditor)
            commitName();
    }

    void commitName()
    {
        if (ctx.isLoadingParameters || ! ctx.hasChannels())
            return;

        ctx.write (WFSParameterIDs::effectName, nameEditor.getText());
    }

    bool keyPressed (const juce::KeyPress& key, juce::Component* origin) override
    {
        if (origin == &nameEditor && key == juce::KeyPress::escapeKey)
        {
            nameEditor.setText (ctx.read (WFSParameterIDs::effectName).toString(), false);
            EffectsFieldEditing::closeField (nameEditor);
            return true;
        }

        // Tab / Shift+Tab: keep the name, then name the next / previous
        // effect, as on the Inputs tab.
        if (origin == &nameEditor && key.getKeyCode() == juce::KeyPress::tabKey)
        {
            if (ctx.parameters.getNumEffectChannels() <= 1)
                return true;

            commitName();
            channelSelector.setSelectedChannelProgrammatically (
                channelSelector.adjacentChannel (key.getModifiers().isShiftDown() ? -1 : 1));
            nameEditor.grabKeyboardFocus();
            nameEditor.selectAll();
            return true;
        }

        return false;
    }

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        // 1. The channel count, from <IO>
        if (property == WFSParameterIDs::effectChannels)
        {
            listChannels();
            if (ctx.hasChannels())
                loadChannelParameters (ctx.currentChannel);

            updateVisibility();
            resized();
            return;
        }

        // 2. The map toggle, wherever it is written from
        if (property == WFSParameterIDs::effectsMapVisible)
        {
            refreshMapVisibilityButton();
            return;
        }

        // 2b. The nine globals: the Settings panel shows them, and the
        //     link-group NAMES are read by the channel combo, the chain badge
        //     and the sends matrix, so all four follow a change - including
        //     the panel's own, which is how an undo shows up there.
        if (tree.hasType (WFSParameterIDs::EffectsGlobal))
        {
            settingsPanel.loadParameters();
            if (property == WFSParameterIDs::effectsGlobalMaxDelaySeconds && ctx.hasChannels())
            {
                const juce::ScopedValueSetter<bool> loadingScope (ctx.isLoadingParameters, true);
                chainPanel.loadParameters();     // Pattern-mode tap times are clamped to it
            }
            if (property == WFSParameterIDs::effectsGlobalLinkNames && ctx.hasChannels())
            {
                rebuildLinkGroupItems();
                chainPanel.loadParameters();
                sendsPanel.refresh();
            }
            return;
        }

        // 2c. The pause latch of any effect: whether all are paused
        if (property == WFSParameterIDs::effectOtomoPauseResume)
            juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<EffectsTab> (this)]
            {
                if (safe != nullptr)
                    safe->movementsPanel.showPauseAllState();
            });

        // 3. OUR OWN WRITES STOP HERE. Without this, every delta of a drag
        //    would schedule a full channel reload, which floods the message
        //    queue and fights the hand that is dragging.
        if (ctx.isSelfWriting || ctx.isLoadingParameters)
            return;

        // 4. Anything else under the SELECTED <Effect>: one coalesced reload.
        //    The walk is by node TYPE and counts Effect children, because that
        //    is how every effects accessor resolves a channel.
        auto node = tree;
        while (node.isValid() && ! node.hasType (WFSParameterIDs::Effect))
            node = node.getParent();

        if (! node.isValid())
            return;

        auto effects = node.getParent();
        int dense = 0;
        for (int i = 0; i < effects.getNumChildren(); ++i)
        {
            auto child = effects.getChild (i);
            if (! child.hasType (WFSParameterIDs::Effect))
                continue;

            if (child == node)
                break;

            ++dense;
        }

        if (dense != ctx.slot() || channelReloadPending)
            return;

        channelReloadPending = true;
        juce::MessageManager::callAsync ([this]
        {
            channelReloadPending = false;
            loadChannelParameters (ctx.currentChannel);
        });
    }

    //==========================================================================
    // Hover help
    //==========================================================================

    void setupHelpText()
    {
        ctx.helpTextMap[&channelSelector]     = LOC ("effects.help.channelSelector");
        ctx.helpTextMap[&nameEditor]          = LOC ("effects.help.name");
        ctx.helpTextMap[&linkGroupCombo]      = LOC ("effects.help.linkGroup");
        ctx.helpTextMap[&muteButton]          = LOC ("effects.help.mute");
        ctx.helpTextMap[&soloButton]          = LOC ("effects.help.solo");
        ctx.helpTextMap[&mapVisibilityButton] = LOC ("effects.help.mapVisible");
        ctx.helpTextMap[&mapEditButton]       = LOC ("effects.help.editOnMap");
        ctx.helpTextMap[&soloEffectsButton]   = LOC ("effects.help.soloEffects");
        ctx.helpTextMap[&clearButton]         = LOC ("effects.help.clear");
        ctx.helpTextMap[&loopGuardLed]        = LOC ("effects.help.loopGuard");
        ctx.helpTextMap[&cycleLed]            = LOC ("effects.help.cycle");
        ctx.helpTextMap[&entryLed]            = LOC ("effects.help.entry");
        ctx.helpTextMap[&storeButton]         = LOC ("effects.help.storeConfig");
        ctx.helpTextMap[&reloadButton]        = LOC ("effects.help.reloadConfig");
        ctx.helpTextMap[&reloadBackupButton]  = LOC ("effects.help.reloadBackup");
        ctx.helpTextMap[&importButton]        = LOC ("effects.help.import");
        ctx.helpTextMap[&exportButton]        = LOC ("effects.help.export");
        ctx.helpTextMap[&subTabBar]           = LOC ("effects.help.subTabs");

        for (auto* b : { &channelHelpButton, &chainHelpButton, &sendsHelpButton,
                         &movementsHelpButton, &settingsHelpButton })
            ctx.helpTextMap[b] = LOC ("effects.help.helpCard");

        using namespace WFSParameterIDs;
        const juce::String fx (WFSNetwork::OSCPaths::EFFECT_PREFIX);
        ctx.oscMethodMap[&channelSelector]     = fx + "selected <ID>";
        ctx.oscMethodMap[&nameEditor]          = EffectsTabContext::oscLine (effectName);
        ctx.oscMethodMap[&linkGroupCombo]      = EffectsTabContext::oscLine (effectLinkGroup);
        ctx.oscMethodMap[&muteButton]          = EffectsTabContext::oscLine (effectMute);
        ctx.oscMethodMap[&soloButton]          = EffectsTabContext::oscLine (effectSolo);
        ctx.oscMethodMap[&mapVisibilityButton] = EffectsTabContext::oscLine (effectsMapVisible);
        ctx.oscMethodMap[&mapEditButton]       = fx + "editOnMap <0|1>";
        ctx.oscMethodMap[&clearButton]         = fx + "clear <ID>  |  " + fx + "clearAll";
    }

    void setupMouseListeners()
    {
        // Both maps: a control may have an OSC line and no help text yet.
        std::set<juce::Component*> hovered;
        for (auto& entry : ctx.helpTextMap)  hovered.insert (entry.first);
        for (auto& entry : ctx.oscMethodMap) hovered.insert (entry.first);
        for (auto* c : hovered)
            c->addMouseListener (this, true);

        ctx.hoverListener = this;
    }

    void mouseEnter (const juce::MouseEvent& e) override
    {
        if (ctx.statusBar == nullptr)
            return;

        // Walk up: a ComboBox hands us its internal child, not itself. The
        // first ancestor in EITHER map is the control; both lines come from it.
        for (auto* c = e.eventComponent; c != nullptr && c != this; c = c->getParentComponent())
        {
            const auto help = ctx.helpTextMap.find (c);
            const auto osc  = ctx.oscMethodMap.find (c);
            if (help != ctx.helpTextMap.end() || osc != ctx.oscMethodMap.end())
            {
                ctx.statusBar->setHelpText (help != ctx.helpTextMap.end() ? help->second : juce::String());
                ctx.statusBar->setOscMethod (osc != ctx.oscMethodMap.end() ? osc->second : juce::String());
                return;
            }
        }
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        if (ctx.statusBar != nullptr)
            ctx.statusBar->clearText();
    }

    //==========================================================================
    int scaled (int ref) const
    {
        return juce::jmax (static_cast<int> (ref * 0.65f), static_cast<int> (ref * layoutScale));
    }

    EffectsTabContext ctx;

    juce::ValueTree effectsTree;
    juce::ValueTree configTree;
    juce::ValueTree ioTree;

    float layoutScale = 1.0f;
    int headerHeight = 60;
    int footerHeight = 50;
    juce::Rectangle<int> subTabContentArea;
    bool channelReloadPending = false;

    // Session-only header state. None of it is a parameter: solo and edit-on-map
    // are monitoring, and the group-mute latch is only which way the button
    // will act next.
    bool soloEffectsActive = false;
    bool mapEditActive = false;

    // Header
    ChannelSelectorButton channelSelector { "Effect" };
    juce::Label nameLabel;
    juce::TextEditor nameEditor;
    juce::Label groupLabel;
    juce::ComboBox linkGroupCombo;
    juce::TextButton muteButton;
    LongPressButton soloButton { 800 };
    juce::TextButton mapVisibilityButton;
    juce::TextButton mapEditButton;
    LongPressButton soloEffectsButton { 800 };
    LongPressButton clearButton { 800 };
    StateLed loopGuardLed { juce::Colour (0xFFFF5722) };
    StateLed cycleLed     { juce::Colour (0xFFD4A017) };
    StateLed entryLed     { juce::Colour (0xFF4CAF50) };

    // Sub-tabs
    juce::TabbedButtonBar subTabBar { juce::TabbedButtonBar::TabsAtTop };
    EffectsChannelPanel channelPanel { ctx };
    EffectsMovementsPanel movementsPanel { ctx };
    EffectsSendsPanel sendsPanel { ctx };
    EffectsChainPanel chainPanel { ctx };
    EffectsSettingsPanel settingsPanel { ctx };
    juce::Label placeholderLabel;
    juce::Label noChannelsLabel;

    // Help cards, one per sub-tab
    HelpCardButton channelHelpButton, chainHelpButton, sendsHelpButton, movementsHelpButton, settingsHelpButton;
    HelpCard channelHelpCard, chainHelpCard, sendsHelpCard, movementsHelpCard, settingsHelpCard;

    // Footer
    LongPressButton storeButton { 1000 };
    LongPressButton reloadButton { 1000 };
    LongPressButton reloadBackupButton { 1000 };
    LongPressButton importButton { 1000 };
    LongPressButton exportButton { 1000 };

    // Footer row 1 - the snapshot row (the SnapshotSession's; see snapshots/SnapshotRow.h)
    SnapshotRow snapshotRow;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (EffectsTab)
};
