#include "TrackEditor.h"
#include "BinaryData.h"
#include "../../../spatcore/ui/TypedValue.h"

namespace wfs::plugin
{
    namespace
    {
        void styleSectionHeader (juce::Label& h)
        {
            h.setFont (juce::FontOptions (16.0f).withStyle ("Bold"));
            h.setColour (juce::Label::textColourId, juce::Colour (DarkPalette::textPrimary));
            h.setJustificationType (juce::Justification::centredLeft);
        }

        juce::String formatDecibels (float dB)
        {
            return juce::String (dB, 1) + " dB";
        }

        juce::String formatDegreesInt (float d)
        {
            return juce::String (static_cast<int> (std::round (d))) + juce::String (juce::CharPointer_UTF8 ("\xc2\xb0"));
        }
    }

    void TrackEditor::setupRowLabel (juce::Label& label, const juce::String& text)
    {
        label.setText (text, juce::dontSendNotification);
        label.setFont (juce::FontOptions (14.0f));
        label.setColour (juce::Label::textColourId, juce::Colour (DarkPalette::textSecondary));
        label.setJustificationType (juce::Justification::centredLeft);
        addAndMakeVisible (label);
    }

    void TrackEditor::setupValueLabel (juce::Label& label)
    {
        label.setFont (juce::FontOptions (14.0f));
        label.setColour (juce::Label::textColourId, juce::Colour (DarkPalette::textPrimary));
        label.setJustificationType (juce::Justification::centredRight);
        addAndMakeVisible (label);
    }

    TrackEditor::TrackEditor (TrackProcessor& p)
        : juce::AudioProcessorEditor (&p), processor (p)
    {
        setLookAndFeel (&lookAndFeel);
        logoImage = juce::ImageCache::getFromMemory (BinaryData::WFSDIY_logo_png,
                                                     BinaryData::WFSDIY_logo_pngSize);
        setSize (500, kBaseHeight);

        // Title
        titleLabel.setText ("WFS-DIY Track", juce::dontSendNotification);
        titleLabel.setFont (juce::FontOptions (18.0f).withStyle ("Bold"));
        titleLabel.setColour (juce::Label::textColourId, juce::Colour (DarkPalette::textPrimary));
        addAndMakeVisible (titleLabel);

        variantLabel.setText (p.getVariant().coordinateTag.toUpperCase(), juce::dontSendNotification);
        variantLabel.setFont (juce::FontOptions (12.0f).withStyle ("Bold"));
        variantLabel.setColour (juce::Label::textColourId, juce::Colour (DarkPalette::accentBlueBright));
        variantLabel.setJustificationType (juce::Justification::centredRight);
        addAndMakeVisible (variantLabel);

        // Section headers
        for (auto* h : { &channelHeader, &stereoHeader, &positionHeader, &dirHeader, &lfoHeader })
        {
            styleSectionHeader (*h);
            addAndMakeVisible (*h);
        }

        // ── Channel ─────────────────────────────────────────────────────
        setupRowLabel (inputIdLabel, "Input ID");
        inputIdSlider.setSliderStyle (juce::Slider::IncDecButtons);
        inputIdSlider.setIncDecButtonsMode (juce::Slider::incDecButtonsDraggable_Vertical);
        inputIdSlider.setTextBoxStyle (juce::Slider::TextBoxLeft, false, 70, 26);
        inputIdSlider.setNumDecimalPlacesToDisplay (0);
        addAndMakeVisible (inputIdSlider);
        inputIdAttachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
            p.getState(), "inputId", inputIdSlider);

        channelInfoLabel.setJustificationType (juce::Justification::centredLeft);
        channelInfoLabel.setFont (juce::FontOptions (12.0f));
        addAndMakeVisible (channelInfoLabel);

        setupRowLabel (attenuationLabel, "Attenuation");
        setupValueLabel (attenuationValueLabel);
        attenuationSlider.setTrackColours (juce::Colour (DarkPalette::sliderTrackBg),
                                           juce::Colour (DarkPalette::accentBlueBright));
        addAndMakeVisible (attenuationSlider);
        if (auto* param = p.getState().getParameter ("attenuation"))
            attenuationAttachment = std::make_unique<WfsSliderNormalisedAttachment> (*param, attenuationSlider);

