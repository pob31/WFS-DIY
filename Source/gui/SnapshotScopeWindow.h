#pragma once

#include <JuceHeader.h>
#include <set>
#include "../WfsParameters.h"
#include "../Parameters/WFSParameterIDs.h"
#include "../Parameters/WFSFileManager.h"
#include "../Parameters/ParameterDirtyTracker.h"
#include "../Localization/LocalizationManager.h"
#include "ColorScheme.h"
#include "WfsLookAndFeel.h"
#include "WindowUtils.h"
#include "ScreenShareRendering.h"
#include "HelpCard.h"
#include "buttons/LongPressButton.h"
#include "DuplicateNameWarning.h"
#include "RefreshableComboBox.h"
#include "MessageBoxes.h"

/**
 * Snapshot Scope Window
 * Allows editing the scope of a snapshot with parameter-level, per-channel control.
 * Parameters are grouped into scope items and organized by sections.
 *
 * A snapshot carries two families (plan revision 8): the inputs and the effects.
 * Each has its own grid (a ScopeMatrix over its own item table), shown on its own
 * tab of this one window; the Inputs tab's and the Effects tab's snapshot rows
 * both open it, each on its own family. Everything above the grids - apply mode,
 * QLab, dirty tracking, templates, the MIDI trigger, OK / Update - is the
 * snapshot's, so it is shared.
 */

//==============================================================================
// Scope Grid Component - Handles the scrollable grid of cells
//==============================================================================
class ScopeGridComponent : public juce::Component
{
public:
    using ExtendedScope = WFSFileManager::ExtendedSnapshotScope;
    using ScopeMatrix = WFSFileManager::ScopeMatrix;
    using ScopeItem = WFSFileManager::ScopeItem;
    using InclusionState = ScopeMatrix::InclusionState;

    /** One family's grid: `scopeRef` is that family's matrix (scope.inputs or
        scope.effects), and its table gives the rows. */
    ScopeGridComponent (ScopeMatrix& scopeRef, int numChannelsValue,
                        const ParameterDirtyTracker* dirtyTrackerPtr = nullptr)
        : scope (scopeRef), numChannels (numChannelsValue), dirtyTracker (dirtyTrackerPtr)
    {
        buildLayout();
    }

    void buildLayout()
    {
        visibleRows.clear();
        sectionStartRows.clear();

        const auto& sections = scope.getTable().sectionIds;
        int currentRow = 0;

        for (const auto& sectionId : sections)
        {
            if (hiddenSections.count (sectionId.toString()) > 0)
                continue;

            // Add section header row
            sectionStartRows[sectionId.toString()] = currentRow;
            visibleRows.push_back ({ sectionId.toString(), true, true });  // isSection = true
            ++currentRow;

            // Add items for this section if expanded
            if (expandedSections.find (sectionId.toString()) == expandedSections.end())
                expandedSections[sectionId.toString()] = true;  // Default: expanded

            if (expandedSections[sectionId.toString()])
            {
                for (const auto* item : scope.getTable().itemsForSection (sectionId))
                {
                    visibleRows.push_back ({ item->itemId, false, false });
                    ++currentRow;
                }
            }
        }

        updateSize();
    }

    void updateSize()
    {
        int width = paramLabelWidth + numChannels * cellSize;
        int height = static_cast<int> (visibleRows.size()) * cellSize;
        setSize (width, height);
    }

    void paint (juce::Graphics& g) override
    {
        const auto& colors = ColorScheme::get();

        // Draw grid background
        g.fillAll (colors.surfaceCard);

        // Draw cells
        for (int row = 0; row < static_cast<int> (visibleRows.size()); ++row)
        {
            const auto& rowInfo = visibleRows[static_cast<size_t> (row)];
            int y = row * cellSize;

            if (rowInfo.isSection)
            {
                // Section header row
                drawSectionHeader (g, row, y, rowInfo.id);
            }
            else
            {
                // Item row
                drawItemRow (g, row, y, rowInfo.id);
            }
        }

        // The names stay in sight when the channels scroll
        for (int row = 0; row < static_cast<int> (visibleRows.size()); ++row)
        {
            const auto& rowInfo = visibleRows[static_cast<size_t> (row)];
            const juce::Graphics::ScopedSaveState state (g);
            g.addTransform (juce::AffineTransform::translation (static_cast<float> (scrolledX), 0.0f));
            if (rowInfo.isSection)
                drawSectionLabel (g, row * cellSize, rowInfo.id);
            else
                drawItemLabel (g, row * cellSize, rowInfo.id);
        }

        // Draw grid lines
        g.setColour (colors.chromeDivider.withAlpha (0.3f));
        for (int row = 0; row <= static_cast<int> (visibleRows.size()); ++row)
        {
            int y = row * cellSize;
            g.drawHorizontalLine (y, 0.0f, static_cast<float> (getWidth()));
        }
        for (int col = 0; col <= numChannels; ++col)
        {
            int x = paramLabelWidth + col * cellSize;
            if (x >= paramLabelWidth + scrolledX)
                g.drawVerticalLine (x, 0.0f, static_cast<float> (getHeight()));
        }
    }

    /** How far the grid is scrolled to the right. */
    void setScrolledX (int x)
    {
        if (std::exchange (scrolledX, x) != x)
            repaint();
    }

    void drawSectionLabel (juce::Graphics& g, int y, const juce::String& sectionId)
    {
        const auto& colors = ColorScheme::get();
        bool expanded = expandedSections[sectionId];

        // Section background
        g.setColour (colors.backgroundAlt);
        g.fillRect (0, y, paramLabelWidth, cellSize);

        // Triangle icon
        juce::Path triangle;
        float triX = 8.0f;
        float triY = static_cast<float> (y) + cellSize / 2.0f;
        float triSize = 8.0f;

        if (expanded)
        {
            // Pointing down
            triangle.addTriangle (triX, triY - triSize / 2,
                                  triX + triSize, triY - triSize / 2,
                                  triX + triSize / 2, triY + triSize / 2);
        }
        else
        {
            // Pointing right
            triangle.addTriangle (triX, triY - triSize / 2,
                                  triX, triY + triSize / 2,
                                  triX + triSize, triY);
        }

        g.setColour (colors.textPrimary);
        g.fillPath (triangle);

        // Section name
        juce::String displayName = getSectionDisplayName (sectionId);
        g.setFont (juce::Font (juce::FontOptions (juce::jmax(10.0f, 14.0f * WfsLookAndFeel::uiScale)).withStyle ("Bold")));
        g.drawText (displayName, 22, y, paramLabelWidth - 26, cellSize, juce::Justification::centredLeft);
    }

    void drawSectionHeader (juce::Graphics& g, int /*row*/, int y, const juce::String& sectionId)
    {
        // Draw section state cells for each channel
        for (int ch = 0; ch < numChannels; ++ch)
        {
            int x = paramLabelWidth + ch * cellSize;
            auto chState = scope.getSectionStateForChannel (juce::Identifier (sectionId), ch);
            drawStateCell (g, x, y, chState, true);

            // Draw dirty earmark if any item in this section was modified
            if (dirtyTracker != nullptr)
            {
                for (const auto* item : scope.getTable().itemsForSection (juce::Identifier (sectionId)))
                {
                    if (dirtyTracker->isDirty (item->itemId, ch))
                    {
                        drawDirtyEarmark (g, x, y);
                        break;
                    }
                }
            }
        }
    }

    void drawItemLabel (juce::Graphics& g, int y, const juce::String& itemId)
    {
        const auto& colors = ColorScheme::get();

        // Item label
        g.setColour (colors.surfaceCard);
        g.fillRect (0, y, paramLabelWidth, cellSize);

        juce::String displayName = getItemDisplayName (itemId);
        g.setColour (colors.textPrimary);
        g.setFont (juce::Font (juce::FontOptions (juce::jmax(8.0f, 12.0f * WfsLookAndFeel::uiScale))));
        g.drawText (displayName, 22, y, paramLabelWidth - 26, cellSize, juce::Justification::centredLeft);
    }

    void drawItemRow (juce::Graphics& g, int /*row*/, int y, const juce::String& itemId)
    {
        // Draw cells for each channel
        for (int ch = 0; ch < numChannels; ++ch)
        {
            int x = paramLabelWidth + ch * cellSize;
            bool included = scope.isIncluded (itemId, ch);
            drawStateCell (g, x, y, included ? InclusionState::AllIncluded : InclusionState::AllExcluded, false);

            // Draw dirty earmark if parameter was modified by user
            if (dirtyTracker != nullptr && dirtyTracker->isDirty (itemId, ch))
                drawDirtyEarmark (g, x, y);
        }
    }

