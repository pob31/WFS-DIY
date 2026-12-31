#include "OutputArrayHelperWindow.h"
#include "ColorScheme.h"
#include "WfsLookAndFeel.h"
#include "../Localization/LocalizationManager.h"
#include "../Parameters/WFSParameterDefaults.h"

//==============================================================================
// Preset configurations
//==============================================================================

const std::array<ArrayPresetConfig, 7> OutputArrayHelperContent::presetConfigs = {{
    // Near Field Array Straight
    {
        ArrayPresetType::NearFieldStraight,
        "Near Field Array Straight",
        true,   // supportsCenterSpacing
        true,   // supportsEndpoints
        false,  // supportsCurve
        false,  // supportsCircle
        false,  // supportsSurround
        true,   // lsAttenEnable
        true,   // frEnable (Floor Reflections)
        -0.4f,  // hfDamping
        2.0f,   // hParallax
        0.5f,   // vParallax
        100,    // distanceAttenPercent
        true,   // hasLowCut
        80,     // lowCutFreq
        false,  // hasHighCut
        300     // highCutFreq (unused)
    },
    // Near Field Array Curved
    {
        ArrayPresetType::NearFieldCurved,
        "Near Field Array Curved",
        false,  // supportsCenterSpacing
        true,   // supportsEndpoints
        true,   // supportsCurve
        false,  // supportsCircle
        false,  // supportsSurround
        true,   // lsAttenEnable
        true,   // frEnable (Floor Reflections)
        -0.4f,  // hfDamping
        2.0f,   // hParallax
        0.5f,   // vParallax
        100,    // distanceAttenPercent
        true,   // hasLowCut
        80,     // lowCutFreq
        false,  // hasHighCut
        300     // highCutFreq (unused)
    },
    // Main Flown Array Straight
    {
        ArrayPresetType::MainRoomStraight,
        "Main Flown Array Straight",
        true,   // supportsCenterSpacing
        true,   // supportsEndpoints
        false,  // supportsCurve
        false,  // supportsCircle
        false,  // supportsSurround
        false,  // lsAttenEnable
        false,  // frEnable (Floor Reflections)
        -0.2f,  // hfDamping
        10.0f,  // hParallax
        -4.0f,  // vParallax
        100,    // distanceAttenPercent
        false,  // hasLowCut
        80,     // lowCutFreq (unused)
        false,  // hasHighCut
        300     // highCutFreq (unused)
    },
    // Sub Bass
    {
        ArrayPresetType::SubBass,
        "Sub Bass",
        true,   // supportsCenterSpacing
        true,   // supportsEndpoints
        false,  // supportsCurve
        false,  // supportsCircle
        false,  // supportsSurround
        false,  // lsAttenEnable
        false,  // frEnable (Floor Reflections)
        0.0f,   // hfDamping
        0.0f,   // hParallax
        0.0f,   // vParallax
        50,     // distanceAttenPercent (50% for N<=2, adjusted dynamically)
        false,  // hasLowCut
        80,     // lowCutFreq (unused)
        true,   // hasHighCut
        300     // highCutFreq
    },
    // Surround
    {
        ArrayPresetType::Surround,
        "Surround",
        false,  // supportsCenterSpacing
        false,  // supportsEndpoints
        false,  // supportsCurve
        false,  // supportsCircle
        true,   // supportsSurround
        false,  // lsAttenEnable
        false,  // frEnable (Floor Reflections)
        -0.3f,  // hfDamping
        3.0f,   // hParallax
        -2.0f,  // vParallax
        100,    // distanceAttenPercent
        false,  // hasLowCut
        80,     // lowCutFreq (unused)
        false,  // hasHighCut
        300     // highCutFreq (unused)
    },
    // Delay Line
    {
        ArrayPresetType::DelayLine,
        "Delay Line",
        true,   // supportsCenterSpacing
        true,   // supportsEndpoints
        true,   // supportsCurve (sag, for curved installs)
        false,  // supportsCircle
        false,  // supportsSurround
        false,  // lsAttenEnable
        false,  // frEnable (Floor Reflections)
        -0.15f, // hfDamping
        3.0f,   // hParallax
        -2.0f,  // vParallax
        100,    // distanceAttenPercent
        false,  // hasLowCut
        80,     // lowCutFreq (unused)
        false,  // hasHighCut
        300     // highCutFreq (unused)
    },
    // Circle
    {
        ArrayPresetType::Circle,
        "Circle",
        false,  // supportsCenterSpacing
        false,  // supportsEndpoints
        false,  // supportsCurve
        true,   // supportsCircle
        false,  // supportsSurround
        false,  // lsAttenEnable
        false,  // frEnable (Floor Reflections)
        -0.3f,  // hfDamping
        0.0f,   // hParallax
        0.0f,   // vParallax
        100,    // distanceAttenPercent
        false,  // hasLowCut
        80,     // lowCutFreq (unused)
        false,  // hasHighCut
        300     // highCutFreq (unused)
    }
}};

//==============================================================================
// ArrayPreviewComponent
//==============================================================================

ArrayPreviewComponent::ArrayPreviewComponent(WfsParameters& params)
    : parameters(params)
{
    setOpaque(true);
}

