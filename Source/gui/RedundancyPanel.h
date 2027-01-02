#pragma once

#include <JuceHeader.h>
#include <functional>

#include "ColorScheme.h"
#include "buttons/LongPressButton.h"
#include "../AppSettings.h"
#include "../Helpers/LaunchOptions.h"
#include "../Localization/LocalizationManager.h"
#include "../Network/Pair/PairManager.h"

/**
    A main and a backup processor, on screen (Documentation/redundancy-plan.md).

    The words are shared by the three places that show them: this panel on the
    Network tab, the status bar, and the banner under the tabs.
*/
namespace PairText
{
    /** "Backup - following": what this computer is and what it does. */
    inline juce::String seat (const Pair::Status& status)
    {
        using Pair::Role;
        using Pair::State;

        if (! status.paired())
            return LOC ("redundancy.seat.notPaired");

        if (status.state == State::bothSending)
            return LOC ("redundancy.seat.twoMains");

        const bool main = status.role == Role::main;

        switch (status.state)
        {
            case State::following:  return LOC (main ? "redundancy.seat.mainFollowing" : "redundancy.seat.backupFollowing");
            case State::waiting:    return LOC ("redundancy.seat.backupWaiting");
            case State::leading:    return LOC (main ? "redundancy.seat.mainSending" : "redundancy.seat.backupSending");
            case State::alone:      return LOC (main ? "redundancy.seat.mainAlone" : "redundancy.seat.backupSending");
            case State::bothSending: break;
        }

        return {};
    }

    /** Whether the two computers hold the same show: what the one that follows
        found, said on both. Empty while it is not known. */
    inline juce::String step (const Pair::Status& status)
    {
        if (! status.linked)
            return {};

        // The live state first, then the show itself (its folder, its media files)
        const bool follows = status.state == Pair::State::following;
        const int inStep = follows ? status.inStep : status.peerInStep;
        const auto& showDiffers = follows ? status.showDiffers : status.peerShowDiffers;

        if (inStep == 0)
            return LOC ("redundancy.step.differs").replace ("{what}", follows ? status.differs : status.peerDiffers);
        if (showDiffers.isNotEmpty())
            return LOC ("redundancy.step.differs").replace ("{what}", showDiffers);
        if (inStep == 1)
            return LOC ("redundancy.step.same");
        return {};
    }

    /** The sentence for the operator, empty when there is nothing to say. */
    inline juce::String alarm (const Pair::Status& status)
    {
        switch (status.alarmKind)
        {
            case Pair::Alarm::twoMains:       return LOC ("redundancy.alarm.twoMains");
            case Pair::Alarm::waiting:        return LOC ("redundancy.alarm.waiting");
            case Pair::Alarm::peerLost:       return LOC ("redundancy.alarm.peerLost");
            case Pair::Alarm::sameRole:       return LOC ("redundancy.alarm.sameRole");
            case Pair::Alarm::linkVersion:    return LOC ("redundancy.alarm.version");
            case Pair::Alarm::noPeerAddress:  return LOC ("redundancy.alarm.noPeer");
            case Pair::Alarm::peerStalled:    return LOC ("redundancy.alarm.peerStalled");
            case Pair::Alarm::cannotListen:   return LOC ("redundancy.alarm.cannotListen");
            case Pair::Alarm::peerSilent:     return LOC (status.peerSilence == Pair::PeerSilence::deviceGone  ? "redundancy.alarm.peerDeviceGone"
                                                        : status.peerSilence == Pair::PeerSilence::switchedOff ? "redundancy.alarm.peerSwitchedOff"
                                                                                                               : "redundancy.alarm.peerNoSound")
                                                         .replace ("{device}", status.peerSilentDevice)
                                                     + (status.differsToo ? " " + LOC ("redundancy.alarm.differs").replace ("{what}", status.whatDiffers())
                                                                          : juce::String());
            case Pair::Alarm::differs:        return LOC ("redundancy.alarm.differs").replace ("{what}", status.whatDiffers());
            case Pair::Alarm::none:           break;
        }

        return {};
    }

