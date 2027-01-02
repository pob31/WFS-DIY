#pragma once

#include <JuceHeader.h>
#include "ColorScheme.h"
#include "WindowUtils.h"
#include "../DSP/HeadTrackerBoards.h"
#include "../Localization/LocalizationManager.h"
#include "../WFSLogger.h"

/**
    Makes new XIAO nRF52840 Sense boards into the dongle and the head units of
    the USB head tracker, one at a time: the board in setup mode is found by
    itself, the operator says what it shall be, and the app writes the firmware
    it brings and looks whether the board then works.

    What is found and what it means is in HeadTrackerBoards; this only shows it.
*/
class HeadTrackerSetupContent : public juce::Component,
                                private juce::Timer
{
public:
    using Receiver = HeadTrackerBoards::Receiver;
    using Role = HeadTrackerBoards::Role;

    static constexpr int width = 600;

    explicit HeadTrackerSetupContent (std::function<Receiver()> receiverProvider)
        : getReceiver (std::move (receiverProvider))
    {
        const auto& cs = ColorScheme::get();
        const auto version = HeadTrackerBoards::bundledVersion();

        for (auto* p : { &intro, &noDrive, &versionNote, &dongleLine, &unitsLine, &boardLine, &resultLine })
            addAndMakeVisible (*p);

        intro.set (LOC ("headTrackerSetup.intro"), cs.textPrimary);
        noDrive.set (LOC ("headTrackerSetup.noDrive"), cs.textSecondary);
        versionNote.set (say ("headTrackerSetup.versionNote", {{ "version", version }}), cs.textSecondary);

        addAndMakeVisible (dongleButton);
        dongleButton.setButtonText (LOC ("headTrackerSetup.makeDongle"));
        dongleButton.onClick = [this] { begin (Role::dongle); };

        addAndMakeVisible (unitButton);
        unitButton.setButtonText (LOC ("headTrackerSetup.makeHeadUnit"));
        unitButton.onClick = [this] { begin (Role::headUnit); };

        addAndMakeVisible (guide);
        guide.setButtonText (LOC ("headTrackerSetup.guide"));
        guide.setURL (juce::URL ("https://github.com/pob31/headtracker_v1/blob/main/docs/FLASHING.md"));
        guide.setJustificationType (juce::Justification::centredRight);

        refresh();
    }

    /** While the window is open. A writing that has begun goes on when it closes. */
    void setActive (bool shouldBeActive)
    {
        active = shouldBeActive;
        if (active)
        {
            if (stage == Stage::finished)
            {
                stage = Stage::choosing;
                resultLine.set ({}, ColorScheme::get().textPrimary);
            }
            worker.start();
            startTimer (250);
            refresh();
        }
    }

    bool isBusy() const   { return stage == Stage::writing; }

    void paint (juce::Graphics& g) override
    {
        const auto& cs = ColorScheme::get();
        g.fillAll (cs.background);
        g.setColour (cs.surfaceCard);
        g.fillRoundedRectangle (card.toFloat(), 6.0f);
    }

    void resized() override   { layOut (true); }

    /** For the pictures of the interface (WFS_TEST_RENDER_UI): a state as it
        would look, without a board. */
    void showForTest (std::vector<HeadTrackerBoards::Drive> drives, const juce::String& resultKey,
                      const std::map<juce::String, juce::String>& values, bool good)
    {
        testDrives = std::move (drives);
        refresh();
        if (resultKey.isNotEmpty())
            showResult (say (resultKey, values), good ? ColorScheme::get().accentGreen : warning());
    }

private:
    /** A paragraph as high as its text. */
    struct Paragraph : public juce::Component
    {
        void set (const juce::String& newText, juce::Colour newColour)
        {
            if (newText == text && newColour == colour)
                return;
            text = newText;
            colour = newColour;
            setTitle (text);
            repaint();
        }

        juce::TextLayout layOut (int forWidth) const
        {
            juce::AttributedString s;
            s.append (text, juce::FontOptions (15.0f), colour);
            s.setLineSpacing (2.0f);
            juce::TextLayout layout;
            layout.createLayout (s, (float) forWidth);
            return layout;
        }

        int heightFor (int forWidth) const   { return text.isEmpty() ? 0 : juce::roundToInt (std::ceil (layOut (forWidth).getHeight())) + 2; }

        void paint (juce::Graphics& g) override   { layOut (getWidth()).draw (g, getLocalBounds().toFloat()); }

        juce::String text;
        juce::Colour colour;
    };

    enum class Stage { choosing, writing, checking, finished };

    static juce::String say (const juce::String& key, const std::map<juce::String, juce::String>& values)
    {
        return LocalizationManager::getInstance().get (key, values);
    }

    static juce::Colour warning()   { return juce::Colour (0xFFE0A030); }

    int getIdealHeight()   { return layOut (false); }

    int layOut (bool place)
    {
        constexpr int margin = 16, gap = 10, buttonHeight = 34;
        const int inner = width - 2 * margin;
        int y = margin;

        const auto paragraph = [&] (Paragraph& p, int x, int w, int atLeast)
        {
            const int h = juce::jmax (atLeast, p.heightFor (w));
            if (place)
                p.setBounds (x, y, w, h);
            y += h + (h > 0 ? gap : 0);
        };

        paragraph (intro, margin, inner, 0);
        paragraph (noDrive, margin, inner, 0);

        const int cardTop = y;
        y += gap;
        // (room for the longest of the messages, so that nothing moves as they change)
        paragraph (boardLine, margin + gap, inner - 2 * gap, 42);
        if (place)
        {
            const int buttonWidth = (inner - 3 * gap) / 2;
            dongleButton.setBounds (margin + gap, y, buttonWidth, buttonHeight);
            unitButton.setBounds (margin + 2 * gap + buttonWidth, y, buttonWidth, buttonHeight);
        }
        y += buttonHeight + gap;
        paragraph (resultLine, margin + gap, inner - 2 * gap, 64);
        card = { margin, cardTop, inner, y - cardTop };
        y += gap;

        paragraph (dongleLine, margin, inner, 21);
        paragraph (unitsLine, margin, inner, 21);
        paragraph (versionNote, margin, inner, 0);
        if (place)
            guide.setBounds (width - margin - 200, y, 200, 24);
        return y + 24 + margin;
    }

    void begin (Role newRole)
    {
        const auto drives = getDrives();
        if (drives.size() != 1 || stage == Stage::writing || stage == Stage::checking)
            return;
        role = newRole;
        before = getReceiver();
        if (! worker.beginWriting (drives.front(), role))
            return;
        WFSLogger::getInstance().logInfo ("Head tracker boards: writing the "
            + juce::String (role == Role::dongle ? "dongle" : "head unit") + " firmware " + HeadTrackerBoards::bundledVersion()
            + " to " + drives.front().root.getFullPathName() + " (" + drives.front().boardId + ")");
        stage = Stage::writing;
        resultLine.set ({}, ColorScheme::get().textPrimary);
        refresh();
    }

    void timerCallback() override
    {
        refresh();

        if (! active && stage != Stage::writing)
        {
            stopTimer();
            worker.stop();
        }
    }

    std::vector<HeadTrackerBoards::Drive> getDrives() const
    {
        return testDrives.empty() ? worker.getDrives() : testDrives;
    }

    void refresh()
    {
        const auto receiver = getReceiver();

        if (stage == Stage::writing)
            if (const auto error = worker.takeResult())
            {
                if (error->isNotEmpty())
                    finish (say ("headTrackerSetup.writeFailed", {{ "reason", *error }}), ColorScheme::get().accentRed,
                            "not written: " + *error);
                else
                {
                    stage = Stage::checking;
                    writtenAt = juce::Time::getMillisecondCounter();
                }
            }

        if (stage == Stage::checking)
            check (receiver);

        showReceiver (receiver);
        showBoard();
        fit();
    }

    /** A message of another length: the window has the height of its content. */
    void fit()
    {
        if (const int height = getIdealHeight(); height != getHeight())
            setSize (width, height);
        else
            resized();
    }

    void check (const Receiver& now)
    {
        using HeadTrackerBoards::Outcome;
        const auto& cs = ColorScheme::get();
        const auto version = HeadTrackerBoards::bundledVersion();
        uint16_t unit = 0;

        switch (HeadTrackerBoards::judge (role, before, now, (int) (juce::Time::getMillisecondCounter() - writtenAt), unit))
        {
            case Outcome::wait:
                break;
            case Outcome::works:
                if (role == Role::dongle)
                    finish (say ("headTrackerSetup.dongleWorks", {{ "version", version }}), cs.accentGreen, "the dongle answers");
                else
                    finish (say ("headTrackerSetup.unitWorks", {{ "unit", HeadTrackerBoards::unitName (unit) }, { "version", version }}),
                            cs.accentGreen, "head unit " + HeadTrackerBoards::unitName (unit) + " is heard");
                break;
            case Outcome::notChecked:
                finish (LOC ("headTrackerSetup.notChecked"), cs.textPrimary, "written, no dongle to check it with");
                break;
            case Outcome::otherDongle:
                finish (say ("headTrackerSetup.otherDongle", {{ "version", now.version }}), warning(), "a dongle with firmware " + now.version + " answers");
                break;
            case Outcome::dongleSilent:
                finish (LOC ("headTrackerSetup.dongleSilent"), warning(), "the dongle does not answer");
                break;
            case Outcome::unitSilent:
                finish (LOC ("headTrackerSetup.unitSilent"), warning(), "the head unit is not heard");
                break;
            case Outcome::unitSilentOldDongle:
                finish (say ("headTrackerSetup.unitSilentOldDongle", {{ "version", now.version }, { "wanted", version }}),
                        warning(), "the head unit is not heard by a dongle with firmware " + now.version);
                break;
        }
    }

    void finish (const juce::String& text, juce::Colour colour, const juce::String& forLog)
    {
        stage = Stage::finished;
        WFSLogger::getInstance().logInfo ("Head tracker boards: " + forLog);
        showResult (text, colour);
    }

    void showResult (const juce::String& text, juce::Colour colour)
    {
        resultLine.set (text, colour);
        fit();
    }

    void showReceiver (const Receiver& receiver)
    {
        const auto& cs = ColorScheme::get();
        const auto wanted = HeadTrackerBoards::bundledVersion();

        if (! receiver.enabled)
            dongleLine.set (LOC ("headTrackerSetup.receiverOff"), warning());
        else if (receiver.ready && receiver.version == wanted)
            dongleLine.set (say ("headTrackerSetup.dongleCurrent", {{ "version", receiver.version }}), cs.accentGreen);
        else if (receiver.ready)
            dongleLine.set (say ("headTrackerSetup.dongleOther", {{ "version", receiver.version }, { "wanted", wanted }}), warning());
        else if (receiver.otherProtocol)
            dongleLine.set (LOC ("headTrackerSetup.dongleIncompatible"), warning());
        else
            dongleLine.set (LOC ("headTrackerSetup.noDongle"), cs.textSecondary);

        juce::StringArray names;
        for (const auto& unit : receiver.units)
            if (unit.live)
                names.add (HeadTrackerBoards::unitName (unit.id) + (unit.version.isNotEmpty() ? " (" + unit.version + ")" : juce::String()));
        unitsLine.set (names.isEmpty() ? (receiver.ready ? LOC ("headTrackerSetup.noUnits") : juce::String())
                                       : say ("headTrackerSetup.unitsHeard", {{ "units", names.joinIntoString (", ") }}),
                       cs.textSecondary);
    }

    void showBoard()
    {
        const auto& cs = ColorScheme::get();
        const auto drives = getDrives();

        // Another board: what was said of the last one is no longer meant
        if (stage == Stage::finished && hadNoBoard && ! drives.empty())
        {
            stage = Stage::choosing;
            resultLine.set ({}, cs.textPrimary);
        }
        hadNoBoard = drives.empty();

        const bool free = stage == Stage::choosing || stage == Stage::finished;
        const bool oneBoard = drives.size() == 1 && drives.front().isXiao;
        const auto where = [&] { return drives.front().root.getFullPathName().trimCharactersAtEnd ("\\/"); };

        if (stage == Stage::writing)
            boardLine.set (LOC ("headTrackerSetup.writing"), cs.textPrimary);
        else if (stage == Stage::checking)
            boardLine.set (LOC (role == Role::dongle ? "headTrackerSetup.checkingDongle" : "headTrackerSetup.checkingUnit"), cs.textPrimary);
        else if (drives.empty())
            boardLine.set (LOC ("headTrackerSetup.waiting"), cs.textSecondary);
        else if (drives.size() > 1)
            boardLine.set (LOC ("headTrackerSetup.several"), warning());
        else if (! drives.front().isXiao)
            boardLine.set (say ("headTrackerSetup.otherBoard", {{ "drive", where() }, { "board", drives.front().boardId }}), warning());
        else
            boardLine.set (say (drives.front().hasMotionSensor ? "headTrackerSetup.found" : "headTrackerSetup.foundNoSensor",
                                {{ "drive", where() }}), cs.textPrimary);

        dongleButton.setEnabled (free && oneBoard);
        unitButton.setEnabled (free && oneBoard && drives.front().hasMotionSensor);
    }

    std::function<Receiver()> getReceiver;
    HeadTrackerBoards::Worker worker;
    std::vector<HeadTrackerBoards::Drive> testDrives;

    Stage stage = Stage::choosing;
    Role role = Role::dongle;
    Receiver before;
    juce::uint32 writtenAt = 0;
    bool active = false;
    bool hadNoBoard = true;

    Paragraph intro, noDrive, versionNote, dongleLine, unitsLine, boardLine, resultLine;
    juce::TextButton dongleButton, unitButton;
    juce::HyperlinkButton guide;
    juce::Rectangle<int> card;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HeadTrackerSetupContent)
};

//==============================================================================
/** System Config > Head Tracking > Set up boards. Owned by MainComponent; hides
    on close. */
class HeadTrackerSetupWindow : public juce::DocumentWindow
{
public:
    explicit HeadTrackerSetupWindow (std::function<HeadTrackerBoards::Receiver()> receiverProvider)
        : DocumentWindow (LOC ("headTrackerSetup.windowTitle"), ColorScheme::get().background, DocumentWindow::closeButton)
    {
        setUsingNativeTitleBar (true);
        content = new HeadTrackerSetupContent (std::move (receiverProvider));
        setContentOwned (content, true);
        setResizable (false, false);
        WindowUtils::centreWithSize (*this, getWidth(), getHeight());
        WindowUtils::enableDarkTitleBar (this);
        WindowUtils::enableRawMultiTouch (this);
    }

    void open()
    {
        content->setActive (true);
        setVisible (true);
        toFront (true);
    }

    void closeButtonPressed() override
    {
        setVisible (false);
        content->setActive (false);
    }

private:
    HeadTrackerSetupContent* content = nullptr;     // owned by the window

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (HeadTrackerSetupWindow)
};
