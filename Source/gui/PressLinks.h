#pragma once

#include <JuceHeader.h>

/** For the press layer (PressLayer.h): a tab or a panel that knows which of its
    controls show what another of its components changes.

    The layer boxes the control that is pressed. Some components change values
    that are shown elsewhere: the joystick of an input moves the position in
    the fields beside it, a band dragged on an EQ graph changes the frequency
    slider and the gain dial under it. The component that holds both is the one
    that knows, so it answers: the layer asks every parent of what is pressed
    that is a PressLinks. Nothing to register. */
struct PressLinks
{
    virtual ~PressLinks() = default;

    /** pressed: a component of yours that is pressed, or that the wheel turned
        over. fingers: how many presses are on it now, 0 for the wheel. Add the
        controls that show what it is changing; none if it is not one you know. */
    virtual void addControlsChangedBy (juce::Component& pressed, int fingers,
                                       std::vector<juce::Component*>& controls) = 0;

    /** The answer for an EQ graph (spatcore's EQDisplayComponent or any that
        has getSelectedBand): a band dragged by one finger changes its
        frequency and its gain; two fingers pinching it, or the wheel, its Q.
        Give the controls of the band the graph has selected. */
    static void addEqBandControls (int fingers, juce::Component* frequency, juce::Component* gain,
                                   juce::Component* q, std::vector<juce::Component*>& controls)
    {
        if (fingers == 1)
        {
            controls.push_back (frequency);
            controls.push_back (gain);
        }
        else
        {
            controls.push_back (q);
        }
    }
};
