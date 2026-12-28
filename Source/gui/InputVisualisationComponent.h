#pragma once

#include <JuceHeader.h>
#include "ColorScheme.h"
#include "ColorUtilities.h"
#include "WfsLookAndFeel.h"
#include "../WfsParameters.h"
#include "../Localization/LocalizationManager.h"

//==============================================================================
/**
 * A read-only vertical slider for displaying DSP values.
 * Shows a filled bar from bottom (or center for bidirectional) with value at top.
 */
class VisualisationSlider : public juce::Component,
                             public juce::TooltipClient
{
public:
    VisualisationSlider()
    {
        setInterceptsMouseClicks(true, false);
    }

    void setRange(float min, float max, bool centerZero = false)
    {
        minValue = min;
        maxValue = max;
        isCenterZero = centerZero;
        repaint();
    }

    void setValue(float newValue)
    {
        value = juce::jlimit(minValue, maxValue, newValue);
        repaint();
    }

    float getValue() const { return value; }

    void setColour(juce::Colour c)
    {
        fillColour = c;
        repaint();
    }

    void setOutputName(const juce::String& name) { outputName = name; }
    void setValueUnit(const juce::String& unit) { valueUnit = unit; }
    void setArrayNumber(int array) { arrayNumber = array; repaint(); }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();
        const float valueTextHeight = juce::jmax(12.0f, 18.0f * WfsLookAndFeel::uiScale);

        // Background — adapt to theme
        bool isDark = ColorScheme::get().background.getBrightness() < 0.5f;
        g.setColour(isDark ? juce::Colour(0xFF1A1A1A) : juce::Colour(0xFF808080));
        g.fillRect(bounds);

        // Calculate fill height
        float sliderArea = bounds.reduced(2.0f).getHeight() - valueTextHeight;
        float fillHeight = 0.0f;

        if (isCenterZero)
        {
            // Bidirectional: fill from center
            float centerY = bounds.getCentreY();
            float normalizedValue = (value - minValue) / (maxValue - minValue) - 0.5f;
            fillHeight = std::abs(normalizedValue) * sliderArea;

            auto fillBounds = bounds.reduced(2.0f);
            fillBounds.removeFromTop(valueTextHeight);

            g.setColour(fillColour);
            if (value >= 0)
                g.fillRect(fillBounds.getX(), centerY - fillHeight, fillBounds.getWidth(), fillHeight);
            else
                g.fillRect(fillBounds.getX(), centerY, fillBounds.getWidth(), fillHeight);
        }
        else
        {
            // Standard: fill from bottom
            float normalizedValue = (value - minValue) / (maxValue - minValue);
            fillHeight = normalizedValue * sliderArea;

            auto fillBounds = bounds.reduced(2.0f);
            fillBounds.removeFromTop(valueTextHeight);

            g.setColour(fillColour);
            g.fillRect(fillBounds.getX(), fillBounds.getBottom() - fillHeight,
                       fillBounds.getWidth(), fillHeight);
        }

        // Value text at top - colored by array assignment
        // Theme text color for Single (0), array color for arrays 1-10
        juce::Colour textColour = (arrayNumber > 0)
            ? WfsColorUtilities::getArrayColor(arrayNumber)
            : ColorScheme::get().textPrimary;
        g.setColour(textColour);
        g.setFont(juce::FontOptions(juce::jmax(7.0f, 10.0f * WfsLookAndFeel::uiScale)).withStyle("Bold"));
        juce::String valueText = juce::String(static_cast<int>(std::round(value)));
        g.drawText(valueText, bounds.removeFromTop(valueTextHeight), juce::Justification::centred, false);
    }

    juce::String getTooltip() override
    {
        return outputName + ": " + juce::String(value, 1) + " " + valueUnit;
    }

