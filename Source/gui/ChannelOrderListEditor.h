#pragma once

#include <JuceHeader.h>
#include "../Localization/LocalizationManager.h"
#include "ColorScheme.h"
#include "MessageBoxes.h"

/**
 * The Arrange window of the outputs and of the effects: one row per channel, in
 * the order of the list. Drag a row, or several selected ones, to another place;
 * remove any row; add one at the end. Where the family has it (the outputs), a
 * row also switches its channel off for the show, or back on; on a selected
 * row, the whole selection with it.
 *
 * What a move keeps (numbers, mutes, sends, hardware patch) is the state's
 * business - see WFSValueTreeState, "Output channels". Here a row only holds the
 * number of its channel, and every change goes through changed(), which reads the
 * list again: on a fresh session one drag can renumber rows it never touched.
 *
 * InputChannelListEditor is the older one, for the inputs. It has the channel
 * types and the identity check against files, which these two families do not.
 */
class ChannelOrderListEditor : public juce::Component,
                               public juce::DragAndDropContainer,
                               public juce::DragAndDropTarget,
                               private juce::ListBoxModel,
                               private juce::Timer
{
public:
    struct Family
    {
        juce::String texts;                                 ///< the localisation group, e.g. "systemConfig.outputList"
        int fewest = 1;                                     ///< as many channels have to stay
        int most = 1;
        std::function<int()> count;
        std::function<int (int slot)> numberOf;
        std::function<juce::String (int slot)> name;
        std::function<juce::String (int slot)> detail;      ///< a second, short text: the array, the link group
        std::function<juce::Colour (int slot)> colour;      ///< of the detail
        std::function<juce::Result (const std::vector<int>& numbers)> arrange;   ///< every number, in the new order
        std::function<juce::Result()> add;
        std::function<juce::Result (int number)> remove;
        std::function<bool()> numbersArePermanent;
        std::function<bool (int slot)> isOn;                ///< optional: a channel can be switched off for the show
        std::function<void (const std::vector<int>& slots, bool on)> setOn;
        std::function<void()> onChange;                     ///< the engine and the tabs follow
    };

    explicit ChannelOrderListEditor (Family familyIn)
        : family (std::move (familyIn))
    {
        listBox.setModel (this);
        listBox.setRowHeight (30);
        listBox.setMultipleSelectionEnabled (true);
        addAndMakeVisible (listBox);

        hintLabel.setJustificationType (juce::Justification::topLeft);
        hintLabel.setMinimumHorizontalScale (1.0f);
        hintLabel.setAlpha (0.8f);
        addAndMakeVisible (hintLabel);

        addButton.setButtonText (LOC (family.texts + ".add"));
        addButton.onClick = [this]
        {
            if (family.add().wasOk())
            {
                changed();
                listBox.selectRow (family.count() - 1);   // and scrolls to it
            }
        };
        addAndMakeVisible (addButton);

        statusLabel.setJustificationType (juce::Justification::centredRight);
        statusLabel.setInterceptsMouseClicks (false, false);
        addAndMakeVisible (statusLabel);

        refresh();
        setSize (540, 580);
    }

    void resized() override
    {
        auto area = getLocalBounds().reduced (10);
        hintLabel.setBounds (area.removeFromTop (family.isOn ? 150 : 112));   // five lines, in the longest language; seven
        area.removeFromTop (4);
        auto bottom = area.removeFromBottom (28);
        listBox.setBounds (area.withTrimmedBottom (6));
        addButton.setBounds (bottom.removeFromLeft (210));
        statusLabel.setBounds (bottom);
    }

    void paintOverChildren (juce::Graphics& g) override
    {
        if (dropRow < 0)
            return;
        const auto y = static_cast<float> (listBox.getY() + dropRow * listBox.getRowHeight()
                                           - listBox.getViewport()->getViewPositionY());
        g.setColour (ColorScheme::get().accentBlue);
        g.fillRect (static_cast<float> (listBox.getX()), y - 1.5f, static_cast<float> (listBox.getWidth()), 3.0f);
    }

    //==========================================================================
    // DragAndDropTarget - the rows are dropped back onto the editor
    //==========================================================================

    bool isInterestedInDragSource (const SourceDetails& details) override
    {
        return details.description.isArray();
    }

    void itemDragEnter (const SourceDetails& details) override { itemDragMove (details); startTimerHz (20); }
    void itemDragExit (const SourceDetails&) override          { stopTimer(); showDropRow (-1); }

    void itemDragMove (const SourceDetails& details) override
    {
        const auto pos = listBox.getLocalPoint (this, details.localPosition);
        showDropRow (listBox.getInsertionIndexForPosition (pos.x, pos.y));
    }

    void itemDropped (const SourceDetails& details) override
    {
        stopTimer();
        const int before = dropRow;
        showDropRow (-1);
        if (before < 0)
            return;

        std::vector<int> moving;
        for (const auto& number : *details.description.getArray())
            moving.push_back (static_cast<int> (number));

        const auto order = orderAfterDrop (numbersInOrder(), moving, before);
        if (order == numbersInOrder() || ! family.arrange (order).wasOk())
            return;

        const int first = static_cast<int> (std::find (order.begin(), order.end(), moving.front()) - order.begin());
        changed();
        juce::SparseSet<int> dropped;
        dropped.addRange ({ first, first + static_cast<int> (moving.size()) });
        listBox.setSelectedRows (dropped, juce::dontSendNotification);
    }

    /** `order` with `moving` taken out and put back, in the order they had, before
        what was at place `before`. */
    static std::vector<int> orderAfterDrop (const std::vector<int>& order, const std::vector<int>& moving, int before)
    {
        const auto moves = [&moving] (int number) { return std::find (moving.begin(), moving.end(), number) != moving.end(); };
        std::vector<int> above, block, below;
        for (size_t place = 0; place < order.size(); ++place)
            (moves (order[place]) ? block : static_cast<int> (place) < before ? above : below).push_back (order[place]);
        above.insert (above.end(), block.begin(), block.end());
        above.insert (above.end(), below.begin(), below.end());
        return above;
    }

    void selectRowsForTest (std::initializer_list<int> rows)
    {
        listBox.deselectAllRows();
        for (const int row : rows)
            listBox.selectRow (row, false, false);
    }

    void switchRowForTest (int row) { switchOnOrOff (row); }

private:
    //==========================================================================
    int getNumRows() override { return family.count(); }

    void paintListBoxItem (int, juce::Graphics&, int, int, bool) override {}

    juce::Component* refreshComponentForRow (int rowNumber, bool selected, juce::Component* existing) override
    {
        auto* row = dynamic_cast<Row*> (existing);
        if (rowNumber >= getNumRows())
        {
            delete existing;
            return nullptr;
        }
        if (row == nullptr)
        {
            delete existing;
            row = new Row (*this);
        }
        row->show (rowNumber, selected);
        return row;
    }

    struct Row : public juce::Component
    {
        explicit Row (ChannelOrderListEditor& ownerIn) : owner (ownerIn)
        {
            gripLabel.setText (juce::String::fromUTF8 ("\xe2\x89\xa1"), juce::dontSendNotification);
            gripLabel.setJustificationType (juce::Justification::centred);
            numberLabel.setJustificationType (juce::Justification::centredRight);
            nameLabel.setJustificationType (juce::Justification::centredLeft);
            detailLabel.setJustificationType (juce::Justification::centredLeft);
            for (auto* label : { &gripLabel, &numberLabel, &nameLabel, &detailLabel })
            {
                label->setInterceptsMouseClicks (false, false);
                addAndMakeVisible (label);
            }

            deleteButton.setButtonText ("x");
            deleteButton.onClick = [this] { owner.confirmRemove (slot); };
            addAndMakeVisible (deleteButton);

            if (owner.family.isOn)
            {
                onButton.setColour (juce::TextButton::buttonOnColourId, juce::Colour (0xFFB71C1C));   // lit while off, as on the Outputs tab
                onButton.setColour (juce::TextButton::textColourOnId, juce::Colours::white);
                onButton.onClick = [this] { owner.switchOnOrOff (slot); };
                addAndMakeVisible (onButton);
            }

            setMouseCursor (juce::MouseCursor::DraggingHandCursor);
        }

        void show (int slotToShow, bool isSelected)
        {
            slot = slotToShow;
            selected = isSelected;
            numberLabel.setText (juce::String (owner.family.numberOf (slot)), juce::dontSendNotification);
            nameLabel.setText (owner.family.name (slot), juce::dontSendNotification);
            detailLabel.setText (owner.family.detail (slot), juce::dontSendNotification);
            detailLabel.setColour (juce::Label::textColourId, owner.family.colour (slot));
            deleteButton.setEnabled (owner.family.count() > owner.family.fewest);

            const bool on = ! owner.family.isOn || owner.family.isOn (slot);
            onButton.setToggleState (! on, juce::dontSendNotification);
            onButton.setButtonText (LOC (on ? "common.on" : "common.off"));
            for (auto* label : { &numberLabel, &nameLabel, &detailLabel })
                label->setAlpha (on ? 1.0f : 0.4f);
            repaint();
        }

        void paint (juce::Graphics& g) override
        {
            if (selected)
                g.fillAll (ColorScheme::get().accentBlue.withAlpha (0.3f));
        }

        void mouseDown (const juce::MouseEvent& e) override
        {
            dragging = false;
            selectOnUp = selected && ! e.mods.isAnyModifierKeyDown();   // it may be the start of a drag of them all
            if (! selectOnUp)
                owner.listBox.selectRowsBasedOnModifierKeys (slot, e.mods, false);
        }

        void mouseDrag (const juce::MouseEvent& e) override
        {
            if (dragging || e.getDistanceFromDragStart() <= 5)
                return;
            dragging = true;

            juce::Array<juce::var> numbers;
            const auto rows = owner.listBox.getSelectedRows();
            for (int i = 0; i < rows.size(); ++i)
                numbers.add (owner.family.numberOf (rows[i]));
            if (! numbers.isEmpty())
                owner.startDragging (juce::var (numbers), this);
        }

        void mouseUp (const juce::MouseEvent&) override
        {
            if (selectOnUp && ! dragging)
                owner.listBox.selectRow (slot);
        }

        void resized() override
        {
            auto area = getLocalBounds().reduced (2);
            gripLabel.setBounds (area.removeFromLeft (20));
            numberLabel.setBounds (area.removeFromLeft (38));
            area.removeFromLeft (6);
            deleteButton.setBounds (area.removeFromRight (40).reduced (0, 2));   // the look-and-feel pads it by 14
            if (owner.family.isOn)
            {
                area.removeFromRight (4);
                onButton.setBounds (area.removeFromRight (96).reduced (0, 2));   // "DESLIGADO", and the 14 of the look-and-feel
            }
            detailLabel.setBounds (area.removeFromRight (90));
            nameLabel.setBounds (area);
        }

        ChannelOrderListEditor& owner;
        int slot = 0;
        bool selected = false, dragging = false, selectOnUp = false;
        juce::Label gripLabel, numberLabel, nameLabel, detailLabel;
        juce::TextButton deleteButton, onButton;
    };

    //==========================================================================
    std::vector<int> numbersInOrder() const
    {
        std::vector<int> numbers;
        for (int slot = 0; slot < family.count(); ++slot)
            numbers.push_back (family.numberOf (slot));
        return numbers;
    }

    void showDropRow (int row)
    {
        if (std::exchange (dropRow, row) != row)
            repaint();
    }

    /** While a drag is held at an end of the list, the list goes on. */
    void timerCallback() override
    {
        const auto pos = listBox.getMouseXYRelative();
        if (listBox.getViewport()->autoScroll (pos.x, pos.y, 25, 15))
            showDropRow (listBox.getInsertionIndexForPosition (pos.x, pos.y));
    }

    void confirmRemove (int slot)
    {
        const int number = family.numberOf (slot);
        const auto options = juce::MessageBoxOptions()
            .withIconType (juce::MessageBoxIconType::WarningIcon)
            .withTitle (LOC (family.texts + ".deleteTitle"))
            .withMessage (LOC (family.texts + ".deleteMessage").replace ("{number}", juce::String (number))
                                                              .replace ("{name}", family.name (slot)))
            .withButton (LOC ("systemConfig.channelList.deleteConfirm"), 1)
            .withButton (juce::MessageBoxButtonOptions (LOC ("common.cancel"), 0).withRole (juce::MessageBoxButtonRole::cancel))
            .withAssociatedComponent (this);

        MessageBoxes::showAsync (options,
            [safeThis = juce::Component::SafePointer<ChannelOrderListEditor> (this), number] (int choice)
            {
                if (safeThis != nullptr && choice == 1 && safeThis->family.remove (number).wasOk())
                    safeThis->changed();
            });
    }

    /** The row's channel off, or back on; with it the rest of the selection when
        the row is part of it. Nothing moves, so the selection stays. */
    void switchOnOrOff (int slot)
    {
        const bool on = ! family.isOn (slot);
        std::vector<int> slots { slot };
        if (const auto rows = listBox.getSelectedRows(); rows.contains (slot))
        {
            slots.clear();
            for (int i = 0; i < rows.size(); ++i)
                slots.push_back (rows[i]);
        }
        family.setOn (slots, on);
        listBox.updateContent();
        listBox.repaint();
        showStatus();
    }

    void showStatus()
    {
        int off = 0;
        for (int slot = 0; family.isOn && slot < family.count(); ++slot)
            off += family.isOn (slot) ? 0 : 1;
        statusLabel.setText (LOC (family.texts + (off > 0 ? ".statusOff" : ".status")).replace ("{count}", juce::String (family.count()))
                                                                                    .replace ("{off}", juce::String (off)),
                             juce::dontSendNotification);
    }

    void changed()
    {
        if (family.onChange)
            family.onChange();
        refresh();
    }

    void refresh()
    {
        listBox.updateContent();
        listBox.deselectAllRows();
        listBox.repaint();

        hintLabel.setText (LOC (family.texts + (family.numbersArePermanent() ? ".hintInUse" : ".hintFresh"))
                               + (family.isOn ? "\n" + LOC (family.texts + ".hintOnOff") : juce::String()),
                           juce::dontSendNotification);
        showStatus();
        addButton.setEnabled (family.count() < family.most);
    }

    Family family;
    juce::ListBox listBox;
    juce::Label hintLabel, statusLabel;
    juce::TextButton addButton;
    int dropRow = -1;       // the row a drop now would put them before; -1 while nothing is dragged

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ChannelOrderListEditor)
};