    /** The one command that fits the seat, if any: Take over for a machine
        that holds, Make this the main between two mains, Hand over for the
        one that leads a follower. */
    inline bool commandFor (const Pair::Status& status, Pair::Command& command)
    {
        if (! status.paired())
            return false;

        if (status.state == Pair::State::bothSending)                           { command = Pair::Command::keep; return true; }
        if (! status.sending())                                                 { command = Pair::Command::takeOver; return true; }
        // (not to a computer that acts on nothing: nobody would send)
        if (status.state == Pair::State::leading && status.linked && status.alarmKind != Pair::Alarm::peerStalled)
                                                                                { command = Pair::Command::handOver; return true; }
        return false;
    }

    inline juce::String commandName (Pair::Command command)
    {
        switch (command)
        {
            case Pair::Command::handOver:  return LOC ("redundancy.buttons.handOver");
            case Pair::Command::keep:      return LOC ("redundancy.buttons.keep");
            case Pair::Command::takeOver:  break;
        }
        return LOC ("redundancy.buttons.takeOver");
    }

    inline juce::String commandHelp (Pair::Command command)
    {
        switch (command)
        {
            case Pair::Command::handOver:  return LOC ("redundancy.help.handOver");
            case Pair::Command::keep:      return LOC ("redundancy.help.keep");
            case Pair::Command::takeOver:  break;
        }
        return LOC ("redundancy.help.takeOver");
    }

    /** Green for a pair at rest, amber for something to know, red for two mains. */
    inline juce::Colour colour (const Pair::Status& status)
    {
        if (status.alarmKind == Pair::Alarm::twoMains || status.alarmKind == Pair::Alarm::sameRole
            || status.alarmKind == Pair::Alarm::linkVersion)
            return ColorScheme::get().accentRed;

        if (status.alarmKind != Pair::Alarm::none)
            return juce::Colour (0xFFE0A030);

        return ColorScheme::get().accentGreen;
    }
}

//==============================================================================
/** The Redundancy section of the Network tab: this computer's part in a pair,
    where the other one is, and what the two are doing. Its settings are the
    computer's (WFS-DIY.settings), never the show's. */
class RedundancyPanel : public juce::Component
{
public:
    /** The settings were changed here and saved: the pair is to start again with them. */
    std::function<void()> onSettingsChanged;
    std::function<void (const juce::String&)> onMessage;     // for the status bar

    /** The operator's command, from the long press. */
    std::function<void (Pair::Command)> onCommand;
    std::function<void()> onRealign;      // the leader's show, whole, to the one that follows

    /** Help for the status bar while the pointer is over a control; empty when it leaves. */
    std::function<void (const juce::String&)> onHelpText;