    void drawStateCell (juce::Graphics& g, int x, int y, InclusionState state, bool /*isSection*/)
    {
        const auto& colors = ColorScheme::get();
        auto cellBounds = juce::Rectangle<float> (static_cast<float> (x) + 2, static_cast<float> (y) + 2,
                                                   static_cast<float> (cellSize) - 4, static_cast<float> (cellSize) - 4);

        if (state == InclusionState::AllIncluded)
        {
            g.setColour (colors.accentGreen);
            g.fillRoundedRectangle (cellBounds, 3.0f);
        }
        else if (state == InclusionState::AllExcluded)
        {
            g.setColour (colors.surfaceCard.darker (0.15f));
            g.fillRoundedRectangle (cellBounds, 3.0f);
            g.setColour (colors.chromeDivider);
            g.drawRoundedRectangle (cellBounds, 3.0f, 1.0f);
        }
        else  // Partial
        {
            // Draw striped pattern
            drawStripedPattern (g, cellBounds);
        }
    }

    void drawStripedPattern (juce::Graphics& g, juce::Rectangle<float> bounds)
    {
        const auto& colors = ColorScheme::get();
        auto greenColor = colors.accentGreen;
        auto greyColor = colors.surfaceCard.darker (0.15f);

        g.saveState();
        g.reduceClipRegion (bounds.toNearestInt());

        // Fill background with grey
        g.setColour (greyColor);
        g.fillRoundedRectangle (bounds, 3.0f);

        // Draw diagonal green stripes
        const float stripeWidth = 4.0f;
        float startX = bounds.getX() - bounds.getHeight();

        g.setColour (greenColor);
        for (float sx = startX; sx < bounds.getRight(); sx += stripeWidth * 2)
        {
            juce::Path stripe;
            stripe.startNewSubPath (sx, bounds.getBottom());
            stripe.lineTo (sx + bounds.getHeight(), bounds.getY());
            stripe.lineTo (sx + bounds.getHeight() + stripeWidth, bounds.getY());
            stripe.lineTo (sx + stripeWidth, bounds.getBottom());
            stripe.closeSubPath();
            g.fillPath (stripe);
        }

        g.restoreState();
    }

    void drawDirtyEarmark (juce::Graphics& g, int x, int y)
    {
        float sz = static_cast<float> (cellSize) * 0.35f;
        float cx = static_cast<float> (x) + static_cast<float> (cellSize) - 2.0f;
        float cy = static_cast<float> (y) + 2.0f;

        juce::Path earmark;
        earmark.addTriangle (cx - sz, cy, cx, cy, cx, cy + sz);

        g.setColour (juce::Colour (0xFFE6B800));  // Golden yellow
        g.fillPath (earmark);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        int row = e.y / cellSize;
        int col = (e.x - paramLabelWidth) / cellSize;

        if (row < 0 || row >= static_cast<int> (visibleRows.size()))
            return;

        const auto& rowInfo = visibleRows[static_cast<size_t> (row)];

        const int labelX = e.x - scrolledX;   // the names do not scroll

        if (labelX < paramLabelWidth)
        {
            // Clicked on label area
            if (rowInfo.isSection)
            {
                // Check if clicked on triangle area (expand/collapse)
                if (labelX < 20)
                {
                    expandedSections[rowInfo.id] = !expandedSections[rowInfo.id];
                    buildLayout();
                    if (onLayoutChanged)
                        onLayoutChanged();
                }
                else
                {
                    // Toggle entire section for all channels
                    auto sectionId = juce::Identifier (rowInfo.id);
                    auto state = scope.getSectionState (sectionId, numChannels);
                    bool newState = (state != InclusionState::AllIncluded);
                    scope.setSectionForAllChannels (sectionId, newState, numChannels);
                }
            }
            else
            {
                // Toggle item for all channels
                auto state = InclusionState::AllIncluded;
                for (int ch = 0; ch < numChannels; ++ch)
                {
                    if (!scope.isIncluded (rowInfo.id, ch))
                    {
                        state = InclusionState::Partial;
                        break;
                    }
                }
                bool newState = (state != InclusionState::AllIncluded);
                scope.setItemForAllChannels (rowInfo.id, newState, numChannels);
            }
        }
        else if (col >= 0 && col < numChannels)
        {
            // Clicked on a cell
            if (rowInfo.isSection)
            {
                // Toggle section for this channel
                auto sectionId = juce::Identifier (rowInfo.id);
                auto state = scope.getSectionStateForChannel (sectionId, col);
                bool newState = (state != InclusionState::AllIncluded);

                for (const auto* item : scope.getTable().itemsForSection (sectionId))
                    scope.setIncluded (item->itemId, col, newState);
            }
            else
            {
                // Toggle single item for this channel
                scope.toggle (rowInfo.id, col);
            }
        }

        repaint();
        if (onScopeChanged)
            onScopeChanged();
    }

    juce::String getSectionDisplayName (const juce::String& sectionId) const
    {
        // The family's table names each section's heading key.
        const auto key = scope.getTable().sectionLabelKey (juce::Identifier (sectionId));
        return key.isNotEmpty() ? LOC (key) : sectionId;
    }

    juce::String getItemDisplayName (const juce::String& itemId) const
    {
        if (const auto* item = scope.getTable().find (itemId))
            return item->displayName;
        return itemId;
    }

    std::function<void()> onScopeChanged;
    std::function<void()> onLayoutChanged;

    /** Sections to hide from the grid (e.g. "Sampler" when disabled) */
    std::set<juce::String> hiddenSections;

    int cellSize = 22;
    int paramLabelWidth = 140;

    void updateScaledSizes()
    {
        const float us = WfsLookAndFeel::uiScale;
        cellSize = juce::jmax(15, static_cast<int>(22.0f * us));
        paramLabelWidth = juce::jmax(90, static_cast<int>(140.0f * us));
        updateSize();
    }

private:
    struct RowInfo
    {
        juce::String id;
        bool isSection;
        bool expanded;
    };

    ScopeMatrix& scope;
    int numChannels;
    int scrolledX = 0;
    const ParameterDirtyTracker* dirtyTracker = nullptr;
    std::vector<RowInfo> visibleRows;
    std::map<juce::String, bool> expandedSections;
    std::map<juce::String, int> sectionStartRows;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ScopeGridComponent)
};

//==============================================================================
// Channel Header Component
//==============================================================================
class ScopeChannelHeader : public juce::Component
{
public:
    using ScopeMatrix = WFSFileManager::ScopeMatrix;
    using InclusionState = ScopeMatrix::InclusionState;

    /** channelNumbersIn labels the columns (the channels' permanent numbers);
        empty = dense 1..n. */
    ScopeChannelHeader (ScopeMatrix& scopeRef, int numChannelsValue,
                        std::vector<int> channelNumbersIn = {})
        : scope (scopeRef), numChannels (numChannelsValue),
          channelNumbers (std::move (channelNumbersIn))
    {
    }