void ArrayPreviewComponent::paint(juce::Graphics& g)
{
    auto bounds = getLocalBounds().toFloat();

    // Background - use theme color
    g.fillAll(ColorScheme::get().backgroundAlt);

    // Get stage shape and dimensions from parameters
    int stageShape = parameters.getConfigParam("stageShape").isVoid() ? 0 :
                     static_cast<int>(parameters.getConfigParam("stageShape"));
    float stageWidth = parameters.getConfigParam("stageWidth").isVoid() ? 20.0f :
                       static_cast<float>(parameters.getConfigParam("stageWidth"));
    float stageDepth = parameters.getConfigParam("stageDepth").isVoid() ? 15.0f :
                       static_cast<float>(parameters.getConfigParam("stageDepth"));
    float stageDiameter = parameters.getConfigParam("stageDiameter").isVoid() ? 20.0f :
                          static_cast<float>(parameters.getConfigParam("stageDiameter"));
    float originX = parameters.getConfigParam("originWidth").isVoid() ? 0.0f :
                    static_cast<float>(parameters.getConfigParam("originWidth"));
    float originY = parameters.getConfigParam("originDepth").isVoid() ? 0.0f :
                    static_cast<float>(parameters.getConfigParam("originDepth"));

    // Determine stage size based on shape
    // For cylinder/dome (shapes 1 and 2), use diameter for both dimensions
    bool isCircular = (stageShape != 0);
    float stageExtentX = isCircular ? stageDiameter : stageWidth;
    float stageExtentY = isCircular ? stageDiameter : stageDepth;

    // Calculate transform to fit the whole stage AND all speakers in view.
    // The stage box (in the raw stage coordinates used by stageToScreen) is
    // centred on (-originX, -originY); speakers may lie outside it, so fit the
    // union bounding box of both rather than the stage alone.
    float boxMinX = -stageExtentX / 2.0f - originX;
    float boxMaxX =  stageExtentX / 2.0f - originX;
    float boxMinY = -stageExtentY / 2.0f - originY;
    float boxMaxY =  stageExtentY / 2.0f - originY;
    for (const auto& pos : speakerPositions)
    {
        boxMinX = juce::jmin(boxMinX, pos.x);
        boxMaxX = juce::jmax(boxMaxX, pos.x);
        boxMinY = juce::jmin(boxMinY, pos.y);
        boxMaxY = juce::jmax(boxMaxY, pos.y);
    }

    const float padding = 20.0f;
    float viewWidth = bounds.getWidth() - padding * 2;
    float viewHeight = bounds.getHeight() - padding * 2;

    float contentWidth = juce::jmax(0.01f, boxMaxX - boxMinX);
    float contentHeight = juce::jmax(0.01f, boxMaxY - boxMinY);

    float scaleX = viewWidth / contentWidth;
    float scaleY = viewHeight / contentHeight;
    scale = juce::jmin(scaleX, scaleY);

    // Centre the content's bounding box in the view. stageToScreen maps
    // (x, y) -> (offsetX + x*scale, offsetY - y*scale), so solve for the offsets
    // that place the box centre at the view centre.
    float centreX = (boxMinX + boxMaxX) / 2.0f;
    float centreY = (boxMinY + boxMaxY) / 2.0f;
    offsetX = bounds.getCentreX() - centreX * scale;
    offsetY = bounds.getCentreY() + centreY * scale;

    // Draw stage bounds
    if (isCircular)
    {
        // Cylinder or Dome - draw circle
        float radius = stageDiameter / 2.0f;
        auto center = stageToScreen(-originX, -originY);
        float radiusPixels = radius * scale;

        g.setColour(ColorScheme::get().surfaceCard);
        g.fillEllipse(center.x - radiusPixels, center.y - radiusPixels,
                      radiusPixels * 2.0f, radiusPixels * 2.0f);
        g.setColour(ColorScheme::get().textPrimary.withAlpha(0.5f));
        g.drawEllipse(center.x - radiusPixels, center.y - radiusPixels,
                      radiusPixels * 2.0f, radiusPixels * 2.0f, 1.0f);
    }
    else
    {
        // Box - draw rectangle
        float halfWidth = stageWidth / 2.0f;
        float halfDepth = stageDepth / 2.0f;
        auto stageTopLeft = stageToScreen(-halfWidth - originX, halfDepth - originY);
        auto stageBottomRight = stageToScreen(halfWidth - originX, -halfDepth - originY);

        juce::Rectangle<float> stageRect(stageTopLeft.x, stageTopLeft.y,
                                          stageBottomRight.x - stageTopLeft.x,
                                          stageBottomRight.y - stageTopLeft.y);

        g.setColour(ColorScheme::get().surfaceCard);
        g.fillRect(stageRect);
        g.setColour(ColorScheme::get().textPrimary.withAlpha(0.5f));
        g.drawRect(stageRect, 1.0f);
    }

    // Draw grid lines (1m spacing)
    g.setColour(ColorScheme::get().chromeDivider);
    float halfExtentX = stageExtentX / 2.0f;
    float halfExtentY = stageExtentY / 2.0f;
    for (float x = -halfExtentX - originX; x <= halfExtentX - originX; x += 1.0f)
    {
        auto top = stageToScreen(x, halfExtentY - originY);
        auto bottom = stageToScreen(x, -halfExtentY - originY);
        g.drawLine(top.x, top.y, bottom.x, bottom.y, 0.5f);
    }
    for (float y = -halfExtentY - originY; y <= halfExtentY - originY; y += 1.0f)
    {
        auto left = stageToScreen(-halfExtentX - originX, y);
        auto right = stageToScreen(halfExtentX - originX, y);
        g.drawLine(left.x, left.y, right.x, right.y, 0.5f);
    }

    // Draw origin marker
    auto origin = stageToScreen(0, 0);
    g.setColour(ColorScheme::get().textPrimary);
    g.drawLine(origin.x - 10, origin.y, origin.x + 10, origin.y, 1.0f);
    g.drawLine(origin.x, origin.y - 10, origin.x, origin.y + 10, 1.0f);
    g.drawEllipse(origin.x - 5, origin.y - 5, 10, 10, 1.0f);

    // Draw calculated speaker positions
    const float ls = static_cast<float>(getHeight()) / 350.0f;  // preview scale factor
    const float speakerRadius = juce::jmax(4.0f, juce::jmin(10.0f, 8.0f * ls));
    const float arrowLength = juce::jmax(8.0f, juce::jmin(18.0f, 15.0f * ls));
    const bool isCirclePreset = (currentPreset == ArrayPresetType::Circle);

    for (size_t i = 0; i < speakerPositions.size(); ++i)
    {
        const auto& pos = speakerPositions[i];
        auto screenPos = stageToScreen(pos.x, pos.y);

        // Draw speaker circle
        g.setColour(ColorScheme::get().accentBlue);
        g.fillEllipse(screenPos.x - speakerRadius, screenPos.y - speakerRadius,
                      speakerRadius * 2, speakerRadius * 2);

        // Draw orientation arrow: 0°→down(audience), 90°→right, 180°→up(upstage)
        float angleRad = juce::degreesToRadians(pos.orientation);
        float arrowDx = std::sin(angleRad) * arrowLength;
        float arrowDy = std::cos(angleRad) * arrowLength;

        g.setColour(ColorScheme::get().textPrimary);
        g.drawArrow(juce::Line<float>(screenPos.x, screenPos.y,
                                       screenPos.x + arrowDx, screenPos.y + arrowDy),
                    2.0f, 6.0f, 6.0f);

        // Draw speaker number
        g.setColour(ColorScheme::get().textPrimary);
        g.setFont(juce::jmax(7.0f, 10.0f * ls));
        float labelW = juce::jmax(20.0f, 30.0f * ls);
        float labelH = juce::jmax(8.0f, 12.0f * ls);

        juce::Rectangle<float> labelRect;
        if (isCirclePreset)
        {
            // Place the number radially outside the ring so it clears the arrow,
            // the speaker icon and neighbouring speakers. A circle array's
            // orientation is exactly radial, so the outward direction is the arrow
            // direction (facing outward) or its opposite (facing inward).
            float radialSign = circleFacingInward ? -1.0f : 1.0f;
            float outwardX = radialSign * std::sin(angleRad);
            float outwardY = radialSign * std::cos(angleRad);
            float labelDist = speakerRadius + arrowLength + labelH * 0.5f + 4.0f * ls;
            float labelCx = screenPos.x + outwardX * labelDist;
            float labelCy = screenPos.y + outwardY * labelDist;
            labelRect = juce::Rectangle<float>(labelCx - labelW / 2, labelCy - labelH / 2, labelW, labelH);
        }
        else
        {
            labelRect = juce::Rectangle<float>(screenPos.x - labelW / 2,
                                               screenPos.y - speakerRadius - labelH - 3.0f * ls,
                                               labelW, labelH);
        }
        g.drawText(juce::String(i + 1), labelRect, juce::Justification::centred);
    }

    // Draw "Audience" label(s) based on stage shape and preset
    g.setColour(ColorScheme::get().textSecondary);
    g.setFont(juce::jmax(8.0f, 12.0f * ls));

    // isCircular and isCirclePreset already defined above
    if (isCirclePreset)
    {
        // Derive the ring centre and radius in screen space from the speakers
        // themselves, so the labels track the actual array even when its centre is
        // offset from the stage origin. Fall back to the stage centre if empty.
        juce::Point<float> ringCentre = stageToScreen(-originX, -originY);
        float ringRadius = (circleRadius > 0 ? circleRadius : 5.0f) * scale;
        if (!speakerPositions.empty())
        {
            ringCentre = { 0.0f, 0.0f };
            for (const auto& p : speakerPositions)
                ringCentre += stageToScreen(p.x, p.y);
            ringCentre /= static_cast<float>(speakerPositions.size());

            ringRadius = 0.0f;
            for (const auto& p : speakerPositions)
                ringRadius = juce::jmax(ringRadius, ringCentre.getDistanceFrom(stageToScreen(p.x, p.y)));
        }

        const float audLabelH = juce::jmax(12.0f, 16.0f * ls);

        if (circleFacingInward)
        {
            // Facing inward: audience sits at the centre (origin) of the ring
            g.drawText(LOC("arrayHelper.preview.audience"),
                       juce::Rectangle<float>(ringCentre.x - 40, ringCentre.y - audLabelH / 2, 80, audLabelH),
                       juce::Justification::centred);
        }
        else
        {
            // Facing outward: audience surrounds the ring — place the labels well
            // outside it, clear of the number ring drawn around the speakers.
            float labelOffset = ringRadius + speakerRadius + arrowLength + audLabelH * 1.5f + 6.0f * ls;
            g.drawText(LOC("arrayHelper.preview.audience"),
                       juce::Rectangle<float>(ringCentre.x - 40, ringCentre.y - labelOffset - audLabelH / 2, 80, audLabelH),
                       juce::Justification::centred);
            g.drawText(LOC("arrayHelper.preview.audience"),
                       juce::Rectangle<float>(ringCentre.x - 40, ringCentre.y + labelOffset - audLabelH / 2, 80, audLabelH),
                       juce::Justification::centred);
        }
    }
    else if (!isCircular)
    {
        // Box mode: audience label in middle of space beneath the stage
        float halfDepth = stageDepth / 2.0f;
        auto stageBottom = stageToScreen(0, -halfDepth - originY);
        float spaceBelow = bounds.getBottom() - stageBottom.y;

        g.drawText(LOC("arrayHelper.preview.audience"),
                   juce::Rectangle<float>(bounds.getX(), stageBottom.y + spaceBelow / 2.0f - 8,
                                          bounds.getWidth(), 16),
                   juce::Justification::centred);
    }
    // For Cylinder/Dome with non-circle preset: no audience label
}

void ArrayPreviewComponent::resized()
{
    repaint();
}

void ArrayPreviewComponent::setPositions(const std::vector<SpeakerPosition>& positions)
{
    speakerPositions = positions;
    repaint();
}