    RedundancyPanel()
    {
        auto label = [this] (juce::Label& l, const char* key)
        {
            addAndMakeVisible (l);
            l.setText (LOC (key), juce::dontSendNotification);
            l.setJustificationType (juce::Justification::centredLeft);
        };

        label (roleLabel, "redundancy.labels.role");
        label (peersLabel, "redundancy.labels.peers");
        label (portLabel, "redundancy.labels.port");
        label (timeoutLabel, "redundancy.labels.timeout");
        label (secondsLabel, "redundancy.labels.seconds");

        addAndMakeVisible (roleSelector);
        roleSelector.addItem (LOC ("redundancy.labels.roleNone"), 1);
        roleSelector.addItem (LOC ("redundancy.labels.roleMain"), 2);
        roleSelector.addItem (LOC ("redundancy.labels.roleBackup"), 3);
        roleSelector.onChange = [this] { apply(); };

        auto editor = [this] (juce::TextEditor& e, const char* allowed, int maxLength)
        {
            addAndMakeVisible (e);
            e.setInputRestrictions (maxLength, allowed);
            e.onReturnKey = [&e] { e.giveAwayKeyboardFocus(); };
            e.onFocusLost = [this] { apply(); };
            e.onEscapeKey = [this, &e] { showSettings(); e.giveAwayKeyboardFocus(); };
        };

        editor (peersEditor, "0123456789.: ", 80);
        editor (portEditor, "0123456789", 5);
        editor (timeoutEditor, "0123456789.,", 5);

        addAndMakeVisible (takePatchButton);
        takePatchButton.setClickingTogglesState (true);
        takePatchButton.onClick = [this] { apply(); };

        addAndMakeVisible (seatLabel);
        seatLabel.setJustificationType (juce::Justification::centredLeft);
        seatLabel.setMinimumHorizontalScale (0.7f);

        addChildComponent (commandButton);
        commandButton.onLongPress = [this]
        {
            Pair::Command command;
            if (onCommand && PairText::commandFor (status, command))
                onCommand (command);
        };

        // The leader's show, whole, to the one that follows: from either screen
        addChildComponent (realignButton);
        realignButton.setButtonText (LOC ("redundancy.buttons.realign"));
        realignButton.onClick = [this] { if (onRealign) onRealign(); };

        for (auto* c : std::initializer_list<juce::Component*> { &roleLabel, &roleSelector, &peersLabel, &peersEditor, &portLabel,
                                                                 &portEditor, &timeoutLabel, &timeoutEditor, &secondsLabel,
                                                                 &takePatchButton, &seatLabel, &commandButton, &realignButton })
            c->addMouseListener (this, false);
    }

    /** What the pair runs with now, and what it says of itself. */
    void setPair (const Pair::Settings& current, const Pair::Status& now)
    {
        settings = current;
        status = now;
        showSettings();
        showStatus();
    }

    void setStatus (const Pair::Status& now)
    {
        status = now;
        showStatus();
    }

    /** Rows of this height, with the Network tab's own spacing between them. */
    void setRowMetrics (int rowHeightToUse, int spacingToUse, float fontScaleToUse)
    {
        rowHeight = rowHeightToUse;
        spacing = spacingToUse;
        fontScale = fontScaleToUse;
        resized();
    }

    int getIdealHeight() const noexcept { return headerHeight() + 3 * rowHeight + 2 * spacing; }

    void paint (juce::Graphics& g) override
    {
        g.setColour (ColorScheme::get().textPrimary);
        g.setFont (juce::FontOptions().withHeight (juce::jmax (10.0f, 14.0f * fontScale)).withStyle ("Bold"));
        const auto title = LOC ("redundancy.section");
        const int titleWidth = juce::roundToInt (juce::GlyphArrangement::getStringWidth (g.getCurrentFont(), title)) + 12;
        g.drawText (title, 0, 0, titleWidth, headerHeight() - 5, juce::Justification::centredLeft);

        g.setColour (ColorScheme::get().textSecondary);
        g.setFont (juce::FontOptions().withHeight (juce::jmax (9.0f, 12.0f * fontScale)));
        g.drawText (LOC ("redundancy.thisComputer"), titleWidth, 0, getWidth() - titleWidth, headerHeight() - 5,
                    juce::Justification::centredLeft, true);
    }

    void resized() override
    {
        auto area = getLocalBounds();
        area.removeFromTop (headerHeight());

        const int w = area.getWidth();
        auto sc = [this] (int ref) { return juce::roundToInt ((float) ref * (float) rowHeight / 30.0f); };
        const int gap = sc (6);

        // Role, the main's address, the port
        auto row = area.removeFromTop (rowHeight);
        roleLabel.setBounds (row.removeFromLeft (sc (50)));
        roleSelector.setBounds (row.removeFromLeft (juce::jmax (sc (110), w / 6)));
        row.removeFromLeft (gap * 2);
        portEditor.setBounds (row.removeFromRight (sc (60)));
        portLabel.setBounds (row.removeFromRight (sc (80)));
        row.removeFromRight (gap * 2);
        peersLabel.setBounds (row.removeFromLeft (sc (120)));
        peersEditor.setBounds (row);
        area.removeFromTop (spacing);

        // The timeout, and what a backup does about the patch
        row = area.removeFromTop (rowHeight);
        timeoutLabel.setBounds (row.removeFromLeft (sc (120)));
        timeoutEditor.setBounds (row.removeFromLeft (sc (55)));
        row.removeFromLeft (gap);
        secondsLabel.setBounds (row.removeFromLeft (sc (20)));
        row.removeFromLeft (gap * 2);
        takePatchButton.setBounds (row.removeFromLeft (juce::jmin (row.getWidth(), sc (260))));
        area.removeFromTop (spacing);

        // What the pair is doing, and the one command that fits
        row = area.removeFromTop (rowHeight);
        commandButton.setBounds (row.removeFromRight (juce::jmin (w / 3, sc (190))));
        row.removeFromRight (gap * 2);
        if (realignButton.isVisible())
        {
            realignButton.setBounds (row.removeFromRight (juce::jmin (w / 5, sc (110))));
            row.removeFromRight (gap * 2);
        }
        seatLabel.setBounds (row);
    }