    void paint (juce::Graphics& g) override
    {
        const auto& colors = ColorScheme::get();
        g.fillAll (colors.backgroundAlt);

        // Draw "All" button in corner
        auto allBounds = juce::Rectangle<float> (2.0f, 2.0f,
                                                  static_cast<float> (paramLabelWidth) - 4.0f,
                                                  static_cast<float> (headerHeight) - 4.0f);

        auto overallState = scope.getOverallState (numChannels);
        if (overallState == InclusionState::AllIncluded)
            g.setColour (colors.accentGreen);
        else if (overallState == InclusionState::AllExcluded)
            g.setColour (colors.surfaceCard.darker (0.15f));
        else
            g.setColour (colors.accentGreen.interpolatedWith (colors.surfaceCard.darker (0.15f), 0.5f));

        g.fillRoundedRectangle (allBounds, 3.0f);
        g.setColour (colors.textPrimary);
        g.setFont (juce::Font (juce::FontOptions (juce::jmax(8.0f, 11.0f * WfsLookAndFeel::uiScale)).withStyle ("Bold")));
        g.drawText (LOC("snapshotScope.all"), allBounds.toNearestInt(), juce::Justification::centred);

        // Draw channel numbers, over the columns as they are scrolled
        g.reduceClipRegion (paramLabelWidth, 0, juce::jmax (0, getWidth() - paramLabelWidth), getHeight());
        g.setOrigin (-scrolledX, 0);
        for (int ch = 0; ch < numChannels; ++ch)
        {
            int x = paramLabelWidth + ch * cellSize;
            auto chState = scope.getChannelState (ch);

            auto cellBounds = juce::Rectangle<float> (static_cast<float> (x) + 2.0f, 2.0f,
                                                       static_cast<float> (cellSize) - 4.0f,
                                                       static_cast<float> (headerHeight) - 4.0f);

            if (chState == InclusionState::AllIncluded)
                g.setColour (colors.accentGreen);
            else if (chState == InclusionState::AllExcluded)
                g.setColour (colors.surfaceCard.darker (0.15f));
            else
                g.setColour (colors.accentGreen.interpolatedWith (colors.surfaceCard.darker (0.15f), 0.5f));

            g.fillRoundedRectangle (cellBounds, 3.0f);

            g.setColour (colors.textPrimary);
            g.setFont (juce::Font (juce::FontOptions (juce::jmax(7.0f, 10.0f * WfsLookAndFeel::uiScale))));
            // Columns are slots; the label is the channel's PERMANENT number
            g.drawText (juce::String (ch < static_cast<int> (channelNumbers.size())
                                          ? channelNumbers[static_cast<size_t> (ch)]
                                          : ch + 1),
                        cellBounds.toNearestInt(), juce::Justification::centred);
        }
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        if (e.x < paramLabelWidth)
        {
            // Clicked on "All" button - toggle everything
            auto state = scope.getOverallState (numChannels);
            bool newState = (state != InclusionState::AllIncluded);
            scope.setAll (newState, numChannels);
        }
        else
        {
            // Clicked on channel header - toggle entire channel
            int ch = (e.x + scrolledX - paramLabelWidth) / cellSize;
            if (ch >= 0 && ch < numChannels)
            {
                auto state = scope.getChannelState (ch);
                bool newState = (state != InclusionState::AllIncluded);
                scope.setAllItemsForChannel (ch, newState);
            }
        }

        repaint();
        if (onScopeChanged)
            onScopeChanged();
    }

    std::function<void()> onScopeChanged;

    void setScrolledX (int x)
    {
        if (std::exchange (scrolledX, x) != x)
            repaint();
    }

    int cellSize = 22;
    int paramLabelWidth = 140;
    int headerHeight = 24;
    int scrolledX = 0;

    void updateScaledSizes()
    {
        const float us = WfsLookAndFeel::uiScale;
        cellSize = juce::jmax(15, static_cast<int>(22.0f * us));
        paramLabelWidth = juce::jmax(90, static_cast<int>(140.0f * us));
        headerHeight = juce::jmax(16, static_cast<int>(24.0f * us));
    }

private:
    ScopeMatrix& scope;
    int numChannels;
    std::vector<int> channelNumbers;   // per-slot permanent numbers (empty = dense ch+1)

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ScopeChannelHeader)
};

