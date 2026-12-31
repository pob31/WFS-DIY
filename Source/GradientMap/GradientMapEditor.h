#pragma once

#include <JuceHeader.h>
#include "GradientMapData.h"
#include "GradientMapEvaluator.h"
#include "../Parameters/WFSParameterIDs.h"
#include "../Parameters/WFSParameterDefaults.h"
#include "../gui/ColorScheme.h"
#include "../gui/StatusBar.h"
#include "../gui/sliders/WfsStandardSlider.h"
#include "../gui/sliders/WfsBidirectionalSlider.h"
#include "../Localization/LocalizationManager.h"
#include "../gui/ColumnFocusTraverser.h"
#include "../gui/TypedTextField.h"
#include "../gui/buttons/LongPressButton.h"
#include "../gui/HelpCard.h"
#include "../MapShapes/ShapeClipboard.h"

/**
 * Gradient Map Editor
 *
 * Full visual editor for drawing greyscale gradient map shapes on a stage map.
 * Layout: Toolbar (top) | Canvas (left 70%) | Property Panel (right 30%)
 *
 * Features:
 * - Draw rectangles, ellipses, polygons
 * - Select, move, resize, rotate shapes
 * - Multi-selection with rubber-band or Shift+click
 * - Uniform, linear, and radial gradient fills
 * - Edge blur per shape
 * - 3 layers with enable/hide toggles
 * - Stage map with grid, bounds, and origin marker
 */