    void mouseEnter (const juce::MouseEvent& e) override
    {
        if (! onHelpText)
            return;

        auto* c = e.eventComponent;
        juce::String help;

        if (c == &roleLabel || c == &roleSelector)              help = LOC ("redundancy.help.role");
        else if (c == &peersLabel || c == &peersEditor)         help = LOC (settings.role == Pair::Role::main ? "redundancy.help.peersOfBackup"
                                                                                                             : "redundancy.help.peers");
        else if (c == &portLabel || c == &portEditor)           help = LOC ("redundancy.help.port");
        else if (c == &timeoutLabel || c == &timeoutEditor || c == &secondsLabel)
                                                                help = LOC ("redundancy.help.timeout");
        else if (c == &takePatchButton)                         help = LOC ("redundancy.help.takePatch");
        else if (c == &seatLabel)                               help = LOC ("redundancy.help.seat");
        else if (c == &realignButton)                           help = LOC ("redundancy.help.realign");
        else if (c == &commandButton)
        {
            Pair::Command command;
            if (PairText::commandFor (status, command))
                help = PairText::commandHelp (command);
        }

        if (help.isNotEmpty())
            onHelpText (help);
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        if (onHelpText)
            onHelpText ({});
    }

private:
    int headerHeight() const noexcept { return juce::roundToInt ((float) rowHeight * 25.0f / 30.0f); }

    void showSettings()
    {
        roleSelector.setSelectedId (settings.role == Pair::Role::main ? 2 : settings.role == Pair::Role::backup ? 3 : 1,
                                    juce::dontSendNotification);
        peersEditor.setText (settings.peers.joinIntoString (" "), false);
        portEditor.setText (juce::String (settings.port), false);
        timeoutEditor.setText (secondsText (settings.timeoutMs), false);
        peersLabel.setText (LOC (settings.role == Pair::Role::main ? "redundancy.labels.peersOfBackup" : "redundancy.labels.peers"),
                            juce::dontSendNotification);
        takePatchButton.setToggleState (settings.takePatch, juce::dontSendNotification);
        takePatchButton.setButtonText (LOC (settings.takePatch ? "redundancy.labels.patchTaken" : "redundancy.labels.patchOwn"));

        const bool paired = settings.role != Pair::Role::none;
        const bool backup = settings.role == Pair::Role::backup;

        takePatchButton.setEnabled (backup);
        for (auto* c : std::initializer_list<juce::Component*> { &peersLabel, &peersEditor, &portLabel, &portEditor,
                                                                 &timeoutLabel, &timeoutEditor, &secondsLabel })
            c->setEnabled (paired);
    }