//==============================================================================
// Snapshot Scope Content Component
//==============================================================================
class SnapshotScopeContent : public juce::Component,
                              public ColorScheme::Manager::Listener,
                              private juce::ChangeListener
{
public:
    using ExtendedScope = WFSFileManager::ExtendedSnapshotScope;
    using Family = WFSFileManager::SnapshotFamily;

    SnapshotScopeContent (WfsParameters& params, const juce::String& snapshotNameValue, ExtendedScope& scopeRef,
                          bool hasSelectedSnapshotValue, ParameterDirtyTracker* dirtyTrackerPtr = nullptr,
                          Family initialFamily = Family::Inputs)
        : parameters (params),
          snapshotName (snapshotNameValue),
          scope (scopeRef),
          originalScope (scopeRef),  // baseline captured before any auto-preselect below
          numChannels (params.getNumInputChannels()),
          numEffects (params.getNumEffectChannels()),
          hasSelectedSnapshot (hasSelectedSnapshotValue),
          dirtyTracker (dirtyTrackerPtr)
    {
        ColorScheme::Manager::getInstance().addListener (this);

        // Title label
        addAndMakeVisible (titleLabel);
        // Says which scope this is: the selected snapshot's (named), or the one
        // the next Store takes. OK only keeps the latter, so an operator who
        // edits a selected snapshot's grid and closes with OK must be able to
        // see that it was not the next snapshot's.
        titleLabel.setText (hasSelectedSnapshot ? LOC("snapshotScope.titleSelected").replace("{name}", snapshotName)
                                                : LOC("snapshotScope.titleNext"),
                            juce::dontSendNotification);
        titleLabel.setFont (juce::Font (juce::FontOptions (16.0f).withStyle ("Bold")));
        titleLabel.setJustificationType (juce::Justification::centred);

        // [X] by the name: drop the selection and go on editing this grid as the
        // next snapshot's scope (SnapshotSession carries the edits over).
        addChildComponent (clearSelectionButton);
        clearSelectionButton.setButtonText ("X");
        clearSelectionButton.setTooltip (LOC("snapshotScope.clearSelectionTooltip"));
        clearSelectionButton.setVisible (hasSelectedSnapshot);
        clearSelectionButton.onClick = [this]() { requestClearSelection(); };

        // Apply mode radio buttons
        addAndMakeVisible (applyModeLabel);
        applyModeLabel.setText (LOC("snapshotScope.applyScope"), juce::dontSendNotification);

        addAndMakeVisible (applySavingButton);
        applySavingButton.setButtonText (LOC("snapshotScope.whenSaving"));
        applySavingButton.setRadioGroupId (1);
        applySavingButton.setClickingTogglesState (true);
        applySavingButton.onClick = [this]() {
            scope.applyMode = ExtendedScope::ApplyMode::OnSave;
            updateSnapshotLoadCueVisibility();
            refreshUpdateScopeButtonVisibility();
        };

        addAndMakeVisible (applyRecallingButton);
        applyRecallingButton.setButtonText (LOC("snapshotScope.whenRecalling"));
        applyRecallingButton.setRadioGroupId (1);
        applyRecallingButton.setClickingTogglesState (true);
        applyRecallingButton.onClick = [this]() {
            scope.applyMode = ExtendedScope::ApplyMode::OnRecall;
            updateSnapshotLoadCueVisibility();
            refreshUpdateScopeButtonVisibility();
        };

        // Set initial state
        if (scope.applyMode == ExtendedScope::ApplyMode::OnSave)
            applySavingButton.setToggleState (true, juce::dontSendNotification);
        else
            applyRecallingButton.setToggleState (true, juce::dontSendNotification);

        // Channel header (fixed at top)
        {
            std::vector<int> channelNumbers;
            auto& vts = parameters.getValueTreeState();
            for (int slot = 0; slot < numChannels; ++slot)
                channelNumbers.push_back (vts.getInputChannelNumber (slot));
            channelHeader = std::make_unique<ScopeChannelHeader> (scope.inputs, numChannels,
                                                                  std::move (channelNumbers));
        }
        addAndMakeVisible (channelHeader.get());
        channelHeader->onScopeChanged = [this]() {
            gridComponent->repaint();
            refreshUpdateScopeButtonVisibility();
        };

        // Scrollable grid (pass dirty tracker for earmarks)
        gridComponent = std::make_unique<ScopeGridComponent> (scope.inputs, numChannels, dirtyTracker);

        // Hide Sampler section if sampler is globally disabled
        {
            auto config = params.getValueTreeState().getConfigState();
            auto ui = config.getChildWithName (WFSParameterIDs::UI);
            bool samplerOn = ui.isValid() && (bool) ui.getProperty (WFSParameterIDs::samplerEnabled, false);
            if (!samplerOn)
                gridComponent->hiddenSections.insert ("Sampler");
        }

        // Hide ADM Mapping section if no ADM-OSC target is configured
        {
            bool hasAdm = false;
            auto networkState = params.getValueTreeState().getNetworkState();
            for (int i = 0; i < networkState.getNumChildren(); ++i)
            {
                auto target = networkState.getChild (i);
                if (target.getType() != WFSParameterIDs::NetworkTarget) continue;
                int protocol = static_cast<int> (target.getProperty (WFSParameterIDs::networkTSProtocol, 0));
                if (protocol == 3)  // 3 = ADM-OSC — target line exists, regardless of tx/rx enable
                {
                    hasAdm = true;
                    break;
                }
            }
            if (!hasAdm)
                gridComponent->hiddenSections.insert ("ADMMapping");
        }

        if (!gridComponent->hiddenSections.empty())
            gridComponent->buildLayout();

        gridComponent->onScopeChanged = [this]() {
            channelHeader->repaint();
            refreshUpdateScopeButtonVisibility();
        };
        gridComponent->onLayoutChanged = [this]() { resized(); };

        addAndMakeVisible (viewport);
        viewport.setViewedComponent (gridComponent.get(), false);
        viewport.setScrollBarsShown (true, true);

        // The effects grid: the same two components over scope.effects
        std::vector<int> effectNumbers;
        for (int slot = 0; slot < numEffects; ++slot)
            effectNumbers.push_back (parameters.getValueTreeState().getEffectChannelNumber (slot));
        effectsHeader = std::make_unique<ScopeChannelHeader> (scope.effects, numEffects, std::move (effectNumbers));
        addChildComponent (effectsHeader.get());
        effectsHeader->onScopeChanged = [this]() {
            effectsGrid->repaint();
            refreshUpdateScopeButtonVisibility();
        };

        effectsGrid = std::make_unique<ScopeGridComponent> (scope.effects, numEffects, dirtyTracker);
        effectsGrid->onScopeChanged = [this]() {
            effectsHeader->repaint();
            refreshUpdateScopeButtonVisibility();
        };
        effectsGrid->onLayoutChanged = [this]() { resized(); };

        addChildComponent (effectsViewport);
        effectsViewport.setViewedComponent (effectsGrid.get(), false);
        effectsViewport.setScrollBarsShown (true, true);

        viewport.onScrolled = [this] (int x) { channelHeader->setScrolledX (x); gridComponent->setScrolledX (x); };
        effectsViewport.onScrolled = [this] (int x) { effectsHeader->setScrolledX (x); effectsGrid->setScrolledX (x); };

        addChildComponent (noEffectsLabel);
        noEffectsLabel.setText (LOC("snapshotScope.noEffectChannels"), juce::dontSendNotification);
        noEffectsLabel.setJustificationType (juce::Justification::centred);

        // One tab per family, the sub-tab bar every tab of the app uses.
        addAndMakeVisible (familyTabBar);
        familyTabBar.addTab (LOC("snapshotScope.families.inputs"), juce::Colour (0xFF2A2A2A), -1);
        familyTabBar.addTab (LOC("snapshotScope.families.effects"), juce::Colour (0xFF2A2A2A), -1);
        familyTabBar.setCurrentTabIndex (initialFamily == Family::Effects ? 1 : 0, false);
        familyTabBar.addChangeListener (this);
        showFamily (initialFamily);

        // Write to QLab radio option (exclusive with save/recall)
        addAndMakeVisible (writeToQLabToggle);
        writeToQLabToggle.setButtonText (LOC("snapshotScope.writeToQLab"));
        writeToQLabToggle.setTooltip (LOC("snapshotScope.writeToQLabTooltip"));
        writeToQLabToggle.setRadioGroupId (1);
        writeToQLabToggle.setClickingTogglesState (true);
        writeToQLabToggle.onClick = [this]() {
            updateSnapshotLoadCueVisibility();
        };
        // Restore persisted "Write to QLab" state
        {
            auto config = params.getValueTreeState().getConfigState();
            auto showSection = config.getChildWithName (WFSParameterIDs::Show);
            bool savedWriteToQLab = showSection.isValid()
                ? static_cast<bool> (showSection.getProperty (WFSParameterIDs::writeToQLab, false))
                : false;
            if (savedWriteToQLab)
                writeToQLabToggle.setToggleState (true, juce::sendNotification);
        }

        // "Write Snapshot Load Cue to QLab" checkbox (additive, not radio)
        addAndMakeVisible (writeSnapshotLoadCueToggle);
        writeSnapshotLoadCueToggle.setButtonText (LOC("snapshotScope.writeSnapshotLoadCue"));
        writeSnapshotLoadCueToggle.setTooltip (LOC("snapshotScope.writeSnapshotLoadCueTooltip"));
        // Restore persisted load cue state
        {
            auto config = params.getValueTreeState().getConfigState();
            auto showSection = config.getChildWithName (WFSParameterIDs::Show);
            bool savedLoadCue = showSection.isValid()
                ? static_cast<bool> (showSection.getProperty (WFSParameterIDs::writeSnapshotLoadCue, false))
                : false;
            writeSnapshotLoadCueToggle.setToggleState (savedLoadCue, juce::dontSendNotification);
        }

        // Dirty tracking controls
        addAndMakeVisible (autoPreselectToggle);
        autoPreselectToggle.setButtonText (LOC("snapshotScope.autoPreselectModified"));
        {
            // Load persisted toggle state from config
            auto config = params.getValueTreeState().getConfigState();
            auto showSection = config.getChildWithName (WFSParameterIDs::Show);
            bool savedState = showSection.isValid()
                                  ? static_cast<bool> (showSection.getProperty (WFSParameterIDs::autoPreselectDirty, false))
                                  : false;
            autoPreselectToggle.setToggleState (savedState, juce::dontSendNotification);
        }
        autoPreselectToggle.onClick = [this]() {
            // Persist the toggle state
            auto config = parameters.getValueTreeState().getConfigState();
            auto showSection = config.getChildWithName (WFSParameterIDs::Show);
            if (showSection.isValid())
                showSection.setProperty (WFSParameterIDs::autoPreselectDirty,
                                         autoPreselectToggle.getToggleState(), nullptr);

            // Apply immediately when toggled ON (new snapshots only)
            if (autoPreselectApplies())
                applyDirtyToScope();

            updateSelectModifiedVisibility();
        };

        addAndMakeVisible (selectModifiedButton);
        selectModifiedButton.setButtonText (LOC("snapshotScope.buttons.selectModified"));
        selectModifiedButton.setEnabled (dirtyTracker != nullptr && dirtyTracker->hasAnyDirty());
        selectModifiedButton.onClick = [this]() {
            applyDirtyToScope();
        };

        addChildComponent (clearChangesButton);
        clearChangesButton.setButtonText (LOC("snapshotScope.buttons.clearChanges"));
        clearChangesButton.setVisible (dirtyTracker != nullptr && dirtyTracker->hasAnyDirty());
        clearChangesButton.onClick = [this]() {
            if (dirtyTracker != nullptr)
                dirtyTracker->clearAll();
        };

        // Live dirty-state updates: repaint grid + update button when dirty flags change.
        // Deliberately does NOT rerun applyDirtyToScope here: auto-preselect applies on
        // window open and on OFF->ON transitions, not continuously — otherwise a later
        // dirty event would clobber any manual tick/untick the user just made.
        if (dirtyTracker != nullptr)
        {
            dirtyTracker->onDirtyStateChanged = [this]() {
                bool hasDirty = dirtyTracker != nullptr && dirtyTracker->hasAnyDirty();
                selectModifiedButton.setEnabled (hasDirty);
                clearChangesButton.setVisible (hasDirty);
                repaintPanes();
            };
        }

        // Hide "Select Modified" button where auto-preselect applies (redundant)
        selectModifiedButton.setVisible (! autoPreselectApplies());

        // Auto-preselect on open if it applies and there are dirty params
        if (autoPreselectApplies() && dirtyTracker != nullptr && dirtyTracker->hasAnyDirty())
            applyDirtyToScope();

        // Scope templates: named grid-only presets stored in <project>/snapshots/scopes
        addAndMakeVisible (templateLabel);
        templateLabel.setText (LOC("snapshotScope.templates.label"), juce::dontSendNotification);

        addAndMakeVisible (templateSelector);
        templateSelector.addItem (LOC("snapshotScope.templates.selectTemplate"), 1);
        templateSelector.onChange = [this]() { updateTemplateButtonStates(); };
        templateSelector.onPopupAboutToShow = [this]() { refreshTemplateList(); };

        addAndMakeVisible (storeTemplateButton);
        storeTemplateButton.setButtonText (LOC("snapshotScope.templates.store"));
        storeTemplateButton.setTooltip (LOC("snapshotScope.templates.storeTooltip"));
        storeTemplateButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xFF996633));  // Yellow-orange
        storeTemplateButton.onClick = [this]() { storeTemplate(); };

        addAndMakeVisible (reloadTemplateButton);
        reloadTemplateButton.setButtonText (LOC("snapshotScope.templates.reload"));
        reloadTemplateButton.setTooltip (LOC("snapshotScope.templates.reloadTooltip"));
        reloadTemplateButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xFF669933));  // Yellow-green
        reloadTemplateButton.onClick = [this]() { reloadTemplate(); };
        reloadTemplateButton.setEnabled (false);

        addAndMakeVisible (updateTemplateButton);
        updateTemplateButton.setButtonText (LOC("snapshotScope.templates.update"));
        updateTemplateButton.setTooltip (LOC("snapshotScope.templates.updateTooltip"));
        updateTemplateButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xFF996633));  // Yellow-orange
        updateTemplateButton.onClick = [this]() { updateTemplate(); };
        updateTemplateButton.setEnabled (false);

        addAndMakeVisible (deleteTemplateButton);
        deleteTemplateButton.setButtonText (LOC("snapshotScope.templates.deleteTemplate"));
        deleteTemplateButton.setTooltip (LOC("snapshotScope.templates.deleteTooltip"));
        deleteTemplateButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xFF661A33));  // Burgundy
        deleteTemplateButton.onClick = [this]() { deleteTemplate(); };
        deleteTemplateButton.setEnabled (false);

        refreshTemplateList();

        // MIDI note trigger. Per-snapshot binding; the input DEVICE is chosen in
        // Audio Interface > Device Settings and is machine-local.
        addAndMakeVisible (midiTriggerLabel);
        midiTriggerLabel.setText (LOC("snapshotScope.midi.label"), juce::dontSendNotification);

        addAndMakeVisible (midiTriggerEnable);
        midiTriggerEnable.setButtonText (LOC("snapshotScope.midi.enable"));
        midiTriggerEnable.setTooltip (LOC("snapshotScope.midi.tooltip"));
        midiTriggerEnable.onClick = [this]()
        {
            if (midiTriggerEnable.getToggleState())
            {
                scope.midiChannel = midiChannelCombo.getSelectedId();
                scope.midiNote    = midiNoteCombo.getSelectedId() - 1;
            }
            else
            {
                scope.clearMidiBinding();
            }

            refreshMidiRow();
        };

        addAndMakeVisible (midiChannelCombo);
        for (int ch = 1; ch <= 16; ++ch)
            midiChannelCombo.addItem (juce::String (ch), ch);
        midiChannelCombo.onChange = [this]() { commitMidiBinding(); };

        addAndMakeVisible (midiNoteCombo);
        // Bare note numbers: the trigger source is a DAW or a console, which
        // speak note numbers, and it sidesteps the C3-vs-C4 convention split.
        for (int n = 0; n <= 127; ++n)
            midiNoteCombo.addItem (juce::String (n), n + 1);
        midiNoteCombo.onChange = [this]() { commitMidiBinding(); };

        addAndMakeVisible (midiConflictLabel);
        midiConflictLabel.setJustificationType (juce::Justification::centredLeft);
        // At the default window width the label gets ~130 px: let the text
        // shrink before it is cut, and keep the whole sentence in the tooltip.
        midiConflictLabel.setMinimumHorizontalScale (0.5f);

        midiTriggerEnable.setToggleState (scope.hasMidiBinding(), juce::dontSendNotification);
        midiChannelCombo.setSelectedId (scope.hasMidiBinding() ? scope.midiChannel : 1,
                                        juce::dontSendNotification);
        midiNoteCombo.setSelectedId ((scope.hasMidiBinding() ? scope.midiNote : 60) + 1,
                                     juce::dontSendNotification);

        // A binding names a snapshot, so there is nothing to bind while the
        // window is editing the session scope for a not-yet-created snapshot.
        for (juce::Component* c : { (juce::Component*) &midiTriggerLabel,
                                    (juce::Component*) &midiTriggerEnable,
                                    (juce::Component*) &midiChannelCombo,
                                    (juce::Component*) &midiNoteCombo,
                                    (juce::Component*) &midiConflictLabel })
            c->setVisible (hasSelectedSnapshot);

        refreshMidiRow();

        // Action buttons
        addAndMakeVisible (saveButton);
        saveButton.setButtonText (LOC("snapshotScope.buttons.ok"));
        saveButton.onClick = [this]() {
            if (onSaveRequested)
                onSaveRequested (writeToQLabToggle.getToggleState(),
                                 writeSnapshotLoadCueToggle.getToggleState());
        };

        addAndMakeVisible (cancelButton);
        cancelButton.setButtonText (LOC("snapshotScope.buttons.cancel"));
        cancelButton.onClick = [this]() {
            if (onCloseRequested)
                onCloseRequested();
        };

        // Long-press: write the edited scope into the selected snapshot (shown
        // only when a snapshot is selected and the scope differs from it)
        addChildComponent (updateScopeButton);
        updateScopeButton.setButtonText (LOC("snapshotScope.buttons.updateSnapshotScope"));
        updateScopeButton.setTooltip (LOC("snapshotScope.buttons.updateSnapshotScopeTooltip"));
        updateScopeButton.setBaseColour (juce::Colour (0xFF996633));  // Yellow-orange, matches footer Update Snapshot
        updateScopeButton.onLongPress = [this]() {
            if (onUpdateScopeRequested)
                onUpdateScopeRequested (writeToQLabToggle.getToggleState(),
                                        writeSnapshotLoadCueToggle.getToggleState());
        };

        // Help card
        addAndMakeVisible(scopeHelpButton);
        addChildComponent(scopeHelpCard);
        scopeHelpCard.setContent(LOC("help.snapshotScope.title"), LOC("help.snapshotScope.body"));
        scopeHelpButton.setCard(&scopeHelpCard);

        refreshUpdateScopeButtonVisibility();
        applyTheme();
    }

    ~SnapshotScopeContent() override
    {
        familyTabBar.removeChangeListener (this);
        if (dirtyTracker != nullptr)
        {
            dirtyTracker->cancelPendingUpdate();
            dirtyTracker->onDirtyStateChanged = nullptr;
        }
        ColorScheme::Manager::getInstance().removeListener (this);
    }

    void colorSchemeChanged() override
    {
        applyTheme();
        repaint();
    }

    void applyTheme()
    {
        const auto& colors = ColorScheme::get();

        titleLabel.setColour (juce::Label::textColourId, colors.textPrimary);
        clearSelectionButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);
        applyModeLabel.setColour (juce::Label::textColourId, colors.textPrimary);
        templateLabel.setColour (juce::Label::textColourId, colors.textPrimary);
        storeTemplateButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);
        reloadTemplateButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);
        updateTemplateButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);
        deleteTemplateButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);

        saveButton.setColour (juce::TextButton::buttonColourId, colors.accentGreen);
        saveButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);

        cancelButton.setColour (juce::TextButton::buttonColourId, colors.buttonNormal);
        cancelButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);

        selectModifiedButton.setColour (juce::TextButton::buttonColourId, juce::Colour (0xFFB8960F));
        selectModifiedButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);

        clearChangesButton.setColour (juce::TextButton::buttonColourId, colors.buttonNormal);
        clearChangesButton.setColour (juce::TextButton::textColourOffId, colors.textPrimary);

        midiTriggerLabel.setColour (juce::Label::textColourId, colors.textPrimary);
        midiTriggerEnable.setColour (juce::ToggleButton::textColourId, colors.textPrimary);
        midiConflictLabel.setColour (juce::Label::textColourId, colors.accentRed);
        noEffectsLabel.setColour (juce::Label::textColourId, colors.textSecondary);
    }

    void paint (juce::Graphics& g) override
    {
        g.fillAll (ColorScheme::get().background);
    }

    void resized() override
    {
        // 701 = 635 + the 33 px MIDI trigger row (28 + 5) + the 33 px family tab
        // bar (28 + 5). Must stay in step with the default height in the window
        // constructor or the scale reference drifts.
        float ls = static_cast<float>(getHeight()) / 701.0f;
        auto sc = [ls](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * ls)); };

        auto bounds = getLocalBounds().reduced (sc(10));

        // Help button — top-right corner
        {
            const int btnSize = sc(22);
            scopeHelpButton.setBounds(getWidth() - sc(10) - btnSize, sc(6), btnSize, btnSize);
            // Help card — over the matrix area, offset right to not hide parameter names
            int cardW = juce::jmin(getWidth() - sc(180), 520);
            int cardH = scopeHelpCard.getIdealHeight(cardW);
            int cardX = getWidth() - sc(10) - cardW;
            int cardY = sc(140);
            scopeHelpCard.setBounds(cardX, cardY, cardW, cardH);
        }

        // Title, and the [X] just right of its centred text
        {
            auto titleRow = bounds.removeFromTop (sc(30));

            if (clearSelectionButton.isVisible())
            {
                // WfsLookAndFeel pads a text button 7 px on each side (on purpose,
                // to line it up with other controls), so a square face needs
                // bounds 14 px wider than they are tall.
                const int btnSize = sc(22);
                const int btnWidth = btnSize + 14;
                const int gap = sc(2);
                titleRow.reduce (btnWidth + gap, 0);   // both sides, so the text stays centred

                const int textWidth = juce::GlyphArrangement::getStringWidthInt (titleLabel.getFont(), titleLabel.getText());
                const int x = juce::jmin (titleRow.getCentreX() + textWidth / 2, titleRow.getRight()) + gap;
                clearSelectionButton.setBounds (x, titleRow.getCentreY() - btnSize / 2, btnWidth, btnSize);
            }

            titleLabel.setBounds (titleRow);
        }
        bounds.removeFromTop (sc(5));

        // Apply mode row (save / recall / QLab — mutually exclusive)
        auto modeRow = bounds.removeFromTop (sc(28));
        applyModeLabel.setBounds (modeRow.removeFromLeft (sc(90)));
        applySavingButton.setBounds (modeRow.removeFromLeft (sc(120)));
        modeRow.removeFromLeft (sc(10));
        applyRecallingButton.setBounds (modeRow.removeFromLeft (sc(140)));
        modeRow.removeFromLeft (sc(10));
        // Wide enough for "Write to QLab and Go.dot" (setCueingAvailable).
        writeToQLabToggle.setBounds (modeRow.removeFromLeft (juce::jmin (modeRow.getWidth(), sc(220))));
        bounds.removeFromTop (sc(5));

        // Snapshot load cue checkbox (below mode row, indented)
        if (writeSnapshotLoadCueToggle.isVisible())
        {
            auto loadCueRow = bounds.removeFromTop (sc(24));
            loadCueRow.removeFromLeft (sc(90));  // Align with radio buttons
            writeSnapshotLoadCueToggle.setBounds (loadCueRow.removeFromLeft (sc(300)));
        }
        bounds.removeFromTop (sc(5));

        // Dirty tracking row (auto-preselect toggle + select modified + clear changes)
        auto dirtyRow = bounds.removeFromTop (sc(28));
        autoPreselectToggle.setBounds (dirtyRow.removeFromLeft (sc(280)));
        dirtyRow.removeFromLeft (sc(10));
        if (selectModifiedButton.isVisible())
            selectModifiedButton.setBounds (dirtyRow.removeFromLeft (sc(130)));
        else
            dirtyRow.removeFromLeft (sc(130));  // reserve space to keep Clear Changes fixed
        dirtyRow.removeFromLeft (sc(10));
        clearChangesButton.setBounds (dirtyRow.removeFromLeft (sc(130)));
        bounds.removeFromTop (sc(5));

        // Scope templates row
        auto tplRow = bounds.removeFromTop (sc(28));
        templateLabel.setBounds (tplRow.removeFromLeft (sc(90)));
        templateSelector.setBounds (tplRow.removeFromLeft (sc(150)).reduced (0, sc(2)));
        tplRow.removeFromLeft (sc(8));
        for (auto* b : { &storeTemplateButton, &reloadTemplateButton, &updateTemplateButton, &deleteTemplateButton })
        {
            b->setBounds (tplRow.removeFromLeft (sc(76)));
            tplRow.removeFromLeft (sc(6));
        }
        bounds.removeFromTop (sc(5));

        // MIDI trigger row (hidden when no snapshot is selected — the height
        // reserved below is then simply given to the grid viewport)
        if (midiChannelCombo.isVisible())
        {
            auto midiRow = bounds.removeFromTop (sc(28));
            midiTriggerLabel.setBounds (midiRow.removeFromLeft (sc(90)));
            midiTriggerEnable.setBounds (midiRow.removeFromLeft (sc(170)));
            midiRow.removeFromLeft (sc(10));
            midiChannelCombo.setBounds (midiRow.removeFromLeft (sc(70)).reduced (0, sc(2)));
            midiRow.removeFromLeft (sc(8));
            midiNoteCombo.setBounds (midiRow.removeFromLeft (sc(80)).reduced (0, sc(2)));
            midiRow.removeFromLeft (sc(10));
            midiConflictLabel.setBounds (midiRow);
            bounds.removeFromTop (sc(5));
        }

        // Action buttons at bottom
        auto buttonRow = bounds.removeFromBottom (sc(35));
        bounds.removeFromBottom (sc(5));

        int buttonWidth = sc(100);
        int buttonSpacing = sc(20);
        int totalButtonWidth = buttonWidth * 2 + buttonSpacing;
        int buttonX = (buttonRow.getWidth() - totalButtonWidth) / 2;

        saveButton.setBounds (buttonX, buttonRow.getY(), buttonWidth, sc(30));
        cancelButton.setBounds (buttonX + buttonWidth + buttonSpacing, buttonRow.getY(), buttonWidth, sc(30));

        // Long-press update button, left-aligned so OK/Cancel never shift when it
        // appears. Width clamped to the free space left of OK (the window has no
        // minimum-size constrainer).
        int updateWidth = juce::jmax (0, juce::jmin (sc(190), buttonX - sc(10) - buttonRow.getX()));
        updateScopeButton.setBounds (buttonRow.getX(), buttonRow.getY(), updateWidth, sc(30));

        // Family tabs (Inputs / Effects) over the grid they switch
        familyTabBar.setBounds (bounds.removeFromTop (sc(28)));
        bounds.removeFromTop (sc(5));

        // Update scaled sizes for grids and headers
        gridComponent->updateScaledSizes();
        channelHeader->updateScaledSizes();
        effectsGrid->updateScaledSizes();
        effectsHeader->updateScaledSizes();

        // Both panes share the rect; showFamily decides which is visible.
        auto layoutPane = [bounds] (ScopeChannelHeader& header, ScopeGridComponent& grid,
                                    juce::Viewport& port, int channels)
        {
            auto area = bounds;
            int gridWidth = grid.paramLabelWidth + channels * grid.cellSize;
            header.setBounds (area.getX(), area.getY(), juce::jmin (gridWidth, area.getWidth()), header.headerHeight);
            area.removeFromTop (header.headerHeight);
            port.setBounds (area);
        };

        layoutPane (*channelHeader, *gridComponent, viewport, numChannels);
        layoutPane (*effectsHeader, *effectsGrid, effectsViewport, numEffects);
        noEffectsLabel.setBounds (bounds);
    }

    /** Show `family`'s grid (the rows' Edit Scope buttons each open their own). */
    void showFamily (Family family)
    {
        const bool effects = family == Family::Effects;
        familyTabBar.setCurrentTabIndex (effects ? 1 : 0, false);

        channelHeader->setVisible (! effects);
        viewport.setVisible (! effects);

        effectsHeader->setVisible (effects && numEffects > 0);
        effectsViewport.setVisible (effects && numEffects > 0);
        noEffectsLabel.setVisible (effects && numEffects == 0);
    }

    /** The grid on show. */
    Family getShownFamily() const
    {
        return familyTabBar.getCurrentTabIndex() == 1 ? Family::Effects : Family::Inputs;
    }

    /** The [X] by the name, also reached from a row's [X] while this is open. */
    void requestClearSelection()
    {
        if (onClearSelectionRequested)
            onClearSelectionRequested (writeToQLabToggle.getToggleState(),
                                       writeSnapshotLoadCueToggle.getToggleState());
    }

    std::function<void()> onCloseRequested;
    std::function<void(bool writeToQLab, bool writeSnapshotLoadCue)> onSaveRequested;
    std::function<void(bool writeToQLab, bool writeSnapshotLoadCue)> onUpdateScopeRequested;
    std::function<void(bool writeToQLab, bool writeSnapshotLoadCue)> onClearSelectionRequested;

    /** Enable/disable the QLab radio option based on whether a QLab target exists */
    void setQLabAvailable (bool available)
    {
        qlabAvailable = available;
        writeToQLabToggle.setEnabled (available);
        writeToQLabToggle.setAlpha (available ? 1.0f : 0.4f);

        // If QLab was selected but becomes unavailable, fall back to recall mode
        if (!available && writeToQLabToggle.getToggleState())
        {
            applyRecallingButton.setToggleState (true, juce::sendNotification);
        }

        updateSnapshotLoadCueVisibility();
    }

    /** The cueing systems a store or an update writes to: QLab, Go.dot, or
        both (Go.dot's authoring protocol). The radio and the load-cue box name
        what exists, and are offered when either does. */
    void setCueingAvailable (bool qlab, bool godot)
    {
        const char* which = qlab && godot ? "Both" : godot ? "GoDot" : "";
        const juce::String suffix (which);

        writeToQLabToggle.setButtonText (LOC ("snapshotScope.writeTo" + (suffix.isEmpty() ? juce::String ("QLab") : suffix)));
        writeToQLabToggle.setTooltip (LOC ("snapshotScope.writeTo" + (suffix.isEmpty() ? juce::String ("QLab") : suffix) + "Tooltip"));
        writeSnapshotLoadCueToggle.setButtonText (LOC ("snapshotScope.writeSnapshotLoadCue" + suffix));
        writeSnapshotLoadCueToggle.setTooltip (LOC ("snapshotScope.writeSnapshotLoadCue" + suffix + "Tooltip"));

        setQLabAvailable (qlab || godot);
    }