void ArrayPreviewComponent::clearPositions()
{
    speakerPositions.clear();
    repaint();
}

void ArrayPreviewComponent::setPresetInfo(ArrayPresetType preset, bool circleInward, float radius)
{
    currentPreset = preset;
    circleFacingInward = circleInward;
    circleRadius = radius;
    repaint();
}

juce::Point<float> ArrayPreviewComponent::stageToScreen(float stageX, float stageY) const
{
    // Stage Y+ is toward back of stage, screen Y+ is downward
    // So we invert Y
    float screenX = offsetX + stageX * scale;
    float screenY = offsetY - stageY * scale;
    return { screenX, screenY };
}

//==============================================================================
// OutputArrayHelperContent
//==============================================================================

OutputArrayHelperContent::OutputArrayHelperContent(WfsParameters& params)
    : parameters(params)
{
    setOpaque(true);
    setFocusContainerType(FocusContainerType::keyboardFocusContainer);

    setupPresetSelector();
    setupGeometrySection();
    setupAcousticSection();
    setupTargetSection();
    setupButtons();

    // Create preview
    preview = std::make_unique<ArrayPreviewComponent>(parameters);
    addAndMakeVisible(*preview);

    // Load initial preset defaults
    loadPresetDefaults(ArrayPresetType::NearFieldStraight);
    updateGeometryVisibility();

    // Initial preview calculation (deferred to ensure layout is ready)
    juce::MessageManager::callAsync([this]() { autoCalculatePreview(); });
}

OutputArrayHelperContent::~OutputArrayHelperContent() = default;

void OutputArrayHelperContent::setupPresetSelector()
{
    addAndMakeVisible(presetLabel);
    presetLabel.setText(LOC("arrayHelper.presets.label"), juce::dontSendNotification);

    addAndMakeVisible(presetSelector);
    // Add localized preset names
    presetSelector.addItem(LOC("arrayHelper.presets.nearFieldStraight"), 1);
    presetSelector.addItem(LOC("arrayHelper.presets.nearFieldCurved"), 2);
    presetSelector.addItem(LOC("arrayHelper.presets.mainRoomStraight"), 3);
    presetSelector.addItem(LOC("arrayHelper.presets.subBass"), 4);
    presetSelector.addItem(LOC("arrayHelper.presets.surround"), 5);
    presetSelector.addItem(LOC("arrayHelper.presets.delayLine"), 6);
    presetSelector.addItem(LOC("arrayHelper.presets.circle"), 7);
    presetSelector.setSelectedId(1, juce::dontSendNotification);
    presetSelector.onChange = [this]() { onPresetChanged(); };
}

void OutputArrayHelperContent::setupGeometrySection()
{
    addAndMakeVisible(geometryGroup);
    geometryGroup.setText(LOC("arrayHelper.sections.geometry"));
    // Colors handled by WfsLookAndFeel

    // Geometry method radio buttons
    addAndMakeVisible(centerSpacingRadio);
    centerSpacingRadio.setButtonText(LOC("arrayHelper.geometry.centerSpacing"));
    centerSpacingRadio.setRadioGroupId(1);
    centerSpacingRadio.setToggleState(true, juce::dontSendNotification);
    centerSpacingRadio.onClick = [this]() { updateGeometryVisibility(); autoCalculatePreview(); };

    addAndMakeVisible(endpointsRadio);
    endpointsRadio.setButtonText(LOC("arrayHelper.geometry.endpoints"));
    endpointsRadio.setRadioGroupId(1);
    endpointsRadio.onClick = [this]() { updateGeometryVisibility(); autoCalculatePreview(); };

    // Common fields
    auto setupLabel = [this](juce::Label& label, const juce::String& text) {
        addAndMakeVisible(label);
        label.setText(text, juce::dontSendNotification);
    };

    auto setupEditor = [this](juce::TextEditor& editor, const juce::String& defaultText = "") {
        addAndMakeVisible(editor);
        editor.setText(defaultText);
        // Colors handled by WfsLookAndFeel
        // Auto-calculate preview on text change
        editor.onTextChange = [this]() { autoCalculatePreview(); };
        // Enter: dismiss focus (value already applied via onTextChange)
        editor.onReturnKey = [&editor]() { editor.giveAwayKeyboardFocus(); };
        // Escape: dismiss focus without further action
        editor.onEscapeKey = [&editor]() { editor.giveAwayKeyboardFocus(); };
    };

    setupLabel(numSpeakersLabel, LOC("arrayHelper.geometry.nSpeakers"));
    setupEditor(numSpeakersEditor, "8");
    numSpeakersEditor.onTextChange = [this]() {
        // For Sub Bass preset, update distance attenuation based on speaker count
        if (currentPreset == ArrayPresetType::SubBass)
        {
            int n = fieldInt(numSpeakersEditor);
            distanceAttenEditor.setText(n <= 2 ? "50" : "100");
        }
        autoCalculatePreview();
    };

    setupLabel(zPositionLabel, LOC("arrayHelper.geometry.zHeight"));
    setupEditor(zPositionEditor, "0");

    setupLabel(orientationLabel, LOC("arrayHelper.geometry.orientation"));
    setupEditor(orientationEditor, "0");

    // Center + Spacing fields
    setupLabel(centerXLabel, LOC("arrayHelper.geometry.centerX"));
    setupEditor(centerXEditor, "0");

    setupLabel(centerYLabel, LOC("arrayHelper.geometry.centerY"));
    setupEditor(centerYEditor, "0");

    setupLabel(spacingLabel, LOC("arrayHelper.geometry.spacing"));
    setupEditor(spacingEditor, "1");

    // Endpoints fields
    setupLabel(startXLabel, LOC("arrayHelper.geometry.startX"));
    setupEditor(startXEditor, "-4");

    setupLabel(startYLabel, LOC("arrayHelper.geometry.startY"));
    setupEditor(startYEditor, "0");

    setupLabel(endXLabel, LOC("arrayHelper.geometry.endX"));
    setupEditor(endXEditor, "4");

    setupLabel(endYLabel, LOC("arrayHelper.geometry.endY"));
    setupEditor(endYEditor, "0");

    // Curved array
    setupLabel(sagLabel, LOC("arrayHelper.geometry.sag"));
    setupEditor(sagEditor, "1");

    // Circle array
    setupLabel(radiusLabel, LOC("arrayHelper.geometry.radius"));
    setupEditor(radiusEditor, "5");

    setupLabel(startAngleLabel, LOC("arrayHelper.geometry.startAngle"));
    setupEditor(startAngleEditor, "0");

    addAndMakeVisible(facingInwardRadio);
    facingInwardRadio.setButtonText(LOC("arrayHelper.geometry.facingInward"));
    facingInwardRadio.setRadioGroupId(2);
    facingInwardRadio.setToggleState(true, juce::dontSendNotification);
    facingInwardRadio.onClick = [this]() { autoCalculatePreview(); };

    addAndMakeVisible(facingOutwardRadio);
    facingOutwardRadio.setButtonText(LOC("arrayHelper.geometry.facingOutward"));
    facingOutwardRadio.setRadioGroupId(2);
    facingOutwardRadio.onClick = [this]() { autoCalculatePreview(); };

    // Surround
    setupLabel(widthLabel, LOC("arrayHelper.geometry.width"));
    setupEditor(widthEditor, "8");

    setupLabel(yStartLabel, LOC("arrayHelper.geometry.yStart"));
    setupEditor(yStartEditor, "2");

    setupLabel(yEndLabel, LOC("arrayHelper.geometry.yEnd"));
    setupEditor(yEndEditor, "10");

    // Delay line
    addAndMakeVisible(frontFacingRadio);
    frontFacingRadio.setButtonText(LOC("arrayHelper.geometry.frontFacing"));
    frontFacingRadio.setRadioGroupId(3);
    frontFacingRadio.setToggleState(true, juce::dontSendNotification);
    frontFacingRadio.onClick = [this]() { autoCalculatePreview(); };

    addAndMakeVisible(backFacingRadio);
    backFacingRadio.setButtonText(LOC("arrayHelper.geometry.backFacing"));
    backFacingRadio.setRadioGroupId(3);
    backFacingRadio.onClick = [this]() { autoCalculatePreview(); };
}

