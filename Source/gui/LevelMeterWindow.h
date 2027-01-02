#pragma once

#include <JuceHeader.h>
#include "../DSP/LevelMeteringManager.h"
#include "../../spatcore/rt/SteadyTime.h"
#include "../DSP/WFSCalculationEngine.h"
#include "../Parameters/WFSValueTreeState.h"
#include "ColorScheme.h"
#include "WindowUtils.h"
#include "ScreenShareRendering.h"
#include "../Localization/LocalizationManager.h"

/**
 * LevelMeterBar
 * A vertical meter bar showing peak and RMS levels with peak hold.
 */
class LevelMeterBar : public juce::Component
{
public:
    LevelMeterBar()
    {
        peakHoldTime = spatcore::rt::steadyMs();
    }

    void setLevel(float peakDb, float rmsDb)
    {
        currentPeakDb = peakDb;
        currentRmsDb = rmsDb;

        // Update peak hold
        if (peakDb > peakHoldDb || (spatcore::rt::steadyMs() - peakHoldTime) > 1500)
        {
            peakHoldDb = peakDb;
            peakHoldTime = spatcore::rt::steadyMs();
        }

        repaint();
    }

    void setSoloHighlight(bool highlighted)
    {
        isSoloHighlighted = highlighted;
        repaint();
    }

    /** Enable contribution mode - shows calculated level from soloed input */
    void setContributionMode(bool enabled)
    {
        isContributionMode = enabled;
        if (!enabled)
            contributionDb = -200.0f;
        repaint();
    }

    /** Set the contribution level (input level + attenuation) */
    void setContributionLevel(float db)
    {
        contributionDb = db;
        repaint();
    }

    /** Compact mode: drop the contribution/solo frame and the border insets so a
        very narrow meter stays readable (the bar reclaims the frame's width).
        Driven by the output layout once meters get squeezed below a legible width. */
    void setCompact(bool c)
    {
        if (compact != c) { compact = c; repaint(); }
    }

    void paint(juce::Graphics& g) override
    {
        const int inset = compact ? 0 : 2;
        auto bounds = getLocalBounds().reduced(inset);

        // Background - darker purple tint when in contribution mode
        if (isContributionMode)
            g.setColour(juce::Colour(0xFF1A1A2E));  // Dark purple-ish background
        else
            g.setColour(juce::Colour(0xFF303030));  // Dark grey - visible against black background
        g.fillRoundedRectangle(bounds.toFloat(), 3.0f);

        // Calculate meter height (0 dB at top, -60 dB at bottom)
        auto meterBounds = bounds.reduced(inset);
        float meterHeight = static_cast<float>(meterBounds.getHeight());

        if (isContributionMode)
        {
            // Contribution mode: show calculated level with cyan/magenta color scheme
            float contribNormalized = juce::jlimit(0.0f, 1.0f, (contributionDb + 60.0f) / 60.0f);
            float contribHeight = contribNormalized * meterHeight;
            if (contribHeight > 1.0f)
            {
                auto contribRect = meterBounds.removeFromBottom(static_cast<int>(contribHeight));
                g.setColour(getContributionColor(contributionDb));
                g.fillRoundedRectangle(contribRect.toFloat(), 2.0f);
            }

            // Contribution level line at top of bar
            if (contribNormalized > 0.01f)
            {
                int contribY = bounds.getY() + 2 + static_cast<int>((1.0f - contribNormalized) * meterHeight);
                g.setColour(juce::Colours::white);
                g.fillRect(bounds.getX() + 2, contribY, bounds.getWidth() - 4, 2);
            }

            // Contribution mode border - cyan (dropped in compact mode so the
            // bar reclaims the frame inset when meters are very narrow)
            if (! compact)
            {
                g.setColour(juce::Colour(0xFF00BFFF));  // Deep sky blue
                g.drawRoundedRectangle(getLocalBounds().toFloat(), 3.0f, 2.0f);
            }
        }
        else
        {
            // Normal mode: RMS level (wider bar)
            float rmsNormalized = juce::jlimit(0.0f, 1.0f, (currentRmsDb + 60.0f) / 60.0f);
            float rmsHeight = rmsNormalized * meterHeight;
            if (rmsHeight > 1.0f)
            {
                auto rmsRect = meterBounds.removeFromBottom(static_cast<int>(rmsHeight));
                g.setColour(getLevelColor(currentRmsDb).withAlpha(0.7f));
                g.fillRoundedRectangle(rmsRect.toFloat(), 2.0f);
            }

            // Peak level (thin line)
            float peakNormalized = juce::jlimit(0.0f, 1.0f, (currentPeakDb + 60.0f) / 60.0f);
            int peakY = meterBounds.getY() + static_cast<int>((1.0f - peakNormalized) * meterHeight);
            if (peakNormalized > 0.01f)
            {
                g.setColour(getLevelColor(currentPeakDb));
                g.fillRect(bounds.getX() + 2, peakY, bounds.getWidth() - 4, 3);
            }

            // Peak hold line
            float holdNormalized = juce::jlimit(0.0f, 1.0f, (peakHoldDb + 60.0f) / 60.0f);
            int holdY = bounds.getY() + 2 + static_cast<int>((1.0f - holdNormalized) * meterHeight);
            if (holdNormalized > 0.01f)
            {
                g.setColour(juce::Colours::white);
                g.fillRect(bounds.getX() + 2, holdY, bounds.getWidth() - 4, 2);
            }

            // Solo highlight border (dropped in compact mode)
            if (isSoloHighlighted && ! compact)
            {
                g.setColour(juce::Colours::yellow);
                g.drawRoundedRectangle(getLocalBounds().toFloat(), 3.0f, 2.0f);
            }

            // Clip indicator
            if (currentPeakDb > -0.5f)
            {
                g.setColour(juce::Colours::red);
                g.fillRoundedRectangle(bounds.toFloat().removeFromTop(6), 2.0f);
            }
        }
    }

private:
    static juce::Colour getLevelColor(float db)
    {
        if (db < -12.0f)
            return juce::Colours::green;
        else if (db < -6.0f)
            return juce::Colours::yellow;
        else
            return juce::Colours::red;
    }

