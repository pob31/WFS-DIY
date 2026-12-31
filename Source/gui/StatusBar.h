#pragma once

#include <JuceHeader.h>
#include "ColorScheme.h"
#include "../Localization/LocalizationManager.h"

/**
 * Status Bar Component
 * Displays contextual information at the bottom of the window
 * - Help mode: Shows help text for UI elements
 * - OSC mode: Shows OSC methods for UI elements
 */
class StatusBar : public juce::Component,
                  private juce::Timer
{
public:
    enum class DisplayMode
    {
        Help,
        OSC
    };

    StatusBar()
    {
        // Mode selector
        addAndMakeVisible(modeLabel);
        modeLabel.setText(LOC("statusBar.displayLabel"), juce::dontSendNotification);

        addAndMakeVisible(modeSelector);
        modeSelector.addItem(LOC("statusBar.helpMode"), 1);
        modeSelector.addItem(LOC("statusBar.oscMode"), 2);
        modeSelector.setSelectedId(1, juce::dontSendNotification);
        modeSelector.onChange = [this]() {
            currentMode = (modeSelector.getSelectedId() == 1) ? DisplayMode::Help : DisplayMode::OSC;
            updateDisplay();
        };

        // Status text
        addAndMakeVisible(statusLabel);
        statusLabel.setJustificationType(juce::Justification::centredLeft);

        // A main or a backup processor says what it is; hidden with no role
        addChildComponent(pairLabel);
        pairLabel.setJustificationType(juce::Justification::centredRight);
        pairLabel.setMinimumHorizontalScale(0.7f);

        setSize(800, 30);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(ColorScheme::get().chromeBackground);

        // Draw separator line at top
        g.setColour(ColorScheme::get().chromeDivider);
        g.drawLine(0.0f, 0.0f, (float)getWidth(), 0.0f, 2.0f);
    }

    void resized() override
    {
        float s = static_cast<float>(getHeight()) / 30.0f;
        auto sc = [s](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * s)); };

        auto area = getLocalBounds().reduced(sc(5), sc(2));

        // Mode selector on the right
        auto selectorArea = area.removeFromRight(sc(200));
        modeLabel.setBounds(selectorArea.removeFromLeft(sc(60)));
        selectorArea.removeFromLeft(sc(5));
        modeSelector.setBounds(selectorArea.removeFromLeft(sc(100)));

        // The pair's seat, when there is one
        area.removeFromRight(sc(10)); // spacing
        if (pairLabel.isVisible())
        {
            pairLabel.setBounds(area.removeFromRight(sc(170)));
            area.removeFromRight(sc(10));
        }

        // What the pair has to say, with its buttons, while it has something
        if (pairStrip != nullptr && pairStrip->isVisible())
        {
            pairStrip->setBounds(area.removeFromRight(juce::jmin(sc(760), area.getWidth() * 60 / 100)));
            area.removeFromRight(sc(10));
        }

        // The audio interface that is gone, while it is
        if (deviceStrip != nullptr && deviceStrip->isVisible())
        {
            deviceStrip->setBounds(area.removeFromRight(juce::jmin(sc(760), area.getWidth() * 70 / 100)));
            area.removeFromRight(sc(10));
        }

        // Status text on the left
        statusLabel.setBounds(area);
    }

    void setHelpText(const juce::String& helpText)
    {
        currentHelpText = helpText;
        updateDisplay();
    }

    void setOscMethod(const juce::String& oscMethod)
    {
        currentOscMethod = oscMethod;
        updateDisplay();
    }

    void clearText()
    {
        currentHelpText = "";
        currentOscMethod = "";
        // Don't clear temporaryMessage — it has its own timer lifecycle
        updateDisplay();
    }

    /** Show a temporary message that auto-clears after specified milliseconds */
    void showTemporaryMessage(const juce::String& message, int durationMs = 3000)
    {
        temporaryMessage = message;
        statusLabel.setText(message, juce::dontSendNotification);
        startTimer(durationMs);

        if (onTemporaryMessage)
            onTemporaryMessage (message);
    }

    /** Every temporary message as it is shown. For a pair of processors: what
        the one that sends says of a cue it writes for the other one's
        operator is said on that operator's screen too. */
    std::function<void (const juce::String& message)> onTemporaryMessage;

    DisplayMode getCurrentMode() const { return currentMode; }

    /** The strip of a main + backup pair (its alarm and the button that mends
        it) lives here, left of the seat: it comes and goes without moving
        anything else in the window. Owned by the caller; call layOutAgain()
        when it shows or hides. */
    void setPairStrip(juce::Component* strip)
    {
        pairStrip = strip;

        if (strip != nullptr)
            addChildComponent(strip);

        resized();
    }

    /** The same for the audio interface that is gone. */
    void setDeviceStrip(juce::Component* strip)
    {
        deviceStrip = strip;
        if (strip != nullptr)
            addChildComponent(strip);
        resized();
    }

    void layOutAgain() { resized(); }

    /** "Backup - following", in the colour of how things are; empty hides it. */
    void setPairSeat(const juce::String& seat, juce::Colour colour)
    {
        const bool wanted = seat.isNotEmpty();
        pairLabel.setText(seat, juce::dontSendNotification);
        pairLabel.setColour(juce::Label::textColourId, colour);

        if (wanted != pairLabel.isVisible())
        {
            pairLabel.setVisible(wanted);
            resized();
        }
    }

private:
    void timerCallback() override
    {
        stopTimer();
        temporaryMessage.clear();
        updateDisplay();
    }
    void updateDisplay()
    {
        // Temporary messages take priority
        if (!temporaryMessage.isEmpty())
        {
            statusLabel.setText(temporaryMessage, juce::dontSendNotification);
            return;
        }

        if (currentMode == DisplayMode::Help && !currentHelpText.isEmpty())
            statusLabel.setText(currentHelpText, juce::dontSendNotification);
        else if (currentMode == DisplayMode::OSC && !currentOscMethod.isEmpty())
            statusLabel.setText(currentOscMethod, juce::dontSendNotification);
        else
            statusLabel.setText("", juce::dontSendNotification);
    }

    juce::Label modeLabel;
    juce::ComboBox modeSelector;
    juce::Label statusLabel;
    juce::Label pairLabel;
    juce::Component::SafePointer<juce::Component> pairStrip;
    juce::Component::SafePointer<juce::Component> deviceStrip;

    DisplayMode currentMode = DisplayMode::Help;
    juce::String currentHelpText;
    juce::String currentOscMethod;
    juce::String temporaryMessage;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(StatusBar)
};
