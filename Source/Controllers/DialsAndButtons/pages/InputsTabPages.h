#pragma once

/**
 * InputsTabPages — Stream Deck+ page definitions for the Inputs tab.
 *
 * Creates StreamDeckPage objects for each subtab of the Inputs tab.
 *
 * Subtabs:
 *   0: Input Parameters  (Attenuation & Delay, Position & Directivity, Position Advanced)
 *   1: Live Source & Hackoustics
 *   2: Movements (LFO, AutomOtion)
 *   3: Visualisation (display-only, minimal controls)
 */

#include "../../../../spatcore/controllers/streamdeck/StreamDeckPage.h"
#include "../../../Parameters/WFSValueTreeState.h"
#include "../../../Parameters/WFSParameterIDs.h"
#include "../../../Parameters/WFSParameterDefaults.h"
#include "../../../Parameters/ClusterParamEdit.h"
#include "../../../Localization/LocalizationManager.h"
#include "../../../gui/TabIndex.h"

namespace InputsTabPages
{

//==============================================================================
// Helper: create a toggle button binding for an integer parameter (0/1)
//==============================================================================

inline ButtonBinding makeToggleButton (const juce::String& label,
                                        juce::Colour offColour,
                                        juce::Colour onColour,
                                        WFSValueTreeState& state,
                                        ClusterParamEdit& clusterEdit,
                                        int ch,
                                        const juce::Identifier& paramId,
                                        bool rebuildsPage = false)
{
    ButtonBinding btn;
    btn.label = label;
    btn.colour = offColour;
    btn.activeColour = onColour;
    btn.type = ButtonBinding::Toggle;
    btn.requestsPageRebuild = rebuildsPage;

    btn.getState = [&state, ch, paramId]()
    {
        return static_cast<int> (state.getInputParameter (ch, paramId)) != 0;
    };

    btn.onPress = [&state, &clusterEdit, ch, paramId]()
    {
        int current = static_cast<int> (state.getInputParameter (ch, paramId));
        clusterEdit.write (ch, paramId, current != 0 ? 0 : 1);
    };

    return btn;
}

//==============================================================================
// Helper: create a float dial binding
//==============================================================================

inline DialBinding makeFloatDial (const juce::String& name,
                                   const juce::String& unit,
                                   float minVal, float maxVal,
                                   float stepVal, float fineVal,
                                   int decimals,
                                   bool exponential,
                                   WFSValueTreeState& state,
                                   ClusterParamEdit& clusterEdit,
                                   int ch,
                                   const juce::Identifier& paramId)
{
    DialBinding dial;
    dial.paramName = name;
    dial.paramUnit = unit;
    dial.minValue = minVal;
    dial.maxValue = maxVal;
    dial.step = stepVal;
    dial.fineStep = fineVal;
    dial.decimalPlaces = decimals;
    dial.isExponential = exponential;
    dial.type = DialBinding::Float;

    dial.getValue = [&state, ch, paramId]()
    {
        return static_cast<float> (state.getInputParameter (ch, paramId));
    };

    dial.setValue = [&clusterEdit, ch, paramId] (float v)
    {
        clusterEdit.write (ch, paramId, v);
    };

    return dial;
}

//==============================================================================
// Helper: create an integer dial binding
//==============================================================================

inline DialBinding makeIntDial (const juce::String& name,
                                 const juce::String& unit,
                                 int minVal, int maxVal,
                                 int stepVal, int fineVal,
                                 WFSValueTreeState& state,
                                 ClusterParamEdit& clusterEdit,
                                 int ch,
                                 const juce::Identifier& paramId)
{
    DialBinding dial;
    dial.paramName = name;
    dial.paramUnit = unit;
    dial.minValue = static_cast<float> (minVal);
    dial.maxValue = static_cast<float> (maxVal);
    dial.step = static_cast<float> (stepVal);
    dial.fineStep = static_cast<float> (fineVal);
    dial.decimalPlaces = 0;
    dial.isExponential = false;
    dial.type = DialBinding::Int;

    dial.getValue = [&state, ch, paramId]()
    {
        return static_cast<float> (static_cast<int> (state.getInputParameter (ch, paramId)));
    };

    dial.setValue = [&clusterEdit, ch, paramId] (float v)
    {
        clusterEdit.write (ch, paramId, juce::roundToInt (v));
    };

    return dial;
}

//==============================================================================
// Subtab 0: Input Parameters
//==============================================================================

inline StreamDeckPage createInputParametersPage (WFSValueTreeState& state,
                                                  ClusterParamEdit& clusterEdit,
                                                  int ch,
                                                  std::shared_ptr<bool> flipMode,
                                                  std::shared_ptr<bool> stereoParamsMode)
{
    using namespace WFSParameterIDs;
    using namespace WFSParameterDefaults;

    StreamDeckPage page ("Inputs > Parameters");

    // --- Section 0: Attenuation & Delay ---
    {
        auto& sec = page.sections[0];
        sec.sectionName = LOC ("streamDeck.inputs.sections.attenuationAndDelay");
        sec.sectionColour = juce::Colour (0xFF4A90D9);  // Blue

        // `ch` is a 0-based SLOT here (the number -> slot conversion happens in
        // MainComponent's onPageNeedsRebuild), which is what this takes.
        const bool isStereo   = state.isInputChannelStereo (ch);
        const bool showStereo = isStereo && stereoParamsMode && *stereoParamsMode;

        // Bottom buttons: [empty] | Minimal Delay | Atten Law | Stereo Params (stereo pairs only)
        sec.buttons[1] = makeToggleButton (LOC ("streamDeck.inputs.buttons.minimalDelay"),
                                            juce::Colour (0xFF3A3A3A), juce::Colour (0xFF4A90D9),
                                            state, clusterEdit, ch, inputMinimalLatency);

        // Stays live while Stereo Parameters is on, even though dial 2 is then
        // showing Stereo Width rather than the law's own parameter: hiding a real
        // parameter behind a display mode would be worse than a momentarily
        // opaque key.
        sec.buttons[2] = makeToggleButton (LOC ("streamDeck.inputs.buttons.attenuationLaw"),
                                            juce::Colour (0xFF3A3A3A), juce::Colour (0xFFC9A94E),
                                            state, clusterEdit, ch, inputAttenuationLaw, true);  // rebuilds page

        // Stereo Parameters: a display mode, not a parameter, so it is written
        // inline rather than through makeToggleButton. Left unset on mono, where
        // an unfilled ButtonBinding is inert on every path (isValid() false: the
        // key paints flat black, presses early-return, the refresh poll skips it)
        // -- so a mono channel's layout is exactly what it was before.
        if (isStereo)
        {
            auto& btn = sec.buttons[3];
            btn.label = LOC ("streamDeck.inputs.buttons.stereoParameters");
            btn.colour = juce::Colour (0xFF3A3A3A);
            btn.activeColour = juce::Colour (0xFF4A90D9);  // Blue, as the GUI stereo dials
            btn.type = ButtonBinding::Toggle;
            btn.requestsPageRebuild = true;

            btn.getState = [stereoParamsMode]() { return stereoParamsMode && *stereoParamsMode; };
            btn.onPress = [stereoParamsMode]()
            {
                if (stereoParamsMode)
                    *stereoParamsMode = ! *stereoParamsMode;
            };
        }

        // Dials: Attenuation | Delay/Latency | DistAtten or Ratio or Stereo Width | Common Atten or Stereo Axis
        sec.dials[0] = makeFloatDial (LOC ("streamDeck.inputs.dials.attenuation"), LOC ("units.decibels"),
                                       inputAttenuationMin, inputAttenuationMax,
                                       1.0f, 0.25f, 1, false,
                                       state, clusterEdit, ch, inputAttenuation);
        sec.dials[0].barColour = juce::Colour (0xFF4A90D9);  // Blue (level)

        sec.dials[1] = makeFloatDial (LOC ("streamDeck.inputs.dials.delay"), LOC ("units.milliseconds"),
                                       inputDelayLatencyMin, inputDelayLatencyMax,
                                       2.0f, 0.5f, 1, false,
                                       state, clusterEdit, ch, inputDelayLatency);
        sec.dials[1].barColour = juce::Colour (0xFFD4A017);  // Gold (time)

        // Dynamic label: "Delay" for values >= 0, "Latency" for values < 0
        sec.dials[1].getDynamicName = [&state, ch]()
        {
            float v = static_cast<float> (state.getInputParameter (ch, WFSParameterIDs::inputDelayLatency));
            return v >= 0.0f ? LOC ("streamDeck.inputs.dials.delay") : LOC ("streamDeck.inputs.dials.latency");
        };

        // Dial 2: Stereo Width when the stereo mode is on, otherwise the
        // attenuation law's own parameter.
        bool is1OverD = static_cast<int> (state.getInputParameter (ch, inputAttenuationLaw)) != 0;
        if (showStereo)
        {
            // Full 0..50 m: the LCD bar reads low around the 4 m default, but every
            // legal width stays reachable from the surface. An exponential taper is
            // not an option -- applyStep guards it on minValue > 0, and this min is 0.
            sec.dials[2] = makeFloatDial (LOC ("streamDeck.inputs.dials.stereoWidth"), LOC ("units.meters"),
                                           inputStereoWidthMin, inputStereoWidthMax,
                                           0.5f, 0.1f, 2, false,
                                           state, clusterEdit, ch, inputStereoWidth);
            sec.dials[2].barColour = juce::Colour (0xFF4A90D9);  // Blue, as the GUI width dial
        }
        else if (is1OverD)
        {
            sec.dials[2] = makeFloatDial (LOC ("streamDeck.inputs.dials.ratio"), "x",
                                           inputDistanceRatioMin, inputDistanceRatioMax,
                                           0.02f, 0.005f, 2, true,
                                           state, clusterEdit, ch, inputDistanceRatio);
            sec.dials[2].barColour = juce::Colour (0xFF4A90D9);  // Blue (level)
        }
        else
        {
            sec.dials[2] = makeFloatDial (LOC ("streamDeck.inputs.dials.distanceAttenuation"), LOC ("units.decibelPerMeter"),
                                           inputDistanceAttenuationMin, inputDistanceAttenuationMax,
                                           0.1f, 0.02f, 2, false,
                                           state, clusterEdit, ch, inputDistanceAttenuation);
            sec.dials[2].barColour = juce::Colour (0xFF4A90D9);  // Blue (level)
        }

        if (showStereo)
        {
            // Clamps at -179 / +180 rather than wrapping, as the LFO Phase dial with
            // the identical step shape does: DialBinding::applyStep ends in jlimit and
            // the struct has no wrap mode. Every other surface wraps via wrapPhaseDegrees.
            sec.dials[3] = makeIntDial (LOC ("streamDeck.inputs.dials.stereoAxis"), LOC ("units.degrees"),
                                         inputStereoAxisOffsetMin, inputStereoAxisOffsetMax,
                                         5, 1,
                                         state, clusterEdit, ch, inputStereoAxisOffset);
            sec.dials[3].barColour = juce::Colour (0xFF4A90D9);  // Blue, as the GUI axis dial
        }
        else
        {
            sec.dials[3] = makeIntDial (LOC ("streamDeck.inputs.dials.commonAttenuation"), LOC ("units.percent"),
                                         inputCommonAttenMin, inputCommonAttenMax,
                                         2, 1,
                                         state, clusterEdit, ch, inputCommonAtten);
            sec.dials[3].barColour = juce::Colour (0xFF4A90D9);  // Blue (level)
        }
    }

    // --- Section 1: Position & Directivity ---
    {
        auto& sec = page.sections[1];
        sec.sectionName = LOC ("streamDeck.inputs.sections.positionAndDirectivity");
        sec.sectionColour = juce::Colour (0xFF5BBFBA);  // Teal

        bool isFlip = flipMode && *flipMode;

        // Bottom buttons: Constraint/Flip meta | X | Y | Z
        {
            auto& btn = sec.buttons[0];
            btn.label = isFlip ? LOC ("streamDeck.inputs.buttons.flip") : LOC ("streamDeck.inputs.buttons.constraint");
            btn.colour = juce::Colour (0xFF3A3A3A);
            btn.activeColour = juce::Colour (0xFF9B6FC3);  // Violet
            btn.type = ButtonBinding::Toggle;
            btn.requestsPageRebuild = true;

            btn.getState = [flipMode]() { return flipMode && *flipMode; };
            btn.onPress = [flipMode]()
            {
                if (flipMode)
                    *flipMode = ! *flipMode;
            };
        }

        if (isFlip)
        {
            sec.buttons[1] = makeToggleButton (LOC ("streamDeck.inputs.buttons.flipX"),
                                                juce::Colour (0xFF3A3A3A), juce::Colour (0xFF9B6FC3),
                                                state, clusterEdit, ch, inputFlipX);
            sec.buttons[2] = makeToggleButton (LOC ("streamDeck.inputs.buttons.flipY"),
                                                juce::Colour (0xFF3A3A3A), juce::Colour (0xFF9B6FC3),
                                                state, clusterEdit, ch, inputFlipY);
            sec.buttons[3] = makeToggleButton (LOC ("streamDeck.inputs.buttons.flipZ"),
                                                juce::Colour (0xFF3A3A3A), juce::Colour (0xFF9B6FC3),
                                                state, clusterEdit, ch, inputFlipZ);
        }
        else
        {
            sec.buttons[1] = makeToggleButton (LOC ("streamDeck.inputs.buttons.constraintX"),
                                                juce::Colour (0xFF3A3A3A), juce::Colour (0xFF5BBFBA),
                                                state, clusterEdit, ch, inputConstraintX);
            sec.buttons[2] = makeToggleButton (LOC ("streamDeck.inputs.buttons.constraintY"),
                                                juce::Colour (0xFF3A3A3A), juce::Colour (0xFF5BBFBA),
                                                state, clusterEdit, ch, inputConstraintY);
            sec.buttons[3] = makeToggleButton (LOC ("streamDeck.inputs.buttons.constraintZ"),
                                                juce::Colour (0xFF3A3A3A), juce::Colour (0xFF5BBFBA),
                                                state, clusterEdit, ch, inputConstraintZ);
        }

        // Dials: Directivity | Rotation | Tilt | HF Shelf
        sec.dials[0] = makeIntDial (LOC ("streamDeck.inputs.dials.directivity"), "deg",
                                     inputDirectivityMin, inputDirectivityMax,
                                     5, 1,
                                     state, clusterEdit, ch, inputDirectivity);
        sec.dials[0].barColour = juce::Colour (0xFF26A69A);  // Teal (spatial)

        sec.dials[1] = makeIntDial (LOC ("streamDeck.inputs.dials.rotation"), "deg",
                                     inputRotationMin, inputRotationMax,
                                     5, 1,
                                     state, clusterEdit, ch, inputRotation);
        sec.dials[1].barColour = juce::Colour (0xFF26A69A);  // Teal (spatial)

        sec.dials[2] = makeIntDial (LOC ("streamDeck.inputs.dials.tilt"), "deg",
                                     inputTiltMin, inputTiltMax,
                                     2, 1,
                                     state, clusterEdit, ch, inputTilt);
        sec.dials[2].barColour = juce::Colour (0xFF26A69A);  // Teal (spatial)

        sec.dials[3] = makeFloatDial (LOC ("streamDeck.inputs.dials.hfShelf"), LOC ("units.decibels"),
                                       inputHFshelfMin, inputHFshelfMax,
                                       0.5f, 0.1f, 1, false,
                                       state, clusterEdit, ch, inputHFshelf);
        sec.dials[3].barColour = juce::Colour (0xFFE07878);  // Rose (HF)
    }

    // --- Section 2: Position Advanced ---
    {
        auto& sec = page.sections[2];
        sec.sectionName = LOC ("streamDeck.inputs.sections.positionAdvanced");
        sec.sectionColour = juce::Colour (0xFFC9A94E);  // Yellow

        // Bottom buttons: Sideline | Tracking | Max Speed | Height Factor 0 / 100 %
        sec.buttons[0] = makeToggleButton (LOC ("streamDeck.inputs.buttons.sideline"),
                                            juce::Colour (0xFF3A3A3A), juce::Colour (0xFFC9A94E),
                                            state, clusterEdit, ch, inputSidelinesActive);

        sec.buttons[1] = makeToggleButton (LOC ("streamDeck.inputs.buttons.tracking"),
                                            juce::Colour (0xFF3A3A3A), juce::Colour (0xFFC9A94E),
                                            state, clusterEdit, ch, inputTrackingActive);

        sec.buttons[2] = makeToggleButton (LOC ("streamDeck.inputs.buttons.maxSpeed"),
                                            juce::Colour (0xFF3A3A3A), juce::Colour (0xFFC9A94E),
                                            state, clusterEdit, ch, inputMaxSpeedActive);

        // Dials: Fringe | Tracking Smooth | Max Speed | Height Factor
        sec.dials[0] = makeFloatDial (LOC ("streamDeck.inputs.dials.fringe"), LOC ("units.meters"),
                                       inputSidelinesFringeMin, inputSidelinesFringeMax,
                                       0.02f, 0.005f, 2, true,
                                       state, clusterEdit, ch, inputSidelinesFringe);
        sec.dials[0].barColour = juce::Colour (0xFF26A69A);  // Teal (matches UI sidelines fringe)

        sec.dials[1] = makeIntDial (LOC ("streamDeck.inputs.dials.trackingSmooth"), LOC ("units.percent"),
                                     inputTrackingSmoothMin, inputTrackingSmoothMax,
                                     2, 1,
                                     state, clusterEdit, ch, inputTrackingSmooth);
        sec.dials[1].barColour = juce::Colour (0xFF00ACC1);  // Cyan (smooth)

        sec.dials[2] = makeFloatDial (LOC ("streamDeck.inputs.dials.maxSpeed"), LOC ("units.metersPerSecond"),
                                       inputMaxSpeedMin, inputMaxSpeedMax,
                                       0.02f, 0.005f, 2, true,
                                       state, clusterEdit, ch, inputMaxSpeed);
        sec.dials[2].barColour = juce::Colour (0xFF00ACC1);  // Cyan (speed)

        sec.dials[3] = makeIntDial (LOC ("streamDeck.inputs.dials.heightFactor"), LOC ("units.percent"),
                                     inputHeightFactorMin, inputHeightFactorMax,
                                     2, 1,
                                     state, clusterEdit, ch, inputHeightFactor);
        sec.dials[3].barColour = juce::Colour (0xFF26A69A);  // Teal (height factor)

        // Between 0% and 100%: on a button, since press + turn is the dial's
        // fine step
        {
            auto& btn = sec.buttons[3];
            btn.label = LOC ("streamDeck.inputs.dials.heightFactor") + "\n0 / 100 %";
            btn.colour = juce::Colour (0xFF3A3A3A);
            btn.activeColour = juce::Colour (0xFF26A69A);
            btn.type = ButtonBinding::Toggle;
            btn.getState = [&state, ch]() { return static_cast<int> (state.getInputParameter (ch, inputHeightFactor)) >= 100; };
            btn.onPress = [&state, &clusterEdit, ch]()
            {
                int current = static_cast<int> (state.getInputParameter (ch, inputHeightFactor));
                clusterEdit.write (ch, inputHeightFactor, (current >= 100) ? 0 : 100);
            };
        }
    }

    page.numSections = 3;
    page.activeSectionIndex = 0;

    // Button 3 (top row): navigate to Map tab
    page.topRowNavigateToTab[3] = TabIndex::Map;
    page.topRowOverrideLabel[3] = LOC ("tabs.map");
    page.topRowOverrideColour[3] = juce::Colour (0xFF7B68EE);  // Medium slate blue

    return page;
}

//==============================================================================
// Subtab 1: Live Source & Hackoustics
//==============================================================================

inline StreamDeckPage createLiveSourcePage (WFSValueTreeState& state,
                                             ClusterParamEdit& clusterEdit,
                                             int channelIndex)
{
    using namespace WFSParameterIDs;
    using namespace WFSParameterDefaults;
    int ch = channelIndex;

    StreamDeckPage page ("Inputs > Live Source");

    const auto offGrey   = juce::Colour (0xFF555555);
    const auto onGreen   = juce::Colour (0xFF4CAF50);

    //======================================================================
    // Section 0: Live Source Basics
    //======================================================================
    {
        auto& sec = page.sections[0];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.liveSourceBasics");
        sec.sectionColour = juce::Colour (0xFFE07B39);

        // Button 0 — Toggle Live Source Tamer
        sec.buttons[0] = makeToggleButton (
            LOC ("streamDeck.inputs.buttons.liveSourceTamer"),
            offGrey, onGreen, state, clusterEdit, ch, inputLSactive);

        // Dial 0 — Shape (ComboBox)
        {
            DialBinding dial;
            dial.paramName = LOC ("streamDeck.inputs.dials.shape");
            dial.type = DialBinding::ComboBox;
            dial.comboOptions = {
                LOC ("inputs.liveSource.linear"),
                LOC ("inputs.liveSource.log"),
                LOC ("streamDeck.inputs.comboOptions.square"),
                LOC ("inputs.liveSource.sine")
            };
            dial.minValue = static_cast<float> (inputLSshapeMin);
            dial.maxValue = static_cast<float> (inputLSshapeMax);

            dial.getValue = [&state, ch]()
            {
                return static_cast<float> (static_cast<int> (state.getInputParameter (ch, inputLSshape)));
            };

            dial.setValue = [&clusterEdit, ch] (float v)
            {
                clusterEdit.write (ch, inputLSshape, juce::roundToInt (v));
            };

            sec.dials[0] = dial;
        }

        // Dial 1 — Radius
        sec.dials[1] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.radius"),
            LOC ("units.meters"),
            inputLSradiusMin, inputLSradiusMax,
            1.0f, 0.25f, 1, false,
            state, clusterEdit, ch, inputLSradius);
        sec.dials[1].barColour = juce::Colour (0xFF00ACC1);  // Cyan (distance)

        // Dial 2 — Fixed Attenuation
        sec.dials[2] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.fixedAttenuation"),
            LOC ("units.decibels"),
            inputLSattenuationMin, inputLSattenuationMax,
            1.0f, 0.25f, 1, false,
            state, clusterEdit, ch, inputLSattenuation);
        sec.dials[2].barColour = juce::Colour (0xFF4A90D9);  // Blue (level)
    }

    //======================================================================
    // Section 1: Live Source Compression
    //======================================================================
    {
        auto& sec = page.sections[1];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.liveSourceCompression");
        sec.sectionColour = juce::Colour (0xFFD94A6B);

        // Dial 0 — Peak Threshold
        sec.dials[0] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.peakThreshold"),
            LOC ("units.decibels"),
            inputLSpeakThresholdMin, inputLSpeakThresholdMax,
            1.0f, 0.25f, 1, false,
            state, clusterEdit, ch, inputLSpeakThreshold);
        sec.dials[0].barColour = juce::Colour (0xFFE67E22);  // Orange (matches UI peak threshold)

        // Dial 1 — Peak Ratio
        sec.dials[1] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.peakRatio"),
            "",
            inputLSpeakRatioMin, inputLSpeakRatioMax,
            0.5f, 0.1f, 1, false,
            state, clusterEdit, ch, inputLSpeakRatio);
        sec.dials[1].barColour = juce::Colour (0xFFE67E22);  // Orange (matches UI peak ratio)

        // Dial 2 — Slow Threshold
        sec.dials[2] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.slowThreshold"),
            LOC ("units.decibels"),
            inputLSslowThresholdMin, inputLSslowThresholdMax,
            1.0f, 0.25f, 1, false,
            state, clusterEdit, ch, inputLSslowThreshold);
        sec.dials[2].barColour = juce::Colour (0xFFCC5522);  // Burnt orange (matches UI slow threshold)

        // Dial 3 — Slow Ratio
        sec.dials[3] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.slowRatio"),
            "",
            inputLSslowRatioMin, inputLSslowRatioMax,
            0.5f, 0.1f, 1, false,
            state, clusterEdit, ch, inputLSslowRatio);
        sec.dials[3].barColour = juce::Colour (0xFFCC5522);  // Burnt orange (matches UI slow ratio)
    }

    //======================================================================
    // Section 2: Hackoustics
    //======================================================================
    {
        auto& sec = page.sections[2];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.hackoustics");
        sec.sectionColour = juce::Colour (0xFF5BBF68);

        // Button 0 — Toggle Floor Reflections
        sec.buttons[0] = makeToggleButton (
            LOC ("streamDeck.inputs.buttons.floorReflections"),
            offGrey, onGreen, state, clusterEdit, ch, inputFRactive);

        // Button 2 — Toggle Low Cut Filter
        sec.buttons[2] = makeToggleButton (
            LOC ("streamDeck.inputs.buttons.lowCutFilter"),
            offGrey, onGreen, state, clusterEdit, ch, inputFRlowCutActive);

        // Dial 0 — FR Attenuation
        sec.dials[0] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.frAttenuation"),
            LOC ("units.decibels"),
            inputFRattenuationMin, inputFRattenuationMax,
            1.0f, 0.25f, 1, false,
            state, clusterEdit, ch, inputFRattenuation);
        sec.dials[0].barColour = juce::Colour (0xFF4A90D9);  // Blue (level)

        // Dial 1 — FR Diffusion
        sec.dials[1] = makeIntDial (
            LOC ("streamDeck.inputs.dials.frDiffusion"),
            LOC ("units.percent"),
            inputFRdiffusionMin, inputFRdiffusionMax,
            5, 1,
            state, clusterEdit, ch, inputFRdiffusion);
        sec.dials[1].barColour = juce::Colour (0xFF26A69A);  // Teal (matches UI FR diffusion)

        // Dial 2 — Low Cut Frequency (exponential 20–20000 Hz)
        {
            DialBinding dial;
            dial.paramName = LOC ("streamDeck.inputs.dials.lowCutFrequency");
            dial.paramUnit = LOC ("units.hertz");
            dial.minValue = static_cast<float> (inputFRfreqMin);
            dial.maxValue = static_cast<float> (inputFRfreqMax);
            dial.step = 0.02f;
            dial.fineStep = 0.005f;
            dial.decimalPlaces = 0;
            dial.isExponential = true;
            dial.type = DialBinding::Int;

            dial.getValue = [&state, ch]()
            {
                return static_cast<float> (static_cast<int> (state.getInputParameter (ch, inputFRlowCutFreq)));
            };

            dial.setValue = [&clusterEdit, ch] (float v)
            {
                clusterEdit.write (ch, inputFRlowCutFreq, juce::roundToInt (v));
            };

            dial.barColour = juce::Colour (0xFF6A5BAF);  // Purple (matches UI low cut freq)
            sec.dials[2] = dial;
        }
    }

    //======================================================================
    // Section 3: Hackoustics (continued)
    //======================================================================
    {
        auto& sec = page.sections[3];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.hackousticsContinued");
        sec.sectionColour = juce::Colour (0xFF4ABFAD);

        // Button 0 — Toggle High Shelf Filter
        sec.buttons[0] = makeToggleButton (
            LOC ("streamDeck.inputs.buttons.highShelfFilter"),
            offGrey, onGreen, state, clusterEdit, ch, inputFRhighShelfActive);

        // Button 3 — Toggle Send to Reverb (inverted: ON = value 0 = not muted)
        {
            ButtonBinding btn;
            btn.label = LOC ("streamDeck.inputs.buttons.sendToReverb");
            btn.colour = offGrey;
            btn.activeColour = onGreen;
            btn.type = ButtonBinding::Toggle;

            btn.getState = [&state, ch]()
            {
                return static_cast<int> (state.getInputParameter (ch, inputMuteReverbSends)) == 0;
            };

            btn.onPress = [&state, &clusterEdit, ch]()
            {
                int current = static_cast<int> (state.getInputParameter (ch, inputMuteReverbSends));
                clusterEdit.write (ch, inputMuteReverbSends, current != 0 ? 0 : 1);
            };

            sec.buttons[3] = btn;
        }

        // Dial 0 — High Shelf Frequency (exponential 20–20000 Hz)
        {
            DialBinding dial;
            dial.paramName = LOC ("streamDeck.inputs.dials.highShelfFrequency");
            dial.paramUnit = LOC ("units.hertz");
            dial.minValue = static_cast<float> (inputFRfreqMin);
            dial.maxValue = static_cast<float> (inputFRfreqMax);
            dial.step = 0.02f;
            dial.fineStep = 0.005f;
            dial.decimalPlaces = 0;
            dial.isExponential = true;
            dial.type = DialBinding::Int;

            dial.getValue = [&state, ch]()
            {
                return static_cast<float> (static_cast<int> (state.getInputParameter (ch, inputFRhighShelfFreq)));
            };

            dial.setValue = [&clusterEdit, ch] (float v)
            {
                clusterEdit.write (ch, inputFRhighShelfFreq, juce::roundToInt (v));
            };

            dial.barColour = juce::Colour (0xFFA67FC4);  // Light purple (matches UI high shelf freq)
            sec.dials[0] = dial;
        }

        // Dial 1 — High Shelf Gain
        sec.dials[1] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.highShelfGain"),
            LOC ("units.decibels"),
            inputFRhighShelfGainMin, inputFRhighShelfGainMax,
            1.0f, 0.25f, 1, false,
            state, clusterEdit, ch, inputFRhighShelfGain);
        sec.dials[1].barColour = juce::Colour (0xFFA67FC4);  // Light purple (matches UI high shelf gain)

        // Dial 2 — High Shelf Slope
        sec.dials[2] = makeFloatDial (
            LOC ("streamDeck.inputs.dials.highShelfSlope"),
            "",
            inputFRhighShelfSlopeMin, inputFRhighShelfSlopeMax,
            0.1f, 0.01f, 2, false,
            state, clusterEdit, ch, inputFRhighShelfSlope);
        sec.dials[2].barColour = juce::Colour (0xFFA67FC4);  // Light purple (matches UI high shelf slope)
    }

    page.numSections = 4;
    page.activeSectionIndex = 0;

    return page;
}