    /** Contribution mode color: cyan → blue → magenta gradient */
    static juce::Colour getContributionColor(float db)
    {
        // Map -60 to 0 dB to a cyan→magenta gradient
        float normalized = juce::jlimit(0.0f, 1.0f, (db + 60.0f) / 60.0f);

        // Cyan (0xFF00FFFF) at low levels → Magenta (0xFFFF00FF) at high levels
        // Through blue (0xFF0080FF) in the middle
        if (normalized < 0.5f)
        {
            // Cyan to Blue: increase red channel slightly, keep full blue
            float t = normalized * 2.0f;
            return juce::Colour::fromFloatRGBA(t * 0.5f, 1.0f - t * 0.5f, 1.0f, 0.85f);
        }
        else
        {
            // Blue to Magenta: increase red, decrease green
            float t = (normalized - 0.5f) * 2.0f;
            return juce::Colour::fromFloatRGBA(0.5f + t * 0.5f, 0.5f - t * 0.5f, 1.0f, 0.85f);
        }
    }

    float currentPeakDb = -200.0f;
    float currentRmsDb = -200.0f;
    float peakHoldDb = -200.0f;
    int64_t peakHoldTime = 0;
    bool isSoloHighlighted = false;
    bool compact = false;  // drop frame + insets when squeezed (set by output layout)

    // Contribution mode state
    bool isContributionMode = false;
    float contributionDb = -200.0f;
};

/**
 * ThreadPerformanceBar
 * A small horizontal bar showing CPU usage percentage.
 */
class ThreadPerformanceBar : public juce::Component,
                             public juce::SettableTooltipClient
{
public:
    void setPerformance(float cpuPercent, float microseconds)
    {
        currentCpuPercent = cpuPercent;
        currentMicroseconds = microseconds;
        setTooltip(juce::String::formatted("%.1f%% | %.0f us", cpuPercent, microseconds));
        repaint();
    }

    /** GPU pipeline strip variant: percent-of-budget fill with a caller-built
        tooltip (setPerformance's default tooltip is CPU-thread-shaped). */
    void setPercent(float percentOfBudget, const juce::String& tooltipText)
    {
        currentCpuPercent = percentOfBudget;
        currentMicroseconds = 0.0f;
        setTooltip(tooltipText);
        repaint();
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().reduced(1);

        // Background
        g.setColour(juce::Colour(0xFF303030));  // Dark grey - visible against black background
        g.fillRoundedRectangle(bounds.toFloat(), 2.0f);

        // CPU bar
        float normalized = juce::jlimit(0.0f, 1.0f, currentCpuPercent / 100.0f);
        int barWidth = static_cast<int>(normalized * bounds.getWidth());
        if (barWidth > 0)
        {
            auto barRect = bounds.removeFromLeft(barWidth);
            g.setColour(getCpuColor(currentCpuPercent));
            g.fillRoundedRectangle(barRect.toFloat(), 2.0f);
        }
    }

private:
    static juce::Colour getCpuColor(float percent)
    {
        if (percent < 50.0f)
            return juce::Colours::green;
        else if (percent < 80.0f)
            return juce::Colours::yellow;
        else
            return juce::Colours::red;
    }

    float currentCpuPercent = 0.0f;
    float currentMicroseconds = 0.0f;
};

/**
 * LevelMeterWindowContent
 * Main content showing input/output meters with thread performance.
 */
