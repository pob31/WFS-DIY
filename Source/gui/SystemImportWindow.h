#pragma once

#include <JuceHeader.h>
#include "ColorScheme.h"
#include "ColorUtilities.h"
#include "MessageBoxes.h"
#include "ScreenShareRendering.h"
#include "TypedTextField.h"
#include "WindowUtils.h"
#include "../AppSettings.h"
#include "../Helpers/SystemImport/ImportWriter.h"
#include "../Helpers/SystemImport/SystemImport.h"
#include "../Localization/LocalizationManager.h"
#include "../WfsParameters.h"

/** The speakers to be, from above: a dot for each output with its number and its
    aim, in the colour of its array, and the boxes it stands for around it. What
    is left out is a faint dot. A click selects. */
class SystemImportPreview : public juce::Component
{
public:
    struct Mark
    {
        int id = 0;
        juce::String number;                        ///< empty: left out
        juce::Colour colour;
        bool selected = false;
        SystemImport::Pose pose;
        std::vector<juce::Point<double>> boxes;     ///< when there are several
    };

    explicit SystemImportPreview (WfsParameters& p) : parameters (p) { setOpaque (true); }

    std::function<void (int id, const juce::ModifierKeys&)> onClick;

    void show (std::vector<Mark> newMarks)
    {
        marks = std::move (newMarks);
        repaint();
    }

    void paint (juce::Graphics& g) override
    {
        const auto& cs = ColorScheme::get();
        g.fillAll (cs.backgroundAlt);

        const auto stage = stageArea();
        auto shown = stage;
        for (const auto& m : marks)
            shown = shown.getUnion (juce::Rectangle<double> (m.pose.x - 0.5, m.pose.y - 0.5, 1.0, 1.0));
        const auto view = getLocalBounds().toDouble().reduced (26.0);
        scale = juce::jmax (0.001, juce::jmin (view.getWidth() / juce::jmax (1.0, shown.getWidth()), view.getHeight() / juce::jmax (1.0, shown.getHeight())));
        middle = shown.getCentre();

        // The stage, upstage at the top
        juce::Path outline;
        const auto topLeft = onScreen ({ stage.getX(), stage.getBottom() });
        const juce::Rectangle<float> box (topLeft.x, topLeft.y, (float) (stage.getWidth() * scale), (float) (stage.getHeight() * scale));
        if (intParam ("stageShape") == 0)
            outline.addRectangle (box);
        else
            outline.addEllipse (box);
        g.setColour (cs.surfaceCard);
        g.fillPath (outline);
        g.setColour (cs.textPrimary.withAlpha (0.5f));
        g.strokePath (outline, juce::PathStrokeType (1.0f));

        const auto origin = onScreen ({ 0.0, 0.0 });
        g.drawLine (origin.x - 8.0f, origin.y, origin.x + 8.0f, origin.y);
        g.drawLine (origin.x, origin.y - 8.0f, origin.x, origin.y + 8.0f);

        g.setFont (juce::FontOptions (11.0f));
        for (const bool selected : { false, true })
            for (const auto& m : marks)
                if (m.selected == selected)
                    paintMark (g, m);

        if (marks.empty())
            return;
        g.setColour (cs.textSecondary);
        g.drawText (LOC ("arrayHelper.preview.audience"), getLocalBounds().removeFromBottom (18), juce::Justification::centred);
    }

    void mouseDown (const juce::MouseEvent& e) override
    {
        const Mark* nearest = nullptr;
        float least = 18.0f;
        for (const auto& m : marks)
            if (const float d = onScreen ({ m.pose.x, m.pose.y }).getDistanceFrom (e.position); d < least)
            {
                least = d;
                nearest = &m;
            }
        if (nearest != nullptr && onClick)
            onClick (nearest->id, e.mods);
    }

private:
    void paintMark (juce::Graphics& g, const Mark& m) const
    {
        const auto& cs = ColorScheme::get();
        const auto at = onScreen ({ m.pose.x, m.pose.y });
        if (m.number.isEmpty())
        {
            g.setColour (m.selected ? cs.accentBlue : cs.textDisabled);
            g.drawEllipse (at.x - 3.0f, at.y - 3.0f, 6.0f, 6.0f, m.selected ? 2.0f : 1.0f);
            return;
        }

        g.setColour (m.colour.withAlpha (0.6f));
        for (const auto& b : m.boxes)
        {
            const auto p = onScreen (b);
            g.fillRect (juce::Rectangle<float> (4.0f, 4.0f).withCentre (p));
        }

        // As far as it aims level: one that looks straight down has no arrow
        const auto yaw = (float) juce::degreesToRadians (m.pose.orientation);
        const float length = 16.0f * (float) std::cos (juce::degreesToRadians (m.pose.pitch));
        if (length > 3.0f)
        {
            g.setColour (cs.textPrimary);
            g.drawArrow ({ at.x, at.y, at.x + std::sin (yaw) * (length + 4.0f), at.y + std::cos (yaw) * (length + 4.0f) }, 1.5f, 6.0f, 6.0f);
        }
        g.setColour (m.colour);
        g.fillEllipse (at.x - 5.0f, at.y - 5.0f, 10.0f, 10.0f);
        if (m.selected)
        {
            g.setColour (cs.accentBlue);
            g.drawEllipse (at.x - 8.0f, at.y - 8.0f, 16.0f, 16.0f, 2.5f);
        }
        // Behind it, clear of the arrow
        g.setColour (cs.textPrimary);
        g.drawText (m.number, juce::Rectangle<float> (30.0f, 12.0f).withCentre ({ at.x - std::sin (yaw) * 15.0f, at.y - std::cos (yaw) * 13.0f }),
                    juce::Justification::centred, false);
    }