void OutputArrayHelperContent::setupAcousticSection()
{
    addAndMakeVisible(acousticGroup);
    acousticGroup.setText(LOC("arrayHelper.sections.acousticDefaults"));
    // Colors handled by WfsLookAndFeel

    auto setupLabel = [this](juce::Label& label, const juce::String& text) {
        addAndMakeVisible(label);
        label.setText(text, juce::dontSendNotification);
    };

    auto setupEditor = [this](juce::TextEditor& editor, const juce::String& defaultText = "") {
        addAndMakeVisible(editor);
        editor.setText(defaultText);
        // Colors handled by WfsLookAndFeel
    };

    addAndMakeVisible(lsEnableButton);
    lsEnableButton.setButtonText(LOC("arrayHelper.acoustic.liveSource"));
    lsEnableButton.setToggleState(true, juce::dontSendNotification);

    addAndMakeVisible(frEnableButton);
    frEnableButton.setButtonText(LOC("arrayHelper.acoustic.floorReflections"));
    frEnableButton.setToggleState(true, juce::dontSendNotification);

    setupLabel(hfDampingLabel, LOC("arrayHelper.acoustic.hfDamping"));
    setupEditor(hfDampingEditor, "-0.4");

    setupLabel(hParallaxLabel, LOC("arrayHelper.acoustic.hParallax"));
    setupEditor(hParallaxEditor, "2");

    setupLabel(vParallaxLabel, LOC("arrayHelper.acoustic.vParallax"));
    setupEditor(vParallaxEditor, "0.5");

    setupLabel(distanceAttenLabel, LOC("arrayHelper.acoustic.distanceAtten"));
    setupEditor(distanceAttenEditor, "100");

    // EQ
    addAndMakeVisible(lowCutEnableButton);
    lowCutEnableButton.setButtonText("");
    lowCutEnableButton.setToggleState(true, juce::dontSendNotification);

    setupLabel(lowCutFreqLabel, LOC("arrayHelper.acoustic.lowCut"));
    setupEditor(lowCutFreqEditor, "80");

    addAndMakeVisible(highCutEnableButton);
    highCutEnableButton.setButtonText("");
    highCutEnableButton.setToggleState(false, juce::dontSendNotification);

    setupLabel(highCutFreqLabel, LOC("arrayHelper.acoustic.highCut"));
    setupEditor(highCutFreqEditor, "300");
}

void OutputArrayHelperContent::setupTargetSection()
{
    addAndMakeVisible(targetGroup);
    targetGroup.setText(LOC("arrayHelper.sections.target"));
    // Colors handled by WfsLookAndFeel

    addAndMakeVisible(arrayLabel);
    arrayLabel.setText(LOC("arrayHelper.target.array"), juce::dontSendNotification);

    addAndMakeVisible(arraySelector);
    for (int i = 1; i <= 10; ++i)
        arraySelector.addItem(LOC("arrayHelper.target.arrayPrefix") + " " + juce::String(i), i);
    arraySelector.setSelectedId(1, juce::dontSendNotification);

    addAndMakeVisible(startOutputLabel);
    startOutputLabel.setText(LOC("arrayHelper.target.startingOutput"), juce::dontSendNotification);

    addAndMakeVisible(startOutputSelector);
    refreshOutputChannels();
}

void OutputArrayHelperContent::refreshOutputChannels()
{
    int numOutputs = parameters.getNumOutputChannels();
    if (numOutputs <= 0) numOutputs = WFSParameterDefaults::maxOutputChannels;

    // Preserve the current selection where it still exists.
    int previousSelection = startOutputSelector.getSelectedId();

    startOutputSelector.clear(juce::dontSendNotification);
    // By number, in the order of the output list: an array goes to the outputs
    // that follow each other there.
    const auto& vts = parameters.getValueTreeState();
    for (int slot = 0; slot < numOutputs; ++slot)
        if (const int number = vts.getOutputChannelNumber(slot); number > 0)
            startOutputSelector.addItem(juce::String(number), number);

    if (startOutputSelector.indexOfItemId(previousSelection) >= 0)
        startOutputSelector.setSelectedId(previousSelection, juce::dontSendNotification);
    else
        startOutputSelector.setSelectedItemIndex(0, juce::dontSendNotification);
}

void OutputArrayHelperContent::setupButtons()
{
    addAndMakeVisible(applyButton);
    applyButton.setButtonText(LOC("arrayHelper.buttons.apply"));
    applyButton.setColour(juce::TextButton::buttonColourId, ColorScheme::get().accentGreen);
    applyButton.onClick = [this]() { applyToOutputs(); };

    addAndMakeVisible(closeButton);
    closeButton.setButtonText(LOC("arrayHelper.buttons.close"));
    closeButton.setColour(juce::TextButton::buttonColourId, ColorScheme::get().accentRed);
    closeButton.onClick = [this]() {
        if (auto* window = findParentComponentOfClass<OutputArrayHelperWindow>())
            window->closeButtonPressed();
    };

    addAndMakeVisible(statusLabel);
    statusLabel.setText(LOC("arrayHelper.status.ready"), juce::dontSendNotification);
    statusLabel.setColour(juce::Label::textColourId, ColorScheme::get().textSecondary);
}

void OutputArrayHelperContent::paint(juce::Graphics& g)
{
    g.fillAll(ColorScheme::get().background);
}

void OutputArrayHelperContent::resized()
{
    layoutScale = static_cast<float>(getHeight()) / 700.0f;
    auto bounds = getLocalBounds();
    const int padding = scaled(10);
    const int rowHeight = scaled(28);

    // Footer with buttons
    auto footer = bounds.removeFromBottom(scaled(50)).reduced(padding, scaled(10));
    auto buttonWidth = scaled(100);
    auto buttonSpacing = scaled(10);

    closeButton.setBounds(footer.removeFromRight(buttonWidth));
    footer.removeFromRight(buttonSpacing);
    applyButton.setBounds(footer.removeFromRight(buttonWidth));

    statusLabel.setBounds(footer.reduced(scaled(5), 0));

    // Main content area
    auto contentArea = bounds.reduced(padding);

    // Split: left panel (controls) and right panel (preview)
    auto leftPanel = contentArea.removeFromLeft(contentArea.getWidth() / 2 - padding / 2);
    contentArea.removeFromLeft(padding);
    auto rightPanel = contentArea;

    // Preview takes the right panel
    preview->setBounds(rightPanel);

    // Left panel layout
    auto area = leftPanel;

    // Preset selector
    auto presetRow = area.removeFromTop(rowHeight);
    presetLabel.setBounds(presetRow.removeFromLeft(scaled(80)));
    presetSelector.setBounds(presetRow);
    area.removeFromTop(padding);

    // Geometry section
    layoutGeometrySection(area);
    area.removeFromTop(padding);

    // Acoustic section
    layoutAcousticSection(area);
    area.removeFromTop(padding);

    // Target section
    layoutTargetSection(area);

    WfsLookAndFeel::scaleTextEditorFonts(*this, layoutScale);
}