class LevelMeterWindowContent : public juce::Component,
                                 private juce::Timer
{
public:
    LevelMeterWindowContent(LevelMeteringManager& manager, WFSValueTreeState& vts,
                            WFSCalculationEngine* calcEngine = nullptr)
        : levelManager(manager), valueTreeState(vts), calculationEngine(calcEngine)
    {
        // Input section label
        addAndMakeVisible(inputsLabel);
        inputsLabel.setText(LOC("levelMeter.inputs"), juce::dontSendNotification);
        inputsLabel.setFont(juce::FontOptions().withHeight(14.0f).withStyle("Bold"));

        // Output section label
        addAndMakeVisible(outputsLabel);
        outputsLabel.setText(LOC("levelMeter.outputs"), juce::dontSendNotification);
        outputsLabel.setFont(juce::FontOptions().withHeight(14.0f).withStyle("Bold"));

        // Input meters live inside a horizontally-scrollable viewport so large
        // input counts stay usable without squashing the meters. Outputs are
        // laid out to always fit (padding shrinks first, then meter width).
        inputViewport.setViewedComponent(&inputMetersHolder, false);
        inputViewport.setScrollBarsShown(false, true);  // vertical off, horizontal on
        addAndMakeVisible(inputViewport);

        // Create meters
        rebuildMeters();

        // Clear Solo button (for binaural solo)
        addAndMakeVisible(clearSoloButton);
        clearSoloButton.setButtonText(LOC("levelMeter.buttons.clearSolo"));
        clearSoloButton.setTooltip(LOC("levelMeter.tooltips.clearSolo"));
        clearSoloButton.onClick = [this]() {
            valueTreeState.clearAllSoloStates();
            updateSoloButtonStates();
        };

        // Solo mode toggle button (Single/Multi)
        addAndMakeVisible(soloModeButton);
        updateSoloModeButtonText();
        soloModeButton.setTooltip(LOC("levelMeter.tooltips.soloMode"));
        soloModeButton.onClick = [this]() {
            toggleSoloMode();
        };

        // GPU pipeline strip (GPU host-path optimization M0): four
        // percent-of-budget bars (WFS pump | Reverb pump | Feed | Engine) plus
        // an underruns/depth/latency status line. Hidden until a native GPU
        // algorithm is current (see timerCallback).
        {
            juce::Label* stripLabels[] = { &gpuWfsLabel, &gpuRevLabel, &gpuFeedLabel, &gpuEngineLabel };
            const char* stripKeys[] = { "levelMeter.gpuStrip.wfsPump", "levelMeter.gpuStrip.reverbPump",
                                        "levelMeter.gpuStrip.feed", "levelMeter.gpuStrip.engine" };
            for (int i = 0; i < 4; ++i)
            {
                stripLabels[i]->setText(LOC(stripKeys[i]), juce::dontSendNotification);
                stripLabels[i]->setJustificationType(juce::Justification::centredRight);
                stripLabels[i]->setFont(juce::FontOptions().withHeight(10.0f));
                addChildComponent(stripLabels[i]);
            }
            addChildComponent(gpuWfsBar);
            addChildComponent(gpuRevBar);
            addChildComponent(gpuFeedBar);
            addChildComponent(gpuEngineBar);

            gpuStripStatus.setJustificationType(juce::Justification::centredLeft);
            gpuStripStatus.setFont(juce::FontOptions().withHeight(10.0f));
            addChildComponent(gpuStripStatus);
        }

        // The effects engine's duty, one percent-of-budget bar in the controls
        // row, beside (and independent of) the GPU strip. Hidden while the
        // session has no effects channels (see timerCallback).
        effectsEngineLabel.setText(LOC("levelMeter.effects.engine"), juce::dontSendNotification);
        effectsEngineLabel.setJustificationType(juce::Justification::centredRight);
        effectsEngineLabel.setFont(juce::FontOptions().withHeight(10.0f));
        addChildComponent(effectsEngineLabel);
        addChildComponent(effectsEngineBar);

        // Initialize button states
        updateSoloButtonStates();
        updateSoloButtonColors();

        startTimerHz(20);  // 20 Hz update rate
    }

    ~LevelMeterWindowContent() override
    {
        stopTimer();
    }

    void paint(juce::Graphics& g) override
    {
        g.fillAll(ColorScheme::get().background);

        // Draw section separators
        auto bounds = getLocalBounds();
        int sectionY = bounds.getHeight() / 2;

        g.setColour(ColorScheme::get().textSecondary.withAlpha(0.3f));
        g.drawLine(10.0f, static_cast<float>(sectionY),
                   static_cast<float>(bounds.getWidth() - 10), static_cast<float>(sectionY), 1.0f);
    }

    void resized() override
    {
        float ls = static_cast<float>(getHeight()) / 500.0f;
        auto sc = [ls](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * ls)); };

        auto bounds = getLocalBounds().reduced(sc(10));
        int controlHeight = sc(30);

        // Bottom controls (clear solo button, solo mode toggle)
        auto controlsArea = bounds.removeFromBottom(controlHeight);
        clearSoloButton.setBounds(controlsArea.removeFromLeft(sc(100)));
        controlsArea.removeFromLeft(sc(10));  // Spacing
        soloModeButton.setBounds(controlsArea.removeFromLeft(sc(100)));

        bounds.removeFromBottom(sc(10));  // Spacing

        // GPU pipeline strip: shares the controls row, to the RIGHT of the
        // buttons. It deliberately carves nothing off `bounds` — when it had its
        // own row above the controls, appearing/disappearing resized the meter
        // areas under a separator that paint() draws at a FIXED getHeight()/2,
        // so the output meters rode up over the line.
        // The effects engine cell takes the right end of the controls row, so
        // the GPU strip (which spends what is left) never overlaps it.
        if (effectsStripVisible)
        {
            auto cell = controlsArea.removeFromRight(sc(150)).withSizeKeepingCentre(sc(150), sc(14));
            effectsEngineLabel.setBounds(cell.removeFromLeft(sc(50)));
            effectsEngineBar.setBounds(cell.reduced(sc(2), 0));
        }

        if (levelManager.isGpuStripRelevant())
        {
            controlsArea.removeFromLeft(sc(10));  // Spacing after the buttons
            auto strip = controlsArea.withSizeKeepingCentre(controlsArea.getWidth(), sc(14));

            // The row is much narrower than the old full-width one, so the status
            // text yields to the bars rather than squeezing them: it only appears
            // once the four cells have their minimum, and is dropped entirely
            // below that (empty bounds draw nothing).
            const int statusW = juce::jmin(sc(230), juce::jmax(0, strip.getWidth() - sc(240)));
            gpuStripStatus.setBounds(statusW >= sc(80)
                                         ? strip.removeFromRight(statusW).reduced(sc(4), 0)
                                         : juce::Rectangle<int>());

            juce::Label* stripLabels[] = { &gpuWfsLabel, &gpuRevLabel, &gpuFeedLabel, &gpuEngineLabel };
            ThreadPerformanceBar* stripBars[] = { &gpuWfsBar, &gpuRevBar, &gpuFeedBar, &gpuEngineBar };
            const int cellW = strip.getWidth() / 4;
            for (int i = 0; i < 4; ++i)
            {
                auto cell = strip.removeFromLeft(cellW).reduced(sc(2), 0);
                stripLabels[i]->setBounds(cell.removeFromLeft(juce::jmin(sc(60), cell.getWidth() / 2)));
                stripBars[i]->setBounds(cell);
            }
        }

        // Split remaining area for inputs and outputs
        int halfHeight = bounds.getHeight() / 2;
        auto inputsArea = bounds.removeFromTop(halfHeight);
        bounds.removeFromTop(sc(5));  // Spacing
        auto outputsArea = bounds;

        // Input section (horizontally scrollable)
        inputsLabel.setBounds(inputsArea.removeFromTop(sc(20)));
        inputViewport.setBounds(inputsArea);
        layoutInputMeters(levelManager.getCurrentAlgorithm() == LevelMeteringManager::ProcessingAlgorithm::InputBuffer);

        // Output section
        outputsLabel.setBounds(outputsArea.removeFromTop(sc(20)));
        layoutMeters(outputsArea, outputMeters, outputLabels, outputPerfBars,
                    levelManager.getCurrentAlgorithm() == LevelMeteringManager::ProcessingAlgorithm::OutputBuffer);
    }

    /** The numbers of the channels in these places, which another show, or the
        same one in another order, may change with no count changing. */
    void showChannelNumbers()
    {
        for (int i = 0; i < inputLabels.size(); ++i)
            inputLabels[i]->setText(juce::String(valueTreeState.getInputChannelNumber(i)), juce::dontSendNotification);
        for (int i = 0; i < outputLabels.size(); ++i)
            outputLabels[i]->setText(juce::String(valueTreeState.getOutputChannelNumber(i)), juce::dontSendNotification);
        for (int i = 0; i < effectLabels.size(); ++i)      // two for each: what goes in, what comes back
            effectLabels[i]->setText(LOC(i % 2 == 0 ? "levelMeter.effects.feed" : "levelMeter.effects.return")
                                         .replace("{n}", juce::String(valueTreeState.getEffectChannelNumber(i / 2))), juce::dontSendNotification);
    }

    void rebuildMeters()
    {
        inputMeters.clear();
        inputLabels.clear();
        inputPerfBars.clear();
        inputSoloButtons.clear();
        outputMeters.clear();
        outputLabels.clear();
        outputPerfBars.clear();

        effectFeedMeters.clear();
        effectReturnMeters.clear();
        effectLabels.clear();

        int numInputs = levelManager.getNumInputChannels();
        int numOutputs = levelManager.getNumOutputChannels();
        const int numEffects = valueTreeState.getNumEffectChannels();

        // One feed / return pair per effect, after the inputs: what goes into
        // the chain and what comes back, as the engine measured them.
        for (int fx = 0; fx < numEffects; ++fx)
        {
            auto* feed = effectFeedMeters.add(new LevelMeterBar());
            inputMetersHolder.addAndMakeVisible(feed);
            auto* ret = effectReturnMeters.add(new LevelMeterBar());
            inputMetersHolder.addAndMakeVisible(ret);

            auto* feedLabel = effectLabels.add(new juce::Label());
            feedLabel->setText(LOC("levelMeter.effects.feed").replace("{n}", juce::String(valueTreeState.getEffectChannelNumber(fx))), juce::dontSendNotification);
            auto* retLabel = effectLabels.add(new juce::Label());
            retLabel->setText(LOC("levelMeter.effects.return").replace("{n}", juce::String(valueTreeState.getEffectChannelNumber(fx))), juce::dontSendNotification);
            for (auto* l : { feedLabel, retLabel })
            {
                l->setJustificationType(juce::Justification::centred);
                l->setFont(juce::FontOptions().withHeight(9.0f));
                l->setColour(juce::Label::textColourId, juce::Colour(0xFF26A69A));
                inputMetersHolder.addAndMakeVisible(l);
            }
        }

        for (int i = 0; i < numInputs; ++i)
        {
            auto* meter = inputMeters.add(new LevelMeterBar());
            inputMetersHolder.addAndMakeVisible(meter);

            auto* label = inputLabels.add(new juce::Label());
            // Meter rows are slots; the label shows the PERMANENT number
            label->setText(juce::String(valueTreeState.getInputChannelNumber(i)), juce::dontSendNotification);
            label->setJustificationType(juce::Justification::centred);
            label->setFont(juce::FontOptions().withHeight(10.0f));
            inputMetersHolder.addAndMakeVisible(label);

            auto* perfBar = inputPerfBars.add(new ThreadPerformanceBar());
            inputMetersHolder.addAndMakeVisible(perfBar);

            auto* soloBtn = inputSoloButtons.add(new juce::TextButton("S"));
            soloBtn->setClickingTogglesState(true);
            soloBtn->setColour(juce::TextButton::buttonOnColourId, juce::Colour(0xFFFFD700));  // Yellow background when on
            soloBtn->setColour(juce::TextButton::textColourOnId, juce::Colours::black);        // Black text when on
            soloBtn->setTooltip(LOC("levelMeter.tooltips.solo"));
            soloBtn->onClick = [this, i]() {
                bool newState = inputSoloButtons[i]->getToggleState();
                valueTreeState.setInputSoloed(i, newState);

                // In Single mode, also update Visual Solo (for map highlighting)
                if (valueTreeState.getBinauralSoloMode() == 0 && newState)
                {
                    levelManager.setVisualSoloInput(i);
                }
                else if (!newState && levelManager.getVisualSoloInput() == i)
                {
                    // Clearing solo also clears visual solo if it was this input
                    levelManager.setVisualSoloInput(-1);
                }

                updateSoloButtonStates();
            };
            inputMetersHolder.addAndMakeVisible(soloBtn);
        }

        for (int i = 0; i < numOutputs; ++i)
        {
            auto* meter = outputMeters.add(new LevelMeterBar());
            addAndMakeVisible(meter);

            auto* label = outputLabels.add(new juce::Label());
            label->setText(juce::String(valueTreeState.getOutputChannelNumber(i)), juce::dontSendNotification);
            label->setJustificationType(juce::Justification::centred);
            label->setFont(juce::FontOptions().withHeight(10.0f));
            addAndMakeVisible(label);

            auto* perfBar = outputPerfBars.add(new ThreadPerformanceBar());
            addAndMakeVisible(perfBar);
        }

        resized();
    }