class GradientMapEditor : public juce::Component,
                          private juce::ValueTree::Listener,
                          public ColorScheme::Manager::Listener,
                          private MapDrawing::ShapeClipboard::Listener
{
public:
    //==========================================================================
    // Tool Modes
    //==========================================================================

    enum class Tool { Select, DrawRect, DrawEllipse, DrawPolygon, Fill, LinearGradient, RadialGradient };

    //==========================================================================
    // Layer Colors (matching input visualisation bars)
    //==========================================================================

    static constexpr juce::uint32 layerColours[3] = {
        0xFF4A90D9,  // Attenuation — blue
        0xFF5BAE5B,  // Height — muted green
        0xFFE07878   // HF Shelf — pink/coral
    };

    static inline const char* layerNames[3] = { "Attenuation", "Height", "HF Shelf" };

    static juce::Colour getLayerColour (int layerIdx)
    {
        return juce::Colour (layerColours[juce::jlimit (0, 2, layerIdx)]);
    }

    //==========================================================================
    // Construction
    //==========================================================================

    GradientMapEditor()
    {
        setOpaque (true);
        setWantsKeyboardFocus (true);
        ColorScheme::Manager::getInstance().addListener (this);
        MapDrawing::ShapeClipboard::get().addListener (this);

        // Toolbar buttons
        selectToolBtn.setButtonText (LOC ("inputs.gradientMap.tools.select"));
        rectToolBtn.setButtonText (LOC ("inputs.gradientMap.tools.rect"));
        ellipseToolBtn.setButtonText (LOC ("inputs.gradientMap.tools.ellipse"));
        polygonToolBtn.setButtonText (LOC ("inputs.gradientMap.tools.polygon"));

        selectToolBtn.setRadioGroupId (1001);
        rectToolBtn.setRadioGroupId (1001);
        ellipseToolBtn.setRadioGroupId (1001);
        polygonToolBtn.setRadioGroupId (1001);

        selectToolBtn.setToggleState (true, juce::dontSendNotification);
        selectToolBtn.setClickingTogglesState (true);
        rectToolBtn.setClickingTogglesState (true);
        ellipseToolBtn.setClickingTogglesState (true);
        polygonToolBtn.setClickingTogglesState (true);

        selectToolBtn.onClick = [this] { currentTool = Tool::Select; };
        rectToolBtn.onClick = [this] { currentTool = Tool::DrawRect; };
        ellipseToolBtn.onClick = [this] { currentTool = Tool::DrawEllipse; };
        polygonToolBtn.onClick = [this] { currentTool = Tool::DrawPolygon; };

        addAndMakeVisible (selectToolBtn);
        addAndMakeVisible (rectToolBtn);
        addAndMakeVisible (ellipseToolBtn);
        addAndMakeVisible (polygonToolBtn);

        // Edit Points toggle (not in radio group — it's a modifier for Select tool)
        editPointsBtn.setButtonText (LOC ("inputs.gradientMap.tools.editPoints"));
        editPointsBtn.setClickingTogglesState (true);
        editPointsBtn.onClick = [this]
        {
            editVerticesMode = editPointsBtn.getToggleState();
            if (editVerticesMode)
            {
                currentTool = Tool::Select;
                selectToolBtn.setToggleState (true, juce::dontSendNotification);

                // Convert rectangle to polygon if needed
                if (selectedShapeIndices.size() == 1)
                {
                    int selIdx = selectedShapeIndices[0];
                    if (selIdx >= 0 && selIdx < static_cast<int> (currentLayerData.shapes.size()))
                    {
                        auto& shape = currentLayerData.shapes[static_cast<size_t> (selIdx)];
                        if (shape.type == GradientMap::ShapeType::Rectangle && shape.vertices.empty())
                        {
                            pushUndo();
                            shape.vertices = { {-1,-1}, {1,-1}, {1,1}, {-1,1} };
                            shape.type = GradientMap::ShapeType::Polygon;
                            saveCurrentLayerToValueTree();
                        }
                    }
                }
            }
            draggedVertexIndex = -1;
            repaint();
        };
        addAndMakeVisible (editPointsBtn);

        // Fill tools
        fillToolBtn.setButtonText (LOC ("inputs.gradientMap.tools.fill"));
        linearGradToolBtn.setButtonText (LOC ("inputs.gradientMap.tools.linGrad"));
        radialGradToolBtn.setButtonText (LOC ("inputs.gradientMap.tools.radGrad"));

        fillToolBtn.setRadioGroupId (1001);
        linearGradToolBtn.setRadioGroupId (1001);
        radialGradToolBtn.setRadioGroupId (1001);

        fillToolBtn.setClickingTogglesState (true);
        linearGradToolBtn.setClickingTogglesState (true);
        radialGradToolBtn.setClickingTogglesState (true);

        fillToolBtn.onClick = [this] { currentTool = Tool::Fill; updateShapeFillPanelVisibility(); };
        linearGradToolBtn.onClick = [this] { currentTool = Tool::LinearGradient; updateShapeFillPanelVisibility(); };
        radialGradToolBtn.onClick = [this] { currentTool = Tool::RadialGradient; updateShapeFillPanelVisibility(); };

        addAndMakeVisible (fillToolBtn);
        addAndMakeVisible (linearGradToolBtn);
        addAndMakeVisible (radialGradToolBtn);

        // Layer buttons — permanently assigned parameters, colored by type
        const char* layerLocKeys[3] = {
            "inputs.gradientMap.layers.attenuation",
            "inputs.gradientMap.layers.height",
            "inputs.gradientMap.layers.hfShelf"
        };
        for (int i = 0; i < 3; ++i)
        {
            layerEnableBtn[i].setButtonText (LOC (layerLocKeys[i]));
            layerEnableBtn[i].setClickingTogglesState (true);
            layerEnableBtn[i].setToggleState (false, juce::dontSendNotification);
            layerEnableBtn[i].setColour (juce::TextButton::buttonOnColourId, getLayerColour (i));
            layerEnableBtn[i].onClick = [this, i] { setActiveLayer (i); };
            addAndMakeVisible (layerEnableBtn[i]);

            layerVisibleBtn[i].layerColour = getLayerColour (i);
            layerVisibleBtn[i].setClickingTogglesState (true);
            layerVisibleBtn[i].setToggleState (true, juce::dontSendNotification);
            layerVisibleBtn[i].onClick = [this] { repaint(); };
            addAndMakeVisible (layerVisibleBtn[i]);
        }

        layerEnableBtn[0].setToggleState (true, juce::dontSendNotification);

        // Layer enable (power) toggles
        for (int i = 0; i < 3; ++i)
        {
            layerEnabledBtn[i].layerColour = getLayerColour (i);
            layerEnabledBtn[i].setClickingTogglesState (true);
            layerEnabledBtn[i].setToggleState (true, juce::dontSendNotification);
            layerEnabledBtn[i].onClick = [this, i] { onLayerEnabledToggle (i); };
            addAndMakeVisible (layerEnabledBtn[i]);
        }

        auto labelFont = juce::FontOptions (juce::jmax (10.0f, 15.0f * WfsLookAndFeel::uiScale));
        whiteValueLabel.setText (LOC ("inputs.gradientMap.labels.white"), juce::dontSendNotification);
        whiteValueLabel.setJustificationType (juce::Justification::centredRight);
        whiteValueLabel.setFont (labelFont);
        blackValueLabel.setText (LOC ("inputs.gradientMap.labels.black"), juce::dontSendNotification);
        blackValueLabel.setJustificationType (juce::Justification::centredRight);
        blackValueLabel.setFont (labelFont);
        curveLabel.setText (LOC ("inputs.gradientMap.labels.curve"), juce::dontSendNotification);
        curveLabel.setJustificationType (juce::Justification::centredRight);
        curveLabel.setFont (labelFont);

        auto clearEditorFrame = [] (juce::TextEditor& ed) {
            ed.setColour (juce::TextEditor::backgroundColourId, juce::Colours::transparentBlack);
            ed.setColour (juce::TextEditor::outlineColourId, juce::Colours::transparentBlack);
        };
        whiteValueEditor.setJustification (juce::Justification::centred);
        blackValueEditor.setJustification (juce::Justification::centred);
        clearEditorFrame (whiteValueEditor);
        clearEditorFrame (blackValueEditor);
        // Written on Enter or on leaving the box, when something was typed: a
        // click in and out of one used to switch the layer on.
        for (auto* editor : { &whiteValueEditor, &blackValueEditor, &curveValueEditor, &shapeFillValueEditor, &shapeBlurEditor })
            typedEdits.watch (*editor);
        whiteValueEditor.onReturnKey = [this] { whiteValueEditor.giveAwayKeyboardFocus(); };
        blackValueEditor.onReturnKey = [this] { blackValueEditor.giveAwayKeyboardFocus(); };
        whiteValueEditor.onFocusLost = [this] { if (typedEdits.take (whiteValueEditor)) onLayerPropertyChanged(); };
        blackValueEditor.onFocusLost = [this] { if (typedEdits.take (blackValueEditor)) onLayerPropertyChanged(); };
        whiteValueEditor.onEscapeKey = [this] {
            typedEdits.forget (whiteValueEditor);
            whiteValueEditor.setText (juce::String (currentLayerData.whiteValue, 2), false);
            whiteValueEditor.giveAwayKeyboardFocus();
        };
        blackValueEditor.onEscapeKey = [this] {
            typedEdits.forget (blackValueEditor);
            blackValueEditor.setText (juce::String (currentLayerData.blackValue, 2), false);
            blackValueEditor.giveAwayKeyboardFocus();
        };

        curveSlider.setTrackColours (juce::Colour::fromRGB (30, 30, 30), getLayerColour (0));
        curveSlider.onValueChanged = [this] (float)
        {
            if (! isLoadingData)
            {
                curveValueEditor.setText (juce::String (curveSlider.getValue(), 2), false);
                onLayerPropertyChanged();
            }
        };
        curveValueEditor.setJustification (juce::Justification::centred);
        clearEditorFrame (curveValueEditor);
        curveValueEditor.onReturnKey = [this] { curveValueEditor.giveAwayKeyboardFocus(); };
        curveValueEditor.onFocusLost = [this]
        {
            if (! typedEdits.take (curveValueEditor))
                return;

            // Read as typed (comma decimals); no number keeps the value (re-audit F8)
            curveSlider.setValue (TypedTextField::parse (curveValueEditor.getText())
                                   .value_or (static_cast<float> (curveSlider.getValue())));
            curveValueEditor.setText (juce::String (curveSlider.getValue(), 2), false);
            onLayerPropertyChanged();
        };
        curveValueEditor.onEscapeKey = [this] {
            typedEdits.forget (curveValueEditor);
            curveValueEditor.setText (juce::String (curveSlider.getValue(), 2), false);
            curveValueEditor.giveAwayKeyboardFocus();
        };

        auto hintFont = juce::FontOptions (juce::jmax (10.0f, 13.0f * WfsLookAndFeel::uiScale));
        mappingHintLabel.setJustificationType (juce::Justification::centred);
        mappingHintLabel.setFont (hintFont);
        mappingHintLabel.setColour (juce::Label::textColourId, juce::Colour (0xFF909090));

        heightWarningLabel.setJustificationType (juce::Justification::centred);
        heightWarningLabel.setFont (hintFont);
        heightWarningLabel.setColour (juce::Label::textColourId, juce::Colour (0xFFDD8844));
        heightWarningLabel.setText (LOC ("inputs.gradientMap.warnings.heightRatioZero"), juce::dontSendNotification);
        heightWarningLabel.setVisible (false);

        addAndMakeVisible (whiteValueLabel);
        addAndMakeVisible (whiteValueEditor);
        addAndMakeVisible (blackValueLabel);
        addAndMakeVisible (blackValueEditor);
        addAndMakeVisible (curveLabel);
        addAndMakeVisible (curveSlider);
        addAndMakeVisible (curveValueEditor);
        addAndMakeVisible (mappingHintLabel);
        addAndMakeVisible (heightWarningLabel);

        // Shape property controls
        shapeNameLabel.setText (LOC ("inputs.gradientMap.labels.name"), juce::dontSendNotification);
        shapeNameLabel.setJustificationType (juce::Justification::centredRight);
        shapeNameLabel.setFont (labelFont);
        shapeNameEditor.onReturnKey = [this]
        {
            if (! selectedShapeIndices.empty())
            {
                auto idx = selectedShapeIndices[0];
                if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                {
                    currentLayerData.shapes[static_cast<size_t> (idx)].name = shapeNameEditor.getText();
                    saveCurrentLayerToValueTree();
                    repaint();
                }
            }
            shapeNameEditor.giveAwayKeyboardFocus();
        };
        shapeNameEditor.onFocusLost = shapeNameEditor.onReturnKey;
        shapeNameEditor.onEscapeKey = [this] {
            if (! selectedShapeIndices.empty()) {
                int idx = selectedShapeIndices[0];
                if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                    shapeNameEditor.setText (currentLayerData.shapes[static_cast<size_t> (idx)].name, false);
            }
            shapeNameEditor.giveAwayKeyboardFocus();
        };

        shapeFillLabel.setText (LOC ("inputs.gradientMap.labels.fill"), juce::dontSendNotification);
        shapeFillLabel.setJustificationType (juce::Justification::centredRight);
        shapeFillLabel.setFont (labelFont);
        shapeFillValueSlider.setValue (1.0f);
        shapeFillValueSlider.onValueChanged = [this] (float v)
        {
            if (! isLoadingData)
            {
                shapeFillValueEditor.setText (juce::String (v, 2), false);
                onShapeFillChanged();
            }
        };
        shapeFillValueEditor.setJustification (juce::Justification::centred);
        shapeFillValueEditor.onReturnKey = [this] { shapeFillValueEditor.giveAwayKeyboardFocus(); };
        shapeFillValueEditor.onFocusLost = [this]
        {
            if (! typedEdits.take (shapeFillValueEditor))
                return;

            // Read as typed (comma decimals); no number keeps the value (re-audit F8)
            shapeFillValueSlider.setValue (TypedTextField::parse (shapeFillValueEditor.getText())
                                   .value_or (static_cast<float> (shapeFillValueSlider.getValue())));
            shapeFillValueEditor.setText (juce::String (shapeFillValueSlider.getValue(), 2), false);
            onShapeFillChanged();
        };
        shapeFillValueEditor.onEscapeKey = [this] {
            typedEdits.forget (shapeFillValueEditor);
            shapeFillValueEditor.setText (juce::String (shapeFillValueSlider.getValue(), 2), false);
            shapeFillValueEditor.giveAwayKeyboardFocus();
        };

        shapeBlurLabel.setText (LOC ("inputs.gradientMap.labels.blur"), juce::dontSendNotification);
        shapeBlurLabel.setJustificationType (juce::Justification::centredRight);
        shapeBlurLabel.setFont (labelFont);
        shapeBlurSlider.onGestureStart = [this]
        {
            if (! isLoadingData)
                pushUndo();
        };
        shapeBlurSlider.onValueChanged = [this] (float v)
        {
            if (! isLoadingData)
            {
                shapeBlurEditor.setText (juce::String (v, 2), false);
                // Update shape data for visual feedback but skip expensive rasterization
                for (int idx : selectedShapeIndices)
                    if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                        currentLayerData.shapes[static_cast<size_t> (idx)].blur = v;
                repaint();
            }
        };
        shapeBlurSlider.onGestureEnd = [this]
        {
            if (! isLoadingData)
                saveCurrentLayerToValueTree();  // Single rasterize on release
        };
        shapeBlurEditor.setJustification (juce::Justification::centred);
        shapeBlurEditor.onReturnKey = [this] { shapeBlurEditor.giveAwayKeyboardFocus(); };
        shapeBlurEditor.onFocusLost = [this]
        {
            if (! typedEdits.take (shapeBlurEditor))
                return;

            // Read as typed (comma decimals); no number keeps the value (re-audit F8).
            // The slider writes the blur of every selected shape as it moves.
            pushUndo();
            shapeBlurSlider.setValue (TypedTextField::parse (shapeBlurEditor.getText())
                                   .value_or (static_cast<float> (shapeBlurSlider.getValue())));
            shapeBlurEditor.setText (juce::String (shapeBlurSlider.getValue(), 2), false);
            saveCurrentLayerToValueTree();
        };
        shapeBlurEditor.onEscapeKey = [this] {
            typedEdits.forget (shapeBlurEditor);
            shapeBlurEditor.setText (juce::String (shapeBlurSlider.getValue(), 2), false);
            shapeBlurEditor.giveAwayKeyboardFocus();
        };

        shapeEnableBtn.setButtonText (LOC ("inputs.gradientMap.buttons.enable"));
        shapeEnableBtn.setClickingTogglesState (true);
        shapeEnableBtn.setToggleState (true, juce::dontSendNotification);
        shapeEnableBtn.onClick = [this]
        {
            editSelectedShapes ([on = shapeEnableBtn.getToggleState()] (GradientMap::Shape& shape) { shape.enabled = on; });
        };

        shapeLockBtn.setButtonText (LOC ("inputs.gradientMap.buttons.lock"));
        shapeLockBtn.setClickingTogglesState (true);
        shapeLockBtn.onClick = [this]
        {
            editSelectedShapes ([on = shapeLockBtn.getToggleState()] (GradientMap::Shape& shape) { shape.locked = on; });
        };

        shapeDeleteBtn.setButtonText (LOC ("inputs.gradientMap.buttons.delete"));
        shapeDeleteBtn.onLongPress = [this] { deleteSelectedShapes(); };

        shapeBackwardBtn.setButtonText (LOC ("inputs.gradientMap.buttons.backward"));
        shapeBackwardBtn.onClick = [this] { reorderSelectedShapes (Reorder::Backward); };

        shapeForwardBtn.setButtonText (LOC ("inputs.gradientMap.buttons.forward"));
        shapeForwardBtn.onClick = [this] { reorderSelectedShapes (Reorder::Forward); };

        shapeToBackBtn.setButtonText (LOC ("inputs.gradientMap.buttons.toBack"));
        shapeToBackBtn.onClick = [this] { reorderSelectedShapes (Reorder::ToBack); };

        shapeToFrontBtn.setButtonText (LOC ("inputs.gradientMap.buttons.toFront"));
        shapeToFrontBtn.onClick = [this] { reorderSelectedShapes (Reorder::ToFront); };

        addAndMakeVisible (shapeNameLabel);
        addAndMakeVisible (shapeNameEditor);
        addAndMakeVisible (shapeFillLabel);
        addAndMakeVisible (shapeFillValueSlider);
        addAndMakeVisible (shapeFillValueEditor);
        addAndMakeVisible (shapeBlurLabel);
        addAndMakeVisible (shapeBlurSlider);
        addAndMakeVisible (shapeBlurEditor);
        addAndMakeVisible (shapeEnableBtn);
        addAndMakeVisible (shapeLockBtn);
        addAndMakeVisible (shapeDeleteBtn);
        addAndMakeVisible (shapeBackwardBtn);
        addAndMakeVisible (shapeForwardBtn);
        addAndMakeVisible (shapeToBackBtn);
        addAndMakeVisible (shapeToFrontBtn);


        // Copy/paste buttons
        copyBtn.setButtonText (LOC ("inputs.gradientMap.buttons.copyLayer"));
        copyBtn.onClick = [this] { onCopy(); };
        pasteBtn.setButtonText (LOC ("inputs.gradientMap.buttons.pasteLayer"));
        pasteBtn.onClick = [this] { onPaste(); };
        pasteBtn.setEnabled (false);
        addAndMakeVisible (copyBtn);
        addAndMakeVisible (pasteBtn);

        // Gradient value sliders (shown for linear/radial fills)
        gradValue1Label.setText (LOC ("inputs.gradientMap.labels.start"), juce::dontSendNotification);
        gradValue1Label.setJustificationType (juce::Justification::centredRight);
        gradValue1Label.setFont (labelFont);
        gradValue2Label.setText (LOC ("inputs.gradientMap.labels.end"), juce::dontSendNotification);
        gradValue2Label.setJustificationType (juce::Justification::centredRight);
        gradValue2Label.setFont (labelFont);

        gradValue1Slider.setValue (1.0f);
        gradValue1Slider.onValueChanged = [this] (float v)
        {
            if (! isLoadingData)
            {
                gradValue1Editor.setText (juce::String (v, 2), false);
                onGradientValueChanged();
            }
        };
        gradValue1Editor.setJustification (juce::Justification::centred);
        gradValue1Editor.onReturnKey = [this]
        {
            // Read as typed (comma decimals); no number keeps the value (re-audit F8)
            gradValue1Slider.setValue (TypedTextField::parse (gradValue1Editor.getText())
                                   .value_or (static_cast<float> (gradValue1Slider.getValue())));
            gradValue1Editor.setText (juce::String (gradValue1Slider.getValue(), 2), false);
            onGradientValueChanged();
            gradValue1Editor.giveAwayKeyboardFocus();
        };
        gradValue1Editor.onFocusLost = gradValue1Editor.onReturnKey;
        gradValue1Editor.onEscapeKey = [this] {
            gradValue1Editor.setText (juce::String (gradValue1Slider.getValue(), 2), false);
            gradValue1Editor.giveAwayKeyboardFocus();
        };

        gradValue2Slider.onValueChanged = [this] (float v)
        {
            if (! isLoadingData)
            {
                gradValue2Editor.setText (juce::String (v, 2), false);
                onGradientValueChanged();
            }
        };
        gradValue2Editor.setJustification (juce::Justification::centred);
        gradValue2Editor.onReturnKey = [this]
        {
            // Read as typed (comma decimals); no number keeps the value (re-audit F8)
            gradValue2Slider.setValue (TypedTextField::parse (gradValue2Editor.getText())
                                   .value_or (static_cast<float> (gradValue2Slider.getValue())));
            gradValue2Editor.setText (juce::String (gradValue2Slider.getValue(), 2), false);
            onGradientValueChanged();
            gradValue2Editor.giveAwayKeyboardFocus();
        };
        gradValue2Editor.onFocusLost = gradValue2Editor.onReturnKey;
        gradValue2Editor.onEscapeKey = [this] {
            gradValue2Editor.setText (juce::String (gradValue2Slider.getValue(), 2), false);
            gradValue2Editor.giveAwayKeyboardFocus();
        };

        addAndMakeVisible (gradValue1Label);
        addAndMakeVisible (gradValue1Slider);
        addAndMakeVisible (gradValue1Editor);
        addAndMakeVisible (gradValue2Label);
        addAndMakeVisible (gradValue2Slider);
        addAndMakeVisible (gradValue2Editor);

        // Greyscale sliders: invert display in light theme so dark = full effect
        bool lightTheme = isLightTheme();
        shapeFillValueSlider.setInvertForLightTheme (lightTheme);
        gradValue1Slider.setInvertForLightTheme (lightTheme);
        gradValue2Slider.setInvertForLightTheme (lightTheme);

        setShapePropertiesVisible (false);

        // Gradient map help card
        clearEditorFrame (shapeNameEditor);
        clearEditorFrame (shapeFillValueEditor);
        clearEditorFrame (gradValue1Editor);
        clearEditorFrame (gradValue2Editor);
        clearEditorFrame (shapeBlurEditor);

        addAndMakeVisible(gradMapHelpButton);
        addChildComponent(gradMapHelpCard);
        gradMapHelpCard.setContent(LOC("help.gradientMap.title"), LOC("help.gradientMap.body"));
        gradMapHelpButton.setCard(&gradMapHelpCard);

        setFocusContainerType (FocusContainerType::keyboardFocusContainer);
    }

    ~GradientMapEditor() override
    {
        if (gradientMapsTree.isValid())
            gradientMapsTree.removeListener (this);
        ColorScheme::Manager::getInstance().removeListener (this);
        MapDrawing::ShapeClipboard::get().removeListener (this);
    }

    // ColorScheme::Manager::Listener — JUCE TextEditors cache their text colour
    // internally so a theme change doesn't visually update existing content.
    // Force a re-query via applyFontToAllText so the White/Black value fields
    // (and every other TextEditor under this component) stay readable.
    void colorSchemeChanged() override
    {
        refreshTextEditorColours (*this);
        repaint();
    }

private:
    static void refreshTextEditorColours (juce::Component& parent)
    {
        for (int i = 0; i < parent.getNumChildComponents(); ++i)
        {
            auto* child = parent.getChildComponent (i);
            if (auto* te = dynamic_cast<juce::TextEditor*> (child))
                te->applyFontToAllText (te->getFont(), true);
            refreshTextEditorColours (*child);
        }
    }

public:

    //==========================================================================
    // Configuration
    //==========================================================================

    /** Set the ValueTree to edit (call when channel changes) */
    void setGradientMapsTree (const juce::ValueTree& gmTree)
    {
        if (gmTree != gradientMapsTree)
            forgetEdits();

        if (gradientMapsTree.isValid())
            gradientMapsTree.removeListener (this);

        gradientMapsTree = gmTree;

        if (gradientMapsTree.isValid())
            gradientMapsTree.addListener (this);

        loadFromValueTree();
        repaint();
    }

    /** Drop the undo history, the selection and any gesture under way: they are
        copies and positions in the layer that was here. Another input is shown, or
        a load or a recall has put other shapes in the same place; undo would
        write the old ones over them. */
    void forgetEdits()
    {
        undoStack.clear();
        redoStack.clear();
        selectedShapeIndices.clear();
        endGesture();
        polygonVertices.clear();
        isBuildingPolygon = false;
        updateShapePropertyPanel();
    }

    /** Let go of the shape or the handle that is held: it is kept as a place in
        the list, which has another shape in it, or none, from here on. */
    void endGesture()
    {
        isDragging = false;
        isDraggingOriginHandle = false;
        isRotating = false;
        rotateShapeIdx = -1;
        draggingScaleHandle = -1;
        scaleHandleShapeIdx = -1;
        draggingGradientHandle = -1;
        gradientEditShapeIdx = -1;
    }

    /** Set stage configuration for coordinate transforms */
    void setStageConfig (int shape, float width, float depth, float diameter,
                         float originW, float originD)
    {
        stageShape = shape;
        stageWidth = width;
        stageDepth = depth;
        stageDiameter = diameter;
        originWidth = originW;
        originDepth = originD;
        recalculateStageBounds();
        hasInitialView = false;
        resetView();
        repaint();
    }

    /** Set the current input's height ratio (0-1) so the editor can warn when it's zero */
    void setHeightRatio (float ratio)
    {
        heightRatio = ratio;
        updateHeightWarning();
    }

    /** Set the current input's position for marker display on the gradient map.
        Called at 50 Hz while the editor is showing, so a still marker does not repaint. */
    void setInputPosition (float x, float y, int channelIndex = -1)
    {
        if (x == inputStageX && y == inputStageY && channelIndex == inputChannelIndex
            && showInputMarker == (channelIndex >= 0))
            return;

        inputStageX = x;
        inputStageY = y;
        inputChannelIndex = channelIndex;
        showInputMarker = (channelIndex >= 0);
        repaint();
    }

    /** Set the status bar for help text display */
    void setStatusBar (StatusBar* bar)
    {
        statusBar = bar;
        setupHelpText();
    }

    /** Callback when gradient maps change (for rasterization trigger) */
    std::function<void()> onGradientMapsChanged;

    /** Callback when active layer or shape selection changes (for StreamDeck sync) */
    std::function<void()> onActiveLayerChanged;
    std::function<void()> onSelectionChanged;

    //==========================================================================
    // Public accessors for StreamDeck integration
    //==========================================================================

    int  getActiveLayerIndex() const { return activeLayer; }
    const GradientMap::Layer& getCurrentLayerData() const { return currentLayerData; }
    const juce::ValueTree& getGradientMapsTree() const { return gradientMapsTree; }

    /** Switch to a layer by index (public wrapper for StreamDeck integration). */
    void switchToLayer (int layerIdx) { setActiveLayer (layerIdx); }
    const std::vector<int>& getSelectedShapeIndices() const { return selectedShapeIndices; }
    bool isEditVerticesMode() const { return editVerticesMode; }

    /** Get the first selected shape, or nullptr if none selected */
    const GradientMap::Shape* getSelectedShape() const
    {
        if (selectedShapeIndices.empty()) return nullptr;
        int idx = selectedShapeIndices[0];
        if (idx < 0 || idx >= static_cast<int> (currentLayerData.shapes.size())) return nullptr;
        return &currentLayerData.shapes[static_cast<size_t> (idx)];
    }

    /** Set layer enable state */
    void setLayerEnabled (int layerIdx, bool enabled)
    {
        if (layerIdx == activeLayer)
        {
            currentLayerData.enabled = enabled;
            saveCurrentLayerToValueTree();
        }
        else
        {
            auto tree = gradientMapsTree.getChild (layerIdx);
            if (tree.isValid())
                tree.setProperty (WFSParameterIDs::gmLayerEnabled, enabled ? 1 : 0, nullptr);
        }
        repaint();
    }

    /** Set layer visibility */
    void setLayerVisible (int layerIdx, bool visible)
    {
        if (layerIdx < 3)
            layerVisibleBtn[layerIdx].setToggleState (visible, juce::dontSendNotification);
        if (layerIdx == activeLayer)
        {
            currentLayerData.visible = visible;
            saveCurrentLayerToValueTree();
        }
        else
        {
            auto tree = gradientMapsTree.getChild (layerIdx);
            if (tree.isValid())
                tree.setProperty (WFSParameterIDs::gmLayerVisible, visible ? 1 : 0, nullptr);
        }
        repaint();
    }

    /** Layer value bounds (exposed for StreamDeck dial ranges). */
    using LayerValueBounds = GradientMap::LayerValueBounds;
    static LayerValueBounds getLayerValueBounds (int layer) { return GradientMap::layerValueBounds (layer); }

    /** Set layer white/black/curve values (only for active layer) */
    void setLayerWhite (float v)
    {
        auto bounds = getLayerBounds (activeLayer);
        currentLayerData.whiteValue = juce::jlimit (bounds.min, bounds.max, v);
        updateLayerPropertyPanel();
        saveCurrentLayerToValueTree();
    }

    void setLayerBlack (float v)
    {
        auto bounds = getLayerBounds (activeLayer);
        currentLayerData.blackValue = juce::jlimit (bounds.min, bounds.max, v);
        updateLayerPropertyPanel();
        saveCurrentLayerToValueTree();
    }

    void setLayerCurve (float v)
    {
        currentLayerData.curve = juce::jlimit (-1.0f, 1.0f, v);
        updateLayerPropertyPanel();
        saveCurrentLayerToValueTree();
    }

    /** Cycle to next shape in the current layer */
    void cycleShapeSelection()
    {
        if (currentLayerData.shapes.empty()) return;
        int nextIdx = 0;
        if (! selectedShapeIndices.empty())
            nextIdx = (selectedShapeIndices[0] + 1) % static_cast<int> (currentLayerData.shapes.size());
        selectedShapeIndices.clear();
        selectedShapeIndices.push_back (nextIdx);
        updateShapePropertyPanel();
        repaint();
        if (onSelectionChanged) onSelectionChanged();
    }

    /** Toggle edit vertices mode */
    void setEditVerticesMode (bool enabled)
    {
        editPointsBtn.setToggleState (enabled, juce::sendNotificationSync);
    }

    /** Get the current drawing tool. */
    Tool getCurrentTool() const { return currentTool; }

    /** Set the current tool and update the on-screen toolbar buttons. */
    void setCurrentTool (Tool tool)
    {
        currentTool = tool;
        selectToolBtn.setToggleState (tool == Tool::Select, juce::dontSendNotification);
        rectToolBtn.setToggleState (tool == Tool::DrawRect, juce::dontSendNotification);
        ellipseToolBtn.setToggleState (tool == Tool::DrawEllipse, juce::dontSendNotification);
        polygonToolBtn.setToggleState (tool == Tool::DrawPolygon, juce::dontSendNotification);
        fillToolBtn.setToggleState (tool == Tool::Fill, juce::dontSendNotification);
        linearGradToolBtn.setToggleState (tool == Tool::LinearGradient, juce::dontSendNotification);
        radialGradToolBtn.setToggleState (tool == Tool::RadialGradient, juce::dontSendNotification);
        repaint();
    }

    /** Set selected shape's fill value (uniform) */
    void setShapeFillValue (float v)
    {
        if (selectedShapeIndices.empty()) return;
        for (int idx : selectedShapeIndices)
            if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                currentLayerData.shapes[static_cast<size_t> (idx)].fillValue = juce::jlimit (0.0f, 1.0f, v);
        updateShapePropertyPanel();
        saveCurrentLayerToValueTree();
        repaint();
    }

    /** Set gradient start/end values */
    void setGradientStart (float v)
    {
        if (selectedShapeIndices.size() != 1) return;
        int idx = selectedShapeIndices[0];
        if (idx < 0 || idx >= static_cast<int> (currentLayerData.shapes.size())) return;
        auto& shape = currentLayerData.shapes[static_cast<size_t> (idx)];
        v = juce::jlimit (0.0f, 1.0f, v);
        if (shape.fillType == GradientMap::FillType::LinearGradient)
            shape.linearGradient.value1 = v;
        else if (shape.fillType == GradientMap::FillType::RadialGradient)
            shape.radialGradient.centerValue = v;
        updateShapePropertyPanel();
        saveCurrentLayerToValueTree();
        repaint();
    }

    void setGradientEnd (float v)
    {
        if (selectedShapeIndices.size() != 1) return;
        int idx = selectedShapeIndices[0];
        if (idx < 0 || idx >= static_cast<int> (currentLayerData.shapes.size())) return;
        auto& shape = currentLayerData.shapes[static_cast<size_t> (idx)];
        v = juce::jlimit (0.0f, 1.0f, v);
        if (shape.fillType == GradientMap::FillType::LinearGradient)
            shape.linearGradient.value2 = v;
        else if (shape.fillType == GradientMap::FillType::RadialGradient)
            shape.radialGradient.edgeValue = v;
        updateShapePropertyPanel();
        saveCurrentLayerToValueTree();
        repaint();
    }

    /** Set shape blur */
    void setShapeBlur (float v)
    {
        if (selectedShapeIndices.empty()) return;
        for (int idx : selectedShapeIndices)
            if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                currentLayerData.shapes[static_cast<size_t> (idx)].blur = juce::jlimit (0.0f, 2.0f, v);
        shapeBlurSlider.setValue (v);
        saveCurrentLayerToValueTree();
        repaint();
    }

    //==========================================================================
    // Component Overrides
    //==========================================================================

    void paint (juce::Graphics& g) override
    {
        g.fillAll (ColorScheme::get().background);

        auto canvasBounds = getCanvasBounds();

        // Clip to canvas area
        g.saveState();
        g.reduceClipRegion (canvasBounds);

        // Fill stage area with "zero effect" color (black in dark themes, white in light)
        drawStageBackground (g, canvasBounds);

        // Grid drawn AFTER background so it's visible on the stage
        drawGrid (g, canvasBounds);

        drawStageBounds (g, canvasBounds);
        drawOriginMarker (g, canvasBounds);

        // Draw shapes for each visible layer
        for (int layerIdx = 0; layerIdx < 3; ++layerIdx)
        {
            if (! layerVisibleBtn[layerIdx].getToggleState())
                continue;

            bool layerEnabled = layerEnabledBtn[layerIdx].getToggleState();
            float alpha = (layerIdx == activeLayer) ? 1.0f : 0.3f;
            if (! layerEnabled)
                alpha *= 0.2f;
            drawLayerShapes (g, canvasBounds, layerIdx, alpha);
        }

        // Draw selection handles
        drawSelectionHandles (g, canvasBounds);

        // Draw input position marker (after shapes and handles, so it's always visible)
        drawInputMarker (g, canvasBounds);

        // Draw gradient control handles
        drawGradientHandles (g, canvasBounds);

        // Draw rubber-band
        if (isRubberBanding)
        {
            g.setColour (juce::Colours::dodgerblue.withAlpha (0.3f));
            g.fillRect (rubberBandRect);
            g.setColour (juce::Colours::dodgerblue);
            g.drawRect (rubberBandRect, 1);
        }

        // Draw shape being created
        if (isCreating)
        {
            g.setColour (juce::Colours::white.withAlpha (0.5f));
            g.drawRect (juce::Rectangle<float> (createStartScreen.toFloat(), createCurrentScreen.toFloat()), 1.0f);
        }

        // Draw polygon being built — vertices, edges, and hint text
        if (isBuildingPolygon && ! polygonVertices.empty())
        {
            auto layerCol = getLayerColour (activeLayer);
            const float dotR = 4.0f;

            // Draw edges between placed vertices
            g.setColour (layerCol.withAlpha (0.6f));
            for (size_t vi = 1; vi < polygonVertices.size(); ++vi)
            {
                auto a = stageToScreen (polygonVertices[vi - 1], canvasBounds).toFloat();
                auto b = stageToScreen (polygonVertices[vi], canvasBounds).toFloat();
                g.drawLine (a.x, a.y, b.x, b.y, 1.5f);
            }

            // Draw vertex dots
            g.setColour (layerCol);
            for (auto& v : polygonVertices)
            {
                auto scr = stageToScreen (v, canvasBounds).toFloat();
                g.fillEllipse (scr.x - dotR, scr.y - dotR, dotR * 2, dotR * 2);
            }

            // Hint text on canvas
            g.setColour (juce::Colours::white.withAlpha (0.7f));
            g.setFont (juce::jmax (10.0f, 13.0f * WfsLookAndFeel::uiScale));
            g.drawText (LOC ("inputs.gradientMap.hints.polygonClose"),
                        canvasBounds.reduced (8).removeFromBottom (24),
                        juce::Justification::centredBottom, false);
        }

        g.restoreState();

        // Property panel background
        auto panelBounds = getPropertyPanelBounds();
        g.setColour (ColorScheme::get().background.brighter (0.05f));
        g.fillRect (panelBounds);

        int panelLeft = panelBounds.getX();
        int panelRight = panelBounds.getRight();

        // Separator lines
        g.setColour (ColorScheme::get().chromeDivider);
        g.drawHorizontalLine (separatorY1, static_cast<float> (panelLeft + 4), static_cast<float> (panelRight - 4));
        g.drawHorizontalLine (separatorY2, static_cast<float> (panelLeft + 4), static_cast<float> (panelRight - 4));
        g.drawHorizontalLine (separatorY3, static_cast<float> (panelLeft + 4), static_cast<float> (panelRight - 4));

        // Layer header — colored by active layer
        g.setColour (getLayerColour (activeLayer));
        {
            const char* headerKeys[3] = {
                "inputs.gradientMap.header.attenuationLayer",
                "inputs.gradientMap.header.heightLayer",
                "inputs.gradientMap.header.hfShelfLayer"
            };
            g.drawText (LOC (headerKeys[juce::jlimit (0, 2, activeLayer)]),
                        panelLeft + 4, layerHeaderY, panelRight - panelLeft - 8, 20,
                        juce::Justification::centred);
        }

    }

    std::unique_ptr<juce::ComponentTraverser> createKeyboardFocusTraverser() override
    {
        return std::make_unique<ColumnCircuitTraverser> (std::vector<std::vector<juce::Component*>> {
            // Layer properties (White / Black / Curve)
            { &whiteValueEditor, &blackValueEditor, &curveValueEditor },
            // Shape properties (Fill or Gradient Start/End + Blur — invisible ones auto-skipped)
            { &shapeFillValueEditor, &gradValue1Editor, &gradValue2Editor, &shapeBlurEditor }
        });
    }

    void resized() override
    {
        // Use 760 as reference (sub-tab content area height at 1080p)
        // so that scaled() values match the parent InputsTab at the same window size
        layoutScale = static_cast<float> (getHeight()) / 760.0f;
        auto bounds = getLocalBounds();

        // Property panel (right 21%)
        int panelWidth = juce::jmax (200, bounds.getWidth() * 21 / 100);
        auto panelBounds = bounds.removeFromRight (panelWidth);

        // Help button — top-right of canvas area (left of panel)
        {
            const int btnSize = scaled (22);
            int canvasW = bounds.getWidth();
            int canvasH = bounds.getHeight();
            gradMapHelpButton.setBounds(bounds.getRight() - btnSize - scaled (8), bounds.getY() + scaled (8), btnSize, btnSize);
            // Help card — centered on canvas
            int cardW = juce::jmin(canvasW - 40, 520);
            int cardH = gradMapHelpCard.getIdealHeight(cardW);
            int cardX = bounds.getX() + (canvasW - cardW) / 2;
            int cardY = bounds.getY() + (canvasH - cardH) / 2;
            gradMapHelpCard.setBounds(cardX, cardY, cardW, cardH);
        }

        int rowH = scaled (30), labelW = scaled (60), pad = scaled (10);
        int eyeBtnW = scaled (24);
        int powerBtnW = scaled (20);

        // Layer selector — Row 1: selection buttons, Row 2: power + eye centered
        auto layerRow1 = panelBounds.removeFromTop (scaled (40));
        auto layerRow2 = panelBounds.removeFromTop (scaled (28));
        {
            int groupW = (panelWidth - scaled (8)) / 3;
            for (int i = 0; i < 3; ++i)
            {
                int lx = layerRow1.getX() + scaled (4) + i * groupW;
                layerEnableBtn[i].setBounds (lx, layerRow1.getY() + 2, groupW - 2, scaled (36));

                int toggleW = powerBtnW + eyeBtnW;
                int toggleX = lx + (groupW - toggleW) / 2;
                layerEnabledBtn[i].setBounds (toggleX, layerRow2.getY() + 1, powerBtnW, scaled (24));
                layerVisibleBtn[i].setBounds (toggleX + powerBtnW, layerRow2.getY() + 1, eyeBtnW, scaled (24));
            }
        }

        // Separator 1
        separatorY1 = panelBounds.getY();
        panelBounds.removeFromTop (scaled (10));

        // Layer header + params
        int headerH = scaled (24);
        panelBounds.removeFromTop (headerH);  // Colored header text (painted)
        layerHeaderY = panelBounds.getY() - headerH;

        int editorW = scaled (50);

        auto row = panelBounds.removeFromTop (rowH);
        whiteValueLabel.setBounds (row.removeFromLeft (labelW));
        whiteValueEditor.setBounds (row.reduced (pad, 2));

        row = panelBounds.removeFromTop (rowH);
        blackValueLabel.setBounds (row.removeFromLeft (labelW));
        blackValueEditor.setBounds (row.reduced (pad, 2));

        row = panelBounds.removeFromTop (rowH);
        curveLabel.setBounds (row.removeFromLeft (labelW));
        curveValueEditor.setBounds (row.removeFromRight (editorW).reduced (0, 2));
        curveSlider.setBounds (row.reduced (pad, 2));

        // Mapping hint label
        mappingHintLabel.setBounds (panelBounds.removeFromTop (scaled (22)).reduced (2, 0));

        // Height ratio warning (only visible on Height layer when ratio is 0%)
        heightWarningLabel.setBounds (panelBounds.removeFromTop (scaled (20)).reduced (2, 0));

        // Separator 2
        separatorY2 = panelBounds.getY() + 2;
        panelBounds.removeFromTop (scaled (10));

        // Shape properties
        row = panelBounds.removeFromTop (rowH);
        shapeNameLabel.setBounds (row.removeFromLeft (labelW));
        shapeNameEditor.setBounds (row.reduced (pad, 2));

        row = panelBounds.removeFromTop (rowH);
        shapeFillLabel.setBounds (row.removeFromLeft (labelW));
        shapeFillValueEditor.setBounds (row.removeFromRight (editorW).reduced (0, 2));
        shapeFillValueSlider.setBounds (row.reduced (pad, 2));

        row = panelBounds.removeFromTop (rowH);
        gradValue1Label.setBounds (row.removeFromLeft (labelW));
        gradValue1Editor.setBounds (row.removeFromRight (editorW).reduced (0, 2));
        gradValue1Slider.setBounds (row.reduced (pad, 2));

        row = panelBounds.removeFromTop (rowH);
        gradValue2Label.setBounds (row.removeFromLeft (labelW));
        gradValue2Editor.setBounds (row.removeFromRight (editorW).reduced (0, 2));
        gradValue2Slider.setBounds (row.reduced (pad, 2));

        row = panelBounds.removeFromTop (rowH);
        shapeBlurLabel.setBounds (row.removeFromLeft (labelW));
        shapeBlurEditor.setBounds (row.removeFromRight (editorW).reduced (0, 2));
        shapeBlurSlider.setBounds (row.reduced (pad, 2));

        row = panelBounds.removeFromTop (rowH);
        {
            int col3W = (row.getWidth() - pad * 4) / 3;
            int bx = row.getX() + pad;
            shapeEnableBtn.setBounds (bx, row.getY() + 2, col3W, row.getHeight() - 4);
            shapeLockBtn.setBounds (bx + col3W + pad, row.getY() + 2, col3W, row.getHeight() - 4);
            shapeDeleteBtn.setBounds (bx + (col3W + pad) * 2, row.getY() + 2, col3W, row.getHeight() - 4);
        }

        // Stacking order: one step, then all the way (back on the left, front on the right)
        for (auto [backBtn, frontBtn] : { std::pair { &shapeBackwardBtn, &shapeForwardBtn },
                                          std::pair { &shapeToBackBtn,   &shapeToFrontBtn } })
        {
            row = panelBounds.removeFromTop (rowH);
            auto orderArea = row.reduced (pad, 2);
            int halfW = orderArea.getWidth() / 2 - pad / 2;
            backBtn->setBounds (orderArea.removeFromLeft (halfW));
            orderArea.removeFromLeft (pad);
            frontBtn->setBounds (orderArea);
        }

        // Tool buttons at bottom of panel (4 rows: copy/paste, select, shapes, fills)
        int toolBtnH = scaled (36), toolPad = scaled (8);
        auto toolArea = panelBounds.removeFromBottom (toolBtnH * 4 + toolPad * 5 + 2);

        // Separator before tools
        separatorY3 = toolArea.getY();
        toolArea.removeFromTop (toolPad + 2);

        // Copy/paste row (above select tool) — same layout as select row
        auto toolRow0 = toolArea.removeFromTop (toolBtnH + toolPad).withTrimmedTop (toolPad);
        {
            auto copyArea = toolRow0.reduced (toolPad, 0);
            int halfW = copyArea.getWidth() / 2 - toolPad / 2;
            copyBtn.setBounds (copyArea.removeFromLeft (halfW));
            copyArea.removeFromLeft (toolPad);
            pasteBtn.setBounds (copyArea);
        }

        auto toolRow1 = toolArea.removeFromTop (toolBtnH + toolPad).withTrimmedTop (toolPad);
        auto toolRow2 = toolArea.removeFromTop (toolBtnH + toolPad).withTrimmedTop (toolPad);
        auto toolRow3 = toolArea.removeFromTop (toolBtnH + toolPad).withTrimmedTop (toolPad);

        {
            auto selectArea = toolRow1.reduced (toolPad, 0);
            int halfW = selectArea.getWidth() / 2 - toolPad / 2;
            selectToolBtn.setBounds (selectArea.removeFromLeft (halfW));
            selectArea.removeFromLeft (toolPad);
            editPointsBtn.setBounds (selectArea);
        }

        int col3W = (toolRow2.getWidth() - toolPad * 4) / 3;
        int tx = toolRow2.getX() + toolPad;
        rectToolBtn.setBounds (tx, toolRow2.getY(), col3W, toolBtnH);
        ellipseToolBtn.setBounds (tx + col3W + toolPad, toolRow2.getY(), col3W, toolBtnH);
        polygonToolBtn.setBounds (tx + (col3W + toolPad) * 2, toolRow2.getY(), col3W, toolBtnH);

        tx = toolRow3.getX() + toolPad;
        fillToolBtn.setBounds (tx, toolRow3.getY(), col3W, toolBtnH);
        linearGradToolBtn.setBounds (tx + col3W + toolPad, toolRow3.getY(), col3W, toolBtnH);
        radialGradToolBtn.setBounds (tx + (col3W + toolPad) * 2, toolRow3.getY(), col3W, toolBtnH);

        if (! hasInitialView)
        {
            resetView();
            hasInitialView = true;
        }
    }

    //==========================================================================
    // Mouse Interaction
    //==========================================================================

    void mouseDown (const juce::MouseEvent& e) override
    {
        // Ignore events forwarded from child components (via addMouseListener for help text)
        if (e.eventComponent != this)
            return;

        auto canvasBounds = getCanvasBounds();
        if (! canvasBounds.contains (e.getPosition()))
        {
            isRubberBanding = false;
            return;
        }

        if (e.mods.isMiddleButtonDown())
        {
            resetView();
            repaint();
            return;
        }

        if (e.mods.isRightButtonDown())
        {
            isPanning = true;
            panStart = viewOffset;
            return;
        }

        auto stagePos = screenToStage (e.getPosition(), canvasBounds);

        if (currentTool == Tool::Select)
        {
            // Origin handle hit-test (works with multi-selection)
            juce::Point<float> originHandlePos;
            if (! selectedShapeIndices.empty()
                && getOriginHandlePos (canvasBounds, originHandlePos)
                && e.getPosition().toFloat().getDistanceFrom (originHandlePos) < 10.0f)
            {
                pushUndo();
                isDraggingOriginHandle = true;
                auto centroid = getSelectionCentroid();
                originHandleStartAngle = std::atan2 (centroid.x, -centroid.y);
                originHandleStartDist = std::hypot (centroid.x, centroid.y);

                originDragStarts.clear();
                for (int idx : selectedShapeIndices)
                {
                    if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                    {
                        auto& s = currentLayerData.shapes[static_cast<size_t> (idx)];
                        OriginDragStart ds;
                        ds.posX = s.posX;  ds.posY = s.posY;
                        ds.scaleX = s.scaleX;  ds.scaleY = s.scaleY;
                        ds.angleFromOrigin = std::atan2 (s.posX, -s.posY);
                        ds.distFromOrigin = std::hypot (s.posX, s.posY);
                        originDragStarts.push_back (ds);
                    }
                }
                repaint();
                return;
            }

            // Gradient handle drag (works in Select mode too)
            if (tryStartGradientHandleDrag (e.getPosition(), canvasBounds))
                return;

            // Vertex editing: hit-test individual vertices before anything else
            if (editVerticesMode && selectedShapeIndices.size() == 1)
            {
                int selIdx = selectedShapeIndices[0];
                if (selIdx >= 0 && selIdx < static_cast<int> (currentLayerData.shapes.size()))
                {
                    auto& shape = currentLayerData.shapes[static_cast<size_t> (selIdx)];
                    if (shape.type == GradientMap::ShapeType::Polygon
                        || shape.type == GradientMap::ShapeType::Rectangle)
                    {
                        // Ensure rectangle has vertices populated
                        if (shape.type == GradientMap::ShapeType::Rectangle && shape.vertices.empty())
                        {
                            shape.vertices = { {-1,-1}, {1,-1}, {1,1}, {-1,1} };
                            shape.type = GradientMap::ShapeType::Polygon;
                        }

                        for (int vi = 0; vi < static_cast<int> (shape.vertices.size()); ++vi)
                        {
                            auto screenP = stageToScreen (shapeLocalToStage (shape.vertices[static_cast<size_t> (vi)], shape), canvasBounds);
                            if (e.getPosition().toFloat().getDistanceFrom (screenP.toFloat()) < 8.0f)
                            {
                                pushUndo();
                                draggedVertexIndex = vi;
                                isDragging = true;
                                dragStartStage = stagePos;
                                repaint();
                                return;
                            }
                        }
                    }
                }
            }

            // Check scale/rotate handles on already-selected shapes first
            if (selectedShapeIndices.size() == 1)
            {
                int selIdx = selectedShapeIndices[0];
                if (selIdx >= 0 && selIdx < static_cast<int> (currentLayerData.shapes.size()))
                {
                    auto& shape = currentLayerData.shapes[static_cast<size_t> (selIdx)];

                    // Rotation handle hit-test (skip if locked)
                    juce::Point<float> rotHandlePos;
                    if (! shape.locked
                        && getRotationHandlePos (shape, canvasBounds, rotHandlePos)
                        && e.getPosition().toFloat().getDistanceFrom (rotHandlePos) < 8.0f)
                    {
                        pushUndo();
                        isRotating = true;
                        rotateShapeIdx = selIdx;
                        shapeStartRotation = shape.rotation;

                        auto pivot = juce::Point<float> (shape.posX, shape.posY);
                        rotateStartAngle = std::atan2 (stagePos.x - pivot.x, -(stagePos.y - pivot.y));
                        repaint();
                        return;
                    }

                    // Scale corner handle hit-test (skip if locked)
                    int cornerIdx = shape.locked ? -1 : hitTestScaleHandle (e.getPosition().toFloat(), shape, canvasBounds);
                    if (cornerIdx >= 0)
                    {
                        pushUndo();
                        draggingScaleHandle = cornerIdx;
                        scaleHandleShapeIdx = selIdx;
                        shapeStartScaleX = shape.scaleX;
                        shapeStartScaleY = shape.scaleY;
                        dragStartStage = stagePos;
                        repaint();
                        return;
                    }
                }
            }

            int hitIdx = hitTestShape (stagePos);

            if (hitIdx >= 0)
            {
                if (e.mods.isShiftDown())
                {
                    // Toggle selection
                    auto it = std::find (selectedShapeIndices.begin(), selectedShapeIndices.end(), hitIdx);
                    if (it != selectedShapeIndices.end())
                        selectedShapeIndices.erase (it);
                    else
                        selectedShapeIndices.push_back (hitIdx);
                }
                else if (std::find (selectedShapeIndices.begin(), selectedShapeIndices.end(), hitIdx)
                         == selectedShapeIndices.end())
                {
                    selectedShapeIndices.clear();
                    selectedShapeIndices.push_back (hitIdx);
                }

                pushUndo();
                isDragging = true;
                dragStartStage = stagePos;
                updateShapePropertyPanel();
            }
            else
            {
                selectedShapeIndices.clear();
                isRubberBanding = true;
                rubberBandStart = e.getPosition();
                rubberBandRect = {};
                setShapePropertiesVisible (false);
            }
        }
        else if (currentTool == Tool::Fill)
        {
            int hitIdx = hitTestShape (stagePos);
            if (hitIdx >= 0)
            {
                pushUndo();
                auto& shape = currentLayerData.shapes[static_cast<size_t> (hitIdx)];
                shape.fillType = GradientMap::FillType::Uniform;
                shape.fillValue = currentFillValue;

                selectedShapeIndices.clear();
                selectedShapeIndices.push_back (hitIdx);
                updateShapePropertyPanel();
                saveCurrentLayerToValueTree();
            }
        }
        else if (currentTool == Tool::LinearGradient)
        {
            // Check if clicking a gradient handle first
            if (tryStartGradientHandleDrag (e.getPosition(), canvasBounds))
                return;

            int hitIdx = hitTestShape (stagePos);
            if (hitIdx >= 0)
            {
                pushUndo();
                auto& shape = currentLayerData.shapes[static_cast<size_t> (hitIdx)];
                if (shape.fillType != GradientMap::FillType::LinearGradient)
                {
                    shape.fillType = GradientMap::FillType::LinearGradient;
                    // Default: horizontal gradient, grey-to-grey (not black-to-white)
                    shape.linearGradient = { -1.0f, 0.0f, 0.8f, 1.0f, 0.0f, 0.2f };
                }

                selectedShapeIndices.clear();
                selectedShapeIndices.push_back (hitIdx);
                gradientEditShapeIdx = hitIdx;
                updateShapePropertyPanel();
                saveCurrentLayerToValueTree();
            }
        }
        else if (currentTool == Tool::RadialGradient)
        {
            if (tryStartGradientHandleDrag (e.getPosition(), canvasBounds))
                return;

            int hitIdx = hitTestShape (stagePos);
            if (hitIdx >= 0)
            {
                pushUndo();
                auto& shape = currentLayerData.shapes[static_cast<size_t> (hitIdx)];
                if (shape.fillType != GradientMap::FillType::RadialGradient)
                {
                    shape.fillType = GradientMap::FillType::RadialGradient;
                    shape.radialGradient = { 0.0f, 0.0f, 0.8f, 1.0f, 0.2f };
                }

                selectedShapeIndices.clear();
                selectedShapeIndices.push_back (hitIdx);
                gradientEditShapeIdx = hitIdx;
                updateShapePropertyPanel();
                saveCurrentLayerToValueTree();
            }
        }
        else if (currentTool == Tool::DrawRect || currentTool == Tool::DrawEllipse)
        {
            isCreating = true;
            createStartScreen = e.getPosition();
            createCurrentScreen = e.getPosition();
            createStartStage = stagePos;
        }
        else if (currentTool == Tool::DrawPolygon)
        {
            if (! isBuildingPolygon)
            {
                isBuildingPolygon = true;
                polygonVertices.clear();
            }
            polygonVertices.push_back (stagePos);
        }

        repaint();
    }

    void mouseDrag (const juce::MouseEvent& e) override
    {
        if (e.eventComponent != this)
            return;

        auto canvasBounds = getCanvasBounds();

        if (isPanning)
        {
            viewOffset.x = panStart.x + static_cast<float> (e.getDistanceFromDragStartX());
            viewOffset.y = panStart.y + static_cast<float> (e.getDistanceFromDragStartY());
            repaint();
            return;
        }

        // Origin handle dragging (rotate position around origin + scale shape size)
        if (isDraggingOriginHandle)
        {
            auto stagePos = screenToStage (e.getPosition(), canvasBounds);
            float currentAngle = std::atan2 (stagePos.x, -stagePos.y);
            float currentDist = std::hypot (stagePos.x, stagePos.y);

            float deltaAngle = currentAngle - originHandleStartAngle;
            float scaleFactor = (originHandleStartDist > 0.01f)
                                ? currentDist / originHandleStartDist : 1.0f;
            scaleFactor = juce::jlimit (0.1f, 10.0f, scaleFactor);

            if (e.mods.isShiftDown())
                deltaAngle = std::round (deltaAngle / juce::degreesToRadians (15.0f))
                             * juce::degreesToRadians (15.0f);

            for (size_t i = 0; i < originDragStarts.size() && i < selectedShapeIndices.size(); ++i)
            {
                auto& shape = currentLayerData.shapes[static_cast<size_t> (selectedShapeIndices[i])];
                auto& ds = originDragStarts[i];

                float newAngle = ds.angleFromOrigin + deltaAngle;
                shape.posX = ds.distFromOrigin * std::sin (newAngle);
                shape.posY = -ds.distFromOrigin * std::cos (newAngle);
                shape.scaleX = juce::jmax (0.05f, ds.scaleX * scaleFactor);
                shape.scaleY = juce::jmax (0.05f, ds.scaleY * scaleFactor);
            }
            repaint();
            return;
        }

        // Vertex dragging
        if (editVerticesMode && draggedVertexIndex >= 0 && selectedShapeIndices.size() == 1)
        {
            int selIdx = selectedShapeIndices[0];
            if (selIdx >= 0 && selIdx < static_cast<int> (currentLayerData.shapes.size()))
            {
                auto& shape = currentLayerData.shapes[static_cast<size_t> (selIdx)];
                auto stagePos = screenToStage (e.getPosition(), canvasBounds);
                auto localPos = stageToShapeLocal (stagePos, shape);

                if (draggedVertexIndex < static_cast<int> (shape.vertices.size()))
                {
                    shape.vertices[static_cast<size_t> (draggedVertexIndex)] = localPos;
                    repaint();
                }
            }
            return;
        }

        // Rotation dragging
        if (isRotating && rotateShapeIdx >= 0
            && rotateShapeIdx < static_cast<int> (currentLayerData.shapes.size()))
        {
            auto stagePos = screenToStage (e.getPosition(), canvasBounds);
            auto& shape = currentLayerData.shapes[static_cast<size_t> (rotateShapeIdx)];
            auto pivot = juce::Point<float> (shape.posX, shape.posY);
            float currentAngle = std::atan2 (stagePos.x - pivot.x, -(stagePos.y - pivot.y));
            float deltaAngle = juce::radiansToDegrees (currentAngle - rotateStartAngle);

            float newRotation = shapeStartRotation + deltaAngle;
            if (e.mods.isShiftDown())
                newRotation = std::round (newRotation / 15.0f) * 15.0f;

            shape.rotation = newRotation;
            repaint();
            return;
        }

        // Scale handle dragging
        if (draggingScaleHandle >= 0 && scaleHandleShapeIdx >= 0
            && scaleHandleShapeIdx < static_cast<int> (currentLayerData.shapes.size()))
        {
            auto stagePos = screenToStage (e.getPosition(), canvasBounds);
            auto& shape = currentLayerData.shapes[static_cast<size_t> (scaleHandleShapeIdx)];

            // For polygons, drag vertex directly (like vertex edit mode)
            if (shape.type == GradientMap::ShapeType::Polygon
                && draggingScaleHandle < static_cast<int> (shape.vertices.size()))
            {
                auto localPos = stageToShapeLocal (stagePos, shape);
                shape.vertices[static_cast<size_t> (draggingScaleHandle)] = localPos;
                repaint();
                return;
            }

            // Rectangle/Ellipse: scale from center
            auto pivot = juce::Point<float> (shape.posX, shape.posY);
            auto rotInverse = juce::AffineTransform::rotation (juce::degreesToRadians (shape.rotation)).inverted();
            auto relStage = stagePos - pivot;
            auto rotatedRel = relStage.transformedBy (rotInverse);

            float newScaleX = juce::jmax (0.05f, std::abs (rotatedRel.x));
            float newScaleY = juce::jmax (0.05f, std::abs (rotatedRel.y));

            if (e.mods.isShiftDown())
            {
                float uniform = juce::jmax (newScaleX, newScaleY);
                newScaleX = uniform;
                newScaleY = uniform;
            }

            shape.scaleX = newScaleX;
            shape.scaleY = newScaleY;
            repaint();
            return;
        }

        if (draggingGradientHandle >= 0 && gradientEditShapeIdx >= 0
            && gradientEditShapeIdx < static_cast<int> (currentLayerData.shapes.size()))
        {
            auto stagePos = screenToStage (e.getPosition(), canvasBounds);
            auto& shape = currentLayerData.shapes[static_cast<size_t> (gradientEditShapeIdx)];
            auto localPos = stageToShapeLocal (stagePos, shape);

            if (shape.fillType == GradientMap::FillType::LinearGradient)
            {
                if (draggingGradientHandle == 0)
                { shape.linearGradient.x1 = localPos.x; shape.linearGradient.y1 = localPos.y; }
                else
                { shape.linearGradient.x2 = localPos.x; shape.linearGradient.y2 = localPos.y; }
            }
            else if (shape.fillType == GradientMap::FillType::RadialGradient)
            {
                if (draggingGradientHandle == 0)
                { shape.radialGradient.cx = localPos.x; shape.radialGradient.cy = localPos.y; }
                else
                {
                    float dx = localPos.x - shape.radialGradient.cx;
                    float dy = localPos.y - shape.radialGradient.cy;
                    shape.radialGradient.radius = std::sqrt (dx * dx + dy * dy);
                }
            }
            repaint();
            return;
        }

        if (isDragging && ! selectedShapeIndices.empty())
        {
            auto stagePos = screenToStage (e.getPosition(), canvasBounds);
            float dx = stagePos.x - dragStartStage.x;
            float dy = stagePos.y - dragStartStage.y;

            for (int idx : selectedShapeIndices)
            {
                if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                {
                    auto& shape = currentLayerData.shapes[static_cast<size_t> (idx)];
                    if (! shape.locked)
                    {
                        shape.posX += dx;
                        shape.posY += dy;
                    }
                }
            }

            dragStartStage = stagePos;
            repaint();
        }

        if (isRubberBanding)
        {
            rubberBandRect = juce::Rectangle<int> (rubberBandStart, e.getPosition());
            repaint();
        }

        if (isCreating)
        {
            createCurrentScreen = e.getPosition();
            repaint();
        }
    }

    void mouseUp (const juce::MouseEvent& e) override
    {
        if (e.eventComponent != this)
            return;

        auto canvasBounds = getCanvasBounds();

        if (isPanning)
        {
            isPanning = false;
            return;
        }

        if (isDraggingOriginHandle)
        {
            isDraggingOriginHandle = false;
            originDragStarts.clear();
            saveCurrentLayerToValueTree();
            return;
        }

        if (draggedVertexIndex >= 0)
        {
            draggedVertexIndex = -1;
            isDragging = false;
            saveCurrentLayerToValueTree();
            return;
        }

        if (isRotating)
        {
            isRotating = false;
            rotateShapeIdx = -1;
            saveCurrentLayerToValueTree();
            return;
        }

        if (draggingScaleHandle >= 0)
        {
            draggingScaleHandle = -1;
            scaleHandleShapeIdx = -1;
            saveCurrentLayerToValueTree();
            return;
        }

        if (draggingGradientHandle >= 0)
        {
            draggingGradientHandle = -1;
            saveCurrentLayerToValueTree();
            return;
        }

        if (isDragging)
        {
            isDragging = false;
            saveCurrentLayerToValueTree();
        }

        if (isRubberBanding)
        {
            isRubberBanding = false;
            // Select shapes inside rubber band
            selectedShapeIndices.clear();
            for (int i = 0; i < static_cast<int> (currentLayerData.shapes.size()); ++i)
            {
                auto& shape = currentLayerData.shapes[static_cast<size_t> (i)];
                auto screenPos = stageToScreen ({ shape.posX, shape.posY }, canvasBounds);
                if (rubberBandRect.contains (screenPos))
                    selectedShapeIndices.push_back (i);
            }
            updateShapePropertyPanel();
            repaint();
        }

        if (isCreating)
        {
            isCreating = false;
            auto stageEnd = screenToStage (e.getPosition(), canvasBounds);

            GradientMap::Shape newShape;
            newShape.type = (currentTool == Tool::DrawRect) ? GradientMap::ShapeType::Rectangle
                                                             : GradientMap::ShapeType::Ellipse;
            newShape.posX = (createStartStage.x + stageEnd.x) * 0.5f;
            newShape.posY = (createStartStage.y + stageEnd.y) * 0.5f;
            newShape.scaleX = std::abs (stageEnd.x - createStartStage.x) * 0.5f;
            newShape.scaleY = std::abs (stageEnd.y - createStartStage.y) * 0.5f;
            newShape.fillValue = 1.0f;
            newShape.order = static_cast<int> (currentLayerData.shapes.size());

            if (newShape.scaleX > 0.05f && newShape.scaleY > 0.05f)
            {
                pushUndo();
                currentLayerData.shapes.push_back (newShape);
                selectedShapeIndices.clear();
                selectedShapeIndices.push_back (static_cast<int> (currentLayerData.shapes.size()) - 1);
                updateShapePropertyPanel();
                saveCurrentLayerToValueTree();
            }

            repaint();
        }

        // Unconditional reset — prevents stale rubber band if mouseUp was missed
        isRubberBanding = false;
    }

    void mouseDoubleClick (const juce::MouseEvent& e) override
    {
        if (e.eventComponent != this)
            return;

        if (isBuildingPolygon && polygonVertices.size() >= 3)
        {
            GradientMap::Shape newShape;
            newShape.type = GradientMap::ShapeType::Polygon;

            // Calculate centroid
            float cx = 0, cy = 0;
            for (auto& v : polygonVertices) { cx += v.x; cy += v.y; }
            cx /= static_cast<float> (polygonVertices.size());
            cy /= static_cast<float> (polygonVertices.size());

            newShape.posX = cx;
            newShape.posY = cy;
            newShape.scaleX = 1.0f;
            newShape.scaleY = 1.0f;

            // Store vertices relative to centroid
            for (auto& v : polygonVertices)
                newShape.vertices.push_back ({ v.x - cx, v.y - cy });

            newShape.fillValue = 1.0f;
            newShape.order = static_cast<int> (currentLayerData.shapes.size());

            pushUndo();
            currentLayerData.shapes.push_back (newShape);
            selectedShapeIndices.clear();
            selectedShapeIndices.push_back (static_cast<int> (currentLayerData.shapes.size()) - 1);
            updateShapePropertyPanel();
            saveCurrentLayerToValueTree();

            isBuildingPolygon = false;
            polygonVertices.clear();
            repaint();
        }
        else if (editVerticesMode && selectedShapeIndices.size() == 1)
        {
            auto canvasBounds = getCanvasBounds();
            int selIdx = selectedShapeIndices[0];
            if (selIdx >= 0 && selIdx < static_cast<int> (currentLayerData.shapes.size()))
            {
                auto& shape = currentLayerData.shapes[static_cast<size_t> (selIdx)];
                if (shape.type == GradientMap::ShapeType::Polygon && ! shape.vertices.empty())
                {
                    auto mouseScreen = e.getPosition().toFloat();

                    // 1) Hit-test vertices — double-click to delete (min 3)
                    for (int vi = 0; vi < static_cast<int> (shape.vertices.size()); ++vi)
                    {
                        auto screenP = stageToScreen (shapeLocalToStage (shape.vertices[static_cast<size_t> (vi)], shape), canvasBounds).toFloat();
                        if (mouseScreen.getDistanceFrom (screenP) < 8.0f)
                        {
                            if (shape.vertices.size() > 3)
                            {
                                pushUndo();
                                shape.vertices.erase (shape.vertices.begin() + vi);
                                saveCurrentLayerToValueTree();
                                repaint();
                            }
                            return;
                        }
                    }

                    // 2) Hit-test segments — double-click to insert vertex
                    int numVerts = static_cast<int> (shape.vertices.size());
                    for (int vi = 0; vi < numVerts; ++vi)
                    {
                        int next = (vi + 1) % numVerts;
                        auto screenA = stageToScreen (shapeLocalToStage (shape.vertices[static_cast<size_t> (vi)], shape), canvasBounds).toFloat();
                        auto screenB = stageToScreen (shapeLocalToStage (shape.vertices[static_cast<size_t> (next)], shape), canvasBounds).toFloat();

                        // Closest point on segment AB to mouse
                        auto ab = screenB - screenA;
                        float abLen2 = ab.x * ab.x + ab.y * ab.y;
                        if (abLen2 < 1.0f) continue;
                        float t = juce::jlimit (0.0f, 1.0f, ((mouseScreen - screenA).getDotProduct (ab)) / abLen2);
                        auto closest = screenA + ab * t;

                        if (mouseScreen.getDistanceFrom (closest) < 8.0f)
                        {
                            pushUndo();
                            auto stagePos = screenToStage (e.getPosition(), canvasBounds);
                            auto localPos = stageToShapeLocal (stagePos, shape);
                            shape.vertices.insert (shape.vertices.begin() + next, localPos);
                            saveCurrentLayerToValueTree();
                            repaint();
                            return;
                        }
                    }
                }
            }
        }
        else
        {
            juce::ignoreUnused (e);
        }
    }

    void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
    {
        if (e.eventComponent != this)
            return;

        if (getCanvasBounds().contains (e.getPosition()))
        {
            float zoomFactor = (wheel.deltaY > 0) ? 1.15f : (1.0f / 1.15f);
            viewScale = juce::jlimit (5.0f, 500.0f, viewScale * zoomFactor);
            repaint();
        }
    }

    void mouseEnter (const juce::MouseEvent& e) override
    {
        if (statusBar != nullptr)
        {
            auto* comp = e.eventComponent;
            while (comp != nullptr)
            {
                auto it = helpTextMap.find (comp);
                if (it != helpTextMap.end())
                {
                    statusBar->setHelpText (it->second);
                    return;
                }
                comp = comp->getParentComponent();
            }
        }
    }

    void mouseExit (const juce::MouseEvent&) override
    {
        if (statusBar != nullptr)
            statusBar->clearText();
    }

    bool keyPressed (const juce::KeyPress& key) override
    {
        if (key == juce::KeyPress::deleteKey || key == juce::KeyPress::backspaceKey)
        {
            deleteSelectedShapes();
            return true;
        }
        if (key == juce::KeyPress ('c', juce::ModifierKeys::commandModifier, 0))
        {
            onCopy();
            return true;
        }
        if (key == juce::KeyPress ('v', juce::ModifierKeys::commandModifier, 0))
        {
            onPaste();
            return true;
        }
        if (key == juce::KeyPress ('z', juce::ModifierKeys::ctrlModifier, 0))
        {
            undo();
            return true;
        }
        if (key == juce::KeyPress ('z', juce::ModifierKeys::ctrlModifier
                                        | juce::ModifierKeys::shiftModifier, 0))
        {
            redo();
            return true;
        }
        if (key == juce::KeyPress ('y', juce::ModifierKeys::ctrlModifier, 0))
        {
            redo();
            return true;
        }

        // Stacking order: Ctrl+] / Ctrl+[ step, with Shift to the front / back.
        // ] and [ need AltGr on AZERTY, so Page Up / Page Down step and
        // Home / End jump as well, on any keyboard layout.
        const auto ctrlShift = juce::ModifierKeys::ctrlModifier | juce::ModifierKeys::shiftModifier;
        if (key == juce::KeyPress (']', juce::ModifierKeys::ctrlModifier, 0) || key == juce::KeyPress::pageUpKey)
        {
            reorderSelectedShapes (Reorder::Forward);
            return true;
        }
        if (key == juce::KeyPress ('[', juce::ModifierKeys::ctrlModifier, 0) || key == juce::KeyPress::pageDownKey)
        {
            reorderSelectedShapes (Reorder::Backward);
            return true;
        }
        if (key == juce::KeyPress (']', ctrlShift, 0) || key == juce::KeyPress::homeKey)
        {
            reorderSelectedShapes (Reorder::ToFront);
            return true;
        }
        if (key == juce::KeyPress ('[', ctrlShift, 0) || key == juce::KeyPress::endKey)
        {
            reorderSelectedShapes (Reorder::ToBack);
            return true;
        }
        return false;
    }

    HelpCardButton& getHelpButton() { return gradMapHelpButton; }

private:
    //==========================================================================
    // Data
    //==========================================================================

    juce::ValueTree gradientMapsTree;
    GradientMap::Layer currentLayerData;
    int activeLayer = 0;
    Tool currentTool = Tool::Select;

    // Stage config
    int stageShape = 0;
    float stageWidth = 20.0f, stageDepth = 10.0f, stageDiameter = 20.0f;
    float originWidth = 0.0f, originDepth = -5.0f;
    float stageMinX = -10.0f, stageMaxX = 10.0f;
    float stageMinY = -10.0f, stageMaxY = 0.0f;

    // View state
    float viewScale = 30.0f;        // Pixels per meter
    juce::Point<float> viewOffset;  // Screen offset from center

    // Interaction state
    std::vector<int> selectedShapeIndices;
    bool isDragging = false;
    bool isPanning = false;
    bool isRubberBanding = false;
    bool isCreating = false;
    bool isBuildingPolygon = false;
    juce::Point<float> dragStartStage;
    juce::Point<float> panStart;
    juce::Point<int> rubberBandStart;
    juce::Rectangle<int> rubberBandRect;
    juce::Point<int> createStartScreen, createCurrentScreen;
    juce::Point<float> createStartStage;
    std::vector<juce::Point<float>> polygonVertices;

    bool isLoadingData = false;
    bool hasInitialView = false;

    // Layout scaling
    float layoutScale = 1.0f;
    int scaled (int ref) const { return juce::jmax (static_cast<int> (ref * 0.65f), static_cast<int> (ref * layoutScale)); }
    float heightRatio = 1.0f;

    // Input position marker
    float inputStageX = 0.0f, inputStageY = 0.0f;
    int inputChannelIndex = -1; // -1 = no marker
    bool showInputMarker = false;

    // Vertex editing mode
    bool editVerticesMode = false;
    int draggedVertexIndex = -1;

    //==========================================================================
    // Toolbar UI
    //==========================================================================

    HelpCardButton gradMapHelpButton;
    HelpCard gradMapHelpCard;

    juce::TextButton selectToolBtn, rectToolBtn, ellipseToolBtn, polygonToolBtn;
    juce::TextButton editPointsBtn;
    juce::TextButton fillToolBtn, linearGradToolBtn, radialGradToolBtn;
    juce::TextButton layerEnableBtn[3];

    /** Small toggle button that paints an eye icon instead of text */
    class EyeButton : public juce::ToggleButton
    {
    public:
        juce::Colour layerColour { juce::Colours::white };

        void paintButton (juce::Graphics& g, bool isHighlighted, bool isDown) override
        {
            auto b = getLocalBounds().toFloat().reduced (3.0f, 5.0f);
            float cx = b.getCentreX(), cy = b.getCentreY();
            float hw = b.getWidth() * 0.48f, hh = b.getHeight() * 0.38f;

            bool open = getToggleState();
            float alpha = 1.0f;
            if (isHighlighted) alpha = 1.0f;
            (void) isDown;

            // ON: layer colour.  OFF: a theme-aware mid-grey so the icon stays
            // readable on both the dark and the light property panel.
            auto col = open ? layerColour.withAlpha (alpha)
                            : ColorScheme::get().textSecondary.withAlpha (alpha);
            g.setColour (col);

            // Eye outline (two arcs)
            juce::Path eye;
            eye.startNewSubPath (cx - hw, cy);
            eye.cubicTo (cx - hw * 0.5f, cy - hh, cx + hw * 0.5f, cy - hh, cx + hw, cy);
            eye.cubicTo (cx + hw * 0.5f, cy + hh, cx - hw * 0.5f, cy + hh, cx - hw, cy);
            eye.closeSubPath();
            g.strokePath (eye, juce::PathStrokeType (1.2f));

            // Pupil
            if (open)
            {
                float r = hh * 0.45f;
                g.fillEllipse (cx - r, cy - r, r * 2.0f, r * 2.0f);
            }
            else
            {
                // Slash through eye when hidden
                g.drawLine (cx - hw * 0.7f, cy + hh * 0.8f,
                            cx + hw * 0.7f, cy - hh * 0.8f, 1.5f);
            }
        }
    };
    EyeButton layerVisibleBtn[3];

    /** Small toggle button that paints a power icon */
    class PowerButton : public juce::ToggleButton
    {
    public:
        juce::Colour layerColour { juce::Colours::white };

        void paintButton (juce::Graphics& g, bool isHighlighted, bool isDown) override
        {
            auto b = getLocalBounds().toFloat().reduced (3.0f, 5.0f);
            float cx = b.getCentreX(), cy = b.getCentreY();
            float r = juce::jmin (b.getWidth(), b.getHeight()) * 0.4f;

            bool on = getToggleState();
            (void) isHighlighted;
            (void) isDown;

            // ON: layer colour.  OFF: a theme-aware mid-grey so the icon stays
            // readable on both the dark and the light property panel.
            auto col = on ? layerColour
                          : ColorScheme::get().textSecondary;
            g.setColour (col);

            // Arc (open at top)
            juce::Path arc;
            float startAngle = juce::degreesToRadians (50.0f);
            float endAngle   = juce::degreesToRadians (310.0f);
            arc.addArc (cx - r, cy - r, r * 2.0f, r * 2.0f, startAngle, endAngle, true);
            g.strokePath (arc, juce::PathStrokeType (1.5f));

            // Vertical line at top
            g.drawLine (cx, cy - r * 1.1f, cx, cy - r * 0.1f, 1.5f);
        }
    };
    PowerButton layerEnabledBtn[3];
    TypedTextField::EditTracker typedEdits;

    // Property panel UI — Layer
    juce::Label whiteValueLabel, blackValueLabel, curveLabel;
    juce::TextEditor whiteValueEditor, blackValueEditor;
    WfsBidirectionalSlider curveSlider;
    juce::TextEditor curveValueEditor;

    juce::Label mappingHintLabel;
    juce::Label heightWarningLabel;

    // Property panel UI — Shape
    juce::Label shapeNameLabel, shapeFillLabel, shapeBlurLabel;
    juce::TextEditor shapeNameEditor;
    WfsGreyscaleSlider shapeFillValueSlider;
    juce::TextEditor shapeFillValueEditor;
    WfsStandardSlider shapeBlurSlider { 0.0f, 5.0f };
    juce::TextEditor shapeBlurEditor;
    juce::TextButton shapeEnableBtn, shapeLockBtn;
    LongPressButton shapeDeleteBtn;
    juce::TextButton shapeBackwardBtn, shapeForwardBtn, shapeToBackBtn, shapeToFrontBtn;

    // Gradient value sliders
    juce::Label gradValue1Label, gradValue2Label;
    WfsGreyscaleSlider gradValue1Slider, gradValue2Slider;
    juce::TextEditor gradValue1Editor, gradValue2Editor;

    // Copy/paste
    juce::TextButton copyBtn, pasteBtn;

    // Separator line Y positions (set in resized, drawn in paint)
    int separatorY1 = 0, separatorY2 = 0, separatorY3 = 0, layerHeaderY = 0;

    // Fill tool state
    float currentFillValue = 1.0f;
    int draggingGradientHandle = -1;   // -1=none, 0=start/center, 1=end/edge
    int gradientEditShapeIdx = -1;     // Shape whose gradient handles are shown

    // Scale/Rotate state
    int draggingScaleHandle = -1;      // -1=none, 0-3=corner index
    int scaleHandleShapeIdx = -1;
    bool isRotating = false;
    int rotateShapeIdx = -1;
    float rotateStartAngle = 0.0f;
    float shapeStartRotation = 0.0f;
    float shapeStartScaleX = 0.0f, shapeStartScaleY = 0.0f;
    // Origin-based handle state
    bool isDraggingOriginHandle = false;
    float originHandleStartAngle = 0.0f;
    float originHandleStartDist = 0.0f;
    struct OriginDragStart {
        float posX, posY, scaleX, scaleY;
        float angleFromOrigin, distFromOrigin;
    };
    std::vector<OriginDragStart> originDragStarts;

    // Undo/Redo — layer-level snapshots
    std::vector<GradientMap::Layer> undoStack;
    std::vector<GradientMap::Layer> redoStack;
    static constexpr int maxUndoLevels = 50;

    void pushUndo()
    {
        undoStack.push_back (currentLayerData);
        if (static_cast<int> (undoStack.size()) > maxUndoLevels)
            undoStack.erase (undoStack.begin());
        redoStack.clear();
    }

    void undo()
    {
        if (undoStack.empty()) return;
        redoStack.push_back (currentLayerData);
        currentLayerData = undoStack.back();
        undoStack.pop_back();
        endGesture();
        selectedShapeIndices.clear();
        saveCurrentLayerToValueTree();
        updateShapePropertyPanel();
        repaint();
    }

    void redo()
    {
        if (redoStack.empty()) return;
        undoStack.push_back (currentLayerData);
        currentLayerData = redoStack.back();
        redoStack.pop_back();
        endGesture();
        selectedShapeIndices.clear();
        saveCurrentLayerToValueTree();
        updateShapePropertyPanel();
        repaint();
    }

    //==========================================================================
    // Layer Value Bounds
    //==========================================================================

    static LayerValueBounds getLayerBounds (int layer)
    {
        return getLayerValueBounds (layer);
    }

    //==========================================================================
    // Theme Helpers
    //==========================================================================

    bool isLightTheme() const
    {
        // Gradient map is rendered in dark-theme colors regardless of global theme,
        // so gradient values display consistently in all color schemes.
        return false;
    }

    /** Map a greyscale value for display: inverted in light theme so dark = full effect */
    float displayGrey (float v) const
    {
        return isLightTheme() ? (1.0f - v) : v;
    }

    //==========================================================================
    // Coordinate Transforms (matching MapTab pattern)
    //==========================================================================

    juce::Point<int> stageToScreen (juce::Point<float> stage, const juce::Rectangle<int>& canvas) const
    {
        float cx = canvas.getCentreX() + stage.x * viewScale + viewOffset.x;
        float cy = canvas.getCentreY() - stage.y * viewScale + viewOffset.y;
        return { juce::roundToInt (cx), juce::roundToInt (cy) };
    }

    juce::Point<float> screenToStage (juce::Point<int> screen, const juce::Rectangle<int>& canvas) const
    {
        float sx = (static_cast<float> (screen.x) - canvas.getCentreX() - viewOffset.x) / viewScale;
        float sy = (canvas.getCentreY() + viewOffset.y - static_cast<float> (screen.y)) / viewScale;
        return { sx, sy };
    }

    juce::Rectangle<int> getCanvasBounds() const
    {
        auto b = getLocalBounds();
        int panelWidth = juce::jmax (200, b.getWidth() * 21 / 100);
        b.removeFromRight (panelWidth);
        return b;
    }

    juce::Rectangle<int> getPropertyPanelBounds() const
    {
        auto b = getLocalBounds();
        int panelWidth = juce::jmax (200, b.getWidth() * 21 / 100);
        return b.removeFromRight (panelWidth);
    }

    //==========================================================================
    // Stage Bounds
    //==========================================================================

    void recalculateStageBounds()
    {
        if (stageShape == 0)  // Box
        {
            float halfW = stageWidth * 0.5f;
            float halfD = stageDepth * 0.5f;
            stageMinX = -halfW - originWidth;
            stageMaxX =  halfW - originWidth;
            stageMinY = -halfD - originDepth;
            stageMaxY =  halfD - originDepth;
        }
        else  // Cylinder / Dome
        {
            float half = stageDiameter * 0.5f;
            stageMinX = -half - originWidth;
            stageMaxX =  half - originWidth;
            stageMinY = -half - originDepth;
            stageMaxY =  half - originDepth;
        }
    }

    void resetView()
    {
        auto canvas = getCanvasBounds();
        if (canvas.isEmpty()) return;

        float stageW = stageMaxX - stageMinX;
        float stageH = stageMaxY - stageMinY;
        if (stageW <= 0 || stageH <= 0) return;

        float scaleW = canvas.getWidth() * 0.8f / stageW;
        float scaleH = canvas.getHeight() * 0.8f / stageH;
        viewScale = juce::jmin (scaleW, scaleH);

        viewOffset.x = originWidth * viewScale;
        viewOffset.y = -originDepth * viewScale;
    }

    //==========================================================================
    // Shape-Local Coordinate Helpers
    //==========================================================================

    juce::Point<float> stageToShapeLocal (juce::Point<float> stagePos, const GradientMap::Shape& shape) const
    {
        auto transform = juce::AffineTransform::scale (shape.scaleX, shape.scaleY)
                            .rotated (juce::degreesToRadians (shape.rotation))
                            .translated (shape.posX, shape.posY);
        return stagePos.transformedBy (transform.inverted());
    }

    juce::Point<float> shapeLocalToStage (juce::Point<float> localPos, const GradientMap::Shape& shape) const
    {
        auto transform = juce::AffineTransform::scale (shape.scaleX, shape.scaleY)
                            .rotated (juce::degreesToRadians (shape.rotation))
                            .translated (shape.posX, shape.posY);
        return localPos.transformedBy (transform);
    }

    //==========================================================================
    // Selection Handle Helpers (corners + rotation handle positions)
    //==========================================================================

    /** Get the 4 transformed corner positions in screen coords for a shape */
    void getCornerScreenPositions (const GradientMap::Shape& shape, const juce::Rectangle<int>& canvas,
                                   juce::Point<float> outCorners[4]) const
    {
        juce::Point<float> localCorners[4] = { {-1,-1}, {1,-1}, {-1,1}, {1,1} };
        for (int i = 0; i < 4; ++i)
            outCorners[i] = stageToScreen (shapeLocalToStage (localCorners[i], shape), canvas).toFloat();
    }

    /** Get the rotation handle screen position for a shape. Returns false if degenerate. */
    bool getRotationHandlePos (const GradientMap::Shape& shape, const juce::Rectangle<int>& canvas,
                               juce::Point<float>& outPos) const
    {
        juce::Point<float> topLocal = { 0.0f, -1.0f };
        if (shape.type == GradientMap::ShapeType::Polygon && shape.vertices.size() >= 3)
        {
            topLocal = shape.vertices[0];
            for (size_t vi = 1; vi < shape.vertices.size(); ++vi)
                if (shape.vertices[vi].y < topLocal.y)
                    topLocal = shape.vertices[vi];
        }
        auto topCenter = stageToScreen (shapeLocalToStage (topLocal, shape), canvas).toFloat();
        auto shapeCenter = stageToScreen ({ shape.posX, shape.posY }, canvas).toFloat();
        auto dir = topCenter - shapeCenter;
        float dirLen = dir.getDistanceFromOrigin();
        if (dirLen < 0.01f) return false;
        outPos = topCenter + dir * (20.0f / dirLen);
        return true;
    }

    /** Hit-test scale/vertex handles. Returns handle index or -1. */
    int hitTestScaleHandle (juce::Point<float> screenPos, const GradientMap::Shape& shape,
                            const juce::Rectangle<int>& canvas) const
    {
        if (shape.type == GradientMap::ShapeType::Polygon && shape.vertices.size() >= 3)
        {
            // Hit-test polygon vertices
            for (int i = 0; i < static_cast<int> (shape.vertices.size()); ++i)
            {
                auto screenP = stageToScreen (shapeLocalToStage (shape.vertices[static_cast<size_t> (i)], shape), canvas).toFloat();
                if (screenPos.getDistanceFrom (screenP) < 8.0f)
                    return i;
            }
            return -1;
        }

        // Rectangle/Ellipse: 4 unit-square corners
        juce::Point<float> corners[4];
        getCornerScreenPositions (shape, canvas, corners);
        for (int i = 0; i < 4; ++i)
            if (screenPos.getDistanceFrom (corners[i]) < 8.0f)
                return i;
        return -1;
    }

    //==========================================================================
    // Origin Handle Helpers
    //==========================================================================

    juce::Point<float> getSelectionCentroid() const
    {
        juce::Point<float> c { 0.0f, 0.0f };
        int n = 0;
        for (int idx : selectedShapeIndices)
        {
            if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
            {
                const auto& s = currentLayerData.shapes[static_cast<size_t> (idx)];
                c += { s.posX, s.posY };
                ++n;
            }
        }
        return n > 0 ? c / static_cast<float> (n) : c;
    }

    /** Returns the screen position of the origin handle, or nullopt if shapes are too close to origin */
    bool getOriginHandlePos (const juce::Rectangle<int>& canvas, juce::Point<float>& outPos) const
    {
        if (selectedShapeIndices.empty()) return false;
        auto centroid = getSelectionCentroid();
        auto originScreen = stageToScreen ({ 0.0f, 0.0f }, canvas).toFloat();
        auto centroidScreen = stageToScreen (centroid, canvas).toFloat();
        auto dir = centroidScreen - originScreen;
        float dirLen = dir.getDistanceFromOrigin();
        if (dirLen < 5.0f) return false;
        outPos = centroidScreen + dir * (25.0f / dirLen);
        return true;
    }

    //==========================================================================
    // Gradient Handle Hit-Testing & Dragging
    //==========================================================================

    bool tryStartGradientHandleDrag (juce::Point<int> screenPos, const juce::Rectangle<int>& canvas)
    {
        if (gradientEditShapeIdx < 0 || gradientEditShapeIdx >= static_cast<int> (currentLayerData.shapes.size()))
            return false;

        const auto& shape = currentLayerData.shapes[static_cast<size_t> (gradientEditShapeIdx)];
        constexpr float hitRadius = 8.0f;

        if (shape.fillType == GradientMap::FillType::LinearGradient)
        {
            auto p1Screen = stageToScreen (shapeLocalToStage ({ shape.linearGradient.x1, shape.linearGradient.y1 }, shape), canvas);
            auto p2Screen = stageToScreen (shapeLocalToStage ({ shape.linearGradient.x2, shape.linearGradient.y2 }, shape), canvas);

            if (screenPos.toFloat().getDistanceFrom (p1Screen.toFloat()) < hitRadius)
            { pushUndo(); draggingGradientHandle = 0; return true; }
            if (screenPos.toFloat().getDistanceFrom (p2Screen.toFloat()) < hitRadius)
            { pushUndo(); draggingGradientHandle = 1; return true; }
        }
        else if (shape.fillType == GradientMap::FillType::RadialGradient)
        {
            auto centerScreen = stageToScreen (shapeLocalToStage ({ shape.radialGradient.cx, shape.radialGradient.cy }, shape), canvas);
            auto edgeLocal = juce::Point<float> (shape.radialGradient.cx + shape.radialGradient.radius, shape.radialGradient.cy);
            auto edgeScreen = stageToScreen (shapeLocalToStage (edgeLocal, shape), canvas);

            if (screenPos.toFloat().getDistanceFrom (centerScreen.toFloat()) < hitRadius)
            { pushUndo(); draggingGradientHandle = 0; return true; }
            if (screenPos.toFloat().getDistanceFrom (edgeScreen.toFloat()) < hitRadius)
            { pushUndo(); draggingGradientHandle = 1; return true; }
        }

        return false;
    }

    //==========================================================================
    // Drawing
    //==========================================================================

    void drawGrid (juce::Graphics& g, const juce::Rectangle<int>& canvas) const
    {
        g.setColour (isLightTheme() ? juce::Colour (0xFFE0E0E0) : juce::Colour (0xFF222222));

        float left = screenToStage ({ canvas.getX(), 0 }, canvas).x;
        float right = screenToStage ({ canvas.getRight(), 0 }, canvas).x;
        float bottom = screenToStage ({ 0, canvas.getBottom() }, canvas).y;
        float top = screenToStage ({ 0, canvas.getY() }, canvas).y;

        for (float x = std::floor (left); x <= std::ceil (right); x += 1.0f)
        {
            auto p = stageToScreen ({ x, 0 }, canvas);
            g.drawVerticalLine (p.x, static_cast<float> (canvas.getY()), static_cast<float> (canvas.getBottom()));
        }

        for (float y = std::floor (bottom); y <= std::ceil (top); y += 1.0f)
        {
            auto p = stageToScreen ({ 0, y }, canvas);
            g.drawHorizontalLine (p.y, static_cast<float> (canvas.getX()), static_cast<float> (canvas.getRight()));
        }
    }

    void drawStageBackground (juce::Graphics& g, const juce::Rectangle<int>& canvas) const
    {
        // "Zero effect" = black on dark/OLED, white on light
        g.setColour (isLightTheme() ? juce::Colour (0xFFFFFFFF) : juce::Colour (0xFF000000));

        if (stageShape == 0)
        {
            auto topLeft = stageToScreen ({ stageMinX, stageMaxY }, canvas);
            auto bottomRight = stageToScreen ({ stageMaxX, stageMinY }, canvas);
            g.fillRect (juce::Rectangle<int> (topLeft, bottomRight));
        }
        else
        {
            auto center = stageToScreen ({ -originWidth, -originDepth }, canvas);
            float radiusPx = (stageDiameter * 0.5f) * viewScale;
            g.fillEllipse (center.x - radiusPx, center.y - radiusPx,
                           radiusPx * 2, radiusPx * 2);
        }
    }

    void drawStageBounds (juce::Graphics& g, const juce::Rectangle<int>& canvas) const
    {
        g.setColour (juce::Colour (0xFFAAAAAA));

        if (stageShape == 0)
        {
            auto topLeft = stageToScreen ({ stageMinX, stageMaxY }, canvas);
            auto bottomRight = stageToScreen ({ stageMaxX, stageMinY }, canvas);
            g.drawRect (juce::Rectangle<int> (topLeft, bottomRight).toFloat(), 2.0f);
        }
        else
        {
            auto center = stageToScreen ({ -originWidth, -originDepth }, canvas);
            float radiusPx = (stageDiameter * 0.5f) * viewScale;
            g.drawEllipse (center.x - radiusPx, center.y - radiusPx,
                           radiusPx * 2, radiusPx * 2, 2.0f);
        }
    }

    void drawOriginMarker (juce::Graphics& g, const juce::Rectangle<int>& canvas) const
    {
        auto origin = stageToScreen ({ 0.0f, 0.0f }, canvas);
        // Origin marker sits on the dark canvas — use dark-theme text color for visibility.
        g.setColour (ColorScheme::DefaultPalette.textPrimary.withAlpha (0.7f));
        g.drawLine (origin.x - 20.0f, static_cast<float> (origin.y),
                    origin.x + 20.0f, static_cast<float> (origin.y), 1.0f);
        g.drawLine (static_cast<float> (origin.x), origin.y - 20.0f,
                    static_cast<float> (origin.x), origin.y + 20.0f, 1.0f);
        g.drawEllipse (origin.x - 5.0f, origin.y - 5.0f, 10.0f, 10.0f, 1.0f);
    }

    void drawInputMarker (juce::Graphics& g, const juce::Rectangle<int>& canvas) const
    {
        if (! showInputMarker || inputChannelIndex < 0)
            return;

        auto pos = stageToScreen ({ inputStageX, inputStageY }, canvas);
        float px = static_cast<float> (pos.x);
        float py = static_cast<float> (pos.y);

        // Only draw if within canvas
        if (! canvas.contains (pos))
            return;

        auto markerColour = juce::Colour (0xFFFFCC00); // Gold/yellow

        // Crosshair arms (20px)
        g.setColour (markerColour.withAlpha (0.8f));
        g.drawLine (px - 12.0f, py, px - 4.0f, py, 1.5f);
        g.drawLine (px + 4.0f, py, px + 12.0f, py, 1.5f);
        g.drawLine (px, py - 12.0f, px, py - 4.0f, 1.5f);
        g.drawLine (px, py + 4.0f, px, py + 12.0f, 1.5f);

        // Filled circle at center
        g.setColour (markerColour);
        g.fillEllipse (px - 3.0f, py - 3.0f, 6.0f, 6.0f);

        // Channel label
        auto label = "In " + juce::String (inputChannelIndex + 1);
        g.setFont (11.0f);
        g.setColour (markerColour);
        g.drawText (label, juce::Rectangle<float> (px + 10.0f, py - 14.0f, 40.0f, 14.0f),
                    juce::Justification::centredLeft, false);
    }

    void drawLayerShapes (juce::Graphics& g, const juce::Rectangle<int>& canvas,
                          int layerIdx, float alpha) const
    {
        const auto& layerData = (layerIdx == activeLayer) ? currentLayerData : getLayerDataFromTree (layerIdx);

        for (int i = 0; i < static_cast<int> (layerData.shapes.size()); ++i)
        {
            const auto& shape = layerData.shapes[static_cast<size_t> (i)];
            float shapeAlpha = shape.enabled ? alpha : alpha * 0.2f;
            juce::Path path = shape.getPath();

            // Stage → screen transform
            float cx = static_cast<float> (canvas.getCentreX()) + viewOffset.x;
            float cy = static_cast<float> (canvas.getCentreY()) + viewOffset.y;

            auto stageToScreenTransform = juce::AffineTransform::scale (viewScale, -viewScale)
                                              .translated (cx, cy);

            path.applyTransform (stageToScreenTransform);

            // Skip degenerate paths — avoids Direct2D initialiseBitmapData assertion
            auto pathBounds = path.getBounds();
            if (pathBounds.isEmpty() || pathBounds.getWidth() < 0.5f || pathBounds.getHeight() < 0.5f)
                continue;

            // Draw fill based on fill type (using displayGrey for theme-correct rendering)
            if (shape.fillType == GradientMap::FillType::LinearGradient)
            {
                auto p1Stage = shapeLocalToStage ({ shape.linearGradient.x1, shape.linearGradient.y1 }, shape);
                auto p2Stage = shapeLocalToStage ({ shape.linearGradient.x2, shape.linearGradient.y2 }, shape);
                auto p1Scr = stageToScreen (p1Stage, canvas);
                auto p2Scr = stageToScreen (p2Stage, canvas);

                auto c1Lin = juce::Colour::greyLevel (displayGrey (shape.linearGradient.value1)).withAlpha (shapeAlpha);
                auto c2Lin = juce::Colour::greyLevel (displayGrey (shape.linearGradient.value2)).withAlpha (shapeAlpha);
                float linDist = p1Scr.toFloat().getDistanceFrom (p2Scr.toFloat());
                if (linDist < 1.0f)
                {
                    g.setColour (c1Lin.interpolatedWith (c2Lin, 0.5f));
                }
                else
                {
                    juce::ColourGradient grad (c1Lin, static_cast<float> (p1Scr.x), static_cast<float> (p1Scr.y),
                                               c2Lin, static_cast<float> (p2Scr.x), static_cast<float> (p2Scr.y), false);
                    g.setGradientFill (grad);
                }
            }
            else if (shape.fillType == GradientMap::FillType::RadialGradient)
            {
                auto centerStage = shapeLocalToStage ({ shape.radialGradient.cx, shape.radialGradient.cy }, shape);
                auto edgeStage = shapeLocalToStage ({ shape.radialGradient.cx + shape.radialGradient.radius, shape.radialGradient.cy }, shape);
                auto cScr = stageToScreen (centerStage, canvas);
                auto eScr = stageToScreen (edgeStage, canvas);
                float rPx = cScr.toFloat().getDistanceFrom (eScr.toFloat());

                auto cCenter = juce::Colour::greyLevel (displayGrey (shape.radialGradient.centerValue)).withAlpha (shapeAlpha);
                auto cEdge   = juce::Colour::greyLevel (displayGrey (shape.radialGradient.edgeValue)).withAlpha (shapeAlpha);
                if (rPx < 1.0f)
                {
                    g.setColour (cCenter.interpolatedWith (cEdge, 0.5f));
                }
                else
                {
                    juce::ColourGradient grad (cCenter, static_cast<float> (cScr.x), static_cast<float> (cScr.y),
                                               cEdge, static_cast<float> (cScr.x) + rPx, static_cast<float> (cScr.y), true);
                    g.setGradientFill (grad);
                }
            }
            else
            {
                g.setColour (juce::Colour::greyLevel (displayGrey (shape.fillValue)).withAlpha (shapeAlpha));
            }
            g.fillPath (path);

            // Draw outline — tinted with layer color
            bool isSelected = (layerIdx == activeLayer) &&
                              std::find (selectedShapeIndices.begin(), selectedShapeIndices.end(), i)
                                  != selectedShapeIndices.end();

            // Outline always visible — boost alpha for non-active layers
            float outlineAlpha = juce::jmax (0.4f, shapeAlpha);
            if (isSelected)
            {
                g.setColour (getLayerColour (layerIdx).withAlpha (outlineAlpha));
                g.strokePath (path, juce::PathStrokeType (2.5f));
            }
            else
            {
                g.setColour (getLayerColour (layerIdx).withAlpha (outlineAlpha * 0.7f));
                g.strokePath (path, juce::PathStrokeType (1.0f));
            }
        }

        // Draw shape names on active layer
        if (layerIdx == activeLayer)
        {
            g.setColour (getLayerColour (layerIdx).withAlpha (0.9f));
            g.setFont (12.0f);
            for (const auto& shape : layerData.shapes)
            {
                if (shape.name.isNotEmpty())
                {
                    auto center = stageToScreen ({ shape.posX, shape.posY }, canvas);
                    g.drawText (shape.name,
                                center.x - 60, center.y - 22, 120, 16,
                                juce::Justification::centred, true);
                }
            }
        }
    }

    void drawSelectionHandles (juce::Graphics& g, const juce::Rectangle<int>& canvas) const
    {
        if (selectedShapeIndices.empty())
            return;

        g.setColour (getLayerColour (activeLayer));
        const float handleSize = 6.0f;

        for (int idx : selectedShapeIndices)
        {
            if (idx < 0 || idx >= static_cast<int> (currentLayerData.shapes.size()))
                continue;

            const auto& shape = currentLayerData.shapes[static_cast<size_t> (idx)];

            // Vertex editing mode: draw individual vertex handles for polygons
            if (editVerticesMode && selectedShapeIndices.size() == 1
                && (shape.type == GradientMap::ShapeType::Polygon
                    || shape.type == GradientMap::ShapeType::Rectangle))
            {
                const auto& verts = shape.vertices;
                for (int vi = 0; vi < static_cast<int> (verts.size()); ++vi)
                {
                    auto screenP = stageToScreen (shapeLocalToStage (verts[static_cast<size_t> (vi)], shape), canvas).toFloat();
                    float r = (vi == draggedVertexIndex) ? 5.0f : 4.0f;
                    g.setColour (getLayerColour (activeLayer));
                    g.fillEllipse (screenP.x - r, screenP.y - r, r * 2.0f, r * 2.0f);
                    g.setColour (juce::Colours::white);
                    g.drawEllipse (screenP.x - r, screenP.y - r, r * 2.0f, r * 2.0f, 1.0f);
                }
                continue; // Skip normal scale/rotation handles in vertex edit mode
            }

            // Normal mode: draw handles matching the actual shape outline
            if (shape.type == GradientMap::ShapeType::Polygon && shape.vertices.size() >= 3)
            {
                // Draw dashed outline connecting actual polygon vertices
                juce::Path outlinePath;
                auto firstScreen = stageToScreen (shapeLocalToStage (shape.vertices[0], shape), canvas).toFloat();
                outlinePath.startNewSubPath (firstScreen);
                for (size_t vi = 1; vi < shape.vertices.size(); ++vi)
                {
                    auto vScreen = stageToScreen (shapeLocalToStage (shape.vertices[vi], shape), canvas).toFloat();
                    outlinePath.lineTo (vScreen);
                }
                outlinePath.closeSubPath();

                g.setColour (getLayerColour (activeLayer).withAlpha (0.6f));
                float dashLengths[] = { 4.0f, 3.0f };
                juce::PathStrokeType dashStroke (1.5f);
                juce::Path dashedPath;
                dashStroke.createDashedStroke (dashedPath, outlinePath, dashLengths, 2);
                g.strokePath (dashedPath, juce::PathStrokeType (1.5f));

                // Draw handles at each vertex
                g.setColour (getLayerColour (activeLayer));
                for (size_t vi = 0; vi < shape.vertices.size(); ++vi)
                {
                    auto screenP = stageToScreen (shapeLocalToStage (shape.vertices[vi], shape), canvas).toFloat();
                    g.fillRect (screenP.x - handleSize * 0.5f, screenP.y - handleSize * 0.5f, handleSize, handleSize);
                }
            }
            else
            {
                // Rectangle/Ellipse: Transform 4 unit-square corners through shape's full transform
                juce::Point<float> localCorners[4] = { {-1,-1}, {1,-1}, {-1,1}, {1,1} };
                for (auto& c : localCorners)
                {
                    auto screenP = stageToScreen (shapeLocalToStage (c, shape), canvas).toFloat();
                    g.fillRect (screenP.x - handleSize * 0.5f, screenP.y - handleSize * 0.5f, handleSize, handleSize);
                }
            }

            // Rotation handle: above top-center of shape
            juce::Point<float> topLocal = { 0.0f, -1.0f };
            if (shape.type == GradientMap::ShapeType::Polygon && shape.vertices.size() >= 3)
            {
                // Use the topmost vertex (smallest Y in local coords)
                topLocal = shape.vertices[0];
                for (size_t vi = 1; vi < shape.vertices.size(); ++vi)
                    if (shape.vertices[vi].y < topLocal.y)
                        topLocal = shape.vertices[vi];
            }
            auto topCenter = stageToScreen (shapeLocalToStage (topLocal, shape), canvas).toFloat();
            auto shapeCenter = stageToScreen ({ shape.posX, shape.posY }, canvas).toFloat();
            auto dir = topCenter - shapeCenter;
            float dirLen = dir.getDistanceFromOrigin();
            if (dirLen > 0.01f)
            {
                auto rotHandlePos = topCenter + dir * (20.0f / dirLen);
                g.drawLine (topCenter.x, topCenter.y, rotHandlePos.x, rotHandlePos.y, 1.0f);
                g.drawEllipse (rotHandlePos.x - 4.0f, rotHandlePos.y - 4.0f, 8.0f, 8.0f, 1.5f);
            }
        }

        // Origin handle — yellow line from origin to centroid, diamond beyond
        juce::Point<float> originHandlePos;
        if (getOriginHandlePos (canvas, originHandlePos))
        {
            auto originScreen = stageToScreen ({ 0.0f, 0.0f }, canvas).toFloat();
            auto centroidScreen = stageToScreen (getSelectionCentroid(), canvas).toFloat();

            g.setColour (getLayerColour (activeLayer).withAlpha (0.5f));
            g.drawLine (originScreen.x, originScreen.y, centroidScreen.x, centroidScreen.y, 1.0f);

            g.setColour (getLayerColour (activeLayer));
            juce::Path diamond;
            diamond.startNewSubPath (originHandlePos.x, originHandlePos.y - 5.0f);
            diamond.lineTo (originHandlePos.x + 5.0f, originHandlePos.y);
            diamond.lineTo (originHandlePos.x, originHandlePos.y + 5.0f);
            diamond.lineTo (originHandlePos.x - 5.0f, originHandlePos.y);
            diamond.closeSubPath();
            g.fillPath (diamond);
        }
    }

    void drawGradientHandles (juce::Graphics& g, const juce::Rectangle<int>& canvas) const
    {
        if (gradientEditShapeIdx < 0 || gradientEditShapeIdx >= static_cast<int> (currentLayerData.shapes.size()))
            return;

        const auto& shape = currentLayerData.shapes[static_cast<size_t> (gradientEditShapeIdx)];
        constexpr float handleR = 6.0f;
        auto handleCol = getLayerColour (activeLayer);

        if (shape.fillType == GradientMap::FillType::LinearGradient)
        {
            auto p1 = stageToScreen (shapeLocalToStage ({ shape.linearGradient.x1, shape.linearGradient.y1 }, shape), canvas).toFloat();
            auto p2 = stageToScreen (shapeLocalToStage ({ shape.linearGradient.x2, shape.linearGradient.y2 }, shape), canvas).toFloat();

            // Connecting line
            g.setColour (handleCol.withAlpha (0.6f));
            float dashLengths[] = { 4.0f, 3.0f };
            g.drawDashedLine (juce::Line<float> (p1, p2), dashLengths, 2, 1.2f);

            // Handle 1 (start)
            g.setColour (handleCol);
            g.fillEllipse (p1.x - handleR, p1.y - handleR, handleR * 2, handleR * 2);
            g.setColour (juce::Colours::white);
            g.drawEllipse (p1.x - handleR, p1.y - handleR, handleR * 2, handleR * 2, 1.5f);

            // Handle 2 (end)
            g.setColour (handleCol);
            g.fillEllipse (p2.x - handleR, p2.y - handleR, handleR * 2, handleR * 2);
            g.setColour (juce::Colours::white);
            g.drawEllipse (p2.x - handleR, p2.y - handleR, handleR * 2, handleR * 2, 1.5f);
        }
        else if (shape.fillType == GradientMap::FillType::RadialGradient)
        {
            auto center = stageToScreen (shapeLocalToStage ({ shape.radialGradient.cx, shape.radialGradient.cy }, shape), canvas).toFloat();
            auto edge = stageToScreen (shapeLocalToStage ({ shape.radialGradient.cx + shape.radialGradient.radius, shape.radialGradient.cy }, shape), canvas).toFloat();

            // Connecting line
            g.setColour (handleCol.withAlpha (0.6f));
            g.drawLine (juce::Line<float> (center, edge), 1.2f);

            // Center handle
            g.setColour (handleCol);
            g.fillEllipse (center.x - handleR, center.y - handleR, handleR * 2, handleR * 2);
            g.setColour (juce::Colours::white);
            g.drawEllipse (center.x - handleR, center.y - handleR, handleR * 2, handleR * 2, 1.5f);

            // Edge handle
            g.setColour (handleCol);
            g.fillEllipse (edge.x - handleR, edge.y - handleR, handleR * 2, handleR * 2);
            g.setColour (juce::Colours::white);
            g.drawEllipse (edge.x - handleR, edge.y - handleR, handleR * 2, handleR * 2, 1.5f);
        }
    }

    //==========================================================================
    // Hit Testing
    //==========================================================================

    int hitTestShape (juce::Point<float> stagePos) const
    {
        // Test in reverse order (topmost shape first)
        for (int i = static_cast<int> (currentLayerData.shapes.size()) - 1; i >= 0; --i)
        {
            const auto& shape = currentLayerData.shapes[static_cast<size_t> (i)];
            juce::Path path = shape.getPath();
            if (path.contains (stagePos.x, stagePos.y))
                return i;
        }
        return -1;
    }

    //==========================================================================
    // Layer Management
    //==========================================================================

    void setActiveLayer (int layerIdx)
    {
        if (layerIdx == activeLayer)
            return;

        // Save current layer back to ValueTree
        saveCurrentLayerToValueTree();

        activeLayer = layerIdx;
        undoStack.clear();
        redoStack.clear();

        // Update curve slider color to match active layer
        curveSlider.setTrackColours (juce::Colour::fromRGB (30, 30, 30), getLayerColour (activeLayer));

        // Highlight active layer button
        for (int i = 0; i < 3; ++i)
            layerEnableBtn[i].setToggleState (i == activeLayer, juce::dontSendNotification);

        // Auto-show layer if hidden
        if (! layerVisibleBtn[activeLayer].getToggleState())
            layerVisibleBtn[activeLayer].setToggleState (true, juce::dontSendNotification);

        selectedShapeIndices.clear();
        loadActiveLayer();

        // Apply default white value for fresh layers
        auto bounds = getLayerBounds (activeLayer);
        if (currentLayerData.whiteValue == 0.0f && currentLayerData.blackValue == 0.0f
            && bounds.defaultWhite != 0.0f)
        {
            currentLayerData.whiteValue = bounds.defaultWhite;
        }

        updateLayerPropertyPanel();
        setShapePropertiesVisible (false);
        repaint();

        if (onActiveLayerChanged)
            onActiveLayerChanged();
    }

    void onLayerEnabledToggle (int layerIdx)
    {
        bool enabled = layerEnabledBtn[layerIdx].getToggleState();

        if (layerIdx == activeLayer)
        {
            currentLayerData.enabled = enabled;
            saveCurrentLayerToValueTree();
        }
        else
        {
            if (gradientMapsTree.isValid() && layerIdx < gradientMapsTree.getNumChildren())
            {
                auto layerTree = gradientMapsTree.getChild (layerIdx);
                layerTree.setProperty (WFSParameterIDs::gmLayerEnabled, enabled ? 1 : 0, nullptr);
                if (onGradientMapsChanged)
                    onGradientMapsChanged();
            }
        }
        repaint();
    }

    void loadFromValueTree()
    {
        isLoadingData = true;
        loadActiveLayer();
        updateLayerPropertyPanel();
        syncLayerEnabledButtons();
        isLoadingData = false;
    }

    void syncLayerEnabledButtons()
    {
        if (! gradientMapsTree.isValid())
            return;
        for (int i = 0; i < 3 && i < gradientMapsTree.getNumChildren(); ++i)
        {
            auto layerTree = gradientMapsTree.getChild (i);
            bool enabled = static_cast<int> (layerTree.getProperty (WFSParameterIDs::gmLayerEnabled, 1)) != 0;
            layerEnabledBtn[i].setToggleState (enabled, juce::dontSendNotification);
        }
    }

    void loadActiveLayer()
    {
        if (! gradientMapsTree.isValid() || activeLayer >= gradientMapsTree.getNumChildren())
        {
            currentLayerData = {};
            return;
        }

        auto layerTree = gradientMapsTree.getChild (activeLayer);
        currentLayerData = GradientMap::Layer::fromValueTree (layerTree);
    }

    GradientMap::Layer getLayerDataFromTree (int layerIdx) const
    {
        if (! gradientMapsTree.isValid() || layerIdx >= gradientMapsTree.getNumChildren())
            return {};
        return GradientMap::Layer::fromValueTree (gradientMapsTree.getChild (layerIdx));
    }

    //==========================================================================
    // Saving to ValueTree
    //==========================================================================

    void saveCurrentLayerToValueTree()
    {
        if (! gradientMapsTree.isValid() || activeLayer >= gradientMapsTree.getNumChildren())
            return;

        isLoadingData = true;

        auto layerTree = gradientMapsTree.getChild (activeLayer);

        // Update layer properties
        using namespace WFSParameterIDs;
        layerTree.setProperty (gmLayerEnabled,  currentLayerData.enabled ? 1 : 0, nullptr);
        layerTree.setProperty (gmLayerParam,    static_cast<int> (currentLayerData.param), nullptr);
        layerTree.setProperty (gmLayerWhite,    currentLayerData.whiteValue, nullptr);
        layerTree.setProperty (gmLayerBlack,    currentLayerData.blackValue, nullptr);
        layerTree.setProperty (gmLayerCurve,    currentLayerData.curve, nullptr);
        layerTree.setProperty (gmLayerVisible,  currentLayerData.visible ? 1 : 0, nullptr);

        // The list position is the stacking order. Renumber so the evaluator,
        // which rebuilds from the tree and sorts by gmShapeOrder, stacks the
        // shapes exactly as the editor draws them (a delete leaves gaps, and the
        // next new shape could otherwise sort below older ones).
        for (size_t i = 0; i < currentLayerData.shapes.size(); ++i)
            currentLayerData.shapes[i].order = static_cast<int> (i);

        // Replace all shape children
        while (layerTree.getNumChildren() > 0)
            layerTree.removeChild (0, nullptr);

        for (const auto& shape : currentLayerData.shapes)
            layerTree.appendChild (shape.toValueTree(), nullptr);

        isLoadingData = false;

        if (onGradientMapsChanged)
            onGradientMapsChanged();
    }

    //==========================================================================
    // Shape Operations
    //==========================================================================

    void deleteSelectedShapes()
    {
        if (selectedShapeIndices.empty())
            return;

        pushUndo();
        endGesture();

        // Sort descending to delete from end first
        std::sort (selectedShapeIndices.begin(), selectedShapeIndices.end(), std::greater<int>());

        for (int idx : selectedShapeIndices)
        {
            if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                currentLayerData.shapes.erase (currentLayerData.shapes.begin() + idx);
        }

        selectedShapeIndices.clear();
        setShapePropertiesVisible (false);
        saveCurrentLayerToValueTree();
        repaint();
    }

    enum class Reorder { ToFront, Forward, Backward, ToBack };

    /** Move the selected shapes in the stacking order. The list position is the
        stacking order (the last shape paints on top), and the selected shapes
        move as a group that keeps its own relative order. */
    void reorderSelectedShapes (Reorder move)
    {
        auto& shapes = currentLayerData.shapes;
        const int n = static_cast<int> (shapes.size());

        std::vector<bool> selected (static_cast<size_t> (n), false);
        for (int idx : selectedShapeIndices)
            if (idx >= 0 && idx < n)
                selected[static_cast<size_t> (idx)] = true;

        auto isSelected = [&selected] (int oldIdx) { return selected[static_cast<size_t> (oldIdx)]; };

        // order[newIdx] = oldIdx
        std::vector<int> order (static_cast<size_t> (n));
        for (int i = 0; i < n; ++i)
            order[static_cast<size_t> (i)] = i;

        switch (move)
        {
            case Reorder::ToFront:
                std::stable_partition (order.begin(), order.end(), [&] (int i) { return ! isSelected (i); });
                break;
            case Reorder::ToBack:
                std::stable_partition (order.begin(), order.end(), isSelected);
                break;
            case Reorder::Forward:
                // Top down, so each selected shape hops over the unselected one above it
                for (int i = n - 2; i >= 0; --i)
                    if (isSelected (order[static_cast<size_t> (i)]) && ! isSelected (order[static_cast<size_t> (i + 1)]))
                        std::swap (order[static_cast<size_t> (i)], order[static_cast<size_t> (i + 1)]);
                break;
            case Reorder::Backward:
                for (int i = 1; i < n; ++i)
                    if (isSelected (order[static_cast<size_t> (i)]) && ! isSelected (order[static_cast<size_t> (i - 1)]))
                        std::swap (order[static_cast<size_t> (i)], order[static_cast<size_t> (i - 1)]);
                break;
        }

        std::vector<int> newIndexOf (static_cast<size_t> (n));
        bool changed = false;
        for (int newIdx = 0; newIdx < n; ++newIdx)
        {
            int oldIdx = order[static_cast<size_t> (newIdx)];
            newIndexOf[static_cast<size_t> (oldIdx)] = newIdx;
            changed = changed || oldIdx != newIdx;
        }

        if (! changed)
            return;  // nothing selected, or already at the front / back

        pushUndo();

        std::vector<GradientMap::Shape> reordered;
        reordered.reserve (static_cast<size_t> (n));
        for (int oldIdx : order)
            reordered.push_back (std::move (shapes[static_cast<size_t> (oldIdx)]));
        shapes = std::move (reordered);

        // The selection and the gradient handles follow their shapes
        for (auto& idx : selectedShapeIndices)
            if (idx >= 0 && idx < n)
                idx = newIndexOf[static_cast<size_t> (idx)];
        if (gradientEditShapeIdx >= 0 && gradientEditShapeIdx < n)
            gradientEditShapeIdx = newIndexOf[static_cast<size_t> (gradientEditShapeIdx)];

        saveCurrentLayerToValueTree();
        repaint();
        if (onSelectionChanged)
            onSelectionChanged();
    }

    //==========================================================================
    // Property Panel Updates
    //==========================================================================

    void updateLayerPropertyPanel()
    {
        whiteValueEditor.setText (juce::String (currentLayerData.whiteValue, 2), false);
        blackValueEditor.setText (juce::String (currentLayerData.blackValue, 2), false);
        curveSlider.setValue (currentLayerData.curve);
        curveValueEditor.setText (juce::String (currentLayerData.curve, 2), false);
        updateMappingHint();
    }

    void updateMappingHint()
    {
        // Use LOC keys: dark* for light theme (inverted), white* for dark/OLED themes
        const char* darkHintKeys[3] = {
            "inputs.gradientMap.hints.darkMaxAtten",
            "inputs.gradientMap.hints.darkMaxHeight",
            "inputs.gradientMap.hints.darkMaxHF"
        };
        const char* whiteHintKeys[3] = {
            "inputs.gradientMap.hints.whiteMaxAtten",
            "inputs.gradientMap.hints.whiteMaxHeight",
            "inputs.gradientMap.hints.whiteMaxHF"
        };

        int idx = juce::jlimit (0, 2, activeLayer);
        const char* key = isLightTheme() ? darkHintKeys[idx] : whiteHintKeys[idx];
        mappingHintLabel.setText (LOC (key), juce::dontSendNotification);
        updateHeightWarning();
    }

    void updateHeightWarning()
    {
        // Show warning only on the Height layer (index 1) when heightRatio is zero
        bool show = (activeLayer == 1) && (heightRatio < 0.001f);
        heightWarningLabel.setVisible (show);
    }

    void updateShapePropertyPanel()
    {
        juce::ScopedValueSetter<bool> loadGuard (isLoadingData, true);

        if (selectedShapeIndices.size() == 1)
        {
            int idx = selectedShapeIndices[0];
            if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
            {
                auto& shape = currentLayerData.shapes[static_cast<size_t> (idx)];
                shapeNameEditor.setText (shape.name, false);
                shapeFillValueSlider.setValue (shape.fillValue);
                shapeFillValueEditor.setText (juce::String (shape.fillValue, 2), false);
                shapeBlurSlider.setValue (shape.blur);
                shapeBlurEditor.setText (juce::String (shape.blur, 2), false);
                shapeLockBtn.setToggleState (shape.locked, juce::dontSendNotification);
                shapeEnableBtn.setToggleState (shape.enabled, juce::dontSendNotification);

                // Populate gradient sliders
                if (shape.fillType == GradientMap::FillType::LinearGradient)
                {
                    gradValue1Slider.setValue (shape.linearGradient.value1);
                    gradValue1Editor.setText (juce::String (shape.linearGradient.value1, 2), false);
                    gradValue2Slider.setValue (shape.linearGradient.value2);
                    gradValue2Editor.setText (juce::String (shape.linearGradient.value2, 2), false);
                    gradValue1Label.setText (LOC ("inputs.gradientMap.labels.start"), juce::dontSendNotification);
                    gradValue2Label.setText (LOC ("inputs.gradientMap.labels.end"), juce::dontSendNotification);
                }
                else if (shape.fillType == GradientMap::FillType::RadialGradient)
                {
                    gradValue1Slider.setValue (shape.radialGradient.centerValue);
                    gradValue1Editor.setText (juce::String (shape.radialGradient.centerValue, 2), false);
                    gradValue2Slider.setValue (shape.radialGradient.edgeValue);
                    gradValue2Editor.setText (juce::String (shape.radialGradient.edgeValue, 2), false);
                    gradValue1Label.setText (LOC ("inputs.gradientMap.labels.center"), juce::dontSendNotification);
                    gradValue2Label.setText (LOC ("inputs.gradientMap.labels.edge"), juce::dontSendNotification);
                }

                gradientEditShapeIdx = idx;
                setShapePropertiesVisible (true);
                updateShapeFillPanelVisibility();
                return;
            }
        }

        if (selectedShapeIndices.empty())
            gradientEditShapeIdx = -1;

        setShapePropertiesVisible (! selectedShapeIndices.empty());

        if (onSelectionChanged)
            onSelectionChanged();
    }

    void setShapePropertiesVisible (bool v)
    {
        shapeNameLabel.setVisible (v);
        shapeNameEditor.setVisible (v);
        shapeBlurLabel.setVisible (v);
        shapeBlurSlider.setVisible (v);
        shapeBlurEditor.setVisible (v);
        shapeEnableBtn.setVisible (v);
        shapeLockBtn.setVisible (v);
        shapeDeleteBtn.setVisible (v);
        shapeBackwardBtn.setVisible (v);
        shapeForwardBtn.setVisible (v);
        shapeToBackBtn.setVisible (v);
        shapeToFrontBtn.setVisible (v);

        // Fill controls are shown/hidden separately by updateShapeFillPanelVisibility
        if (! v)
        {
            shapeFillLabel.setVisible (false);
            shapeFillValueSlider.setVisible (false);
            shapeFillValueEditor.setVisible (false);
            gradValue1Label.setVisible (false);
            gradValue1Slider.setVisible (false);
            gradValue1Editor.setVisible (false);
            gradValue2Label.setVisible (false);
            gradValue2Slider.setVisible (false);
            gradValue2Editor.setVisible (false);
        }
        else
        {
            updateShapeFillPanelVisibility();
        }

        updateCopyPasteButtons();
    }

    void updateShapeFillPanelVisibility()
    {
        GradientMap::FillType ft = GradientMap::FillType::Uniform;

        if (selectedShapeIndices.size() == 1)
        {
            int idx = selectedShapeIndices[0];
            if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                ft = currentLayerData.shapes[static_cast<size_t> (idx)].fillType;
        }

        bool isUniform = (ft == GradientMap::FillType::Uniform);
        bool isGradient = (ft == GradientMap::FillType::LinearGradient || ft == GradientMap::FillType::RadialGradient);

        shapeFillLabel.setVisible (isUniform);
        shapeFillValueSlider.setVisible (isUniform);
        shapeFillValueEditor.setVisible (isUniform);
        gradValue1Label.setVisible (isGradient);
        gradValue1Slider.setVisible (isGradient);
        gradValue1Editor.setVisible (isGradient);
        gradValue2Label.setVisible (isGradient);
        gradValue2Slider.setVisible (isGradient);
        gradValue2Editor.setVisible (isGradient);
    }

    void onLayerPropertyChanged()
    {
        if (isLoadingData)
            return;

        pushUndo();

        // Layer param is fixed: 0=Attenuation, 1=Height, 2=HF Shelf (matches activeLayer)
        currentLayerData.param = static_cast<GradientMap::TargetParam> (activeLayer);

        auto bounds = getLayerBounds (activeLayer);
        // Read as typed (comma decimals); a box with no number keeps the layer's
        // value - an emptied white box on the attenuation layer used to read 0 dB,
        // full level (re-audit F8).
        currentLayerData.whiteValue = juce::jlimit (bounds.min, bounds.max,
            TypedTextField::parse (whiteValueEditor.getText()).value_or (currentLayerData.whiteValue));
        currentLayerData.blackValue = juce::jlimit (bounds.min, bounds.max,
            TypedTextField::parse (blackValueEditor.getText()).value_or (currentLayerData.blackValue));
        whiteValueEditor.setText (juce::String (currentLayerData.whiteValue, 2), false);
        blackValueEditor.setText (juce::String (currentLayerData.blackValue, 2), false);

        currentLayerData.curve = curveSlider.getValue();
        currentLayerData.enabled = true;  // Enable layer when properties are edited

        saveCurrentLayerToValueTree();
        syncLayerEnabledButtons();
        repaint();
    }

    /** One property of every selected shape. Only the one whose control was
        used: with several shapes selected the panel still shows the last single
        one, and its fill must not go to them all with a Lock. */
    void editSelectedShapes (const std::function<void (GradientMap::Shape&)>& edit)
    {
        if (isLoadingData || selectedShapeIndices.empty())
            return;

        pushUndo();

        for (int idx : selectedShapeIndices)
            if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                edit (currentLayerData.shapes[static_cast<size_t> (idx)]);

        saveCurrentLayerToValueTree();
        repaint();
    }

    void onShapeFillChanged()
    {
        if (isLoadingData || selectedShapeIndices.empty())
            return;

        // Keep fill tool value in sync with panel slider
        currentFillValue = shapeFillValueSlider.getValue();
        editSelectedShapes ([fill = currentFillValue] (GradientMap::Shape& shape) { shape.fillValue = fill; });
    }

    void onGradientValueChanged()
    {
        if (isLoadingData || selectedShapeIndices.size() != 1)
            return;

        pushUndo();

        int idx = selectedShapeIndices[0];
        if (idx < 0 || idx >= static_cast<int> (currentLayerData.shapes.size()))
            return;

        auto& shape = currentLayerData.shapes[static_cast<size_t> (idx)];

        if (shape.fillType == GradientMap::FillType::LinearGradient)
        {
            shape.linearGradient.value1 = gradValue1Slider.getValue();
            shape.linearGradient.value2 = gradValue2Slider.getValue();
        }
        else if (shape.fillType == GradientMap::FillType::RadialGradient)
        {
            shape.radialGradient.centerValue = gradValue1Slider.getValue();
            shape.radialGradient.edgeValue   = gradValue2Slider.getValue();
        }

        saveCurrentLayerToValueTree();
        repaint();
    }

    //==========================================================================
    // ValueTree::Listener
    //==========================================================================

    void valueTreePropertyChanged (juce::ValueTree&, const juce::Identifier&) override
    {
        if (! isLoadingData)
        {
            loadActiveLayer();
            updateLayerPropertyPanel();
            repaint();
        }
    }

    void valueTreeChildAdded (juce::ValueTree&, juce::ValueTree&) override
    {
        if (! isLoadingData)
        {
            loadActiveLayer();
            repaint();
        }
    }

    void valueTreeChildRemoved (juce::ValueTree&, juce::ValueTree&, int) override
    {
        if (! isLoadingData)
        {
            loadActiveLayer();
            repaint();
        }
    }

    void valueTreeChildOrderChanged (juce::ValueTree&, int, int) override {}
    void valueTreeParentChanged (juce::ValueTree&) override {}

    //==========================================================================
    // Copy / Paste
    //==========================================================================

    // The clipboard is shared with the Map's shape editor (ShapeClipboard.h).
    // Gradient → gradient keeps the +0.5 m offset so a duplicate is visible;
    // shapes coming from the Map are pasted IN PLACE (same stage frame).

    void shapeClipboardChanged() override { updateCopyPasteButtons(); }

    void onCopy()
    {
        auto& clip = MapDrawing::ShapeClipboard::get();
        if (! selectedShapeIndices.empty())
        {
            std::vector<GradientMap::Shape> shapes;
            for (int idx : selectedShapeIndices)
                if (idx >= 0 && idx < static_cast<int> (currentLayerData.shapes.size()))
                    shapes.push_back (currentLayerData.shapes[static_cast<size_t> (idx)]);
            clip.setGradientShapes (std::move (shapes));
        }
        else
        {
            clip.setGradientLayer (currentLayerData);
        }
        updateCopyPasteButtons();
    }

    void onPaste()
    {
        using Kind = MapDrawing::ShapeClipboard::Kind;
        auto& clip = MapDrawing::ShapeClipboard::get();

        auto appendShapes = [this] (std::vector<GradientMap::Shape> shapes, float offset)
        {
            if (shapes.empty())
                return;
            pushUndo();
            selectedShapeIndices.clear();
            for (auto& shape : shapes)
            {
                shape.posX += offset;
                shape.posY += offset;
                shape.order = static_cast<int> (currentLayerData.shapes.size());
                currentLayerData.shapes.push_back (shape);
                selectedShapeIndices.push_back (static_cast<int> (currentLayerData.shapes.size()) - 1);
            }
            updateShapePropertyPanel();
            saveCurrentLayerToValueTree();
        };

        switch (clip.getKind())
        {
            case Kind::GradientShapes:
                appendShapes (clip.getGradientShapes(), 0.5f);
                break;

            case Kind::MapShapes:
            {
                int skipped = 0;
                appendShapes (clip.mapShapesAsGradient (skipped), 0.0f);
                if (skipped > 0 && statusBar != nullptr)
                    statusBar->showTemporaryMessage (LOC ("inputs.gradientMap.messages.linesSkipped")
                                                         .replace ("{count}", juce::String (skipped)));
                break;
            }

            case Kind::GradientLayer:
            {
                const auto& layer = clip.getGradientLayer();
                pushUndo();
                currentLayerData.shapes = layer.shapes;
                currentLayerData.whiteValue = layer.whiteValue;
                currentLayerData.blackValue = layer.blackValue;
                currentLayerData.curve = layer.curve;
                selectedShapeIndices.clear();
                updateLayerPropertyPanel();
                setShapePropertiesVisible (false);
                saveCurrentLayerToValueTree();
                break;
            }

            case Kind::None:
                break;
        }
        repaint();
    }

    void updateCopyPasteButtons()
    {
        using Kind = MapDrawing::ShapeClipboard::Kind;
        const auto kind = MapDrawing::ShapeClipboard::get().getKind();

        bool shapeMode = ! selectedShapeIndices.empty();
        copyBtn.setButtonText (shapeMode ? LOC ("inputs.gradientMap.buttons.copyShape")
                                         : LOC ("inputs.gradientMap.buttons.copyLayer"));

        // Paste always shows what's on clipboard, enabled if anything is copied
        if (kind == Kind::GradientLayer)
            pasteBtn.setButtonText (LOC ("inputs.gradientMap.buttons.pasteLayer"));
        else if (kind == Kind::MapShapes)
            pasteBtn.setButtonText (LOC ("inputs.gradientMap.buttons.pasteFromMap"));
        else
            pasteBtn.setButtonText (LOC ("inputs.gradientMap.buttons.pasteShape"));
        pasteBtn.setEnabled (kind != Kind::None);
    }

    //==========================================================================
    // Status Bar Help Text
    //==========================================================================

    StatusBar* statusBar = nullptr;
    std::unordered_map<juce::Component*, juce::String> helpTextMap;

    void setupHelpText()
    {
        for (int i = 0; i < 3; ++i)
        {
            helpTextMap[&layerEnableBtn[i]]  = LOC ("inputs.gradientMap.help.layerSelect");
            helpTextMap[&layerEnabledBtn[i]] = LOC ("inputs.gradientMap.help.layerEnable");
            helpTextMap[&layerVisibleBtn[i]] = LOC ("inputs.gradientMap.help.layerVisible");
        }
        helpTextMap[&whiteValueEditor]     = LOC ("inputs.gradientMap.help.whiteValue");
        helpTextMap[&blackValueEditor]     = LOC ("inputs.gradientMap.help.blackValue");
        helpTextMap[&curveSlider]          = LOC ("inputs.gradientMap.help.curve");
        helpTextMap[&curveValueEditor]     = LOC ("inputs.gradientMap.help.curve");
        helpTextMap[&shapeFillValueSlider] = LOC ("inputs.gradientMap.help.fillValue");
        helpTextMap[&shapeFillValueEditor] = LOC ("inputs.gradientMap.help.fillValue");
        helpTextMap[&shapeBlurSlider]      = LOC ("inputs.gradientMap.help.blur");
        helpTextMap[&shapeEnableBtn]       = LOC ("inputs.gradientMap.help.shapeEnable");
        helpTextMap[&shapeLockBtn]         = LOC ("inputs.gradientMap.help.shapeLock");
        helpTextMap[&shapeDeleteBtn]       = LOC ("inputs.gradientMap.help.shapeDelete");
        helpTextMap[&shapeBackwardBtn]     = LOC ("inputs.gradientMap.help.shapeBackward");
        helpTextMap[&shapeForwardBtn]      = LOC ("inputs.gradientMap.help.shapeForward");
        helpTextMap[&shapeToBackBtn]       = LOC ("inputs.gradientMap.help.shapeToBack");
        helpTextMap[&shapeToFrontBtn]      = LOC ("inputs.gradientMap.help.shapeToFront");
        helpTextMap[&selectToolBtn]        = LOC ("inputs.gradientMap.help.selectTool");
        helpTextMap[&rectToolBtn]          = LOC ("inputs.gradientMap.help.rectTool");
        helpTextMap[&ellipseToolBtn]       = LOC ("inputs.gradientMap.help.ellipseTool");
        helpTextMap[&polygonToolBtn]       = LOC ("inputs.gradientMap.help.polygonTool");
        helpTextMap[&fillToolBtn]          = LOC ("inputs.gradientMap.help.fillTool");
        helpTextMap[&linearGradToolBtn]    = LOC ("inputs.gradientMap.help.linGradTool");
        helpTextMap[&radialGradToolBtn]    = LOC ("inputs.gradientMap.help.radGradTool");
        helpTextMap[&copyBtn]              = LOC ("inputs.gradientMap.help.copy");
        helpTextMap[&pasteBtn]             = LOC ("inputs.gradientMap.help.paste");
        helpTextMap[&gradMapHelpButton]    = LOC ("help.gradientMap.title");


        for (auto& [comp, text] : helpTextMap)
            comp->addMouseListener (this, true);
    }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (GradientMapEditor)
};