private:
    WfsParameters& parameters;
    juce::String snapshotName;
    ExtendedScope& scope;
    ExtendedScope originalScope;  // as opened — drives "changes made" detection
    int numChannels;
    int numEffects;
    bool hasSelectedSnapshot = false;

    juce::Label titleLabel;
    juce::TextButton clearSelectionButton;
    juce::Label applyModeLabel;
    juce::ToggleButton applySavingButton;
    juce::ToggleButton applyRecallingButton;

    /** Tells the header above it, and the names in it, how far it is scrolled. */
    struct GridViewport final : juce::Viewport
    {
        std::function<void (int)> onScrolled;
        void visibleAreaChanged (const juce::Rectangle<int>& area) override
        {
            if (onScrolled)
                onScrolled (area.getX());
        }
    };

    // The input grid, and the effects grid behind the family tab bar
    std::unique_ptr<ScopeChannelHeader> channelHeader;
    std::unique_ptr<ScopeGridComponent> gridComponent;
    GridViewport viewport;

    juce::TabbedButtonBar familyTabBar { juce::TabbedButtonBar::TabsAtTop };
    std::unique_ptr<ScopeChannelHeader> effectsHeader;
    std::unique_ptr<ScopeGridComponent> effectsGrid;
    GridViewport effectsViewport;
    juce::Label noEffectsLabel;

    juce::ToggleButton writeToQLabToggle;
    juce::ToggleButton writeSnapshotLoadCueToggle;
    juce::ToggleButton autoPreselectToggle;
    juce::TextButton selectModifiedButton;
    juce::TextButton clearChangesButton;
    juce::Label templateLabel;
    RefreshableComboBox templateSelector;
    juce::TextButton storeTemplateButton;
    juce::TextButton reloadTemplateButton;
    juce::TextButton updateTemplateButton;
    juce::TextButton deleteTemplateButton;

    // MIDI note trigger row. Per-snapshot binding; the input DEVICE is chosen in
    // Audio Interface > Device Settings and is machine-local.
    juce::Label        midiTriggerLabel;
    juce::ToggleButton midiTriggerEnable;
    juce::ComboBox     midiChannelCombo;   // ids 1..16 == MIDI channels 1..16
    juce::ComboBox     midiNoteCombo;      // id = note + 1 (ComboBox id 0 means "none")
    juce::Label        midiConflictLabel;
    bool               hasMidiConflict = false;

    juce::TextButton saveButton;
    juce::TextButton cancelButton;
    LongPressButton updateScopeButton;
    bool qlabAvailable = false;
    ParameterDirtyTracker* dirtyTracker = nullptr;
    HelpCardButton scopeHelpButton;
    HelpCard scopeHelpCard;

    void changeListenerCallback (juce::ChangeBroadcaster*) override
    {
        showFamily (familyTabBar.getCurrentTabIndex() == 1 ? Family::Effects : Family::Inputs);
    }

    void repaintPanes()
    {
        gridComponent->repaint();
        channelHeader->repaint();
        effectsGrid->repaint();
        effectsHeader->repaint();
    }

    /** Copy dirty flags to scope selection: dirty items included, others excluded */
    void applyDirtyToScope()
    {
        if (dirtyTracker == nullptr || !dirtyTracker->hasAnyDirty())
            return;

        const auto& dirtyKeys = dirtyTracker->getDirtyKeys();

        // Both grids from the one key set: an effects item id starts with "fx",
        // so its keys can never be an input item's.
        auto fill = [&dirtyKeys] (WFSFileManager::ScopeMatrix& matrix, int channels)
        {
            for (const auto& item : matrix.getTable().items)
            {
                for (int ch = 0; ch < channels; ++ch)
                {
                    auto key = ExtendedScope::makeKey (item.itemId, ch);
                    matrix.itemChannelStates[key] = (dirtyKeys.find (key) != dirtyKeys.end());
                }
            }
        };

        fill (scope.inputs, numChannels);
        fill (scope.effects, numEffects);

        repaintPanes();
        refreshUpdateScopeButtonVisibility();
    }

    void refreshUpdateScopeButtonVisibility()
    {
        // A colliding MIDI binding must not be writable: this button is the only
        // path that writes the scope into the snapshot file, so hiding it is how
        // "refuse to save a collision" is enforced. midiConflictLabel says why.
        updateScopeButton.setVisible (hasSelectedSnapshot
                                      && !scope.isEquivalentTo (originalScope, numChannels, numEffects)
                                      && !hasMidiConflict);
    }

    void commitMidiBinding()
    {
        if (! midiTriggerEnable.getToggleState())
            return;   // combos are disabled, but a programmatic set must not bind

        scope.midiChannel = midiChannelCombo.getSelectedId();
        scope.midiNote    = midiNoteCombo.getSelectedId() - 1;

        refreshMidiRow();
    }

    void refreshMidiRow()
    {
        const bool on = scope.hasMidiBinding();
        midiChannelCombo.setEnabled (on);
        midiNoteCombo.setEnabled (on);

        // Live duplicate check. Cheap enough to run on every edit: it parses only
        // the outer element of each snapshot file (scanSnapshotMidiBindings).
        juce::String owner;
        if (on && hasSelectedSnapshot)
        {
            for (const auto& b : parameters.getFileManager().scanSnapshotMidiBindings())
            {
                if (b.channel == scope.midiChannel && b.note == scope.midiNote
                    && b.snapshotName != snapshotName)
                {
                    owner = b.snapshotName;
                    break;
                }
            }
        }

        hasMidiConflict = owner.isNotEmpty();

        const auto conflictText = hasMidiConflict
                                    ? LOC("snapshotScope.midi.conflict")
                                        .replace ("{ch}",   juce::String (scope.midiChannel))
                                        .replace ("{note}", juce::String (scope.midiNote))
                                        .replace ("{name}", owner)
                                    : juce::String();

        midiConflictLabel.setText (conflictText, juce::dontSendNotification);
        midiConflictLabel.setTooltip (conflictText);

        refreshUpdateScopeButtonVisibility();
    }

    void refreshTemplateList()
    {
        auto previousSelection = templateSelector.getText();

        auto names = parameters.getFileManager().getScopeTemplateNames();
        templateSelector.clear (juce::dontSendNotification);
        templateSelector.addItem (LOC("snapshotScope.templates.selectTemplate"), 1);
        int itemId = 2;
        for (const auto& n : names)
            templateSelector.addItem (n, itemId++);

        // Keep the current selection if that template still exists,
        // otherwise fall back to the placeholder so the box is never blank
        if (previousSelection.isNotEmpty() && names.contains (previousSelection))
            templateSelector.setText (previousSelection, juce::dontSendNotification);
        else
            templateSelector.setSelectedId (1, juce::dontSendNotification);

        updateTemplateButtonStates();
    }

    void updateTemplateButtonStates()
    {
        bool hasSelection = templateSelector.getSelectedId() > 1;
        reloadTemplateButton.setEnabled (hasSelection);
        updateTemplateButton.setEnabled (hasSelection);
        deleteTemplateButton.setEnabled (hasSelection);
    }

    void storeTemplate()
    {
        if (! MessageBoxes::canBeShown())
            return;

        auto* dialog = new juce::AlertWindow (
            LOC("snapshotScope.templates.storeTitle"),
            LOC("snapshotScope.templates.storeMessage"),
            juce::MessageBoxIconType::NoIcon);

        dialog->addTextEditor ("name", WFSFileManager::getDefaultSnapshotName(),
                               LOC("snapshotScope.templates.nameLabel"));
        dialog->addButton (LOC("common.ok"), 1, juce::KeyPress (juce::KeyPress::returnKey));
        dialog->addButton (LOC("common.cancel"), 0, juce::KeyPress (juce::KeyPress::escapeKey));

        // Warn (red field + message) if the name would overwrite an existing template
        auto warning = DuplicateNameWarning::attach (*dialog, "name",
                           parameters.getFileManager().getScopeTemplateNames(),
                           LOC("snapshotScope.templates.overwriteWarning"));

        // The window can be closed from outside meanwhile: channels moved, another show
        ScreenShareRendering::apply (*dialog);
        dialog->enterModalState (true, juce::ModalCallbackFunction::create (
            [this, safe = juce::Component::SafePointer<juce::Component> (this), dialog, warning](int result)
            {
                if (result == 1 && safe != nullptr)
                {
                    auto templateName = dialog->getTextEditorContents ("name").trim();
                    if (templateName.isNotEmpty())
                    {
                        auto& fileManager = parameters.getFileManager();
                        if (fileManager.saveScopeTemplate (templateName, scope))
                        {
                            refreshTemplateList();
                            templateSelector.setText (templateName, juce::dontSendNotification);
                            updateTemplateButtonStates();
                        }
                        else
                        {
                            showTemplateError (fileManager.getLastError());
                        }
                    }
                }
                delete dialog;
            }
        ), true);
    }

    void reloadTemplate()
    {
        if (templateSelector.getSelectedId() <= 1)
            return;

        auto& fileManager = parameters.getFileManager();
        if (fileManager.loadScopeTemplateGrid (templateSelector.getText(), scope))
        {
            repaintPanes();
            refreshUpdateScopeButtonVisibility();
        }
        else
        {
            showTemplateError (fileManager.getLastError());
        }
    }

    void updateTemplate()
    {
        if (templateSelector.getSelectedId() <= 1)
            return;

        auto& fileManager = parameters.getFileManager();
        auto templateName = templateSelector.getText();
        // saveScopeTemplate backs the template up first, and stops when it cannot.
        if (! fileManager.saveScopeTemplate (templateName, scope))
            showTemplateError (fileManager.getLastError());
    }

    void deleteTemplate()
    {
        if (templateSelector.getSelectedId() <= 1)
            return;

        auto& fileManager = parameters.getFileManager();
        auto deletedName = templateSelector.getText();
        if (fileManager.deleteScopeTemplate (deletedName))
        {
            templateSelector.setSelectedId (1, juce::dontSendNotification);
            refreshTemplateList();
        }
        else
        {
            showTemplateError (fileManager.getLastError());
        }
    }

    void showTemplateError (const juce::String& message)
    {
        MessageBoxes::showMessageBoxAsync (juce::MessageBoxIconType::WarningIcon,
                                                LOC("snapshotScope.templates.errorTitle"), message);
    }

    /** Auto-preselect only shapes the scope of a snapshot still to be created.
        An existing snapshot opens with its saved grid: a long press on Update
        Snapshot Scope -- the only way to save a MIDI note -- writes the whole
        grid, and for a When Saving snapshot that trims its stored values, so
        a preselected grid there cost values the operator never meant to drop. */
    bool autoPreselectApplies() const
    {
        return ! hasSelectedSnapshot && autoPreselectToggle.getToggleState();
    }

    void updateSelectModifiedVisibility()
    {
        // Redundant only where auto-preselect applies; for an existing
        // snapshot it is the deliberate way to apply the modified set.
        selectModifiedButton.setVisible (! autoPreselectApplies());
        resized();
    }

    void updateSnapshotLoadCueVisibility()
    {
        bool saveOrRecallMode = !writeToQLabToggle.getToggleState();
        bool shouldShow = qlabAvailable && saveOrRecallMode;

        writeSnapshotLoadCueToggle.setVisible (shouldShow);
        writeSnapshotLoadCueToggle.setEnabled (shouldShow);
        resized();
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SnapshotScopeContent)
};