    void showStatus()
    {
        auto text = PairText::seat (status);

        if (status.paired())
        {
            text << "  -  " << (status.linked ? LOC ("redundancy.labels.linkedTo").replace ("{peer}", status.peer)
                                              : LOC ("redundancy.labels.notLinked"));

            // (an alarm about what differs says it already)
            const auto step = PairText::step (status);
            if (step.isNotEmpty() && status.alarmKind != Pair::Alarm::differs && ! status.differsToo)
                text << "  -  " << step;

            const auto alarm = PairText::alarm (status);
            if (alarm.isNotEmpty())
                text << "  -  " << alarm;
        }

        seatLabel.setText (text, juce::dontSendNotification);
        seatLabel.setColour (juce::Label::textColourId, status.paired() ? PairText::colour (status)
                                                                         : ColorScheme::get().textSecondary);

        Pair::Command command = Pair::Command::takeOver;
        const bool has = PairText::commandFor (status, command);

        // A press in progress was for the command the button showed when it
        // began: if the seat has moved under the finger, its release does nothing
        if (has != commandShown || (has && command != shownCommand))
            commandButton.cancelPress();

        commandShown = has;
        shownCommand = command;
        commandButton.setVisible (has);
        if (has)
            commandButton.setButtonText (PairText::commandName (command));

        // Realign: while one leads the other, linked
        const bool canRealign = status.linked && (status.state == Pair::State::leading || status.state == Pair::State::following);
        if (canRealign != realignButton.isVisible())
        {
            realignButton.setVisible (canRealign);
            resized();
        }
    }

    /** Seconds as they were typed: "1", "1.25", never rounded on the way back. */
    static juce::String secondsText (int milliseconds)
    {
        auto text = juce::String (milliseconds / 1000.0, 3);
        while (text.endsWithChar ('0'))
            text = text.dropLastCharacters (1);
        if (text.endsWithChar ('.'))
            text = text.dropLastCharacters (1);
        return text;
    }

    /** What the controls say, into this computer's settings; then the pair
        starts again. An option given at launch stops speaking over them. */
    void apply()
    {
        Pair::Settings next = settings;

        const int roleId = roleSelector.getSelectedId();
        next.role = roleId == 2 ? Pair::Role::main : roleId == 3 ? Pair::Role::backup : Pair::Role::none;
        next.peers = juce::StringArray::fromTokens (peersEditor.getText(), " ,;", "");
        next.peers.removeEmptyStrings();

        // A slip changes nothing, as in the port: the address left out used to
        // break a linked pair, and to leave a main that any computer may join
        for (const auto& address : next.peers)
            if (! Pair::Link::isNumericAddress (address))
            {
                if (onMessage)
                    onMessage (LOC ("redundancy.messages.notAnAddress").replace ("{address}", address.substring (0, 40)));
                next.peers = settings.peers;
                break;
            }

        const int port = portEditor.getText().getIntValue();
        next.port = port > 0 && port <= 65535 ? port : settings.port;

        const double seconds = timeoutEditor.getText().replaceCharacter (',', '.').getDoubleValue();
        next.timeoutMs = seconds > 0.0 ? juce::jlimit (100, 30000, juce::roundToInt (seconds * 1000.0)) : settings.timeoutMs;

        next.takePatch = takePatchButton.getToggleState();

        const bool same = next.role == settings.role && next.peers == settings.peers && next.port == settings.port
                          && next.timeoutMs == settings.timeoutMs && next.takePatch == settings.takePatch;

        settings = next;
        showSettings();

        if (same)
            return;

        AppSettings::setPairRole (Pair::toString (next.role));
        AppSettings::setPairPeers (next.peers.joinIntoString (" "));
        AppSettings::setPairPort (next.port);
        AppSettings::setPairTimeoutMs (next.timeoutMs);
        AppSettings::setPairTakePatch (next.takePatch);

        auto& launchValues = LaunchOptions::ofThisLaunch().values;
        for (const char* name : { "role", "peer", "link-port", "link-timeout" })
            launchValues.remove (name);

        if (onSettingsChanged)
            onSettingsChanged();
    }

    Pair::Settings settings;
    Pair::Status status;
    bool commandShown = false;
    Pair::Command shownCommand = Pair::Command::takeOver;

    int rowHeight = 30, spacing = 5;
    float fontScale = 1.0f;

    juce::Label roleLabel, peersLabel, portLabel, timeoutLabel, secondsLabel, seatLabel;
    juce::TextButton realignButton;
    juce::ComboBox roleSelector;
    juce::TextEditor peersEditor, portEditor, timeoutEditor;
    juce::TextButton takePatchButton;
    LongPressButton commandButton;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (RedundancyPanel)
};