private:
    float value = 0.0f;
    float minValue = 0.0f;
    float maxValue = 100.0f;
    bool isCenterZero = false;
    juce::Colour fillColour { 0xFF4A90D9 };
    juce::String outputName;
    juce::String valueUnit;
    int arrayNumber = 0;  // 0 = Single (grey), 1-10 = Array colors

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(VisualisationSlider)
};

//==============================================================================
/**
 * Input Visualisation Component
 *
 * Displays DSP matrix values for the currently selected input channel:
 * - Row 1: Delay times (0-350ms) - Yellow
 * - Row 2: HF attenuation (-24 to 0 dB) - Pink
 * - Row 3: Level attenuation (-60 to 0 dB) - Blue
 *
 * Shows one slider per output channel + reverb feed.
 * Read-only display that updates from WFSCalculationEngine.
 */
class InputVisualisationComponent : public juce::Component,
                                     private juce::Timer
{
public:
    InputVisualisationComponent()
    {
        // Create tooltip window for hover tooltips on sliders
        tooltipWindow = std::make_unique<juce::TooltipWindow>(this, 300);

        // Row labels
        addAndMakeVisible(delayLabel);
        delayLabel.setText(LOC("inputs.visualisation.delay"), juce::dontSendNotification);
        delayLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFD4A017));  // Yellow
        delayLabel.setJustificationType(juce::Justification::centredRight);

        addAndMakeVisible(delayUnitLabel);
        delayUnitLabel.setText("ms", juce::dontSendNotification);
        delayUnitLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFD4A017));
        delayUnitLabel.setJustificationType(juce::Justification::centredRight);

        addAndMakeVisible(hfLabel);
        hfLabel.setText(LOC("inputs.visualisation.hfDamping"), juce::dontSendNotification);
        hfLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFE07878));  // Pink/coral
        hfLabel.setJustificationType(juce::Justification::centredRight);

        addAndMakeVisible(hfUnitLabel);
        hfUnitLabel.setText("dB", juce::dontSendNotification);
        hfUnitLabel.setColour(juce::Label::textColourId, juce::Colour(0xFFE07878));
        hfUnitLabel.setJustificationType(juce::Justification::centredRight);

        addAndMakeVisible(levelLabel);
        levelLabel.setText(LOC("inputs.visualisation.level"), juce::dontSendNotification);
        levelLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF4A90D9));  // Blue
        levelLabel.setJustificationType(juce::Justification::centredRight);

        addAndMakeVisible(levelUnitLabel);
        levelUnitLabel.setText("dB", juce::dontSendNotification);
        levelUnitLabel.setColour(juce::Label::textColourId, juce::Colour(0xFF4A90D9));
        levelUnitLabel.setJustificationType(juce::Justification::centredRight);
    }

    ~InputVisualisationComponent() override
    {
        stopTimer();
    }

    /**
     * Configure the component with output and reverb count.
     * Creates sliders for each output + reverb feed.
     * @param params Pointer to WfsParameters for querying output array assignments (can be nullptr)
     */
    void configure(int outputCount, int reverbCount, int effectCount, WfsParameters* params = nullptr)
    {
        parameters = params;
        numOutputs = outputCount;
        numReverbs = reverbCount;
        numEffects = effectCount;
        int totalSliders = outputCount + reverbCount + effectCount;

        // One naming rule for the three rows. Outputs carry their array's
        // colour; the feeds that follow carry only a name.
        auto nameSlider = [this](VisualisationSlider* slider, int i)
        {
            if (i < numOutputs)
            {
                slider->setOutputName("Output " + juce::String(parameters != nullptr
                                                                   ? parameters->getValueTreeState().getOutputChannelNumber(i) : i + 1));
                if (parameters != nullptr)
                    slider->setArrayNumber(static_cast<int>(parameters->getOutputParam(i, "outputArray")));
            }
            else if (i < numOutputs + numReverbs)
                slider->setOutputName("Reverb " + juce::String(i - numOutputs + 1));
            else
                            {
                const int fx = i - numOutputs - numReverbs;
                slider->setOutputName("Effect " + juce::String(parameters != nullptr
                                                                   ? parameters->getValueTreeState().getEffectChannelNumber(fx) : fx + 1));
            }
        };


        // Create delay sliders
        delaySliders.clear();
        for (int i = 0; i < totalSliders; ++i)
        {
            auto* slider = delaySliders.add(new VisualisationSlider());
            slider->setRange(0.0f, 350.0f);
            slider->setColour(juce::Colour(0xFFD4A017));  // Yellow
            slider->setValueUnit("ms");
            nameSlider(slider, i);
            addAndMakeVisible(slider);
        }

        // Create HF sliders
        hfSliders.clear();
        for (int i = 0; i < totalSliders; ++i)
        {
            auto* slider = hfSliders.add(new VisualisationSlider());
            slider->setRange(-24.0f, 0.0f);
            slider->setColour(juce::Colour(0xFFE07878));  // Pink/coral
            slider->setValueUnit("dB");
            nameSlider(slider, i);
            addAndMakeVisible(slider);
        }

        // Create level sliders
        levelSliders.clear();
        for (int i = 0; i < totalSliders; ++i)
        {
            auto* slider = levelSliders.add(new VisualisationSlider());
            slider->setRange(-60.0f, 0.0f);
            slider->setColour(juce::Colour(0xFF4A90D9));  // Blue
            slider->setValueUnit("dB");
            nameSlider(slider, i);
            addAndMakeVisible(slider);
        }

        refreshEnabledOutputs();    // lays them out
    }

    /**
     * An output switched off for the show has no bars: nothing is sent to it.
     * Call this when one is switched off or back on. The bars stay in the three
     * rows, by slot, and are only hidden, so the matrix is read as before.
     */
    void refreshEnabledOutputs()
    {
        for (int i = 0; i < numOutputs; ++i)
        {
            const bool on = parameters == nullptr || parameters->getValueTreeState().isOutputEnabled(i);
            for (auto* row : { &delaySliders, &hfSliders, &levelSliders })
                if (i < row->size())
                    (*row)[i]->setVisible(on);
        }
        resized();
    }

    /** Whether an output has its bars (see refreshEnabledOutputs). */
    bool isOutputShown(int outputSlot) const
    {
        return outputSlot >= 0 && outputSlot < numOutputs && outputSlot < levelSliders.size()
            && levelSliders[outputSlot]->isVisible();
    }

    /**
     * Refresh array color indicators when output array assignments change.
     * Call this after output arrays are modified.
     */
    void refreshArrayColors()
    {
        if (parameters == nullptr)
            return;

        for (int i = 0; i < numOutputs; ++i)
        {
            int array = static_cast<int>(parameters->getOutputParam(i, "outputArray"));
            if (i < delaySliders.size())
                delaySliders[i]->setArrayNumber(array);
            if (i < hfSliders.size())
                hfSliders[i]->setArrayNumber(array);
            if (i < levelSliders.size())
                levelSliders[i]->setArrayNumber(array);
        }
    }

    /**
     * Set the currently selected input channel (0-based index).
     */
    void setSelectedInput(int inputIndex)
    {
        if (selectedInput == inputIndex)
            return;

        selectedInput = inputIndex;

        // Re-render immediately from the cached matrix so the bars track the
        // new channel without waiting for the next DSP push — that push is
        // gated on the calculation matrix being dirty, so simply switching
        // channels would otherwise leave stale values on screen.
        if (inputIndex >= 0 && inputIndex < cachedNumInputs)
            applyToSliders(inputIndex);
    }

    /**
     * Update display with new DSP values.
     * Call this from a timer at ~50Hz.
     *
     * @param delaysMs Array of delay values [inputIndex * numOutputs + outputIndex]
     * @param levels Array of level values (linear 0-1)
     * @param hfDb Array of HF attenuation values (dB, negative)
     * @param reverbDelaysMs Array of reverb delays [inputIndex * numReverbs + reverbIndex]
     * @param reverbLevels Array of reverb levels (linear 0-1)
     * @param reverbHfDb Array of reverb HF attenuation (dB)
     * @param effectDelaysMs Array of effect-send delays [inputIndex * numEffects + effectIndex]
     * @param effectLevels Array of effect-send levels (linear 0-1)
     * @param effectHfDb Array of effect-send HF attenuation (dB)
     */
    void updateValues(const float* delaysMs, const float* levels, const float* hfDb,
                      const float* reverbDelaysMs, const float* reverbLevels, const float* reverbHfDb,
                      const float* effectDelaysMs = nullptr, const float* effectLevels = nullptr,
                      const float* effectHfDb = nullptr)
    {
        int numInputs = (parameters != nullptr) ? parameters->getNumInputChannels() : 0;
        if (numInputs <= 0)
            numInputs = juce::jmax (selectedInput + 1, 1);

        if (delaysMs       != nullptr) cachedDelays      .assign (delaysMs,       delaysMs       + numInputs * numOutputs);
        if (levels         != nullptr) cachedLevels      .assign (levels,         levels         + numInputs * numOutputs);
        if (hfDb           != nullptr) cachedHfDb        .assign (hfDb,           hfDb           + numInputs * numOutputs);
        if (reverbDelaysMs != nullptr) cachedReverbDelays.assign (reverbDelaysMs, reverbDelaysMs + numInputs * numReverbs);
        if (reverbLevels   != nullptr) cachedReverbLevels.assign (reverbLevels,   reverbLevels   + numInputs * numReverbs);
        if (reverbHfDb     != nullptr) cachedReverbHfDb  .assign (reverbHfDb,     reverbHfDb     + numInputs * numReverbs);
        if (effectDelaysMs != nullptr) cachedEffectDelays.assign (effectDelaysMs, effectDelaysMs + numInputs * numEffects);
        if (effectLevels   != nullptr) cachedEffectLevels.assign (effectLevels,   effectLevels   + numInputs * numEffects);
        if (effectHfDb     != nullptr) cachedEffectHfDb  .assign (effectHfDb,     effectHfDb     + numInputs * numEffects);
        cachedNumInputs = numInputs;

        if (selectedInput < 0) return;
        applyToSliders (selectedInput);
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(ColorScheme::get().background);

        // Draw row backgrounds with colored borders matching slider colors
        auto bounds = getLocalBounds();
        int rowHeight = (bounds.getHeight() - 6) / 3;

        // Delay row - yellow border
        g.setColour(juce::Colour(0xFFD4A017));
        g.drawRect(bounds.removeFromTop(rowHeight), 1);

        bounds.removeFromTop(2);  // Spacing

        // HF row - pink border
        g.setColour(juce::Colour(0xFFE07878));
        g.drawRect(bounds.removeFromTop(rowHeight), 1);

        bounds.removeFromTop(2);  // Spacing

        // Level row - blue border
        g.setColour(juce::Colour(0xFF4A90D9));
        g.drawRect(bounds, 1);
    }

    void resized() override
    {
        float s = WfsLookAndFeel::uiScale;
        auto sc = [s](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * s)); };

        auto bounds = getLocalBounds();
        const int labelWidth = sc(80);
        const int spacing = sc(2);
        const int gapBetweenOutputsAndReverbs = sc(10);  // Double padding between groups

        // The outputs that are switched off take no room (see refreshEnabledOutputs)
        int shownOutputs = 0;
        for (int i = 0; i < numOutputs && i < delaySliders.size(); ++i)
            shownOutputs += delaySliders[i]->isVisible() ? 1 : 0;

        int totalSliders = shownOutputs + numReverbs + numEffects;
        if (totalSliders == 0) totalSliders = 1;

        // Calculate slider width accounting for the gaps between the groups
        int availableWidth = bounds.getWidth() - labelWidth - sc(10);
        if (shownOutputs > 0 && numReverbs > 0)
            availableWidth -= gapBetweenOutputsAndReverbs;
        if (shownOutputs + numReverbs > 0 && numEffects > 0)
            availableWidth -= gapBetweenOutputsAndReverbs;
        int sliderWidth = juce::jmax(sc(15), availableWidth / totalSliders);
        int rowHeight = (bounds.getHeight() - sc(6)) / 3;

        // Helper to layout sliders in a row with gap between outputs and reverbs
        auto layoutSlidersInRow = [&](juce::OwnedArray<VisualisationSlider>& sliders,
                                       juce::Rectangle<int>& row) {
            int x = spacing;
            for (int i = 0; i < sliders.size(); ++i)
            {
                if (! sliders[i]->isVisible())
                    continue;

                // Add a gap before each following group
                if (i == numOutputs && numReverbs > 0 && shownOutputs > 0)
                    x += gapBetweenOutputsAndReverbs;
                if (i == numOutputs + numReverbs && numEffects > 0 && shownOutputs + numReverbs > 0)
                    x += gapBetweenOutputsAndReverbs;

                sliders[i]->setBounds(x, row.getY() + spacing,
                                      sliderWidth - spacing, row.getHeight() - spacing * 2);
                x += sliderWidth;
            }
        };

        // Delay row
        auto delayRow = bounds.removeFromTop(rowHeight);
        auto delayLabelArea = delayRow.removeFromRight(labelWidth);
        delayUnitLabel.setBounds(delayLabelArea.removeFromTop(sc(20)));
        delayLabel.setBounds(delayLabelArea.removeFromTop(sc(20)));
        layoutSlidersInRow(delaySliders, delayRow);

        bounds.removeFromTop(spacing);

        // HF row
        auto hfRow = bounds.removeFromTop(rowHeight);
        auto hfLabelArea = hfRow.removeFromRight(labelWidth);
        hfUnitLabel.setBounds(hfLabelArea.removeFromTop(sc(20)));
        hfLabel.setBounds(hfLabelArea.removeFromTop(sc(35)));
        layoutSlidersInRow(hfSliders, hfRow);

        bounds.removeFromTop(spacing);

        // Level row
        auto levelRow = bounds;
        auto levelLabelArea = levelRow.removeFromRight(labelWidth);
        levelUnitLabel.setBounds(levelLabelArea.removeFromTop(sc(20)));
        levelLabel.setBounds(levelLabelArea.removeFromTop(sc(20)));
        layoutSlidersInRow(levelSliders, levelRow);
    }

    /**
     * Enable/disable automatic updates via timer.
     * When enabled, call setDataSource() to provide callback for fetching values.
     */
    void setAutoUpdate(bool enabled)
    {
        if (enabled)
            startTimerHz(50);
        else
            stopTimer();
    }

    /**
     * Set callback to fetch DSP values.
     * Signature: void callback(int inputIndex, float* delays, float* levels, float* hf,
     *                          float* reverbDelays, float* reverbLevels, float* reverbHf)
     */
    std::function<void(int, float*, float*, float*, float*, float*, float*)> onFetchValues;