private:
    void timerCallback() override
    {
        // Update input meters
        for (int i = 0; i < inputMeters.size(); ++i)
        {
            auto level = levelManager.getInputLevel(i);
            inputMeters[i]->setLevel(level.peakDb, level.rmsDb);
        }

        // The effects: their feed / return pairs, and the engine bar
        for (int fx = 0; fx < effectFeedMeters.size(); ++fx)
        {
            const auto feed = levelManager.getEffectLevel(fx);
            const auto ret = levelManager.getEffectReturnLevel(fx);
            effectFeedMeters[fx]->setLevel(feed.peakDb, feed.rmsDb);
            effectReturnMeters[fx]->setLevel(ret.peakDb, ret.rmsDb);
        }
        {
            const bool relevant = effectFeedMeters.size() > 0;
            if (relevant != effectsStripVisible)
            {
                effectsStripVisible = relevant;
                effectsEngineLabel.setVisible(relevant);
                effectsEngineBar.setVisible(relevant);
                resized();
            }
            if (relevant)
            {
                const auto s = levelManager.getEffectsStats();
                if (s.live)
                    effectsEngineBar.setPercent(s.pct,
                        LOC("levelMeter.effects.tooltip")
                            .replace("{last}", juce::String(s.lastMs, 2))
                            .replace("{budget}", juce::String(s.budgetMs, 2))
                            .replace("{peak}", juce::String(s.uiPeakMs, 2))
                            .replace("{batches}", juce::String(s.batchesPerWake)));
                else
                    effectsEngineBar.setPercent(0.0f, LOC("levelMeter.gpuStrip.inactive"));
            }
        }

        // Update output meters
        // Solo highlighting and contribution mode
        // Cleared on another tab, by an undo or by Clear Solo, it is soloed no more
        int soloInput = levelManager.getVisualSoloInput();
        if (soloInput >= 0 && ! valueTreeState.isInputSoloed(soloInput))
        {
            levelManager.setVisualSoloInput(-1);
            soloInput = -1;
        }
        bool isSingleMode = (valueTreeState.getBinauralSoloMode() == 0);
        int numSoloed = valueTreeState.getNumSoloedInputs();

        // Contribution mode: single mode with solo OR exactly one input soloed
        bool showContribution = calculationEngine != nullptr &&
                                ((isSingleMode && soloInput >= 0) || numSoloed == 1);

        // If exactly one soloed but not in single mode, find which one
        int contributionInput = soloInput;
        if (showContribution && contributionInput < 0 && numSoloed == 1)
        {
            for (int ch = 0; ch < valueTreeState.getNumInputChannels(); ++ch)
            {
                if (valueTreeState.isInputSoloed(ch))
                {
                    contributionInput = ch;
                    break;
                }
            }
        }

        for (int i = 0; i < outputMeters.size(); ++i)
        {
            auto level = levelManager.getOutputLevel(i);
            outputMeters[i]->setLevel(level.peakDb, level.rmsDb);

            if (showContribution && contributionInput >= 0)
            {
                // Get routing level from calculation engine
                float routingLevel = calculationEngine->getLevel(contributionInput, i);

                // Calculate contribution: input level + routing attenuation
                float contributionDb = levelManager.getInputContributionToOutput(
                    contributionInput, i, routingLevel);

                outputMeters[i]->setContributionMode(true);
                outputMeters[i]->setContributionLevel(contributionDb);
                outputMeters[i]->setSoloHighlight(false);  // Don't show yellow border in contribution mode
            }
            else
            {
                outputMeters[i]->setContributionMode(false);

                // Solo highlighting - only in Single mode (when not in contribution mode)
                bool highlight = false;
                if (isSingleMode && soloInput >= 0)
                {
                    highlight = level.peakDb > -60.0f;
                }
                outputMeters[i]->setSoloHighlight(highlight);
            }
        }

        // Update thread performance bars — or, in GPU mode, the GPU pipeline
        // strip that replaces them (the per-channel bars are meaningless with
        // a single pump thread; LevelMeteringManager clears them).
        // Two DIFFERENT questions, previously conflated into one:
        //   stripRelevant — is anything on a GPU (direct path, reverb, or both)?
        //                   Governs whether the strip has anything to show.
        //   gpuMode       — is the DIRECT path on a GPU? Only then are the
        //                   per-channel CPU thread bars meaningless.
        // GPU reverb with a CPU direct path is a normal configuration, and it
        // must show the strip while KEEPING the per-channel bars.
        const bool stripRelevant = levelManager.isGpuStripRelevant();
        const bool gpuMode = levelManager.isGpuAlgorithmCurrent();
        if (stripRelevant != gpuStripVisible)
        {
            gpuStripVisible = stripRelevant;
            for (auto* c : gpuStripComponents())
                c->setVisible(stripRelevant);
            resized();   // (re)place the strip within the controls row
        }
        if (stripRelevant)
            updateGpuStrip();

        if (gpuMode)
        {
            for (auto* bar : inputPerfBars)
                bar->setVisible(false);
            for (auto* bar : outputPerfBars)
                bar->setVisible(false);
        }
        else
        {
            bool isInputBuffer = (levelManager.getCurrentAlgorithm() ==
                                  LevelMeteringManager::ProcessingAlgorithm::InputBuffer);

            if (isInputBuffer)
            {
                for (int i = 0; i < inputPerfBars.size(); ++i)
                {
                    auto perf = levelManager.getThreadPerformance(i);
                    inputPerfBars[i]->setPerformance(perf.cpuPercent, perf.microsecondsPerBlock);
                    inputPerfBars[i]->setVisible(true);
                }
                for (auto* bar : outputPerfBars)
                    bar->setVisible(false);
            }
            else
            {
                for (int i = 0; i < outputPerfBars.size(); ++i)
                {
                    auto perf = levelManager.getThreadPerformance(i);
                    outputPerfBars[i]->setPerformance(perf.cpuPercent, perf.microsecondsPerBlock);
                    outputPerfBars[i]->setVisible(true);
                }
                for (auto* bar : inputPerfBars)
                    bar->setVisible(false);
            }
        }

        // Update solo button states and colors
        updateSoloButtonStates();
        updateSoloButtonColors();
        updateSoloModeButtonText();  // Keep in sync with changes from other tabs
    }

    //==========================================================================
    // GPU pipeline strip (see constructor / resized / timerCallback)
    //==========================================================================

    std::array<juce::Component*, 9> gpuStripComponents()
    {
        return { &gpuWfsLabel, &gpuWfsBar, &gpuRevLabel, &gpuRevBar,
                 &gpuFeedLabel, &gpuFeedBar, &gpuEngineLabel, &gpuEngineBar,
                 &gpuStripStatus };
    }

    void updateGpuStrip()
    {
        const auto s = levelManager.getGpuPipelineStats();

        auto pctOf = [](float lastMs, float budgetMs)
        {
            return budgetMs > 0.0f ? 100.0f * lastMs / budgetMs : 0.0f;
        };
        auto tooltip = [](float lastMs, float budgetMs, float peakMs,
                          juce::uint32 underruns, bool showUnderruns)
        {
            juce::String t = LOC(showUnderruns ? "levelMeter.gpuStrip.tooltip"
                                               : "levelMeter.gpuStrip.tooltipNoUnderruns")
                                 .replace("{last}", juce::String(lastMs, 2))
                                 .replace("{budget}", juce::String(budgetMs, 2))
                                 .replace("{peak}", juce::String(peakMs, 2));
            if (showUnderruns)
                t = t.replace("{under}", juce::String(underruns));
            return t;
        };
        const juce::String inactive = LOC("levelMeter.gpuStrip.inactive");

        if (s.wfsLive)
            gpuWfsBar.setPercent(pctOf(s.wfsLastMs, s.wfsBudgetMs),
                                 tooltip(s.wfsLastMs, s.wfsBudgetMs, s.wfsUiPeakMs, s.wfsUnderruns, true));
        else
            gpuWfsBar.setPercent(0.0f, inactive);

        if (s.revLive)
            gpuRevBar.setPercent(pctOf(s.revLastMs, s.revBudgetMs),
                                 tooltip(s.revLastMs, s.revBudgetMs, s.revUiPeakMs, s.revUnderruns, true));
        else
            gpuRevBar.setPercent(0.0f, inactive);

        if (s.feedLive)
            gpuFeedBar.setPercent(s.feedPct,
                                  tooltip(s.feedLastMs, s.feedBudgetMs, s.feedUiPeakMs, 0, false));
        else
            gpuFeedBar.setPercent(0.0f, inactive);

        if (s.engineLive)
            gpuEngineBar.setPercent(s.enginePct,
                                    tooltip(s.engineLastMs, s.engineBudgetMs, s.engineUiPeakMs, 0, false));
        else
            gpuEngineBar.setPercent(0.0f, inactive);

        const juce::String dash("-");
        gpuStripStatus.setText(
            LOC("levelMeter.gpuStrip.status")
                .replace("{wu}", s.wfsLive ? juce::String(s.wfsUnderruns) : dash)
                .replace("{ru}", s.revLive ? juce::String(s.revUnderruns) : dash)
                .replace("{wd}", s.wfsLive ? juce::String(s.wfsDepthBlocks) : dash)
                .replace("{rd}", s.revLive ? juce::String(s.revDepthBlocks) : dash)
                .replace("{wl}", s.wfsLive ? juce::String(s.wfsLatencyMs, 1) : dash)
                .replace("{rl}", s.revLive ? juce::String(s.revLatencyMs, 1) : dash),
            juce::dontSendNotification);
    }

    void layoutInputMeters(bool showPerfBars)
    {
        if (inputMeters.isEmpty())
        {
            inputMetersHolder.setSize(0, 0);
            return;
        }

        float ls = static_cast<float>(getHeight()) / 500.0f;
        auto sc = [ls](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * ls)); };

        auto viewArea = inputViewport.getLocalBounds();
        int numMeters = inputMeters.size();
        const int numEffectMeters = effectFeedMeters.size() * 2;

        // Inputs keep their preferred meter width; the row scrolls horizontally
        // when the total exceeds the viewport. The effect pairs follow after a
        // gap the width of one meter.
        int meterWidth = sc(30);
        int spacing = sc(4);
        int contentWidth = spacing + numMeters * (meterWidth + spacing)
                         + (numEffectMeters > 0 ? meterWidth + numEffectMeters * (meterWidth + spacing) : 0);

        bool needsScroll = contentWidth > viewArea.getWidth();
        int holderW = juce::jmax(contentWidth, viewArea.getWidth());
        int holderH = viewArea.getHeight() - (needsScroll ? inputViewport.getScrollBarThickness() : 0);
        inputMetersHolder.setSize(holderW, holderH);

        int labelHeight = sc(15);
        int soloButtonHeight = sc(18);
        int perfBarHeight = showPerfBars ? sc(10) : 0;
        int meterHeight = holderH - labelHeight - soloButtonHeight - perfBarHeight - sc(8);

        int x = spacing;
        for (int i = 0; i < numMeters; ++i)
        {
            int y = 0;
            inputMeters[i]->setBounds(x, y, meterWidth, meterHeight);
            y += meterHeight + 2;
            inputLabels[i]->setBounds(x, y, meterWidth, labelHeight);
            y += labelHeight + 2;
            inputSoloButtons[i]->setBounds(x, y, meterWidth, soloButtonHeight);
            y += soloButtonHeight + 2;

            if (showPerfBars && i < inputPerfBars.size())
            {
                inputPerfBars[i]->setBounds(x, y, meterWidth, perfBarHeight);
            }

            x += meterWidth + spacing;
        }

        if (numEffectMeters > 0)
            x += meterWidth;   // the gap between the inputs and the effects

        for (int fx = 0; fx < effectFeedMeters.size(); ++fx)
        {
            LevelMeterBar* pair[] = { effectFeedMeters[fx], effectReturnMeters[fx] };
            for (int k = 0; k < 2; ++k)
            {
                pair[k]->setBounds(x, 0, meterWidth, meterHeight);
                effectLabels[fx * 2 + k]->setBounds(x, meterHeight + 2, meterWidth, labelHeight);
                x += meterWidth + spacing;
            }
        }
    }

    void layoutMeters(juce::Rectangle<int>& area,
                      juce::OwnedArray<LevelMeterBar>& meters,
                      juce::OwnedArray<juce::Label>& labels,
                      juce::OwnedArray<ThreadPerformanceBar>& perfBars,
                      bool showPerfBars)
    {
        if (meters.isEmpty())
            return;

        float ls = static_cast<float>(getHeight()) / 500.0f;
        auto sc = [ls](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * ls)); };

        int numMeters = meters.size();

        // Outputs always fit (no horizontal scroll). The width budget is spent in
        // stages as the channel count grows:
        //   1. shrink the inter-meter padding (meters stay at preferred width)
        //   2. shrink the meter width (padding pinned at the minimum)
        //   3. once a meter is too narrow for its frame to read, drop the
        //      contribution/solo frame (setCompact) so the bar reclaims the border
        //      inset and looks a bit larger again
        //   4. keep shrinking the (now frameless) meter width
        const int preferredWidth = sc(30);
        const int minSpacing = juce::jmax(2, sc(2));
        const int frameThreshold = sc(16);  // below this meter width the frame is dropped

        int spc = (area.getWidth() - numMeters * preferredWidth) / (numMeters + 1);
        int meterWidth, spacing;
        if (spc >= minSpacing)
        {
            // Stage 1: room to spare at preferred width -> distribute it as padding.
            meterWidth = preferredWidth;
            spacing = spc;
        }
        else
        {
            // Stage 2/4: padding pinned at minimum, shrink the meter width.
            spacing = minSpacing;
            meterWidth = juce::jmax(sc(5), (area.getWidth() - (numMeters + 1) * minSpacing) / numMeters);
        }

        // Stage 3: drop the frame once a meter is too narrow to wear one.
        const bool compact = (meterWidth < frameThreshold);

        int x = area.getX() + spacing;
        int baseY = area.getY();
        int labelHeight = sc(15);
        int perfBarHeight = showPerfBars ? sc(10) : 0;
        int meterHeight = area.getHeight() - labelHeight - perfBarHeight - sc(5);

        for (int i = 0; i < numMeters; ++i)
        {
            meters[i]->setCompact(compact);
            meters[i]->setBounds(x, baseY, meterWidth, meterHeight);
            labels[i]->setBounds(x, baseY + meterHeight + 2, meterWidth, labelHeight);

            if (showPerfBars && i < perfBars.size())
            {
                perfBars[i]->setBounds(x, baseY + meterHeight + labelHeight + 3, meterWidth, perfBarHeight);
            }

            x += meterWidth + spacing;
        }
    }

    void updateSoloButtonStates()
    {
        bool anySoloed = false;
        for (int i = 0; i < inputSoloButtons.size(); ++i)
        {
            bool isSoloed = valueTreeState.isInputSoloed(i);
            inputSoloButtons[i]->setToggleState(isSoloed, juce::dontSendNotification);
            if (isSoloed) anySoloed = true;
        }

        // Dim Clear Solo button when no solos are engaged
        auto disabledColour = ColorScheme::get().textDisabled;
        auto enabledColour = ColorScheme::get().textPrimary;
        clearSoloButton.setColour(juce::TextButton::textColourOffId, anySoloed ? enabledColour : disabledColour);
        clearSoloButton.setColour(juce::TextButton::textColourOnId, anySoloed ? enabledColour : disabledColour);
    }

    void updateSoloButtonColors()
    {
        // Yellow in Single mode, Orange in Multi mode
        bool isMultiMode = (valueTreeState.getBinauralSoloMode() == 1);
        juce::Colour buttonOnColour = isMultiMode ? juce::Colour(0xFFFF8C00) : juce::Colour(0xFFFFD700);  // Orange vs Yellow

        for (auto* btn : inputSoloButtons)
        {
            btn->setColour(juce::TextButton::buttonOnColourId, buttonOnColour);
            btn->setColour(juce::TextButton::textColourOnId, juce::Colours::black);
        }
    }

    void toggleSoloMode()
    {
        int currentMode = valueTreeState.getBinauralSoloMode();
        int newMode = (currentMode == 0) ? 1 : 0;  // Toggle between Single (0) and Multi (1)
        valueTreeState.setBinauralSoloMode(newMode);
        updateSoloModeButtonText();
        updateSoloButtonColors();
    }

    void updateSoloModeButtonText()
    {
        int mode = valueTreeState.getBinauralSoloMode();
        if (mode == 0)
            soloModeButton.setButtonText(LOC("levelMeter.buttons.soloModeSingle"));
        else
            soloModeButton.setButtonText(LOC("levelMeter.buttons.soloModeMulti"));
    }

    LevelMeteringManager& levelManager;
    WFSValueTreeState& valueTreeState;
    WFSCalculationEngine* calculationEngine = nullptr;

    juce::Label inputsLabel;
    juce::Label outputsLabel;

    // Inputs scroll horizontally inside this viewport (meters live in the holder).
    juce::Viewport inputViewport;
    juce::Component inputMetersHolder;

    juce::OwnedArray<LevelMeterBar> inputMeters;
    juce::OwnedArray<juce::Label> inputLabels;
    juce::OwnedArray<ThreadPerformanceBar> inputPerfBars;
    juce::OwnedArray<juce::TextButton> inputSoloButtons;

    juce::OwnedArray<LevelMeterBar> outputMeters;
    juce::OwnedArray<juce::Label> outputLabels;
    juce::OwnedArray<ThreadPerformanceBar> outputPerfBars;

    juce::TextButton clearSoloButton;
    juce::TextButton soloModeButton;

    // GPU pipeline strip (visible only when a native GPU algorithm is current)
    juce::Label gpuWfsLabel, gpuRevLabel, gpuFeedLabel, gpuEngineLabel;
    ThreadPerformanceBar gpuWfsBar, gpuRevBar, gpuFeedBar, gpuEngineBar;
    juce::Label gpuStripStatus;
    bool gpuStripVisible = false;

    // The effects: a feed / return pair per channel in the sources row, and
    // the engine's duty in the controls row (visible only with effects channels)
    juce::OwnedArray<LevelMeterBar> effectFeedMeters, effectReturnMeters;
    juce::OwnedArray<juce::Label> effectLabels;
    juce::Label effectsEngineLabel;
    ThreadPerformanceBar effectsEngineBar;
    bool effectsStripVisible = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LevelMeterWindowContent)
};