void OutputArrayHelperContent::layoutGeometrySection(juce::Rectangle<int>& area)
{
    const int rowHeight = scaled(28);
    const int editorWidth = scaled(60);
    const int colSpacing = scaled(10);
    const int checkboxWidth = scaled(25);
    const int labelWidth = scaled(130);

    auto& config = presetConfigs[static_cast<int>(currentPreset)];

    // Calculate height needed
    int height = scaled(30);  // Header
    height += rowHeight;  // Radio buttons
    height += rowHeight;  // N Speakers + Z Height
    height += rowHeight;  // Orientation

    if (config.supportsCenterSpacing || config.supportsEndpoints)
    {
        if (centerSpacingRadio.getToggleState() && config.supportsCenterSpacing)
            height += rowHeight * 2;  // Center X/Y, Spacing
        else if (config.supportsEndpoints)
            height += rowHeight * 2;  // Start/End points
    }

    if (config.supportsCurve)
        height += rowHeight;
    if (config.supportsCircle)
        height += rowHeight * 2;
    if (config.supportsSurround)
        height += rowHeight * 2;
    if (currentPreset == ArrayPresetType::DelayLine)
        height += rowHeight;

    height += scaled(15);  // Padding

    auto section = area.removeFromTop(height);
    geometryGroup.setBounds(section);

    auto content = section.reduced(scaled(10), scaled(20));
    content.removeFromTop(scaled(10));

    // Split into two main columns
    const int columnWidth = content.getWidth() / 2 - colSpacing / 2;

    // Radio buttons row
    if (config.supportsCenterSpacing && config.supportsEndpoints)
    {
        auto radioRow = content.removeFromTop(rowHeight);
        auto leftCol = radioRow.removeFromLeft(columnWidth);
        radioRow.removeFromLeft(colSpacing);
        auto rightCol = radioRow;
        centerSpacingRadio.setBounds(leftCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));
        endpointsRadio.setBounds(rightCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));
        centerSpacingRadio.setVisible(true);
        endpointsRadio.setVisible(true);
    }
    else
    {
        centerSpacingRadio.setVisible(false);
        endpointsRadio.setVisible(false);
    }

    // N Speakers + Z Height row
    auto row = content.removeFromTop(rowHeight);
    auto leftCol = row.removeFromLeft(columnWidth);
    row.removeFromLeft(colSpacing);
    auto rightCol = row;
    leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    numSpeakersLabel.setBounds(leftCol.removeFromLeft(labelWidth));
    numSpeakersEditor.setBounds(leftCol.removeFromLeft(editorWidth));
    rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    zPositionLabel.setBounds(rightCol.removeFromLeft(labelWidth));
    zPositionEditor.setBounds(rightCol.removeFromLeft(editorWidth));

    // Orientation row (for straight arrays)
    if (!config.supportsCircle && !config.supportsSurround
        && currentPreset != ArrayPresetType::DelayLine)
    {
        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        orientationLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        orientationEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        orientationLabel.setVisible(true);
        orientationEditor.setVisible(true);
    }
    else
    {
        orientationLabel.setVisible(false);
        orientationEditor.setVisible(false);
    }

    // Center + Spacing fields
    bool showCenterSpacing = config.supportsCenterSpacing &&
                             (centerSpacingRadio.getToggleState() || !config.supportsEndpoints);
    centerXLabel.setVisible(showCenterSpacing);
    centerXEditor.setVisible(showCenterSpacing);
    centerYLabel.setVisible(showCenterSpacing);
    centerYEditor.setVisible(showCenterSpacing);
    spacingLabel.setVisible(showCenterSpacing);
    spacingEditor.setVisible(showCenterSpacing);

    if (showCenterSpacing)
    {
        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        centerXLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        centerXEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        centerYLabel.setBounds(rightCol.removeFromLeft(labelWidth));
        centerYEditor.setBounds(rightCol.removeFromLeft(editorWidth));

        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        spacingLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        spacingEditor.setBounds(leftCol.removeFromLeft(editorWidth));
    }

    // Endpoints fields
    bool showEndpoints = config.supportsEndpoints &&
                         (endpointsRadio.getToggleState() || !config.supportsCenterSpacing);
    startXLabel.setVisible(showEndpoints);
    startXEditor.setVisible(showEndpoints);
    startYLabel.setVisible(showEndpoints);
    startYEditor.setVisible(showEndpoints);
    endXLabel.setVisible(showEndpoints);
    endXEditor.setVisible(showEndpoints);
    endYLabel.setVisible(showEndpoints);
    endYEditor.setVisible(showEndpoints);

    if (showEndpoints)
    {
        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        startXLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        startXEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        startYLabel.setBounds(rightCol.removeFromLeft(labelWidth));
        startYEditor.setBounds(rightCol.removeFromLeft(editorWidth));

        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        endXLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        endXEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        endYLabel.setBounds(rightCol.removeFromLeft(labelWidth));
        endYEditor.setBounds(rightCol.removeFromLeft(editorWidth));
    }

    // Curved array (sag)
    sagLabel.setVisible(config.supportsCurve);
    sagEditor.setVisible(config.supportsCurve);
    if (config.supportsCurve)
    {
        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        sagLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        sagEditor.setBounds(leftCol.removeFromLeft(editorWidth));
    }

    // Circle array
    radiusLabel.setVisible(config.supportsCircle);
    radiusEditor.setVisible(config.supportsCircle);
    startAngleLabel.setVisible(config.supportsCircle);
    startAngleEditor.setVisible(config.supportsCircle);
    facingInwardRadio.setVisible(config.supportsCircle);
    facingOutwardRadio.setVisible(config.supportsCircle);

    if (config.supportsCircle)
    {
        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        centerXLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        centerXEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        centerYLabel.setBounds(rightCol.removeFromLeft(labelWidth));
        centerYEditor.setBounds(rightCol.removeFromLeft(editorWidth));
        centerXLabel.setVisible(true);
        centerXEditor.setVisible(true);
        centerYLabel.setVisible(true);
        centerYEditor.setVisible(true);

        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        radiusLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        radiusEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        startAngleLabel.setBounds(rightCol.removeFromLeft(labelWidth));
        startAngleEditor.setBounds(rightCol.removeFromLeft(editorWidth));

        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        facingInwardRadio.setBounds(leftCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));
        facingOutwardRadio.setBounds(rightCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));
    }

    // Surround
    widthLabel.setVisible(config.supportsSurround);
    widthEditor.setVisible(config.supportsSurround);
    yStartLabel.setVisible(config.supportsSurround);
    yStartEditor.setVisible(config.supportsSurround);
    yEndLabel.setVisible(config.supportsSurround);
    yEndEditor.setVisible(config.supportsSurround);

    if (config.supportsSurround)
    {
        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        centerXLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        centerXEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        widthLabel.setBounds(rightCol.removeFromLeft(labelWidth));
        widthEditor.setBounds(rightCol.removeFromLeft(editorWidth));
        centerXLabel.setVisible(true);
        centerXEditor.setVisible(true);

        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        yStartLabel.setBounds(leftCol.removeFromLeft(labelWidth));
        yStartEditor.setBounds(leftCol.removeFromLeft(editorWidth));
        rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
        yEndLabel.setBounds(rightCol.removeFromLeft(labelWidth));
        yEndEditor.setBounds(rightCol.removeFromLeft(editorWidth));

        // Note: For surround, numSpeakers is actually number of pairs
        numSpeakersLabel.setText(LOC("arrayHelper.geometry.nPairs"), juce::dontSendNotification);
    }
    else
    {
        numSpeakersLabel.setText(LOC("arrayHelper.geometry.nSpeakers"), juce::dontSendNotification);
    }

    // Delay line front/back
    frontFacingRadio.setVisible(currentPreset == ArrayPresetType::DelayLine);
    backFacingRadio.setVisible(currentPreset == ArrayPresetType::DelayLine);

    if (currentPreset == ArrayPresetType::DelayLine)
    {
        row = content.removeFromTop(rowHeight);
        leftCol = row.removeFromLeft(columnWidth);
        row.removeFromLeft(colSpacing);
        rightCol = row;
        frontFacingRadio.setBounds(leftCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));
        backFacingRadio.setBounds(rightCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));
    }
}

void OutputArrayHelperContent::layoutAcousticSection(juce::Rectangle<int>& area)
{
    const int rowHeight = scaled(28);
    const int editorWidth = scaled(60);
    const int colSpacing = scaled(10);
    const int checkboxWidth = scaled(25);
    const int labelWidth = scaled(130);

    int height = scaled(30) + rowHeight * 4 + scaled(15);
    auto section = area.removeFromTop(height);
    acousticGroup.setBounds(section);

    auto content = section.reduced(scaled(10), scaled(20));
    content.removeFromTop(scaled(10));

    // Split into two main columns
    const int columnWidth = content.getWidth() / 2 - colSpacing / 2;

    // Row 1: Live Source | Floor Reflections
    auto row = content.removeFromTop(rowHeight);
    auto leftCol = row.removeFromLeft(columnWidth);
    row.removeFromLeft(colSpacing);
    auto rightCol = row;
    lsEnableButton.setBounds(leftCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));
    frEnableButton.setBounds(rightCol.removeFromLeft(checkboxWidth + labelWidth + editorWidth));

    // Row 2: HF Damping | Distance Atten (no checkbox, indent to align)
    row = content.removeFromTop(rowHeight);
    leftCol = row.removeFromLeft(columnWidth);
    row.removeFromLeft(colSpacing);
    rightCol = row;
    leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    hfDampingLabel.setBounds(leftCol.removeFromLeft(labelWidth));
    hfDampingEditor.setBounds(leftCol.removeFromLeft(editorWidth));
    rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    distanceAttenLabel.setBounds(rightCol.removeFromLeft(labelWidth));
    distanceAttenEditor.setBounds(rightCol.removeFromLeft(editorWidth));

    // Row 3: H Parallax | V Parallax (no checkbox, indent to align)
    row = content.removeFromTop(rowHeight);
    leftCol = row.removeFromLeft(columnWidth);
    row.removeFromLeft(colSpacing);
    rightCol = row;
    leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    hParallaxLabel.setBounds(leftCol.removeFromLeft(labelWidth));
    hParallaxEditor.setBounds(leftCol.removeFromLeft(editorWidth));
    rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    vParallaxLabel.setBounds(rightCol.removeFromLeft(labelWidth));
    vParallaxEditor.setBounds(rightCol.removeFromLeft(editorWidth));

    // Row 4: Low Cut | High Cut (checkbox + label + editor)
    row = content.removeFromTop(rowHeight);
    leftCol = row.removeFromLeft(columnWidth);
    row.removeFromLeft(colSpacing);
    rightCol = row;
    lowCutEnableButton.setBounds(leftCol.removeFromLeft(checkboxWidth));
    lowCutFreqLabel.setBounds(leftCol.removeFromLeft(labelWidth));
    lowCutFreqEditor.setBounds(leftCol.removeFromLeft(editorWidth));
    highCutEnableButton.setBounds(rightCol.removeFromLeft(checkboxWidth));
    highCutFreqLabel.setBounds(rightCol.removeFromLeft(labelWidth));
    highCutFreqEditor.setBounds(rightCol.removeFromLeft(editorWidth));
}