//==============================================================================
// Snapshot Scope Window
//==============================================================================
class SnapshotScopeWindow : public juce::DocumentWindow,
                            public ColorScheme::Manager::Listener
{
public:
    using ExtendedScope = WFSFileManager::ExtendedSnapshotScope;

    /** How the window was dismissed:
        Saved        = OK — keep the edited scope for the session (new snapshots).
        ScopeUpdated = long-press — write the edited scope into the selected snapshot.
        SelectionCleared = the [X] by the name — drop the selection, keep the
                       edited grid as the next snapshot's scope (as OK would) and
                       reopen on it. */
    enum class CloseResult { Cancelled, Saved, ScopeUpdated, SelectionCleared };

    using Family = WFSFileManager::SnapshotFamily;

    SnapshotScopeWindow (WfsParameters& params, const juce::String& snapshotName, ExtendedScope& scope,
                         bool hasSelectedSnapshot, ParameterDirtyTracker* dirtyTracker = nullptr,
                         Family initialFamily = Family::Inputs)
        : DocumentWindow (LOC("snapshotScope.windowTitle"),
                          ColorScheme::get().background,
                          DocumentWindow::closeButton)
    {
        setUsingNativeTitleBar (true);
        setResizable (true, true);

        content = std::make_unique<SnapshotScopeContent> (params, snapshotName, scope, hasSelectedSnapshot,
                                                          dirtyTracker, initialFamily);
        content->onCloseRequested = [this]() { closeButtonPressed(); };
        content->onSaveRequested = [this](bool writeQLab, bool writeLoadCue) {
            result = CloseResult::Saved;
            writeToQLab = writeQLab;
            writeSnapshotLoadCue = writeLoadCue;
            closeButtonPressed();
        };
        content->onUpdateScopeRequested = [this](bool writeQLab, bool writeLoadCue) {
            result = CloseResult::ScopeUpdated;
            writeToQLab = writeQLab;
            writeSnapshotLoadCue = writeLoadCue;
            closeButtonPressed();
        };
        content->onClearSelectionRequested = [this](bool writeQLab, bool writeLoadCue) {
            result = CloseResult::SelectionCleared;
            writeToQLab = writeQLab;
            writeSnapshotLoadCue = writeLoadCue;
            closeButtonPressed();
        };

        setContentOwned (content.release(), false);

        // Size based on number of channels, scaled with display resolution
        auto* disp = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay();
        float ds = (disp && !disp->userBounds.isEmpty()) ? disp->userBounds.getHeight() / 1080.0f : 1.0f;
        auto dsc = [ds](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * ds)); };

        // Wide enough for the wider of the two grids: one window shows both.
        int numChannels = juce::jmax (params.getNumInputChannels(), params.getNumEffectChannels());
        int scaledCellSize = juce::jmax(15, static_cast<int>(22.0f * ds));
        int scaledParamLabelWidth = juce::jmax(90, static_cast<int>(140.0f * ds));
        int gridWidth = scaledParamLabelWidth + numChannels * scaledCellSize + dsc(50);
        int width = juce::jmax (dsc(600), juce::jmin (dsc(1200), gridWidth));
        int height = dsc(701);   // 635 + the MIDI trigger row + the family tab bar; keep in step with resized()
        WindowUtils::centreWithSize (*this, width, height);
        ScreenShareRendering::apply (*this);
        setVisible (true);
        WindowUtils::enableDarkTitleBar (this);
        WindowUtils::enableRawMultiTouch (this);

        ColorScheme::Manager::getInstance().addListener (this);
    }

    ~SnapshotScopeWindow() override
    {
        ColorScheme::Manager::getInstance().removeListener (this);
    }

    void closeButtonPressed() override
    {
        setVisible (false);
        if (onWindowClosed)
            onWindowClosed (result, writeToQLab, writeSnapshotLoadCue);
    }

    void colorSchemeChanged() override
    {
        setBackgroundColour (ColorScheme::get().background);
        repaint();
    }

    std::function<void (CloseResult result, bool writeToQLab, bool writeSnapshotLoadCue)> onWindowClosed;

    /** Set whether QLab export is available (pass through to content) */
    void setQLabAvailable (bool available)
    {
        if (auto* c = dynamic_cast<SnapshotScopeContent*> (getContentComponent()))
            c->setQLabAvailable (available);
    }

    /** Which cueing systems a store writes to (pass through to content) */
    void setCueingAvailable (bool qlab, bool godot)
    {
        if (auto* c = dynamic_cast<SnapshotScopeContent*> (getContentComponent()))
            c->setCueingAvailable (qlab, godot);
    }

    /** Switch the open window to `family`'s grid (a second row's Edit Scope). */
    void selectFamily (Family family)
    {
        if (auto* c = dynamic_cast<SnapshotScopeContent*> (getContentComponent()))
            c->showFamily (family);
    }

    /** The grid on show (pass through to content). */
    Family getShownFamily() const
    {
        if (auto* c = dynamic_cast<SnapshotScopeContent*> (getContentComponent()))
            return c->getShownFamily();
        return Family::Inputs;
    }

    /** As the [X] by the name (pass through to content). */
    void requestClearSelection()
    {
        if (auto* c = dynamic_cast<SnapshotScopeContent*> (getContentComponent()))
            c->requestClearSelection();
    }

private:
    std::unique_ptr<SnapshotScopeContent> content;
    CloseResult result = CloseResult::Cancelled;
    bool writeToQLab = false;
    bool writeSnapshotLoadCue = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SnapshotScopeWindow)
};