/**
 * LevelMeterWindow
 * Floating window for monitoring audio levels and thread performance.
 */
class LevelMeterWindow : public juce::DocumentWindow,
                         public ColorScheme::Manager::Listener
{
public:
    LevelMeterWindow(LevelMeteringManager& manager, WFSValueTreeState& vts,
                     WFSCalculationEngine* calcEngine = nullptr)
        : DocumentWindow(LOC("levelMeter.windowTitle"),
                         ColorScheme::get().background,
                         DocumentWindow::allButtons),
          levelManager(manager), valueTreeState(vts), calculationEngine(calcEngine)
    {
        setUsingNativeTitleBar(true);
        setResizable(true, true);

        content = std::make_unique<LevelMeterWindowContent>(manager, vts, calcEngine);
        content->setName(LOC("levelMeter.windowTitle"));
        setContentOwned(content.get(), false);

        // Window size — scale with display resolution
        auto& displays = juce::Desktop::getInstance().getDisplays();
        const auto* displayPtr = displays.getPrimaryDisplay();
        juce::Rectangle<int> userArea = (displayPtr != nullptr && !displayPtr->userBounds.isEmpty())
            ? displayPtr->userBounds.toNearestInt()
            : displays.getTotalBounds(true);

        float ds = static_cast<float>(userArea.getHeight()) / 1080.0f;
        auto dsc = [ds](int ref) { return juce::jmax(static_cast<int>(ref * 0.65f), static_cast<int>(ref * ds)); };

        // First-open width scales with channel count so large rigs show more
        // meters at once, but never exceeds 80% of the screen. Low channel
        // counts keep the classic ~800px width. The window stays resizable.
        const int nMax = juce::jmax(manager.getNumInputChannels(), manager.getNumOutputChannels());
        const int desiredWidth = juce::jmax(dsc(800), dsc(60) + nMax * dsc(34));
        const int maxWidth     = juce::jmax(dsc(800), static_cast<int>(0.8 * userArea.getWidth()));
        const int preferredWidth = juce::jmin(desiredWidth, maxWidth);
        const int preferredHeight = dsc(500);

        const int margin = 40;
        const int windowWidth = juce::jmin(preferredWidth, userArea.getWidth() - margin);
        const int windowHeight = juce::jmin(preferredHeight, userArea.getHeight() - margin);

        setResizeLimits(dsc(400), dsc(300), userArea.getWidth(), userArea.getHeight());

        WindowUtils::centreWithSize (*this, windowWidth, windowHeight);
        ScreenShareRendering::apply(*this);
        setVisible(true);
        WindowUtils::enableDarkTitleBar(this);
        WindowUtils::enableRawMultiTouch(this);

        ColorScheme::Manager::getInstance().addListener(this);

        // Enable metering when window opens
        levelManager.setMeterWindowEnabled(true);
    }

    ~LevelMeterWindow() override
    {
        ColorScheme::Manager::getInstance().removeListener(this);
    }

    void moved() override
    {
        DocumentWindow::moved();
        WindowUtils::fitResizeLimitsToDisplay(*this);   // limits follow the display it is on
    }

    void closeButtonPressed() override
    {
        levelManager.setMeterWindowEnabled(false);
        setVisible(false);
    }

    void colorSchemeChanged() override
    {
        setBackgroundColour(ColorScheme::get().background);
        repaint();
    }

    void rebuildMeters()
    {
        if (content)
            content->rebuildMeters();
    }

    void showChannelNumbers()
    {
        if (content)
            content->showChannelNumbers();
    }

private:
    LevelMeteringManager& levelManager;
    WFSValueTreeState& valueTreeState;
    WFSCalculationEngine* calculationEngine = nullptr;
    std::unique_ptr<LevelMeterWindowContent> content;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(LevelMeterWindow)
};
