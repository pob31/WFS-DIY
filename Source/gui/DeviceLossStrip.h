#pragma once

#include <JuceHeader.h>
#include <functional>

#include "ColorScheme.h"
#include "../Localization/LocalizationManager.h"
#include "buttons/LongPressButton.h"

/**
    In the status bar while the audio interface is gone. The system has opened
    another output in its place, which nobody chose: a show made for sixty
    speakers must not come out of a laptop. It is held silent until the interface
    is back, or until somebody presses the button.
*/
class DeviceLossStrip : public juce::Component
{
public:
    std::function<void()> onPlayOn;
    std::function<void()> onVisibilityWanted;       // the status bar lays itself out again

    DeviceLossStrip()
    {
        addAndMakeVisible (message);
        message.setJustificationType (juce::Justification::centredLeft);
        message.setMinimumHorizontalScale (0.7f);

        addChildComponent (playOn);
        playOn.setButtonText (LOC ("audioPatch.deviceLost.playOn"));
        playOn.onLongPress = [this] { if (onPlayOn) onPlayOn(); };

        setVisible (false);
    }

    /** @param lost        the interface that is gone; empty hides the strip
        @param substitute  what was opened in its place; empty for nothing
        @param inputTo     the output that was chosen with it, when the one that
                           is gone was the input only: it can play without */
    void show (const juce::String& lost, const juce::String& substitute, bool playingOn, const juce::String& inputTo = {})
    {
        const bool wanted = lost.isNotEmpty(), input = inputTo.isNotEmpty();
        if (wanted)
        {
            const char* key = input ? (playingOn ? "withoutInput" : "input")
                                    : substitute.isEmpty() ? "nothing" : (playingOn ? "playingOn" : "silent");
            playOn.setButtonText (LOC (input ? "audioPatch.deviceLost.goOnWithoutInput" : "audioPatch.deviceLost.playOn"));
            const auto text = LOC (juce::String ("audioPatch.deviceLost.") + key)
                                  .replace ("{device}", lost).replace ("{substitute}", substitute).replace ("{output}", inputTo);
            message.setText (text, juce::dontSendNotification);
            message.setTooltip (text);
        }
        playOn.setVisible (wanted && (input || substitute.isNotEmpty()) && ! playingOn);

        const bool was = isVisible();
        setVisible (wanted);
        resized();
        repaint();
        if (was != wanted && onVisibilityWanted)
            onVisibilityWanted();
    }

    void paint (juce::Graphics& g) override
    {
        const auto area = getLocalBounds().toFloat().reduced (0.5f);
        const auto corner = 4.0f * (float) getHeight() / 30.0f;
        g.setColour (ColorScheme::get().accentRed.withAlpha (0.18f));
        g.fillRoundedRectangle (area, corner);
        g.setColour (ColorScheme::get().accentRed.withAlpha (0.6f));
        g.drawRoundedRectangle (area, corner, 1.0f);
    }

    void resized() override
    {
        const float s = (float) getHeight() / 30.0f;
        message.setColour (juce::Label::textColourId, ColorScheme::get().textPrimary);

        auto bounds = getLocalBounds().reduced (juce::roundToInt (8 * s), juce::roundToInt (1 * s));
        if (playOn.isVisible())
        {
            playOn.setBounds (bounds.removeFromRight (juce::roundToInt (190 * s)));
            bounds.removeFromRight (juce::roundToInt (10 * s));
        }
        message.setBounds (bounds);
    }

private:
    juce::Label message;
    LongPressButton playOn;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (DeviceLossStrip)
};