        // Attenuation Law — ComboBox (Log / 1/d) driving the two distance dials.
        setupRowLabel (attenuationLawLabel, "Attenuation Law");
        attenuationLawCombo.addItem ("Log",  1);
        attenuationLawCombo.addItem ("1/d",  2);
        addAndMakeVisible (attenuationLawCombo);
        attenuationLawAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ComboBoxAttachment> (
            p.getState(), "attenuationLaw", attenuationLawCombo);

        setupRowLabel   (distanceAttenuationLabel, "Distance Atten.");
        setupValueLabel (distanceAttenuationValueLabel);
        distanceAttenuationSlider.setTrackColours (juce::Colour (DarkPalette::sliderTrackBg),
                                                   juce::Colour (DarkPalette::accentBlueBright));
        addAndMakeVisible (distanceAttenuationSlider);
        if (auto* param = p.getState().getParameter ("distanceAttenuation"))
            distanceAttenuationAttachment = std::make_unique<WfsSliderNormalisedAttachment> (
                *param, distanceAttenuationSlider);

        setupRowLabel   (distanceRatioLabel, "Distance Ratio");
        setupValueLabel (distanceRatioValueLabel);
        distanceRatioSlider.setTrackColours (juce::Colour (DarkPalette::sliderTrackBg),
                                             juce::Colour (DarkPalette::accentBlueBright));
        addAndMakeVisible (distanceRatioSlider);
        if (auto* param = p.getState().getParameter ("distanceRatio"))
            distanceRatioAttachment = std::make_unique<WfsSliderNormalisedAttachment> (
                *param, distanceRatioSlider);

        // Listen on the law parameter to toggle visibility of the two dials.
        if (auto* law = p.getState().getParameter ("attenuationLaw"))
        {
            lawVisibilityAttachment = std::make_unique<juce::ParameterAttachment> (
                *law,
                [this] (float value)
                {
                    const bool isLog = value < 0.5f;
                    distanceAttenuationLabel.setVisible       (isLog);
                    distanceAttenuationSlider.setVisible      (isLog);
                    distanceAttenuationValueLabel.setVisible  (isLog);
                    distanceRatioLabel.setVisible             (! isLog);
                    distanceRatioSlider.setVisible            (! isLog);
                    distanceRatioValueLabel.setVisible        (! isLog);
                    resized();
                });
            lawVisibilityAttachment->sendInitialUpdate();
        }

        setupRowLabel   (commonAttenLabel, "Common Atten.");
        setupValueLabel (commonAttenValueLabel);
        commonAttenSlider.setTrackColours (juce::Colour (DarkPalette::sliderTrackBg),
                                           juce::Colour (DarkPalette::accentBlueBright));
        addAndMakeVisible (commonAttenSlider);
        if (auto* param = p.getState().getParameter ("commonAtten"))
            commonAttenAttachment = std::make_unique<WfsSliderNormalisedAttachment> (
                *param, commonAttenSlider);

        // ── Position ───────────────────────────────────────────────────
        if (p.getVariant().positionsWired)
        {
            for (size_t i = 0; i < 3; ++i)
            {
                auto& row = positionRows[i];
                auto& pos = p.getVariant().positions[i];
                setupRowLabel (row.label, pos.label);
                row.slider.setSliderStyle (juce::Slider::IncDecButtons);
                row.slider.setIncDecButtonsMode (juce::Slider::incDecButtonsDraggable_Vertical);
                row.slider.setTextBoxStyle (juce::Slider::TextBoxLeft, false, 90, 26);
                addAndMakeVisible (row.slider);
                // Text formatting lives on the parameter (see TrackProcessor::buildLayout),
                // because SliderParameterAttachment overrides slider-level text callbacks.
                // Likewise, the slider's NormalisableRange (including step interval)
                // is driven by the attachment from the parameter's own range.
                row.attachment = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment> (
                    p.getState(), pos.paramID, row.slider);
            }
        }
        else
        {
            positionsPlaceholder.setText ("Position parameters wired up in Phase 1",
                                          juce::dontSendNotification);
            positionsPlaceholder.setJustificationType (juce::Justification::centred);
            positionsPlaceholder.setColour (juce::Label::textColourId,
                                            juce::Colour (DarkPalette::textSecondary));
            addAndMakeVisible (positionsPlaceholder);
        }