void OutputArrayHelperContent::layoutTargetSection(juce::Rectangle<int>& area)
{
    const int rowHeight = scaled(28);
    const int colSpacing = scaled(10);
    const int checkboxWidth = scaled(25);
    const int labelWidth = scaled(130);
    const int selectorWidth = scaled(100);
    const int arrayLabelWidth = scaled(60);       // Shorter label for "Array:"
    const int arraySelectorWidth = scaled(150);   // Wider to show full "Array 10"

    int height = scaled(30) + rowHeight + scaled(15);
    auto section = area.removeFromTop(height);
    targetGroup.setBounds(section);

    auto content = section.reduced(scaled(10), scaled(20));
    content.removeFromTop(scaled(10));

    // Split into two main columns
    const int columnWidth = content.getWidth() / 2 - colSpacing / 2;

    auto row = content.removeFromTop(rowHeight);
    auto leftCol = row.removeFromLeft(columnWidth);
    row.removeFromLeft(colSpacing);
    auto rightCol = row;
    leftCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    arrayLabel.setBounds(leftCol.removeFromLeft(arrayLabelWidth));
    arraySelector.setBounds(leftCol.removeFromLeft(arraySelectorWidth));
    rightCol.removeFromLeft(checkboxWidth);  // Skip checkbox space
    startOutputLabel.setBounds(rightCol.removeFromLeft(labelWidth));
    startOutputSelector.setBounds(rightCol.removeFromLeft(selectorWidth));
}

void OutputArrayHelperContent::onPresetChanged()
{
    int selectedId = presetSelector.getSelectedId();
    if (selectedId < 1 || selectedId > static_cast<int>(presetConfigs.size()))
        return;

    currentPreset = static_cast<ArrayPresetType>(selectedId - 1);
    loadPresetDefaults(currentPreset);
    updateGeometryVisibility();

    // Update preview preset info before calculating
    float radius = (currentPreset == ArrayPresetType::Circle) ? fieldValue(radiusEditor) : 5.0f;
    preview->setPresetInfo(currentPreset, facingInwardRadio.getToggleState(), radius);

    autoCalculatePreview();  // Auto-calculate with new preset defaults
}

void OutputArrayHelperContent::updateGeometryVisibility()
{
    resized();
    repaint();
}

void OutputArrayHelperContent::loadPresetDefaults(ArrayPresetType preset)
{
    auto& config = presetConfigs[static_cast<int>(preset)];

    // Acoustic defaults
    lsEnableButton.setToggleState(config.lsAttenEnable, juce::dontSendNotification);
    frEnableButton.setToggleState(config.frEnable, juce::dontSendNotification);
    hfDampingEditor.setText(juce::String(config.hfDamping, 2));
    hParallaxEditor.setText(juce::String(config.hParallax, 1));
    vParallaxEditor.setText(juce::String(config.vParallax, 1));
    distanceAttenEditor.setText(juce::String(config.distanceAttenPercent));

    lowCutEnableButton.setToggleState(config.hasLowCut, juce::dontSendNotification);
    lowCutFreqEditor.setText(juce::String(config.lowCutFreq));
    highCutEnableButton.setToggleState(config.hasHighCut, juce::dontSendNotification);
    highCutFreqEditor.setText(juce::String(config.highCutFreq));

    // Geometry defaults per preset
    switch (preset)
    {
        case ArrayPresetType::NearFieldStraight:
            numSpeakersEditor.setText("8");
            centerXEditor.setText("0");
            centerYEditor.setText("-0.5");
            spacingEditor.setText("1");
            startXEditor.setText("-4");
            startYEditor.setText("-0.5");
            endXEditor.setText("4");
            endYEditor.setText("-0.5");
            orientationEditor.setText("0");  // Face audience (0° = toward -Y)
            break;

        case ArrayPresetType::NearFieldCurved:
            numSpeakersEditor.setText("8");
            startXEditor.setText("-4");
            startYEditor.setText("0");
            endXEditor.setText("4");
            endYEditor.setText("0");
            sagEditor.setText("-1");  // Negative sag = toward audience
            break;

        case ArrayPresetType::MainRoomStraight:
            numSpeakersEditor.setText("8");
            centerXEditor.setText("0");
            centerYEditor.setText("-0.5");
            spacingEditor.setText("2");
            startXEditor.setText("-8");
            startYEditor.setText("-0.5");
            endXEditor.setText("8");
            endYEditor.setText("-0.5");
            orientationEditor.setText("0");  // Face audience (0° = toward -Y)
            break;

        case ArrayPresetType::SubBass:
            numSpeakersEditor.setText("2");
            centerXEditor.setText("0");
            centerYEditor.setText("0");
            spacingEditor.setText("16");
            startXEditor.setText("-8");
            startYEditor.setText("0");
            endXEditor.setText("8");
            endYEditor.setText("0");
            orientationEditor.setText("0");  // Face audience (0° = toward -Y)
            // Select endpoints method by default for sub bass
            endpointsRadio.setToggleState(true, juce::dontSendNotification);
            break;

        case ArrayPresetType::Surround:
            numSpeakersEditor.setText("2");  // 2 pairs = 4 speakers
            centerXEditor.setText("0");
            widthEditor.setText("8");
            yStartEditor.setText("-4");
            yEndEditor.setText("0");  // 4m Y spacing between pairs
            break;

        case ArrayPresetType::DelayLine:
            numSpeakersEditor.setText("4");
            centerXEditor.setText("0");
            centerYEditor.setText("-12");  // Above audience
            spacingEditor.setText("4");
            startXEditor.setText("-6");
            startYEditor.setText("-12");
            endXEditor.setText("6");
            endYEditor.setText("-12");
            orientationEditor.setText("0");  // Face audience (0° = toward -Y)
            sagEditor.setText("0");  // Straight by default; >0 curves upstage (+Y) for curved installs
            break;

        case ArrayPresetType::Circle:
            numSpeakersEditor.setText("12");
            centerXEditor.setText("0");
            centerYEditor.setText("0");  // Center at origin by default
            radiusEditor.setText("5");
            startAngleEditor.setText("0");
            facingInwardRadio.setToggleState(true, juce::dontSendNotification);
            break;
    }
}