//==============================================================================
// Subtab 2: Movements (LFO + AutomOtion)
//==============================================================================

/** Callbacks for AutomOtion transport controls, wired by MainComponent. */
struct MovementCallbacks
{
    std::function<void (int)> startMotion;    // channelIndex (0-based)
    std::function<void (int)> stopMotion;     // channelIndex (0-based)
    std::function<void (int)> pauseMotion;    // channelIndex (0-based)
    std::function<void (int)> resumeMotion;   // channelIndex (0-based)
    std::function<void()>     stopAll;
};

inline StreamDeckPage createMovementsPage (WFSValueTreeState& state,
                                            ClusterParamEdit& clusterEdit,
                                            int ch,
                                            std::shared_ptr<int> lfoSubMode,
                                            MovementCallbacks movCB = {})
{
    using namespace WFSParameterIDs;
    using namespace WFSParameterDefaults;

    StreamDeckPage page ("Inputs > Movements");

    const auto offGrey = juce::Colour (0xFF3A3A3A);

    //======================================================================
    // Section 0: LFO (with sub-mode switching via bottom buttons)
    //======================================================================
    {
        auto& sec = page.sections[0];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.lfo");
        sec.sectionColour = juce::Colour (0xFF6A5ACD);

        int currentSubMode = lfoSubMode ? *lfoSubMode : 0;

        // --- Bottom buttons: sub-mode selectors (LFO / X / Y / Z) ---
        const juce::String btnLocKeys[] = {
            "streamDeck.inputs.buttons.lfo",
            "streamDeck.inputs.buttons.lfoX",
            "streamDeck.inputs.buttons.lfoY",
            "streamDeck.inputs.buttons.lfoZ"
        };

        for (int i = 0; i < 4; ++i)
        {
            auto& btn   = sec.buttons[i];
            btn.label   = LOC (btnLocKeys[i]);
            btn.type    = ButtonBinding::Toggle;
            btn.colour  = offGrey;
            btn.activeColour = juce::Colour (0xFF6A5ACD);
            btn.requestsPageRebuild = true;

            int idx = i;
            btn.getState = [lfoSubMode, idx]() { return lfoSubMode && *lfoSubMode == idx; };
            btn.onPress  = [lfoSubMode, idx]() { if (lfoSubMode) *lfoSubMode = idx; };
        }

        // --- Dials: depend on the active sub-mode ---
        if (currentSubMode == 0)
        {
            // Sub-mode 0: LFO — Toggle, Period, Phase, Gyrophone

            // Dial 0: LFO On/Off toggle (press to toggle, value shows OFF/ON)
            {
                DialBinding d;
                d.paramName = LOC ("streamDeck.inputs.dials.lfoToggle");
                d.type      = DialBinding::ComboBox;
                d.comboOptions = { "OFF", "ON" };
                d.minValue  = 0.0f;
                d.maxValue  = 1.0f;

                d.getValue = [&state, ch]()
                {
                    return static_cast<float> (static_cast<int> (state.getInputParameter (ch, inputLFOactive)));
                };
                d.setValue = [&clusterEdit, ch] (float v)
                {
                    clusterEdit.write (ch, inputLFOactive, juce::roundToInt (v));
                };
                d.onPress = [&state, &clusterEdit, ch]()
                {
                    int current = static_cast<int> (state.getInputParameter (ch, inputLFOactive));
                    clusterEdit.write (ch, inputLFOactive, current != 0 ? 0 : 1);
                };
                sec.dials[0] = std::move (d);
            }

            sec.dials[1] = makeFloatDial (LOC ("streamDeck.inputs.dials.lfoPeriod"),
                                           LOC ("units.seconds"),
                                           inputLFOperiodMin, inputLFOperiodMax,
                                           0.02f, 0.005f, 2, true,
                                           state, clusterEdit, ch, inputLFOperiod);
            sec.dials[1].barColour = juce::Colour (0xFFD4A017);  // Gold (time/period)

            sec.dials[2] = makeIntDial (LOC ("streamDeck.inputs.dials.lfoPhase"),
                                         LOC ("units.degrees"),
                                         inputLFOphaseMin, inputLFOphaseMax,
                                         5, 1, state, clusterEdit, ch, inputLFOphase);
            sec.dials[2].barColour = juce::Colour (0xFF9B59B6);  // Purple (phase)

            // Gyrophone: ComboBox, param values -1/0/1 mapped to index 0/1/2
            {
                DialBinding gyroDial;
                gyroDial.paramName = LOC ("streamDeck.inputs.dials.gyrophone");
                gyroDial.type      = DialBinding::ComboBox;
                gyroDial.comboOptions = {
                    LOC ("inputs.lfo.gyrophone.antiClockwise"),
                    LOC ("inputs.lfo.gyrophone.off"),
                    LOC ("inputs.lfo.gyrophone.clockwise")
                };
                gyroDial.minValue = 0.0f;
                gyroDial.maxValue = 2.0f;

                gyroDial.getValue = [&state, ch]()
                {
                    int v = static_cast<int> (state.getInputParameter (ch, inputLFOgyrophone));
                    return static_cast<float> (v + 1);  // -1->0, 0->1, 1->2
                };
                gyroDial.setValue = [&clusterEdit, ch] (float v)
                {
                    clusterEdit.write (ch, inputLFOgyrophone, juce::roundToInt (v) - 1);
                };
                sec.dials[3] = std::move (gyroDial);
            }
        }
        else
        {
            // Sub-modes 1/2/3: LFO X / Y / Z — Shape, Amplitude, Rate, Phase
            const juce::Identifier shapeIds[]     = { inputLFOshapeX,     inputLFOshapeY,     inputLFOshapeZ };
            const juce::Identifier amplitudeIds[] = { inputLFOamplitudeX, inputLFOamplitudeY, inputLFOamplitudeZ };
            const juce::Identifier rateIds[]      = { inputLFOrateX,      inputLFOrateY,      inputLFOrateZ };
            const juce::Identifier phaseIds[]     = { inputLFOphaseX,     inputLFOphaseY,     inputLFOphaseZ };
            int axis = currentSubMode - 1;  // 0=X, 1=Y, 2=Z

            // Shape ComboBox (9 options, index 0-8)
            {
                DialBinding shapeDial;
                shapeDial.paramName = LOC ("streamDeck.inputs.dials.lfoShape");
                shapeDial.type      = DialBinding::ComboBox;
                shapeDial.comboOptions = {
                    LOC ("inputs.lfo.shapes.off"),      LOC ("inputs.lfo.shapes.sine"),
                    LOC ("inputs.lfo.shapes.square"),   LOC ("inputs.lfo.shapes.sawtooth"),
                    LOC ("inputs.lfo.shapes.triangle"), LOC ("inputs.lfo.shapes.keystone"),
                    LOC ("inputs.lfo.shapes.log"),      LOC ("inputs.lfo.shapes.exp"),
                    LOC ("inputs.lfo.shapes.random")
                };
                shapeDial.minValue = static_cast<float> (inputLFOshapeMin);
                shapeDial.maxValue = static_cast<float> (inputLFOshapeMax);

                auto shapeId = shapeIds[axis];
                shapeDial.getValue = [&state, ch, shapeId]()
                {
                    return static_cast<float> (static_cast<int> (state.getInputParameter (ch, shapeId)));
                };
                shapeDial.setValue = [&clusterEdit, ch, shapeId] (float v)
                {
                    clusterEdit.write (ch, shapeId, juce::roundToInt (v));
                };
                sec.dials[0] = std::move (shapeDial);
            }

            sec.dials[1] = makeFloatDial (LOC ("streamDeck.inputs.dials.lfoAmplitude"),
                                           LOC ("units.meters"),
                                           inputLFOamplitudeMin, inputLFOamplitudeMax,
                                           0.5f, 0.1f, 1, false,
                                           state, clusterEdit, ch, amplitudeIds[axis]);
            sec.dials[1].barColour = juce::Colour (0xFF26A69A);  // Teal (LFO amplitude)

            sec.dials[2] = makeFloatDial (LOC ("streamDeck.inputs.dials.lfoRate"),
                                           "x",
                                           inputLFOrateMin, inputLFOrateMax,
                                           0.02f, 0.005f, 2, true,
                                           state, clusterEdit, ch, rateIds[axis]);
            sec.dials[2].barColour = juce::Colour (0xFFD4A017);  // Gold (LFO rate)

            sec.dials[3] = makeIntDial (LOC ("streamDeck.inputs.dials.lfoAxisPhase"),
                                         LOC ("units.degrees"),
                                         inputLFOphaseMin, inputLFOphaseMax,
                                         5, 1, state, clusterEdit, ch, phaseIds[axis]);
            sec.dials[3].barColour = juce::Colour (0xFF9B59B6);  // Purple (LFO phase)
        }
    }

    //======================================================================
    // Section 1: AutomOtion Position
    //======================================================================
    {
        auto& sec = page.sections[1];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.automOtionPosition");
        sec.sectionColour = juce::Colour (0xFF26A69A);

        const auto teal = juce::Colour (0xFF26A69A);

        // Button 0: Absolute/Relative toggle
        {
            auto& btn = sec.buttons[0];
            btn.label  = LOC ("streamDeck.inputs.buttons.absRel");
            btn.colour = offGrey;
            btn.activeColour = teal;
            btn.type   = ButtonBinding::Toggle;

            btn.getState = [&state, ch]()
            {
                return static_cast<int> (state.getInputParameter (ch, inputOtomoAbsoluteRelative)) != 0;
            };
            btn.onPress = [&state, &clusterEdit, ch]()
            {
                int cur = static_cast<int> (state.getInputParameter (ch, inputOtomoAbsoluteRelative));
                clusterEdit.write (ch, inputOtomoAbsoluteRelative, cur != 0 ? 0 : 1);
            };
        }

        // Button 1: Stay/Return toggle
        {
            auto& btn = sec.buttons[1];
            btn.label  = LOC ("streamDeck.inputs.buttons.stayReturn");
            btn.colour = offGrey;
            btn.activeColour = teal;
            btn.type   = ButtonBinding::Toggle;

            btn.getState = [&state, ch]()
            {
                return static_cast<int> (state.getInputParameter (ch, inputOtomoStayReturn)) != 0;
            };
            btn.onPress = [&state, &clusterEdit, ch]()
            {
                int cur = static_cast<int> (state.getInputParameter (ch, inputOtomoStayReturn));
                clusterEdit.write (ch, inputOtomoStayReturn, cur != 0 ? 0 : 1);
            };
        }

        // Buttons 2-3: unused

        // --- Dials 0-2: coordinate-dependent position ---
        int coordMode = static_cast<int> (state.getInputParameter (ch, inputOtomoCoordinateMode));

        // Dial 0: X / R(cyl) / R(sph)
        {
            const juce::Identifier pids[] = { inputOtomoX, inputOtomoR, inputOtomoRsph };
            const float mins[] = { inputOtomoMin, inputOtomoRMin, inputOtomoRsphMin };
            const float maxs[] = { inputOtomoMax, inputOtomoRMax, inputOtomoRsphMax };

            DialBinding dial;
            dial.type  = DialBinding::Float;
            dial.minValue = mins[coordMode];
            dial.maxValue = maxs[coordMode];
            dial.step      = 0.5f;
            dial.fineStep  = 0.1f;
            dial.decimalPlaces = 2;
            dial.paramUnit = LOC ("units.meters");

            auto pid = pids[coordMode];
            dial.getValue = [&state, ch, pid]() { return static_cast<float> (state.getInputParameter (ch, pid)); };
            dial.setValue = [&clusterEdit, ch, pid] (float v) { clusterEdit.write (ch, pid, v); };

            dial.getDynamicName = [&state, ch]()
            {
                int m = static_cast<int> (state.getInputParameter (ch, inputOtomoCoordinateMode));
                return (m != 0) ? juce::String ("Radius") : juce::String ("Dest X");
            };
            dial.barColour = juce::Colour (0xFF4CAF50);  // Green (position)
            sec.dials[0] = std::move (dial);
        }

        // Dial 1: Y / Theta(cyl+sph)
        {
            const juce::Identifier pids[] = { inputOtomoY, inputOtomoTheta, inputOtomoTheta };
            const float mins[] = { inputOtomoMin, inputOtomoThetaMin, inputOtomoThetaMin };
            const float maxs[] = { inputOtomoMax, inputOtomoThetaMax, inputOtomoThetaMax };

            DialBinding dial;
            dial.type  = DialBinding::Float;
            dial.minValue = mins[coordMode];
            dial.maxValue = maxs[coordMode];
            dial.step      = (coordMode == 0) ? 0.5f : 10.0f;
            dial.fineStep  = (coordMode == 0) ? 0.1f : 1.0f;
            dial.decimalPlaces = (coordMode == 0) ? 2 : 1;
            dial.paramUnit = (coordMode == 0) ? LOC ("units.meters") : LOC ("units.degrees");

            auto pid = pids[coordMode];
            dial.getValue = [&state, ch, pid]() { return static_cast<float> (state.getInputParameter (ch, pid)); };
            dial.setValue = [&clusterEdit, ch, pid] (float v) { clusterEdit.write (ch, pid, v); };

            dial.getDynamicName = [&state, ch]()
            {
                int m = static_cast<int> (state.getInputParameter (ch, inputOtomoCoordinateMode));
                return (m != 0) ? juce::String ("Azimuth") : juce::String ("Dest Y");
            };
            dial.barColour = juce::Colour (0xFF4CAF50);  // Green (position)
            sec.dials[1] = std::move (dial);
        }

        // Dial 2: Z(cart+cyl) / Phi(sph)
        {
            const juce::Identifier pids[] = { inputOtomoZ, inputOtomoZ, inputOtomoPhi };
            const float mins[] = { inputOtomoMin, inputOtomoMin, inputOtomoPhiMin };
            const float maxs[] = { inputOtomoMax, inputOtomoMax, inputOtomoPhiMax };

            DialBinding dial;
            dial.type  = DialBinding::Float;
            dial.minValue = mins[coordMode];
            dial.maxValue = maxs[coordMode];
            dial.step      = (coordMode == 2) ? 10.0f : 0.5f;
            dial.fineStep  = (coordMode == 2) ? 1.0f : 0.1f;
            dial.decimalPlaces = (coordMode == 2) ? 1 : 2;
            dial.paramUnit = (coordMode == 2) ? LOC ("units.degrees") : LOC ("units.meters");

            auto pid = pids[coordMode];
            dial.getValue = [&state, ch, pid]() { return static_cast<float> (state.getInputParameter (ch, pid)); };
            dial.setValue = [&clusterEdit, ch, pid] (float v) { clusterEdit.write (ch, pid, v); };

            dial.getDynamicName = [&state, ch]()
            {
                int m = static_cast<int> (state.getInputParameter (ch, inputOtomoCoordinateMode));
                return (m == 2) ? juce::String ("Elevation") : juce::String ("Dest Z");
            };
            dial.barColour = juce::Colour (0xFF4CAF50);  // Green (position)
            sec.dials[2] = std::move (dial);
        }

        // Dial 3: unused
    }

    //======================================================================
    // Section 2: AutomOtion (continued)
    //======================================================================
    {
        auto& sec = page.sections[2];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.automOtionContinued");
        sec.sectionColour = juce::Colour (0xFFD4A843);

        // Button 3: Manual/Triggered toggle
        sec.buttons[3] = makeToggleButton (
            LOC ("streamDeck.inputs.buttons.manualTriggered"),
            offGrey, juce::Colour (0xFFD4A843), state, clusterEdit, ch, inputOtomoTrigger);

        // Dial 0: Duration (exponential 0.1–3600 s)
        sec.dials[0] = makeFloatDial (LOC ("streamDeck.inputs.dials.duration"),
                                       LOC ("units.seconds"),
                                       inputOtomoDurationMin, inputOtomoDurationMax,
                                       0.02f, 0.005f, 1, true,
                                       state, clusterEdit, ch, inputOtomoDuration);
        sec.dials[0].barColour = juce::Colour (0xFFD4A017);  // Gold (time/duration)

        // Dial 1: Curve (-100 to 100 %)
        sec.dials[1] = makeIntDial (LOC ("streamDeck.inputs.dials.curve"),
                                     LOC ("units.percent"),
                                     inputOtomoCurveMin, inputOtomoCurveMax,
                                     2, 1, state, clusterEdit, ch, inputOtomoCurve);
        sec.dials[1].barColour = juce::Colour (0xFF00ACC1);  // Cyan (speed/smooth)

        // Dial 2: Speed Profile (0–100 %)
        sec.dials[2] = makeIntDial (LOC ("streamDeck.inputs.dials.speedProfile"),
                                     LOC ("units.percent"),
                                     inputOtomoSpeedProfileMin, inputOtomoSpeedProfileMax,
                                     2, 1, state, clusterEdit, ch, inputOtomoSpeedProfile);
        sec.dials[2].barColour = juce::Colour (0xFF00ACC1);  // Cyan (speed)

        // Dial 3: Trigger Threshold (primary) + Trigger Reset (altBinding on press)
        sec.dials[3] = makeFloatDial (LOC ("streamDeck.inputs.dials.triggerThreshold"),
                                       LOC ("units.decibels"),
                                       inputOtomoThresholdMin, inputOtomoThresholdMax,
                                       1.0f, 0.25f, 1, false,
                                       state, clusterEdit, ch, inputOtomoThreshold);
        sec.dials[3].barColour = juce::Colour (0xFF4A90D9);  // Blue (level)

        sec.dials[3].altBinding = std::make_unique<DialBinding> (
            makeFloatDial (LOC ("streamDeck.inputs.dials.triggerReset"),
                           LOC ("units.decibels"),
                           inputOtomoResetMin, inputOtomoResetMax,
                           1.0f, 0.25f, 1, false,
                           state, clusterEdit, ch, inputOtomoReset));
        sec.dials[3].altBinding->barColour = juce::Colour (0xFF4A90D9);  // Blue (level)
    }

    //======================================================================
    // Section 3: AutomOtion Manual (transport controls)
    //======================================================================
    {
        auto& sec = page.sections[3];
        sec.sectionName   = LOC ("streamDeck.inputs.sections.automOtionManual");
        sec.sectionColour = juce::Colour (0xFFE05555);

        // Button 0: Play (Action — starts motion)
        {
            auto& btn = sec.buttons[0];
            btn.label    = juce::String::charToString (0x25B6);  // ▶
            btn.colour   = offGrey;
            btn.fontSize = 70.0f;
            btn.type     = ButtonBinding::Action;
            btn.onPress  = [movCB, ch]() { if (movCB.startMotion) movCB.startMotion (ch); };
        }

        // Button 1: Pause/Resume (Toggle — reads inputOtomoPauseResume)
        {
            auto& btn = sec.buttons[1];
            btn.label    = juce::String::charToString (0x275A) + juce::String::charToString (0x275A);  // ❚❚
            btn.colour   = offGrey;
            btn.fontSize = 70.0f;
            btn.activeColour = juce::Colour (0xFFD4A843);  // gold when paused
            btn.type     = ButtonBinding::Toggle;

            // State: true when PAUSED (param value 0 = paused, 1 = running)
            btn.getState = [&state, ch]()
            {
                return static_cast<int> (state.getInputParameter (ch, inputOtomoPauseResume)) == 0;
            };

            btn.onPress = [&state, ch, movCB]()
            {
                int current = static_cast<int> (state.getInputParameter (ch, inputOtomoPauseResume));
                if (current == 0)
                {
                    // Currently paused -> resume
                    state.setInputParameter (ch, inputOtomoPauseResume, 1);
                    if (movCB.resumeMotion) movCB.resumeMotion (ch);
                }
                else
                {
                    // Currently running -> pause
                    state.setInputParameter (ch, inputOtomoPauseResume, 0);
                    if (movCB.pauseMotion) movCB.pauseMotion (ch);
                }
            };
        }

        // Button 2: Stop (Action — stops motion for this channel)
        {
            auto& btn = sec.buttons[2];
            btn.label    = juce::String::charToString (0x25A0);  // ■
            btn.colour   = offGrey;
            btn.fontSize = 70.0f;
            btn.type     = ButtonBinding::Action;
            btn.onPress  = [movCB, ch]() { if (movCB.stopMotion) movCB.stopMotion (ch); };
        }

        // Button 3: Stop All (Action — stops all motions globally)
        {
            auto& btn = sec.buttons[3];
            btn.label  = LOC ("streamDeck.inputs.buttons.stopAll");
            btn.colour = juce::Colour (0xFFE05555);  // red background always
            btn.type   = ButtonBinding::Action;
            btn.onPress = [movCB]() { if (movCB.stopAll) movCB.stopAll(); };
        }

        // No dials in this section
    }

    page.numSections = 4;
    page.activeSectionIndex = 0;

    return page;
}