        // ── Directivity ────────────────────────────────────────────────
        setupRowLabel    (directivityLabel, "Directivity");
        setupValueLabel  (directivityValueLabel);
        addAndMakeVisible (directivitySlider);
        if (auto* param = p.getState().getParameter ("directivity"))
            directivityAttachment = std::make_unique<WfsSliderNormalisedAttachment> (*param, directivitySlider);

        setupRowLabel   (rotationLabel, "Rotation");
        setupValueLabel (rotationValueLabel);
        addAndMakeVisible (rotationDial);
        if (auto* param = p.getState().getParameter ("rotation"))
            rotationAttachment = std::make_unique<WfsRotationDialAttachment> (*param, rotationDial);

        setupRowLabel   (tiltLabel, "Tilt");
        setupValueLabel (tiltValueLabel);
        addAndMakeVisible (tiltSlider);
        if (auto* param = p.getState().getParameter ("tilt"))
            tiltAttachment = std::make_unique<WfsSliderDirectAttachment> (*param, tiltSlider);

        setupRowLabel    (hfShelfLabel, "HF Shelf");
        setupValueLabel  (hfShelfValueLabel);
        hfShelfSlider.setTrackColours (juce::Colour (DarkPalette::sliderTrackBg),
                                       juce::Colour (DarkPalette::accentBlueBright));
        addAndMakeVisible (hfShelfSlider);
        if (auto* param = p.getState().getParameter ("hfShelf"))
            hfShelfAttachment = std::make_unique<WfsSliderNormalisedAttachment> (*param, hfShelfSlider);

        // ── Stereo Image ────────────────────────────────────────────────
        setupRowLabel   (stereoWidthLabel, "Width");
        setupValueLabel (stereoWidthValueLabel);
        stereoWidthSlider.setTrackColours (juce::Colour (DarkPalette::sliderTrackBg),
                                           juce::Colour (DarkPalette::accentBlueBright));
        addAndMakeVisible (stereoWidthSlider);
        if (auto* param = p.getState().getParameter ("stereoWidth"))
            stereoWidthAttachment = std::make_unique<WfsSliderNormalisedAttachment> (*param, stereoWidthSlider);

        setupRowLabel   (stereoAxisLabel, "Axis");
        setupValueLabel (stereoAxisValueLabel);
        addAndMakeVisible (stereoAxisDial);
        if (auto* param = p.getState().getParameter ("stereoAxisOffset"))
            stereoAxisAttachment = std::make_unique<WfsRotationDialAttachment> (*param, stereoAxisDial);