void OutputArrayHelperContent::autoCalculatePreview()
{
    // Silently calculate and update preview without showing status
    auto& config = presetConfigs[static_cast<int>(currentPreset)];
    firstUnreadable = nullptr;

    int numSpeakers = fieldInt(numSpeakersEditor);
    if (numSpeakers <= 0)
    {
        preview->clearPositions();
        return;
    }

    float z = fieldValue(zPositionEditor);
    float orientation = fieldValue(orientationEditor);

    std::vector<SpeakerPosition> positions;

    switch (currentPreset)
    {
        case ArrayPresetType::NearFieldStraight:
        case ArrayPresetType::MainRoomStraight:
        case ArrayPresetType::SubBass:
        {
            if (centerSpacingRadio.getToggleState() && config.supportsCenterSpacing)
            {
                float cx = fieldValue(centerXEditor);
                float cy = fieldValue(centerYEditor);
                float spacing = fieldValue(spacingEditor);
                positions = ArrayGeometry::calculateStraightFromCenter(
                    numSpeakers, cx, cy, z, spacing, orientation);
            }
            else
            {
                float x1 = fieldValue(startXEditor);
                float y1 = fieldValue(startYEditor);
                float x2 = fieldValue(endXEditor);
                float y2 = fieldValue(endYEditor);
                positions = ArrayGeometry::calculateStraightFromEndpoints(
                    numSpeakers, x1, y1, x2, y2, z, orientation);
            }
            break;
        }

        case ArrayPresetType::NearFieldCurved:
        {
            float x1 = fieldValue(startXEditor);
            float y1 = fieldValue(startYEditor);
            float x2 = fieldValue(endXEditor);
            float y2 = fieldValue(endYEditor);
            float sag = fieldValue(sagEditor);
            positions = ArrayGeometry::calculateCurvedArray(
                numSpeakers, x1, y1, x2, y2, sag, z);
            break;
        }

        case ArrayPresetType::DelayLine:
        {
            float sag = fieldValue(sagEditor);
            bool  backFacing = backFacingRadio.getToggleState();
            float delayOrientation = backFacing ? 180.0f : 0.0f;  // Front=audience (0°), Back=stage (180°)
            bool  useCenter = centerSpacingRadio.getToggleState() && config.supportsCenterSpacing;

            float cx = fieldValue(centerXEditor);
            float cy = fieldValue(centerYEditor);
            float spacing = fieldValue(spacingEditor);
            float x1 = fieldValue(startXEditor);
            float y1 = fieldValue(startYEditor);
            float x2 = fieldValue(endXEditor);
            float y2 = fieldValue(endYEditor);

            if (std::abs(sag) < 0.001f)
            {
                // Straight (unchanged behaviour): fixed front/back orientation
                if (useCenter)
                    positions = ArrayGeometry::calculateStraightFromCenter(
                        numSpeakers, cx, cy, z, spacing, delayOrientation);
                else
                    positions = ArrayGeometry::calculateStraightFromEndpoints(
                        numSpeakers, x1, y1, x2, y2, z, delayOrientation);
            }
            else
            {
                // Curved: derive a left->right horizontal chord for center+spacing,
                // then reuse the curved-front-fill math (positions + fanned orientations)
                if (useCenter)
                {
                    float halfWidth = spacing * juce::jmax(0, numSpeakers - 1) / 2.0f;
                    x1 = cx - halfWidth; y1 = cy;
                    x2 = cx + halfWidth; y2 = cy;
                }
                positions = ArrayGeometry::calculateCurvedArray(
                    numSpeakers, x1, y1, x2, y2, sag, z);

                // calculateCurvedArray fans toward the audience (-Y); a back-facing
                // rear line faces upstage, so flip every orientation by 180°.
                if (backFacing)
                    for (auto& p : positions)
                        p.orientation = ArrayGeometry::normalizeAngle(p.orientation + 180.0f);
            }
            break;
        }

        case ArrayPresetType::Circle:
        {
            float cx = fieldValue(centerXEditor);
            float cy = fieldValue(centerYEditor);
            float radius = fieldValue(radiusEditor);
            float startAngle = fieldValue(startAngleEditor);
            bool inward = facingInwardRadio.getToggleState();
            positions = ArrayGeometry::calculateCircleArray(
                numSpeakers, cx, cy, radius, startAngle, z, inward);
            break;
        }

        case ArrayPresetType::Surround:
        {
            int numPairs = numSpeakers;
            float cx = fieldValue(centerXEditor);
            float width = fieldValue(widthEditor);
            float yStart = fieldValue(yStartEditor);
            float yEnd = fieldValue(yEndEditor);
            positions = ArrayGeometry::calculateSurroundPairs(
                numPairs, cx, width, yStart, yEnd, z);
            break;
        }
    }

    // Update preview with positions and preset info
    float radius = (currentPreset == ArrayPresetType::Circle) ? fieldValue(radiusEditor) : 5.0f;
    if (firstUnreadable != nullptr)
        return;   // a field holds no number: keep the last preview rather than draw zeros
    preview->setPresetInfo(currentPreset, facingInwardRadio.getToggleState(), radius);
    preview->setPositions(positions);
}

void OutputArrayHelperContent::calculatePositions()
{
    auto& config = presetConfigs[static_cast<int>(currentPreset)];
    firstUnreadable = nullptr;

    int numSpeakers = fieldInt(numSpeakersEditor);
    float z = fieldValue(zPositionEditor);
    float orientation = fieldValue(orientationEditor);

    if (numSpeakers <= 0)
    {
        showError(LOC("arrayHelper.errors.speakerCountZero"));
        return;
    }

    calculatedPositions.clear();

    switch (currentPreset)
    {
        case ArrayPresetType::NearFieldStraight:
        case ArrayPresetType::MainRoomStraight:
        case ArrayPresetType::SubBass:
        {
            if (centerSpacingRadio.getToggleState() && config.supportsCenterSpacing)
            {
                float cx = fieldValue(centerXEditor);
                float cy = fieldValue(centerYEditor);
                float spacing = fieldValue(spacingEditor);
                calculatedPositions = ArrayGeometry::calculateStraightFromCenter(
                    numSpeakers, cx, cy, z, spacing, orientation);
            }
            else
            {
                float x1 = fieldValue(startXEditor);
                float y1 = fieldValue(startYEditor);
                float x2 = fieldValue(endXEditor);
                float y2 = fieldValue(endYEditor);
                calculatedPositions = ArrayGeometry::calculateStraightFromEndpoints(
                    numSpeakers, x1, y1, x2, y2, z, orientation);
            }
            break;
        }

        case ArrayPresetType::NearFieldCurved:
        {
            float x1 = fieldValue(startXEditor);
            float y1 = fieldValue(startYEditor);
            float x2 = fieldValue(endXEditor);
            float y2 = fieldValue(endYEditor);
            float sag = fieldValue(sagEditor);
            calculatedPositions = ArrayGeometry::calculateCurvedArray(
                numSpeakers, x1, y1, x2, y2, sag, z);
            break;
        }

        case ArrayPresetType::DelayLine:
        {
            float sag = fieldValue(sagEditor);
            bool  backFacing = backFacingRadio.getToggleState();
            float delayOrientation = backFacing ? 180.0f : 0.0f;  // Front=audience (0°), Back=stage (180°)
            bool  useCenter = centerSpacingRadio.getToggleState() && config.supportsCenterSpacing;

            float cx = fieldValue(centerXEditor);
            float cy = fieldValue(centerYEditor);
            float spacing = fieldValue(spacingEditor);
            float x1 = fieldValue(startXEditor);
            float y1 = fieldValue(startYEditor);
            float x2 = fieldValue(endXEditor);
            float y2 = fieldValue(endYEditor);

            if (std::abs(sag) < 0.001f)
            {
                // Straight (unchanged behaviour): fixed front/back orientation
                if (useCenter)
                    calculatedPositions = ArrayGeometry::calculateStraightFromCenter(
                        numSpeakers, cx, cy, z, spacing, delayOrientation);
                else
                    calculatedPositions = ArrayGeometry::calculateStraightFromEndpoints(
                        numSpeakers, x1, y1, x2, y2, z, delayOrientation);
            }
            else
            {
                // Curved: derive a left->right horizontal chord for center+spacing,
                // then reuse the curved-front-fill math (positions + fanned orientations)
                if (useCenter)
                {
                    float halfWidth = spacing * juce::jmax(0, numSpeakers - 1) / 2.0f;
                    x1 = cx - halfWidth; y1 = cy;
                    x2 = cx + halfWidth; y2 = cy;
                }
                calculatedPositions = ArrayGeometry::calculateCurvedArray(
                    numSpeakers, x1, y1, x2, y2, sag, z);

                // calculateCurvedArray fans toward the audience (-Y); a back-facing
                // rear line faces upstage, so flip every orientation by 180°.
                if (backFacing)
                    for (auto& p : calculatedPositions)
                        p.orientation = ArrayGeometry::normalizeAngle(p.orientation + 180.0f);
            }
            break;
        }

        case ArrayPresetType::Circle:
        {
            float cx = fieldValue(centerXEditor);
            float cy = fieldValue(centerYEditor);
            float radius = fieldValue(radiusEditor);
            float startAngle = fieldValue(startAngleEditor);
            bool inward = facingInwardRadio.getToggleState();
            calculatedPositions = ArrayGeometry::calculateCircleArray(
                numSpeakers, cx, cy, radius, startAngle, z, inward);
            break;
        }

        case ArrayPresetType::Surround:
        {
            // numSpeakers is actually number of pairs for surround
            int numPairs = numSpeakers;
            float cx = fieldValue(centerXEditor);
            float width = fieldValue(widthEditor);
            float yStart = fieldValue(yStartEditor);
            float yEnd = fieldValue(yEndEditor);
            calculatedPositions = ArrayGeometry::calculateSurroundPairs(
                numPairs, cx, width, yStart, yEnd, z);
            break;
        }
    }

    // Update preview with positions and preset info
    float radius = (currentPreset == ArrayPresetType::Circle) ? fieldValue(radiusEditor) : 5.0f;
    if (firstUnreadable != nullptr)
    {
        calculatedPositions.clear();
        showError(LOC("arrayHelper.errors.fieldNotNumber"));
        return;
    }
    preview->setPresetInfo(currentPreset, facingInwardRadio.getToggleState(), radius);
    preview->setPositions(calculatedPositions);
    showStatus(LOC("arrayHelper.status.calculated").replace("{count}", juce::String(calculatedPositions.size())));
}