//==============================================================================
// Subtab 3: Visualisation (display-only — minimal/no controls)
//==============================================================================

inline StreamDeckPage createVisualisationPage (WFSValueTreeState& /*state*/,
                                                int /*channelIndex*/)
{
    StreamDeckPage page ("Inputs > Visualisation");

    page.sections[0].sectionName = "View";
    page.sections[0].sectionColour = juce::Colour (0xFF4A90D9);

    page.numSections = 1;
    page.activeSectionIndex = 0;

    return page;
}

//==============================================================================
// Sub-tab 6: Effect Sends (this input's send into every effect, four at a time)
//==============================================================================

/** What the Effect Sends page needs from the app beyond the state. */
struct EffectSendsCallbacks
{
    /** A top-row button moved the window. The manager lays a page out again
        after a bottom-row press that asks for it, but not after a top-row
        Action, so the press asks the app - which does it on the next
        message-loop turn, never from inside the press. */
    std::function<void()> requestRebuild;

    /** The effects the deck holds (first dense index, how many), told when the
        page is built, so the GUI's strips can mark them. */
    std::function<void (int firstEffect, int count)> onWindowChanged;
};

/** How many effects the page holds: one per dial. */
static constexpr int kEffectSendsPerPage = 4;

/** The first effect of a window that fits: never past the last four, never
    before the first. */