    int intParam (const char* name) const
    {
        const auto v = parameters.getConfigParam (name);
        return v.isVoid() ? 0 : (int) v;
    }

    double metres (const char* name, double fallback) const
    {
        const auto v = parameters.getConfigParam (name);
        return v.isVoid() ? fallback : (double) v;
    }

    juce::Rectangle<double> stageArea() const
    {
        const bool round = intParam ("stageShape") != 0;
        const double width = round ? metres ("stageDiameter", 20.0) : metres ("stageWidth", 20.0);
        const double depth = round ? width : metres ("stageDepth", 10.0);
        return juce::Rectangle<double> (width, depth).withCentre ({ -metres ("originWidth", 0.0), -metres ("originDepth", 0.0) });
    }

    juce::Point<float> onScreen (juce::Point<double> p) const
    {
        return { (float) (getWidth() * 0.5 + (p.x - middle.x) * scale), (float) (getHeight() * 0.5 - (p.y - middle.y) * scale) };
    }

    WfsParameters& parameters;
    std::vector<Mark> marks;
    double scale = 1.0;
    juce::Point<double> middle;
};

//==============================================================================
/**
    A speaker system of another maker on its way into the outputs: opened from
    its file, shown as groups (the arrays to be) of outputs, rearranged, placed in
    the coordinates of the show, and written from one output on.

    What the file holds and what each change does to it is SystemImport::System;
    this shows it. The show is not touched before Write.
*/
class SystemImportContent : public juce::Component,
                            public juce::DragAndDropContainer,
                            public juce::DragAndDropTarget,
                            private juce::ListBoxModel,
                            private juce::Timer
{
public:
    /** addOutputs: makes the show have so many, engine and tabs included. */
    SystemImportContent (WfsParameters& p, std::function<void (int total)> addOutputsIn)
        : parameters (p), state (p.getValueTreeState()), addOutputs (std::move (addOutputsIn)), preview (p)
    {
        for (auto* label : { &fileLabel, &hintLabel, &statusLabel, &rotationLabel, &xLabel, &yLabel, &zLabel, &firstLabel })
            addAndMakeVisible (label);
        fileLabel.setMinimumHorizontalScale (0.7f);
        hintLabel.setJustificationType (juce::Justification::topLeft);
        hintLabel.setMinimumHorizontalScale (1.0f);
        hintLabel.setAlpha (0.8f);
        hintLabel.setText (LOC ("systemImport.hint"), juce::dontSendNotification);
        statusLabel.setJustificationType (juce::Justification::topLeft);
        statusLabel.setMinimumHorizontalScale (1.0f);
        fileLabel.setText (LOC ("systemImport.noFile"), juce::dontSendNotification);

        const auto button = [this] (juce::TextButton& b, const char* key, std::function<void()> action)
        {
            b.setButtonText (LOC (key));
            b.onClick = std::move (action);
            addAndMakeVisible (b);
        };
        button (openButton,   "systemImport.open",    [this] { chooseFile(); });
        button (mergeButton,  "systemImport.merge",   [this] { edit ([this] (auto& s) { return s.merge (selected); }); });
        button (splitButton,  "systemImport.split",   [this] { edit ([this] (auto& s) { return s.split (selected); }); });
        button (gatherButton, "systemImport.gather",  [this] { edit ([this] (auto& s) { return s.gather (selected); }); });
        button (undoButton,   "systemImport.undo",    [this] { undo(); });
        button (writeButton,  "systemImport.write",   [this] { write(); });
        button (closeButton,  "common.close",         [this] { if (onClose) onClose(); });
        openButton.setColour (juce::TextButton::buttonColourId, ColorScheme::get().accentBlue);

        listBox.setModel (this);
        listBox.setRowHeight (26);
        listBox.setMultipleSelectionEnabled (true);
        listBox.setTitle (LOC ("systemImport.windowTitle"));
        addAndMakeVisible (listBox);

        addAndMakeVisible (preview);
        preview.onClick = [this] (int id, const juce::ModifierKeys& mods) { selectFromPreview (id, mods); };

        addAndMakeVisible (mirrorButton);
        mirrorButton.setButtonText (LOC ("systemImport.mirror"));
        mirrorButton.onClick = [this] { placement.mirrored = mirrorButton.getToggleState(); replan(); };
        const auto field = [this] (juce::Label& label, const char* key, juce::TextEditor& editor, double& value)
        {
            label.setText (LOC (key), juce::dontSendNotification);
            label.setJustificationType (juce::Justification::centredRight);
            TypedTextField::restrictDecimal (editor, 8, true);
            editor.setText ("0", false);
            editor.setSelectAllWhenFocused (true);
            editor.setTitle (LOC (key));
            const auto take = [this, &editor, &value]
            {
                if (const auto typed = TypedTextField::read (editor, juce::String (value)); typed && std::abs (*typed - value) > 1.0e-6)
                {
                    value = *typed;
                    replan();
                }
            };
            editor.onFocusLost = take;
            editor.onReturnKey = take;
            editor.onEscapeKey = [&editor, &value] { editor.setText (juce::String (value), false); };
            addAndMakeVisible (editor);
        };
        field (rotationLabel, "systemImport.rotation", rotationEditor, placement.rotation);
        field (xLabel, "systemImport.x", xEditor, placement.x);
        field (yLabel, "systemImport.y", yEditor, placement.y);
        field (zLabel, "systemImport.z", zEditor, placement.z);

        firstLabel.setText (LOC ("systemImport.firstOutput"), juce::dontSendNotification);
        firstLabel.setJustificationType (juce::Justification::centredRight);
        addAndMakeVisible (firstSelector);
        firstSelector.onChange = [this] { replan(); };
        refreshOutputs();
    }

    ~SystemImportContent() override     { listBox.setModel (nullptr); }

    std::function<void()> onClose;

    /** The outputs of the show have changed, or whether the processing runs. */
    void refreshOutputs()
    {
        const int number = firstSelector.getSelectedId();
        firstSelector.clear (juce::dontSendNotification);
        for (int slot = 0; slot < state.getNumOutputChannels(); ++slot)
            firstSelector.addItem (juce::String (state.getOutputChannelNumber (slot)), state.getOutputChannelNumber (slot));
        firstSelector.setSelectedId (firstSelector.indexOfItemId (number) >= 0 ? number : state.getOutputChannelNumber (0), juce::dontSendNotification);
        refresh();
    }

    void open (const juce::File& file)
    {
        auto read = SystemImport::readFile (file);
        if (read.problem != SystemImport::Problem::none)
        {
            using P = SystemImport::Problem;
            const char* key = read.problem == P::cannotRead    ? "systemImport.problems.cannotRead"
                            : read.problem == P::damaged       ? "systemImport.problems.damaged"
                            : read.problem == P::noSpeakers    ? "systemImport.problems.noSpeakers"
                            : read.problem == P::encryptedSoundvision ? "systemImport.problems.soundvision"
                                                               : "systemImport.problems.notRecognised";
            MessageBoxes::showAsync (juce::MessageBoxOptions()
                                         .withIconType (juce::MessageBoxIconType::WarningIcon)
                                         .withTitle (LOC ("systemImport.windowTitle"))
                                         .withMessage (LOC (key).replace ("{file}", file.getFileName()))
                                         .withButton (LOC ("common.ok"), 0)
                                         .withAssociatedComponent (this),
                                     nullptr);
            return;
        }

        system = std::move (read.system);
        for (auto& g : system.groups)
            if (g.name.isEmpty())
                g.name = LOC ("systemImport.otherSpeakers");
        earlier.clear();
        closed.clear();
        written = 0;
        selected.clear();
        fileLabel.setText (system.format + ": " + file.getFileName(), juce::dontSendNotification);
        fileLabel.setTooltip (system.project);
        changed();
    }

    //==========================================================================
    void paint (juce::Graphics& g) override     { g.fillAll (ColorScheme::get().background); }

    void paintOverChildren (juce::Graphics& g) override
    {
        if (dropRow < 0)
            return;
        const auto y = (float) (listBox.getY() + dropRow * listBox.getRowHeight() - listBox.getViewport()->getViewPositionY());
        g.setColour (ColorScheme::get().accentBlue);
        g.fillRect ((float) listBox.getX(), y - 1.5f, (float) listBox.getWidth(), 3.0f);
    }

    void resized() override
    {
        constexpr int row = 30, gap = 6;
        auto area = getLocalBounds().reduced (10);

        auto top = area.removeFromTop (row);
        openButton.setBounds (top.removeFromLeft (190));
        top.removeFromLeft (gap);
        fileLabel.setBounds (top);
        area.removeFromTop (gap);

        auto bottom = area.removeFromBottom (48);
        closeButton.setBounds (bottom.removeFromRight (120).withHeight (row));
        writeButton.setBounds (bottom.removeFromRight (190).withHeight (row));
        firstLabel.setBounds (bottom.removeFromLeft (130).withHeight (row));
        firstSelector.setBounds (bottom.removeFromLeft (80).withHeight (row));
        bottom.removeFromLeft (gap * 2);
        statusLabel.setBounds (bottom);
        area.removeFromBottom (gap);

        auto left = area.removeFromLeft (juce::roundToInt (area.getWidth() * 0.56f));
        area.removeFromLeft (gap * 2);

        hintLabel.setBounds (left.removeFromTop (54));
        left.removeFromTop (gap);
        auto tools = left.removeFromTop (row);
        const int each = tools.getWidth() / 4;
        for (auto* b : { &mergeButton, &splitButton, &gatherButton })
            b->setBounds (tools.removeFromLeft (each));
        undoButton.setBounds (tools);
        left.removeFromTop (gap);
        listBox.setBounds (left);

        auto moves = area.removeFromBottom (row);
        area.removeFromBottom (gap);
        auto turns = area.removeFromBottom (row);
        area.removeFromBottom (gap);
        preview.setBounds (area);
        mirrorButton.setBounds (turns.removeFromLeft (turns.getWidth() / 2));
        rotationEditor.setBounds (turns.removeFromRight (64).reduced (0, 2));
        rotationLabel.setBounds (turns);
        const int third = moves.getWidth() / 3;
        for (auto [label, editor] : { std::pair { &xLabel, &xEditor }, std::pair { &yLabel, &yEditor }, std::pair { &zLabel, &zEditor } })
        {
            auto part = moves.removeFromLeft (third);
            editor->setBounds (part.removeFromRight (64).reduced (0, 2));
            label->setBounds (part);
        }
    }

    bool keyPressed (const juce::KeyPress& key) override
    {
        if (key == juce::KeyPress ('z', juce::ModifierKeys::commandModifier, 0))
        {
            undo();
            return true;
        }
        if (key.isKeyCode (juce::KeyPress::spaceKey) && ! selected.empty())
        {
            include (selected.front());
            return true;
        }
        return false;
    }

    //==========================================================================
    // DragAndDropTarget - the rows are dropped back onto the list
    bool isInterestedInDragSource (const SourceDetails& details) override   { return details.description.toString() == "systemImport"; }
    void itemDragEnter (const SourceDetails& details) override              { itemDragMove (details); startTimerHz (20); }
    void itemDragExit (const SourceDetails&) override                       { stopTimer(); showDropRow (-1); }

    void itemDragMove (const SourceDetails& details) override
    {
        const auto pos = listBox.getLocalPoint (this, details.localPosition);
        showDropRow (listBox.getInsertionIndexForPosition (pos.x, pos.y));
    }

    void itemDropped (const SourceDetails&) override
    {
        stopTimer();
        const int before = dropRow;
        showDropRow (-1);
        if (before >= 0)
            dropSelectionBefore (before);
    }

    /** The selection to before that row: whole groups between groups, outputs
        into the group they are dropped in. */
    void dropSelectionBefore (int row)
    {
        const bool groupsMove = std::any_of (selected.begin(), selected.end(), [this] (int id) { return system.findGroup (id) != nullptr; });
        if (groupsMove)
        {
            // In the middle of a group: after it
            int at = row;
            while (at < (int) rows.size() && rows[(size_t) at].output != 0)
                ++at;
            edit ([&] (auto& s) { return s.moveGroups (selected, at < (int) rows.size() ? rows[(size_t) at].group : 0); });
            return;
        }
        // Above an output: before it. Above a group, or at the end: to the end of the group before
        const bool beforeOutput = row < (int) rows.size() && rows[(size_t) row].output != 0;
        const auto& place = rows[(size_t) juce::jlimit (0, (int) rows.size() - 1, beforeOutput || row == 0 ? row : row - 1)];
        edit ([&] (auto& s) { return s.moveOutputs (selected, place.group, beforeOutput ? rows[(size_t) row].output : 0); });
    }

    //==========================================================================
    // For the pictures of the interface and the self-test
    SystemImport::System& getSystem()                   { return system; }
    void selectForTest (const std::vector<int>& ids)    { selected = ids; showSelection(); refresh(); }
    void writeForTest()                                 { write(); }
    void mergeForTest()                                 { mergeButton.onClick(); }
    void tiltForTest (int groupId, bool asHung)         { chooseTilt (groupId, asHung); }
    void undoForTest()                                  { undoButton.onClick(); }
    /** As a click on the tick of a row. */
    void tickForTest (int row)
    {
        if (auto* shown = dynamic_cast<Row*> (listBox.getComponentForRowNumber (row)))
            shown->tick.onClick();
    }
    juce::String statusForTest() const                  { return statusLabel.getText(); }
    bool canWriteForTest() const                        { return writeButton.isEnabled(); }

private:
    struct RowItem
    {
        int group = 0, output = 0;      ///< output 0: the row of the group itself
        int id() const      { return output != 0 ? output : group; }
    };

    //==========================================================================
    int getNumRows() override                                                   { return (int) rows.size(); }
    void paintListBoxItem (int, juce::Graphics&, int, int, bool) override       {}
    juce::String getNameForRow (int row) override
    {
        if (! juce::isPositiveAndBelow (row, (int) rows.size()))
            return {};
        const auto& item = rows[(size_t) row];
        return item.output != 0 ? system.findOutput (item.output)->name : system.findGroup (item.group)->name;
    }

    void selectedRowsChanged (int) override
    {
        if (showingSelection)
            return;
        selected.clear();
        const auto chosen = listBox.getSelectedRows();
        for (int i = 0; i < chosen.size(); ++i)
            if (juce::isPositiveAndBelow (chosen[i], (int) rows.size()))
                selected.push_back (rows[(size_t) chosen[i]].id());
        refreshTools();
        showPreview();
    }

    juce::Component* refreshComponentForRow (int rowNumber, bool isSelected, juce::Component* existing) override
    {
        if (rowNumber >= getNumRows())
        {
            delete existing;
            return nullptr;
        }
        auto* row = dynamic_cast<Row*> (existing);
        if (row == nullptr)
        {
            delete existing;
            row = new Row (*this);
        }
        row->show (rowNumber, isSelected);
        return row;
    }

    struct Row : public juce::Component
    {
        explicit Row (SystemImportContent& o) : owner (o)
        {
            tick.onClick = [this] { owner.include (item.id()); };
            addAndMakeVisible (tick);
            for (auto* label : { &numberLabel, &nameLabel, &detailLabel })
            {
                label->setInterceptsMouseClicks (false, false);
                addAndMakeVisible (label);
            }
            numberLabel.setJustificationType (juce::Justification::centredRight);
            nameLabel.setInterceptsMouseClicks (false, true);       // its editor, once it is open
            nameLabel.onTextChange = [this]
            {
                // The row may show another one by the time this is done
                juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<SystemImportContent> (&owner), id = item.id(), text = nameLabel.getText()]
                {
                    if (safe != nullptr)
                    {
                        safe->edit ([&] (auto& s) { return s.rename (id, text); });
                        safe->refresh();
                    }
                });
            };
            arrayBox.addItem (LOC ("outputs.arrayModes.single"), 1);
            for (int n = 1; n <= SystemImport::System::mostArrays; ++n)
                arrayBox.addItem (LOC ("outputs.arrayModes.array") + " " + juce::String (n), n + 1);
            arrayBox.onChange = [this] { owner.edit ([this] (auto& s) { return s.setArray (item.group, arrayBox.getSelectedId() - 1); }); };
            addChildComponent (arrayBox);
            tiltBox.addItem (LOC ("systemImport.tiltLevel"), 1);
            tiltBox.addItem (LOC ("systemImport.tiltAsHung"), 2);
            tiltBox.setTooltip (LOC ("systemImport.tiltHelp"));
            tiltBox.onChange = [this] { owner.chooseTilt (item.group, tiltBox.getSelectedId() == 2); };
            addChildComponent (tiltBox);
        }

        void show (int rowNumber, bool isSelected)
        {
            row = rowNumber;
            selected = isSelected;
            item = owner.rows[(size_t) row];
            const auto& cs = ColorScheme::get();
            const auto* g = owner.system.findGroup (item.group);
            const auto* o = owner.system.findOutput (item.output);
            const int ticked = SystemImport::System::countIncluded (*g);
            const bool on = o != nullptr ? o->included : ticked > 0;

            tick.setToggleState (on, juce::dontSendNotification);
            nameLabel.setText (o != nullptr ? o->name : g->name, juce::dontSendNotification);
            nameLabel.setFont (juce::FontOptions (15.0f, o != nullptr ? juce::Font::plain : juce::Font::bold));
            tick.setTitle (nameLabel.getText());
            numberLabel.setText (o != nullptr ? owner.numberOf (o->id) : juce::String(), juce::dontSendNotification);
            detailLabel.setText (o == nullptr ? LOC ("systemImport.groupCount").replace ("{ticked}", juce::String (ticked))
                                                                               .replace ("{count}", juce::String ((int) g->outputs.size()))
                                              : SystemImport::describeBoxes (*o)
                                                  + (o->source.isNotEmpty() ? "   (" + o->source + ")" : juce::String()),
                                 juce::dontSendNotification);
            for (auto* label : { &numberLabel, &nameLabel, &detailLabel })
                label->setAlpha (on ? 1.0f : 0.45f);
            detailLabel.setColour (juce::Label::textColourId, cs.textSecondary);
            arrayBox.setVisible (o == nullptr);
            tiltBox.setVisible (o == nullptr);
            tiltBox.setSelectedId (g->asHung ? 2 : 1, juce::dontSendNotification);
            if (o == nullptr)
            {
                arrayBox.setSelectedId (g->array + 1, juce::dontSendNotification);
                arrayBox.setColour (juce::ComboBox::textColourId, g->array > 0 ? WfsColorUtilities::getArrayColor (g->array) : cs.textPrimary);
            }
            resized();
            repaint();
        }

        void paint (juce::Graphics& g) override
        {
            const auto& cs = ColorScheme::get();
            if (item.output == 0)
                g.fillAll (cs.surfaceCard);
            if (selected)
                g.fillAll (cs.accentBlue.withAlpha (0.35f));
            if (item.output == 0)
            {
                juce::Path arrow;
                arrow.addTriangle (-4.0f, -4.0f, 4.0f, -4.0f, 0.0f, 4.0f);
                const bool isClosed = SystemImport::System::contains (owner.closed, item.group);
                g.setColour (cs.textPrimary);
                g.fillPath (arrow, juce::AffineTransform::rotation (isClosed ? -juce::MathConstants<float>::halfPi : 0.0f)
                                       .translated (11.0f, (float) getHeight() * 0.5f));
            }
        }

        void resized() override
        {
            auto area = getLocalBounds().reduced (2, 1);
            area.removeFromLeft (item.output != 0 ? 32 : 20);
            tick.setBounds (area.removeFromLeft (26));
            if (item.output != 0)
                numberLabel.setBounds (area.removeFromLeft (38));
            else
            {
                arrayBox.setBounds (area.removeFromRight (120));
                tiltBox.setBounds (area.removeFromRight (150));
            }
            detailLabel.setBounds (area.removeFromRight (juce::jmin (item.output != 0 ? 250 : 90, area.getWidth() / 2)));
            nameLabel.setBounds (area);
        }

        void mouseDown (const juce::MouseEvent& e) override
        {
            dragging = false;
            selectOnUp = false;
            if (item.output == 0 && e.x < 22)
            {
                owner.openOrClose (item.group);
                return;
            }
            selectOnUp = selected && ! e.mods.isAnyModifierKeyDown();   // it may be the start of a drag of them all
            if (! selectOnUp)
                owner.listBox.selectRowsBasedOnModifierKeys (row, e.mods, false);
        }

        void mouseDrag (const juce::MouseEvent& e) override
        {
            if (dragging || e.getDistanceFromDragStart() <= 5 || e.mouseDownPosition.x < 22.0f || owner.selected.empty())
                return;
            dragging = true;
            owner.startDragging ("systemImport", this);
        }

        void mouseUp (const juce::MouseEvent&) override
        {
            if (selectOnUp && ! dragging)
                owner.listBox.selectRow (row);
        }

        void mouseDoubleClick (const juce::MouseEvent& e) override
        {
            if (e.x >= 22)
                nameLabel.showEditor();
        }

        SystemImportContent& owner;
        RowItem item;
        int row = 0;
        bool selected = false, dragging = false, selectOnUp = false;
        juce::ToggleButton tick;
        juce::Label numberLabel, nameLabel, detailLabel;
        juce::ComboBox arrayBox, tiltBox;
    };

    //==========================================================================
    void chooseFile()
    {
        auto chooser = std::make_shared<juce::FileChooser> (LOC ("systemImport.open"), AppSettings::getLastFolder ("lastSystemImportFolder"),
                                                            SystemImport::fileWildcards);
        chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles,
                              [safe = juce::Component::SafePointer<SystemImportContent> (this), chooser] (const juce::FileChooser& fc)
        {
            const auto file = fc.getResult();
            if (safe == nullptr || ! file.existsAsFile())
                return;
            AppSettings::setLastFolder ("lastSystemImportFolder", file.getParentDirectory());
            safe->open (file);
        });
    }

    /** One change of the list, to be undone as one. */
    template <typename Change>
    void edit (Change&& change)
    {
        auto before = system;
        if (! change (system))
            return;
        earlier.push_back (std::move (before));
        if (earlier.size() > 100)
            earlier.erase (earlier.begin());
        changed();
    }

    void undo()
    {
        if (earlier.empty())
            return;
        system = std::move (earlier.back());
        earlier.pop_back();
        changed();
    }

    /** The tick of a row; with it the whole selection when the row is part of it. */
    void include (int id)
    {
        const auto ids = SystemImport::System::contains (selected, id) ? selected : std::vector<int> { id };
        const auto outputs = system.outputsIn ({ id });
        const bool on = std::none_of (outputs.begin(), outputs.end(), [this] (int o) { return system.findOutput (o)->included; });
        edit ([&] (auto& s) { return s.setIncluded (ids, on); });
        refresh();
    }

    /** The tilt of a group; with it the other selected groups when it is one of them. */
    void chooseTilt (int groupId, bool asHung)
    {
        const auto ids = SystemImport::System::contains (selected, groupId) ? selected : std::vector<int> { groupId };
        edit ([&] (auto& s) { return s.setAsHung (ids, asHung); });
    }

    void openOrClose (int groupId)
    {
        if (const auto it = std::find (closed.begin(), closed.end(), groupId); it != closed.end())
            closed.erase (it);
        else
            closed.push_back (groupId);
        juce::MessageManager::callAsync ([safe = juce::Component::SafePointer<SystemImportContent> (this)]   // not under the row's own click
        {
            if (safe != nullptr)
                safe->changed();
        });
    }

    void changed()
    {
        rows.clear();
        for (const auto& g : system.groups)
        {
            rows.push_back ({ g.id, 0 });
            if (! SystemImport::System::contains (closed, g.id))
                for (const auto& o : g.outputs)
                    rows.push_back ({ g.id, o.id });
        }
        selected.erase (std::remove_if (selected.begin(), selected.end(), [this] (int id)
                                        { return system.findGroup (id) == nullptr && system.findOutput (id) == nullptr; }),
                        selected.end());
        written = 0;
        {
            const juce::ScopedValueSetter<bool> quiet (showingSelection, true);
            listBox.updateContent();
        }
        showSelection();
        refresh();
    }

    void showSelection()
    {
        juce::SparseSet<int> chosen;
        for (int i = 0; i < (int) rows.size(); ++i)
            if (SystemImport::System::contains (selected, rows[(size_t) i].id()))
                chosen.addRange ({ i, i + 1 });
        const juce::ScopedValueSetter<bool> quiet (showingSelection, true);
        listBox.setSelectedRows (chosen, juce::dontSendNotification);
    }

    void selectFromPreview (int id, const juce::ModifierKeys& mods)
    {
        if (! mods.isAnyModifierKeyDown())
            selected.clear();
        if (const auto it = std::find (selected.begin(), selected.end(), id); it != selected.end())
            selected.erase (it);
        else
            selected.push_back (id);
        for (const auto& g : system.groups)     // its group has to be open to show it
            if (std::any_of (g.outputs.begin(), g.outputs.end(), [id] (const auto& o) { return o.id == id; }))
                closed.erase (std::remove (closed.begin(), closed.end(), g.id), closed.end());
        const int keep = written;
        changed();
        written = keep;
        refresh();
        for (int i = 0; i < (int) rows.size(); ++i)
            if (rows[(size_t) i].id() == id)
                listBox.scrollToEnsureRowIsOnscreen (i);
    }

    //==========================================================================
    /** The number the output at a slot has, or will get once it is added. */
    juce::String numberAt (int slot) const
    {
        const int count = state.getNumOutputChannels();
        const int number = slot < count ? state.getOutputChannelNumber (slot) : state.getHighestOutputNumber() + slot - count + 1;
        return number <= WFSParameterDefaults::maxOutputChannels ? juce::String (number) : juce::String ("?");
    }

    juce::String numberOf (int outputId) const
    {
        const int first = state.getSlotForOutputNumber (firstSelector.getSelectedId());
        for (size_t i = 0; i < planned.size(); ++i)
            if (planned[i].id == outputId)
                return numberAt (first + (int) i);
        return {};
    }

    void refresh()
    {
        planned = SystemImport::planOutputs (system, placement);
        listBox.updateContent();
        refreshTools();
        showPreview();
        showStatus();
    }

    /** What was written is not what is shown any more. */
    void replan()
    {
        written = 0;
        refresh();
    }

    void refreshTools()
    {
        const auto outputs = system.outputsIn (selected);
        mergeButton.setEnabled (outputs.size() > 1);
        gatherButton.setEnabled (! outputs.empty());
        splitButton.setEnabled (std::any_of (outputs.begin(), outputs.end(), [this] (int id) { return system.findOutput (id)->boxes.size() > 1; }));
        undoButton.setEnabled (! earlier.empty());
    }

    void showPreview()
    {
        std::vector<SystemImportPreview::Mark> marks;
        const auto chosen = system.outputsIn (selected);
        for (const auto& g : system.groups)
            for (const auto& o : g.outputs)
            {
                SystemImportPreview::Mark m;
                m.id = o.id;
                m.number = o.included ? numberOf (o.id) : juce::String();
                m.colour = g.array > 0 ? WfsColorUtilities::getArrayColor (g.array) : ColorScheme::get().textSecondary;
                m.selected = SystemImport::System::contains (chosen, o.id);
                m.pose = placement.apply (SystemImport::poseIn (g, o));
                if (o.boxes.size() > 1)
                    for (const auto& b : o.boxes)
                    {
                        const auto p = placement.apply (b.pose);
                        m.boxes.push_back ({ p.x, p.y });
                    }
                marks.push_back (std::move (m));
            }
        preview.show (std::move (marks));
    }

    int firstSlot() const       { return state.getSlotForOutputNumber (firstSelector.getSelectedId()); }

    void showStatus()
    {
        const int count = (int) planned.size();
        const int needed = firstSlot() + count, there = state.getNumOutputChannels();
        juce::StringArray lines;
        bool possible = count > 0 && firstSlot() >= 0;

        if (system.groups.empty())
        {
            statusLabel.setText (LOC ("systemImport.status.formats"), juce::dontSendNotification);
            writeButton.setEnabled (false);
            return;
        }
        if (written > 0)
            lines.add (LOC ("systemImport.status.written").replace ("{count}", juce::String (written)));
        else if (count == 0)
            lines.add (LOC ("systemImport.status.nothing"));
        else
            lines.add (LOC ("systemImport.status.range").replace ("{count}", juce::String (count))
                                                        .replace ("{first}", numberAt (firstSlot()))
                                                        .replace ("{last}", numberAt (needed - 1)));
        if (needed > WFSParameterDefaults::maxOutputChannels)
        {
            lines.add (LOC ("systemImport.status.tooMany").replace ("{most}", juce::String (WFSParameterDefaults::maxOutputChannels)));
            possible = false;
        }
        else if (needed > there)
        {
            const bool running = state.isProcessingEnabled();
            lines.add (LOC (running ? "systemImport.status.stopFirst" : "systemImport.status.added").replace ("{count}", juce::String (needed - there)));
            possible = possible && ! running;
        }
        if (const auto beyond = std::count_if (planned.begin(), planned.end(), [] (const auto& p) { return p.moved; }); beyond > 0)
            lines.add (LOC ("systemImport.status.tooFar").replace ("{count}", juce::String ((int) beyond))
                                                         .replace ("{limit}", juce::String ((int) WFSParameterDefaults::outputPositionMax)));
        if (system.notFed > 0 && written == 0)
            lines.add (LOC ("systemImport.status.notFed").replace ("{count}", juce::String (system.notFed)));

        statusLabel.setText (lines.joinIntoString (" "), juce::dontSendNotification);
        statusLabel.setTooltip (statusLabel.getText());
        writeButton.setEnabled (possible);
    }

    void write()
    {
        planned = SystemImport::planOutputs (system, placement);
        const int first = firstSlot(), needed = first + (int) planned.size();
        if (planned.empty() || first < 0 || needed > WFSParameterDefaults::maxOutputChannels)
            return showStatus();
        if (needed > state.getNumOutputChannels())
        {
            if (state.isProcessingEnabled())        // as in System Config: never under a running engine
                return showStatus();
            addOutputs (needed);
        }
        written = SystemImport::writeOutputs (state, first, planned) ? (int) planned.size() : 0;
        refresh();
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

    //==========================================================================
    WfsParameters& parameters;
    WFSValueTreeState& state;
    std::function<void (int)> addOutputs;

    SystemImport::System system;
    SystemImport::Placement placement;
    std::vector<SystemImport::System> earlier;
    std::vector<SystemImport::PlannedOutput> planned;
    std::vector<RowItem> rows;
    std::vector<int> selected, closed;      ///< ids of outputs and groups; of groups
    int written = 0;                        ///< outputs, until something changes again
    int dropRow = -1;
    bool showingSelection = false;

    juce::TextButton openButton, mergeButton, splitButton, gatherButton, undoButton, writeButton, closeButton;
    juce::Label fileLabel, hintLabel, statusLabel, rotationLabel, xLabel, yLabel, zLabel, firstLabel;
    juce::ToggleButton mirrorButton;
    juce::TextEditor rotationEditor, xEditor, yEditor, zEditor;
    juce::ComboBox firstSelector;
    juce::ListBox listBox;
    SystemImportPreview preview;
    juce::TooltipWindow tooltips { this };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SystemImportContent)
};