void OutputArrayHelperContent::applyToOutputs()
{
    // Calculate positions before applying (auto-calculates from current UI values)
    calculatePositions();

    if (calculatedPositions.empty())
    {
        showError(LOC("arrayHelper.errors.noPositions"));
        return;
    }

    auto& vts = parameters.getValueTreeState();
    int arrayId = arraySelector.getSelectedId();
    // The slot, by the number the window shows: the outputs may have been
    // rearranged since the list was filled.
    const int startOutput = vts.getSlotForOutputNumber(startOutputSelector.getSelectedId());
    int N = static_cast<int>(calculatedPositions.size());
    int numOutputs = parameters.getNumOutputChannels();
    if (numOutputs <= 0) numOutputs = WFSParameterDefaults::maxOutputChannels;

    // Validate
    if (startOutput < 0 || startOutput + N > numOutputs)   // -1: that output is gone
    {
        showError(LOC("arrayHelper.errors.notEnoughOutputs")
                  .replace("{count}", juce::String(N))
                  .replace("{start}", startOutputSelector.getText()));
        return;
    }

    // Get acoustic settings from UI
    bool lsEnabled = lsEnableButton.getToggleState();
    bool frEnabled = frEnableButton.getToggleState();
    float hfDamping = fieldValue(hfDampingEditor);
    float hParallax = fieldValue(hParallaxEditor);
    float vParallax = fieldValue(vParallaxEditor);
    int distAtten = fieldInt(distanceAttenEditor);

    // Sub bass special rule: 50% if N <= 2
    if (currentPreset == ArrayPresetType::SubBass && N <= 2)
        distAtten = 50;

    bool enableLowCut = lowCutEnableButton.getToggleState();
    int lowCutFreq = fieldInt(lowCutFreqEditor);
    bool enableHighCut = highCutEnableButton.getToggleState();
    int highCutFreq = fieldInt(highCutFreqEditor);

    if (firstUnreadable != nullptr)
    {
        showError(LOC("arrayHelper.errors.fieldNotNumber"));
        return;
    }

    // These are written straight into the output sections, past the store's
    // bounds, so they are held to them here (re-audit F8).
    hfDamping  = juce::jlimit(WFSParameterDefaults::outputHFdampingMin, WFSParameterDefaults::outputHFdampingMax, hfDamping);
    hParallax  = juce::jlimit(WFSParameterDefaults::outputHparallaxMin, WFSParameterDefaults::outputHparallaxMax, hParallax);
    vParallax  = juce::jlimit(WFSParameterDefaults::outputVparallaxMin, WFSParameterDefaults::outputVparallaxMax, vParallax);
    distAtten  = juce::jlimit(WFSParameterDefaults::outputDistanceAttenPercentMin, WFSParameterDefaults::outputDistanceAttenPercentMax, distAtten);
    lowCutFreq  = juce::jlimit((int) WFSParameterDefaults::eqFrequencyMin, (int) WFSParameterDefaults::eqFrequencyMax, lowCutFreq);
    highCutFreq = juce::jlimit((int) WFSParameterDefaults::eqFrequencyMin, (int) WFSParameterDefaults::eqFrequencyMax, highCutFreq);

    // Begin undo transaction on the Output domain
    auto* um = vts.getUndoManagerForDomain(UndoDomain::Output);
    um->beginNewTransaction("Array Position Helper");

    for (int i = 0; i < N; ++i)
    {
        int idx = startOutput + i;
        const auto& pos = calculatedPositions[i];

        // Use ValueTreeState directly for all parameters
        auto posSection = vts.getOutputPositionSection(idx);
        auto optSection = vts.getOutputOptionsSection(idx);
        auto chanSection = vts.getOutputChannelSection(idx);

        if (!posSection.isValid() || !optSection.isValid() || !chanSection.isValid())
            continue;

        // Position (in Position section)
        const auto inStage = [] (float v) { return juce::jlimit(WFSParameterDefaults::outputPositionMin, WFSParameterDefaults::outputPositionMax, v); };
        posSection.setProperty(WFSParameterIDs::outputPositionX, inStage(pos.x), um);
        posSection.setProperty(WFSParameterIDs::outputPositionY, inStage(pos.y), um);
        posSection.setProperty(WFSParameterIDs::outputPositionZ, inStage(pos.z), um);
        posSection.setProperty(WFSParameterIDs::outputOrientation,
                               juce::jlimit(WFSParameterDefaults::outputOrientationMin, WFSParameterDefaults::outputOrientationMax,
                                            juce::roundToInt(pos.orientation)), um);
        posSection.setProperty(WFSParameterIDs::outputHFdamping, hfDamping, um);

        // Array assignment (in Channel section)
        chanSection.setProperty(WFSParameterIDs::outputArray, arrayId, um);

        // Acoustic defaults (in Options section)
        optSection.setProperty(WFSParameterIDs::outputLSattenEnable, lsEnabled ? 1 : 0, um);
        optSection.setProperty(WFSParameterIDs::outputFRenable, frEnabled ? 1 : 0, um);
        optSection.setProperty(WFSParameterIDs::outputHparallax, hParallax, um);
        optSection.setProperty(WFSParameterIDs::outputVparallax, vParallax, um);
        optSection.setProperty(WFSParameterIDs::outputDistanceAttenPercent, distAtten, um);

        // EQ bands if configured (Low Cut = band 0, High Cut = band 5)
        if (enableLowCut || enableHighCut)
        {
            auto eqSection = vts.getOutputEQSection(idx);
            if (eqSection.isValid())
                eqSection.setProperty(WFSParameterIDs::outputEQenabled, 1, um);
        }
        if (enableLowCut)
        {
            auto eqBand0 = vts.getOutputEQBand(idx, 0);
            if (eqBand0.isValid())
            {
                eqBand0.setProperty(WFSParameterIDs::eqShape, 1, um);  // LowCut shape
                eqBand0.setProperty(WFSParameterIDs::eqFrequency, static_cast<float>(lowCutFreq), um);
            }
        }
        if (enableHighCut)
        {
            auto eqBand5 = vts.getOutputEQBand(idx, 5);
            if (eqBand5.isValid())
            {
                eqBand5.setProperty(WFSParameterIDs::eqShape, 6, um);  // HighCut shape
                eqBand5.setProperty(WFSParameterIDs::eqFrequency, static_cast<float>(highCutFreq), um);
            }
        }
    }

    // Advance for next array
    int nextArray = (arrayId % 10) + 1;  // Wrap 10 -> 1

    if (const int next = vts.getOutputChannelNumber(startOutput + N); startOutput + N < numOutputs && next > 0)
    {
        if (startOutputSelector.indexOfItemId(next) < 0)
            refreshOutputChannels();
        startOutputSelector.setSelectedId(next, juce::dontSendNotification);
    }

    arraySelector.setSelectedId(nextArray, juce::dontSendNotification);

    showStatus(LOC("arrayHelper.status.applied")
               .replace("{count}", juce::String(N))
               .replace("{array}", juce::String(arrayId)));

    // Clear calculated positions for next calculation
    calculatedPositions.clear();
    preview->clearPositions();
}

void OutputArrayHelperContent::showStatus(const juce::String& message)
{
    statusLabel.setColour(juce::Label::textColourId, ColorScheme::get().textSecondary);
    statusLabel.setText(message, juce::dontSendNotification);
}

float OutputArrayHelperContent::fieldValue(juce::TextEditor& editor)
{
    if (const auto value = TypedTextField::parse(editor.getText()))
    {
        editor.removeColour(juce::TextEditor::outlineColourId);
        return *value;
    }

    editor.setColour(juce::TextEditor::outlineColourId, juce::Colours::red);
    if (firstUnreadable == nullptr)
        firstUnreadable = &editor;
    return 0.0f;
}

void OutputArrayHelperContent::showError(const juce::String& message)
{
    statusLabel.setColour(juce::Label::textColourId, ColorScheme::get().accentRed);
    statusLabel.setText(LOC("arrayHelper.errors.prefix") + message, juce::dontSendNotification);
}