inline int clampEffectSendsWindow (int first, int numEffects)
{
    return juce::jlimit (0, juce::jmax (0, numEffects - kEffectSendsPerPage), first);
}

/** THE INPUTS TAB'S EFFECT SENDS STRIPS, FOUR AT A TIME. Each dial is one
    effect's send level from the shown input (press + turn for the fine step),
    the switch under it turns that send on or off without moving the level -
    the only switch: a dial press never toggles - and the top row moves the
    window: a page (four) or one effect, left or right.
    Every cell goes through the typed accessors, keyed by the input's
    PERMANENT number - the same cells the sub-tab and the Effects tab's matrix
    edit. The window lives in `sendsWindow`, shared across rebuilds like the
    Chain page's bank; a page built past the end is pulled back. */
inline StreamDeckPage createEffectSendsPage (WFSValueTreeState& state,
                                              int channelIndex,
                                              std::shared_ptr<int> sendsWindow,
                                              const EffectSendsCallbacks& cb)
{
    StreamDeckPage page ("Inputs > Effect Sends");
    const auto teal = juce::Colour (0xFF26A69A);      // effect returns everywhere
    const auto grey = juce::Colour (0xFF3A3A3A);
    const auto dim  = juce::Colour (0xFF242424);      // a move that cannot happen

    const int inputNumber = state.getInputChannelNumber (channelIndex);
    const int numEffects  = state.getNumEffectChannels();
    const int first = clampEffectSendsWindow (sendsWindow ? *sendsWindow : 0, numEffects);
    if (sendsWindow)
        *sendsWindow = first;
    const int shown = juce::jlimit (0, kEffectSendsPerPage, numEffects - first);
    if (cb.onWindowChanged)
        cb.onWindowChanged (first, shown);

    auto effectLabel = [&state] (int fx)
    {
        const auto name = state.getEffectParameter (fx, WFSParameterIDs::effectName).toString();
        return LOC ("effects.sends.effectPrefix") + " " + juce::String (state.getEffectChannelNumber (fx))
             + (name.isNotEmpty() ? "\n" + name : juce::String());
    };

    // Top row: the window. Glyphs, not text (the source is compiled under the
    // ANSI code page, so they are built from code points).
    const juce::juce_wchar left = 0x25C0, right = 0x25B6;
    const juce::String glyphs[4] = { juce::String::charToString (left) + juce::String::charToString (left),
                                     juce::String::charToString (left),
                                     juce::String::charToString (right),
                                     juce::String::charToString (right) + juce::String::charToString (right) };
    const int deltas[4] = { -kEffectSendsPerPage, -1, 1, kEffectSendsPerPage };
    for (int i = 0; i < 4; ++i)
    {
        auto& btn = page.topRowButtons[i];
        const int delta = deltas[i];
        const bool canMove = clampEffectSendsWindow (first + delta, numEffects) != first;
        btn.label = glyphs[i];
        btn.fontSize = 40.0f;
        btn.colour = canMove ? grey : dim;
        btn.type = ButtonBinding::Action;
        btn.onPress = [sendsWindow, delta, &state, cb]
        {
            if (! sendsWindow)
                return;
            const int next = clampEffectSendsWindow (*sendsWindow + delta, state.getNumEffectChannels());
            if (next == *sendsWindow)
                return;                     // at the edge: nothing to lay out again
            *sendsWindow = next;
            if (cb.requestRebuild)
                cb.requestRebuild();
        };
    }

    // The one section: a switch and a dial per effect in the window.
    auto& sec = page.sections[0];
    sec.sectionName = LOC ("streamDeck.inputs.sections.effectSends")
                          .replace ("{first}", juce::String (first + 1))
                          .replace ("{last}", juce::String (first + shown));
    sec.sectionColour = teal;

    for (int i = 0; i < kEffectSendsPerPage; ++i)
    {
        const int fx = first + i;
        if (fx >= numEffects)
            continue;                       // an empty button and a blank dial past the last effect

        auto toggle = [&state, fx, inputNumber]
        {
            state.setEffectSendOnFromInput (fx, inputNumber, ! state.getEffectSendOnFromInput (fx, inputNumber));
        };

        auto& btn = sec.buttons[i];
        btn.type = ButtonBinding::Toggle;
        btn.colour = grey;
        btn.activeColour = teal;
        btn.label = effectLabel (fx);
        btn.getDynamicLabel = [effectLabel, fx] { return effectLabel (fx); };
        btn.getState = [&state, fx, inputNumber] { return state.getEffectSendOnFromInput (fx, inputNumber); };
        btn.onPress = toggle;

        auto& dial = sec.dials[i];
        dial.paramName = effectLabel (fx);
        dial.getDynamicName = [effectLabel, fx] { return effectLabel (fx); };
        dial.paramUnit = LOC ("units.decibels");
        dial.minValue = WFSParameterDefaults::effectSendLevelMin;
        dial.maxValue = WFSParameterDefaults::effectSendLevelMax;
        dial.step = 1.0f;
        dial.fineStep = 0.1f;
        dial.decimalPlaces = 1;
        dial.type = DialBinding::Float;
        dial.barColour = teal;
        dial.getValue = [&state, fx, inputNumber] { return state.getEffectSendLevelFromInput (fx, inputNumber); };
        dial.setValue = [&state, fx, inputNumber] (float v) { state.setEffectSendLevelFromInput (fx, inputNumber, v); };
        // No dial press here: press + turn is the manager's fine step, and a
        // switch on the same press would flip the send while levelling it.
    }

    page.numSections = 1;
    page.activeSectionIndex = 0;

    if (numEffects == 0)
        page.lcdMessage = LOC ("inputs.effectSends.none");

    return page;
}