private:
    /** Push cached matrix row for the given input index into the sliders. */
    void applyToSliders (int idx)
    {
        for (int i = 0; i < numOutputs && i < delaySliders.size(); ++i)
        {
            int dataIdx = idx * numOutputs + i;

            if (dataIdx < (int) cachedDelays.size())
                delaySliders[i]->setValue (cachedDelays[(size_t) dataIdx]);

            if (dataIdx < (int) cachedLevels.size())
            {
                float linearLevel = cachedLevels[(size_t) dataIdx];
                float dB = (linearLevel > 0.0f) ? 20.0f * std::log10 (linearLevel) : -60.0f;
                levelSliders[i]->setValue (juce::jmax (-60.0f, dB));
            }

            if (dataIdx < (int) cachedHfDb.size())
                hfSliders[i]->setValue (cachedHfDb[(size_t) dataIdx]);
        }

        for (int i = 0; i < numReverbs && (numOutputs + i) < delaySliders.size(); ++i)
        {
            int dataIdx  = idx * numReverbs + i;
            int sliderIdx = numOutputs + i;

            if (dataIdx < (int) cachedReverbDelays.size())
                delaySliders[sliderIdx]->setValue (cachedReverbDelays[(size_t) dataIdx]);

            if (dataIdx < (int) cachedReverbLevels.size())
            {
                float linearLevel = cachedReverbLevels[(size_t) dataIdx];
                float dB = (linearLevel > 0.0f) ? 20.0f * std::log10 (linearLevel) : -60.0f;
                levelSliders[sliderIdx]->setValue (juce::jmax (-60.0f, dB));
            }

            if (dataIdx < (int) cachedReverbHfDb.size())
                hfSliders[sliderIdx]->setValue (cachedReverbHfDb[(size_t) dataIdx]);
        }

        for (int i = 0; i < numEffects && (numOutputs + numReverbs + i) < delaySliders.size(); ++i)
        {
            int dataIdx  = idx * numEffects + i;
            int sliderIdx = numOutputs + numReverbs + i;

            if (dataIdx < (int) cachedEffectDelays.size())
                delaySliders[sliderIdx]->setValue (cachedEffectDelays[(size_t) dataIdx]);

            if (dataIdx < (int) cachedEffectLevels.size())
            {
                float linearLevel = cachedEffectLevels[(size_t) dataIdx];
                float dB = (linearLevel > 0.0f) ? 20.0f * std::log10 (linearLevel) : -60.0f;
                levelSliders[sliderIdx]->setValue (juce::jmax (-60.0f, dB));
            }

            if (dataIdx < (int) cachedEffectHfDb.size())
                hfSliders[sliderIdx]->setValue (cachedEffectHfDb[(size_t) dataIdx]);
        }

        repaint();
    }

    void timerCallback() override
    {
        if (onFetchValues && selectedInput >= 0)
        {
            std::vector<float> delays(numOutputs);
            std::vector<float> levels(numOutputs);
            std::vector<float> hf(numOutputs);
            std::vector<float> reverbDelays(numReverbs);
            std::vector<float> reverbLevels(numReverbs);
            std::vector<float> reverbHf(numReverbs);

            onFetchValues(selectedInput, delays.data(), levels.data(), hf.data(),
                          reverbDelays.data(), reverbLevels.data(), reverbHf.data());

            updateValues(delays.data(), levels.data(), hf.data(),
                         reverbDelays.data(), reverbLevels.data(), reverbHf.data());
        }
    }

    WfsParameters* parameters = nullptr;
    int numOutputs = 0;
    int numReverbs = 0;
    int numEffects = 0;
    int selectedInput = 0;

    // Cached matrix from the latest updateValues() call, indexed
    // [inputIndex * numOutputs (or numReverbs) + slot]. Used to repaint
    // the bars when the user switches channels between DSP pushes.
    std::vector<float> cachedDelays, cachedLevels, cachedHfDb;
    std::vector<float> cachedReverbDelays, cachedReverbLevels, cachedReverbHfDb;
    std::vector<float> cachedEffectDelays, cachedEffectLevels, cachedEffectHfDb;
    int cachedNumInputs = 0;

    // Sliders for each output, reverb feed and effect send
    juce::OwnedArray<VisualisationSlider> delaySliders;
    juce::OwnedArray<VisualisationSlider> hfSliders;
    juce::OwnedArray<VisualisationSlider> levelSliders;

    // Labels
    juce::Label delayLabel, delayUnitLabel;
    juce::Label hfLabel, hfUnitLabel;
    juce::Label levelLabel, levelUnitLabel;

    // Tooltip window for hover tooltips on sliders
    std::unique_ptr<juce::TooltipWindow> tooltipWindow;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(InputVisualisationComponent)
};