        // ── LFO ─────────────────────────────────────────────────────────
        setupRowLabel (lfoActiveLabel, "Active");
        lfoActiveButton.setButtonText ("");
        addAndMakeVisible (lfoActiveButton);
        lfoActiveAttachment = std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
            p.getState(), "lfoActive", lfoActiveButton);

        // Live value readouts — one ParameterAttachment per value label.
        auto wireValueLabel = [&] (const juce::String& paramId,
                                   juce::Label& valueLabel,
                                   std::function<juce::String (float)> formatter)
        {
            if (auto* prm = p.getState().getParameter (paramId))
            {
                auto* holder = valueLabelAttachments.add (
                    new juce::ParameterAttachment (
                        *prm,
                        [&valueLabel, formatter = std::move (formatter)] (float realValue)
                        {
                            valueLabel.setText (formatter (realValue), juce::dontSendNotification);
                        }));
                holder->sendInitialUpdate();
            }
        };

        wireValueLabel ("attenuation",         attenuationValueLabel,         formatDecibels);
        wireValueLabel ("directivity",         directivityValueLabel,         formatDegreesInt);
        wireValueLabel ("rotation",            rotationValueLabel,            formatDegreesInt);
        wireValueLabel ("tilt",                tiltValueLabel,                formatDegreesInt);
        wireValueLabel ("hfShelf",             hfShelfValueLabel,             formatDecibels);
        wireValueLabel ("distanceAttenuation", distanceAttenuationValueLabel,
                        [] (float v) { return juce::String (v, 2) + " dB/m"; });
        wireValueLabel ("distanceRatio",       distanceRatioValueLabel,
                        [] (float v) { return juce::String (v, 2) + " x"; });
        wireValueLabel ("commonAtten",         commonAttenValueLabel,
                        [] (float v) { return juce::String (juce::roundToInt (v)) + " %"; });
        wireValueLabel ("stereoWidth",         stereoWidthValueLabel,
                        [] (float v) { return juce::String (v, 2) + " m"; });
        wireValueLabel ("stereoAxisOffset",    stereoAxisValueLabel,          formatDegreesInt);

        // Make the value labels editable: double-click to type a value,
        // Enter to commit. Parses out any unit suffix (" dB", "°", etc.).
        auto wireEditable = [this] (juce::Label& label, const juce::String& paramID)
        {
            label.setEditable (false, true, false);
            label.setColour (juce::Label::backgroundWhenEditingColourId,
                             juce::Colour (DarkPalette::surfaceCard));
            label.setColour (juce::Label::textWhenEditingColourId,
                             juce::Colour (DarkPalette::textPrimary));
            label.setColour (juce::Label::outlineWhenEditingColourId,
                             juce::Colour (DarkPalette::accentBlueBright));
            label.onTextChange = [this, &label, paramID]
            {
                if (auto* param = processor.getState().getParameter (paramID))
                {
                    // Read as typed, like the app's value fields: a comma is a
                    // decimal point and a typed minus sign counts. Text with no
                    // number puts the current value back; it used to set 0 - an
                    // attenuation of 0 dB (re-audit F8).
                    const auto typed = spatcore::ui::typed::number (label.getText());
                    if (! typed)
                    {
                        param->sendValueChangedMessageToListeners (param->getValue());
                        return;
                    }
                    const float parsed = *typed;
                    const float norm   = juce::jlimit (0.0f, 1.0f,
                                                       param->convertTo0to1 (parsed));
                    param->beginChangeGesture();
                    param->setValueNotifyingHost (norm);
                    param->endChangeGesture();
                }
            };
        };
        wireEditable (attenuationValueLabel,         "attenuation");
        wireEditable (directivityValueLabel,         "directivity");
        wireEditable (rotationValueLabel,            "rotation");
        wireEditable (tiltValueLabel,                "tilt");
        wireEditable (hfShelfValueLabel,             "hfShelf");
        wireEditable (distanceAttenuationValueLabel, "distanceAttenuation");
        wireEditable (distanceRatioValueLabel,       "distanceRatio");
        wireEditable (commonAttenValueLabel,         "commonAtten");
        wireEditable (stereoWidthValueLabel,         "stereoWidth");
        wireEditable (stereoAxisValueLabel,          "stereoAxisOffset");

        buildLabel.setText ("Build: " + TrackProcessor::getBuildStamp(), juce::dontSendNotification);
        buildLabel.setFont (juce::FontOptions (11.0f));
        buildLabel.setColour (juce::Label::textColourId, juce::Colour (DarkPalette::textSecondary));
        addAndMakeVisible (buildLabel);

        statusLog = std::make_unique<StatusLogView> (p.getDiagnosticLog());
        addAndMakeVisible (*statusLog);

        processor.onChannelInfoChanged = [this] { refreshChannelInfo(); };
        refreshChannelInfo();
    }

    TrackEditor::~TrackEditor()
    {
        processor.onChannelInfoChanged = nullptr;
        setLookAndFeel (nullptr);
    }

    void TrackEditor::refreshChannelInfo()
    {
        // A Track from an old session counts from the other side than one inserted
        // today: say so where the angle is.
        for (size_t i = 0; i < positionRows.size(); ++i)
            if (processor.getVariant().positionsWired && juce::String (processor.getVariant().positions[i].paramID) == "positionTheta")
                positionRows[i].label.setText (juce::String (juce::CharPointer_UTF8 ("Theta, 0\xc2\xb0 "))
                                                   + (processor.isAzimuthZeroAudience() ? "audience" : "upstage"),
                                               juce::dontSendNotification);

        const auto presence = processor.getChannelPresence();
        const bool stereo   = processor.isChannelStereo();
        const auto name     = processor.getChannelName();
        const int  id       = processor.getInputId();

        // Same shape the app uses everywhere for a channel: number first, because
        // the number is the address; name quoted, because a default name carries a
        // per-type ordinal that is not the number.
        juce::String text;
        juce::Colour colour { DarkPalette::textSecondary };
        switch (presence)
        {
            case TrackProcessor::ChannelPresence::Present:
                text = "#" + juce::String (id);
                if (name.isNotEmpty())
                    text += " \"" + name + "\"";
                text += stereo ? " (stereo)" : " (mono)";
                colour = juce::Colour (DarkPalette::textSecondary);
                break;

            case TrackProcessor::ChannelPresence::Missing:
                // Channel numbers are permanent and deletions leave gaps, so a
                // number that names nothing is an ordinary state, not a typo. The
                // app drops writes to it silently; say so here instead.
                text = "#" + juce::String (id) + " - no such channel";
                colour = juce::Colour (DarkPalette::accentRed).brighter (0.6f);
                break;

            case TrackProcessor::ChannelPresence::Unknown:
            default:
                // Not connected, or connected and not yet told. Claiming the
                // channel is missing would be a guess.
                text = {};
                break;
        }
        channelInfoLabel.setText (text, juce::dontSendNotification);
        channelInfoLabel.setColour (juce::Label::textColourId, colour);

        // The stereo image exists only on a stereo channel, so on a mono one the
        // section is not merely disabled but absent — and the editor shrinks back,
        // rather than every mono user carrying 146 px of dead space. The outbound
        // guard in the processor is what actually protects a retyped channel; this
        // is only what the operator sees.
        const bool wantStereo = (presence == TrackProcessor::ChannelPresence::Present) && stereo;
        for (auto* c : { (juce::Component*) &stereoHeader,
                         (juce::Component*) &stereoWidthLabel,
                         (juce::Component*) &stereoWidthValueLabel,
                         (juce::Component*) &stereoWidthSlider,
                         (juce::Component*) &stereoAxisLabel,
                         (juce::Component*) &stereoAxisValueLabel,
                         (juce::Component*) &stereoAxisDial })
            c->setVisible (wantStereo);

        if (wantStereo != stereoSectionVisible)
        {
            stereoSectionVisible = wantStereo;
            setSize (getWidth(), kBaseHeight + (wantStereo ? kStereoSectionHeight : 0));
        }
        resized();
        repaint();
    }

    void TrackEditor::paint (juce::Graphics& g)
    {
        g.fillAll (juce::Colour (DarkPalette::background));

        // Separator under title
        g.setColour (juce::Colour (DarkPalette::chromeDivider));
        g.drawHorizontalLine (44, 14.0f, static_cast<float> (getWidth() - 14));

        // Separator under each visible section header
        auto drawHeaderDivider = [&] (const juce::Label& header)
        {
            if (! header.isVisible())
                return;
            const auto b = header.getBounds();
            g.drawHorizontalLine (b.getBottom() + 1,
                                  static_cast<float> (b.getX()),
                                  static_cast<float> (getWidth() - 14));
        };
        g.setColour (juce::Colour (DarkPalette::chromeDivider).withAlpha (0.5f));
        drawHeaderDivider (channelHeader);
        drawHeaderDivider (positionHeader);
        drawHeaderDivider (dirHeader);
        drawHeaderDivider (lfoHeader);

        // Logo bottom-right
        if (logoImage.isValid())
        {
            auto logoArea = getLocalBounds()
                                .removeFromBottom (52)
                                .removeFromRight (130)
                                .reduced (10, 6);
            g.setOpacity (0.85f);
            g.drawImageWithin (logoImage,
                               logoArea.getX(), logoArea.getY(),
                               logoArea.getWidth(), logoArea.getHeight(),
                               juce::RectanglePlacement::xRight | juce::RectanglePlacement::yBottom
                                 | juce::RectanglePlacement::onlyReduceInSize);
            g.setOpacity (1.0f);
        }
    }

    juce::Rectangle<int> TrackEditor::layoutSectionHeader (juce::Label& header, juce::Rectangle<int>& area)
    {
        auto headerArea = area.removeFromTop (24);
        header.setBounds (headerArea);
        area.removeFromTop (6);
        return headerArea;
    }

    void TrackEditor::resized()
    {
        auto area = getLocalBounds().reduced (14);
        area.removeFromBottom (52); // logo strip

        // Title row
        auto titleArea = area.removeFromTop (32);
        variantLabel.setBounds (titleArea.removeFromRight (140));
        titleLabel.setBounds   (titleArea);
        area.removeFromTop (8);

        const int rowHeight   = 30;
        const int rowSpacing  = 4;
        const int labelWidth  = 110;
        const int valueWidth  = 90;

        auto layoutLabelSliderValue = [&] (juce::Label& label,
                                           juce::Component& control,
                                           juce::Label& value)
        {
            auto r = area.removeFromTop (rowHeight);
            label.setBounds   (r.removeFromLeft  (labelWidth));
            value.setBounds   (r.removeFromRight (valueWidth));
            control.setBounds (r.reduced (2, 4));
            area.removeFromTop (rowSpacing);
        };

        auto layoutLabelControl = [&] (juce::Label& label, juce::Component& control, int heightOverride = 0)
        {
            auto r = area.removeFromTop (heightOverride > 0 ? heightOverride : rowHeight);
            label.setBounds   (r.removeFromLeft (labelWidth));
            control.setBounds (r.reduced (2, 2));
            area.removeFromTop (rowSpacing);
        };

        // ── Channel ───────────────────────────────
        layoutSectionHeader (channelHeader, area);
        layoutLabelControl        (inputIdLabel, inputIdSlider);
        {
            auto r = area.removeFromTop (24);
            r.removeFromLeft (labelWidth);
            channelInfoLabel.setBounds (r.reduced (2, 0));
            area.removeFromTop (4);
        }
        layoutLabelSliderValue    (attenuationLabel, attenuationSlider, attenuationValueLabel);
        layoutLabelControl        (attenuationLawLabel, attenuationLawCombo);
        if (distanceAttenuationSlider.isVisible())
            layoutLabelSliderValue (distanceAttenuationLabel,
                                    distanceAttenuationSlider,
                                    distanceAttenuationValueLabel);
        else
            layoutLabelSliderValue (distanceRatioLabel,
                                    distanceRatioSlider,
                                    distanceRatioValueLabel);
        layoutLabelSliderValue (commonAttenLabel, commonAttenSlider, commonAttenValueLabel);
        area.removeFromTop (6);

        // ── Stereo Image ──────────────────────────
        // Laid out only when the app says this channel is stereo; the editor is
        // sized to match, so the section costs a mono channel nothing.
        if (stereoSectionVisible)
        {
            layoutSectionHeader (stereoHeader, area);
            layoutLabelSliderValue (stereoWidthLabel, stereoWidthSlider, stereoWidthValueLabel);
            {
                auto r = area.removeFromTop (72);
                stereoAxisLabel.setBounds      (r.removeFromLeft  (labelWidth));
                stereoAxisValueLabel.setBounds (r.removeFromRight (valueWidth));
                stereoAxisDial.setBounds       (r.withSizeKeepingCentre (juce::jmin (r.getWidth(), 64), 64));
                area.removeFromTop (rowSpacing);
            }
            area.removeFromTop (6);
        }

        // ── Position ──────────────────────────────
        layoutSectionHeader (positionHeader, area);
        if (processor.getVariant().positionsWired)
        {
            for (auto& row : positionRows)
                layoutLabelControl (row.label, row.slider);
        }
        else
        {
            positionsPlaceholder.setBounds (area.removeFromTop (32));
        }
        area.removeFromTop (6);

        // ── Directivity ───────────────────────────
        layoutSectionHeader (dirHeader, area);
        layoutLabelSliderValue (directivityLabel, directivitySlider, directivityValueLabel);
        {
            // Rotation dial needs a taller row
            auto r = area.removeFromTop (72);
            rotationLabel.setBounds      (r.removeFromLeft  (labelWidth));
            rotationValueLabel.setBounds (r.removeFromRight (valueWidth));
            rotationDial.setBounds       (r.withSizeKeepingCentre (juce::jmin (r.getWidth(), 64), 64));
            area.removeFromTop (rowSpacing);
        }
        layoutLabelSliderValue (tiltLabel,    tiltSlider,    tiltValueLabel);
        layoutLabelSliderValue (hfShelfLabel, hfShelfSlider, hfShelfValueLabel);
        area.removeFromTop (6);

        // ── LFO ───────────────────────────────────
        layoutSectionHeader (lfoHeader, area);
        layoutLabelControl (lfoActiveLabel, lfoActiveButton);
        area.removeFromTop (8);

        if (statusLog != nullptr)
            statusLog->setBounds (area.removeFromTop (72));
        area.removeFromTop (4);
        buildLabel.setBounds (area.removeFromTop (16));
    }
}