//==============================================================================
// Factory: Create and register all Inputs tab pages
//==============================================================================

/** Main tab index for Inputs (0-based position in the tab bar).
    Tab order: 0=SystemConfig, 1=Network, 2=Outputs, 3=Reverb, 4=Inputs, 5=Clusters, 6=Map */
static constexpr int INPUTS_MAIN_TAB_INDEX = TabIndex::Inputs;

/** Build the page for a given subtab and register it with the manager.
    Call this whenever the channel changes to rebind getValue/setValue callbacks.
    @param flipMode         Shared state for Constraint/Flip toggle (subtab 0 only)
    @param stereoParamsMode Shared state for the Stereo Parameters toggle (subtab 0,
                            stereo pairs only). Deliberately has no default: a call
                            site that forgets it should fail to compile rather than
                            silently pass nullptr and lose the toggle.
    @param lfoSubMode       Shared state for LFO sub-mode selector (subtab 2 only)
    @param movementCB       Transport callbacks for AutomOtion (subtab 2 only)
    @param sendsWindow      Shared state for the Effect Sends window (subtab 6 only)
    @param sendsCB          Rebuild and window callbacks of that page (subtab 6 only) */
inline StreamDeckPage createPage (int subTabIndex,
                                   WFSValueTreeState& state,
                                   ClusterParamEdit& clusterEdit,
                                   int channelIndex,
                                   std::shared_ptr<bool> flipMode,
                                   std::shared_ptr<bool> stereoParamsMode,
                                   std::shared_ptr<int> lfoSubMode = nullptr,
                                   MovementCallbacks movementCB = {},
                                   std::shared_ptr<int> sendsWindow = nullptr,
                                   EffectSendsCallbacks sendsCB = {})
{
    switch (subTabIndex)
    {
        case 0:  return createInputParametersPage (state, clusterEdit, channelIndex, flipMode, stereoParamsMode);
        case 1:  return createLiveSourcePage (state, clusterEdit, channelIndex);
        case 2:  return createMovementsPage (state, clusterEdit, channelIndex, lfoSubMode, movementCB);
        case 3:  return StreamDeckPage ("Gradient Map");  // Handled separately via GradientMapPages
        case 4:  return createVisualisationPage (state, channelIndex);
        case 6:  return createEffectSendsPage (state, channelIndex, sendsWindow, sendsCB);   // 5 is the Sampler: no page
        default: return StreamDeckPage ("Inputs > Unknown");
    }
}

} // namespace InputsTabPages