//==============================================================================
class SystemImportWindow : public juce::DocumentWindow,
                           private ColorScheme::Manager::Listener
{
public:
    SystemImportWindow (WfsParameters& parameters, std::function<void (int total)> addOutputs)
        : DocumentWindow (LOC ("systemImport.windowTitle"), ColorScheme::get().background, DocumentWindow::allButtons)
    {
        setUsingNativeTitleBar (true);
        setResizable (true, true);
        content = new SystemImportContent (parameters, std::move (addOutputs));
        content->onClose = [this] { closeButtonPressed(); };
        setContentOwned (content, false);

        const auto* display = juce::Desktop::getInstance().getDisplays().getPrimaryDisplay();
        const auto user = display != nullptr ? display->userBounds.toNearestInt() : juce::Rectangle<int> (1280, 800);
        setResizeLimits (820, 480, juce::jmax (820, user.getWidth()), juce::jmax (480, user.getHeight()));
        WindowUtils::centreWithSize (*this, juce::jmin (1200, user.getWidth() - 40), juce::jmin (760, user.getHeight() - 60));
        ScreenShareRendering::apply (*this);
        WindowUtils::enableDarkTitleBar (this);
        WindowUtils::enableRawMultiTouch (this);
        ColorScheme::Manager::getInstance().addListener (this);
    }

    ~SystemImportWindow() override      { ColorScheme::Manager::getInstance().removeListener (this); }

    void open()
    {
        content->refreshOutputs();
        setVisible (true);
        toFront (true);
    }

    void refreshOutputs()               { content->refreshOutputs(); }

    void moved() override
    {
        DocumentWindow::moved();
        WindowUtils::fitResizeLimitsToDisplay (*this);
    }

    /** What was opened stays, for when it is shown again. */
    void closeButtonPressed() override  { setVisible (false); }

private:
    void colorSchemeChanged() override
    {
        setBackgroundColour (ColorScheme::get().background);
        content->refreshOutputs();
        repaint();
    }

    SystemImportContent* content = nullptr;     // owned by the window

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SystemImportWindow)
};