//==============================================================================
/** The strip under the tabs while the pair has something to say: what it is,
    and the command that answers it. Hidden for a pair at rest. */
class PairBanner : public juce::Component
{
public:
    std::function<void (Pair::Command)> onCommand;
    std::function<void()> onRealign;      // the leader's show, whole, to the one that follows

    /** The banner came or went: the status bar, where it lives, lays itself
        out again. (It was a strip across the top of the window: the tabs were
        squashed by its height every time it came.) */
    std::function<void()> onVisibilityWanted;

    PairBanner()
    {
        addAndMakeVisible (messageLabel);
        messageLabel.setJustificationType (juce::Justification::centredLeft);
        messageLabel.setMinimumHorizontalScale (0.7f);

        addChildComponent (commandButton);
        commandButton.onLongPress = [this]
        {
            Pair::Command command;
            if (onCommand && PairText::commandFor (status, command))
                onCommand (command);
        };

        addChildComponent (realignButton);
        realignButton.setButtonText (LOC ("redundancy.buttons.realign"));
        realignButton.onClick = [this] { if (onRealign) onRealign(); };

        setVisible (false);
    }

    void setStatus (const Pair::Status& now)
    {
        status = now;

        const auto alarm = PairText::alarm (status);
        const bool wanted = status.paired() && alarm.isNotEmpty();

        // The seat itself is said beside it, in the status bar
        messageLabel.setText (alarm, juce::dontSendNotification);
        messageLabel.setTooltip (alarm);    // the whole sentence, when the bar is short of room

        Pair::Command command = Pair::Command::takeOver;
        const bool has = PairText::commandFor (status, command);

        if (has != commandShown || (has && command != shownCommand))
            commandButton.cancelPress();    // the seat moved under the finger

        commandShown = has;
        shownCommand = command;
        commandButton.setVisible (has);
        if (has)
        {
            commandButton.setButtonText (PairText::commandName (command));
            commandButton.setTooltip (PairText::commandHelp (command));
        }

        // What mends a difference that stays, beside the alarm that says it
        realignButton.setVisible (status.alarmKind == Pair::Alarm::differs || status.differsToo);
        realignButton.setTooltip (LOC ("redundancy.help.realign"));

        const bool was = isVisible();
        setVisible (wanted);
        resized();
        repaint();

        if (was != wanted && onVisibilityWanted)
            onVisibilityWanted();
    }

    void paint (juce::Graphics& g) override
    {
        const auto tint = PairText::colour (status);
        const auto area = getLocalBounds().toFloat().reduced (0.5f);
        const auto corner = 4.0f * (float) getHeight() / 30.0f;
        g.setColour (tint.withAlpha (0.18f));
        g.fillRoundedRectangle (area, corner);
        g.setColour (tint.withAlpha (0.6f));
        g.drawRoundedRectangle (area, corner, 1.0f);
    }

    void resized() override
    {
        const float s = (float) getHeight() / 30.0f;
        messageLabel.setColour (juce::Label::textColourId, ColorScheme::get().textPrimary);

        auto bounds = getLocalBounds().reduced (juce::roundToInt (8 * s), juce::roundToInt (1 * s));

        if (commandButton.isVisible())
        {
            commandButton.setBounds (bounds.removeFromRight (juce::roundToInt (190 * s)));
            bounds.removeFromRight (juce::roundToInt (10 * s));
        }

        if (realignButton.isVisible())
        {
            realignButton.setBounds (bounds.removeFromRight (juce::roundToInt (120 * s)));
            bounds.removeFromRight (juce::roundToInt (10 * s));
        }

        messageLabel.setBounds (bounds);
    }

private:
    Pair::Status status;
    bool commandShown = false;
    Pair::Command shownCommand = Pair::Command::takeOver;
    juce::Label messageLabel;
    LongPressButton commandButton;
    juce::TextButton realignButton;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PairBanner)
};
