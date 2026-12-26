#pragma once

#include <JuceHeader.h>
#include "Parameters/WFSParameterIDs.h"
#include "Parameters/WFSParameterDefaults.h"
#include "Parameters/WFSValueTreeState.h"
#include "Parameters/WFSFileManager.h"
#include "Parameters/ParameterDirtyTracker.h"
#include "Parameters/ClusterParamEdit.h"
#include "Parameters/ArrayParamEdit.h"
#include "Parameters/EffectParamEdit.h"

/**
 * WFS Parameters - Backward Compatible Wrapper
 *
 * This class provides backward compatibility for existing GUI code
 * while using the new WFSValueTreeState system internally.
 *
 * For new code, prefer using WFSValueTreeState directly.
 */
class WfsParameters
{
public:
    WfsParameters()
        : fileManager (valueTreeState),
          dirtyTracker (valueTreeState.getState())
    {
    }

    //==============================================================================
    // Config Parameter Access (backward compatible API)
    //==============================================================================

    /** Get config parameter value */
    juce::var getConfigParam (const juce::String& paramName) const
    {
        // Map old parameter names to new identifiers
        auto id = mapParamNameToIdentifier (paramName);

        // Try to find in config sections
        auto config = valueTreeState.getConfigState();
        if (!config.isValid())
            return {};

        // Search through all config subsections
        for (int i = 0; i < config.getNumChildren(); ++i)
        {
            auto child = config.getChild (i);
            if (child.hasProperty (id))
                return child.getProperty (id);
        }

        return {};
    }

    /** Whether Undo may take a config parameter back: only one whose readers
        follow the tree. The others are applied by the call after the write - an
        engine started, a receiver or a controller opened, a folder switched -
        and an undo replays on the tree alone. With processing it turned the
        button off and left the audio running. */
    static bool isUndoableConfigParam (const juce::Identifier& id)
    {
        using namespace WFSParameterIDs;
        for (const auto& followed : { showName, showLocation,
                                      stageShape, stageWidth, stageDepth, stageHeight, stageDiameter, domeElevation,
                                      originWidth, originDepth, originHeight, speedOfSound, temperature,
                                      masterLevel, systemLatency, haasEffect,
                                      reverbsMapVisible, effectsMapVisible, effectsGlobalLoopGuardCeiling })
            if (id == followed)
                return true;
        return false;
    }

    /** Set config parameter value */
    void setConfigParam (const juce::String& paramName, const juce::var& value)
    {
        auto id = mapParamNameToIdentifier (paramName);

        auto config = valueTreeState.getConfigState();
        if (!config.isValid())
            return;

        // Search through all config subsections and set
        for (int i = 0; i < config.getNumChildren(); ++i)
        {
            auto child = config.getChild (i);
            if (child.hasProperty (id))
            {
                child.setProperty (id, value, undoManagerForConfigEdit (id, child.getProperty (id) != value));
                return;
            }
        }

        // If not found, try setting directly on subsections based on param prefix
        setConfigParamBySection (paramName, id, value);
    }

    //==============================================================================
    // Input Parameter Access (backward compatible API)
    //==============================================================================

    /** Get input channel parameter */
    juce::var getInputParam (int channelIndex, const juce::String& paramName) const
    {
        auto id = mapParamNameToIdentifier (paramName);
        return valueTreeState.getInputParameter (channelIndex, id);
    }

    /** Set input channel parameter */
    void setInputParam (int channelIndex, const juce::String& paramName, const juce::var& value)
    {
        auto id = mapParamNameToIdentifier (paramName);
        valueTreeState.setInputParameter (channelIndex, id, value);
    }

    //==============================================================================
    // Output Parameter Access (backward compatible API)
    //==============================================================================

    /** Get output channel parameter */
    juce::var getOutputParam (int channelIndex, const juce::String& paramName) const
    {
        auto id = mapParamNameToIdentifier (paramName);
        return valueTreeState.getOutputParameter (channelIndex, id);
    }

    /** Set output channel parameter with array propagation
     *  If the output is part of an array and applyToArray is enabled,
     *  propagates the change to other array members.
     */
    void setOutputParam (int channelIndex, const juce::String& paramName, const juce::var& value)
    {
        auto id = mapParamNameToIdentifier (paramName);
        valueTreeState.setOutputParameterWithArrayPropagation (channelIndex, id, value);
    }

    /** Set output channel parameter without array propagation
     *  Use this when you explicitly want to set only this output's parameter.
     */
    void setOutputParamDirect (int channelIndex, const juce::String& paramName, const juce::var& value)
    {
        auto id = mapParamNameToIdentifier (paramName);
        valueTreeState.setOutputParameter (channelIndex, id, value);
    }

    /** Set output EQ band parameter with array propagation */
    void setOutputEQBandParam (int channelIndex, int bandIndex, const juce::String& paramName, const juce::var& value)
    {
        auto id = mapParamNameToIdentifier (paramName);
        valueTreeState.setOutputEQBandParameterWithArrayPropagation (channelIndex, bandIndex, id, value);
    }

    //==============================================================================
    // Reverb Parameter Access (backward compatible API)
    //==============================================================================

    /** Get reverb channel parameter */
    juce::var getReverbParam (int channelIndex, const juce::String& paramName) const
    {
        auto id = mapParamNameToIdentifier (paramName);
        return valueTreeState.getReverbParameter (channelIndex, id);
    }

    /** Set reverb channel parameter */
    void setReverbParam (int channelIndex, const juce::String& paramName, const juce::var& value)
    {
        auto id = mapParamNameToIdentifier (paramName);
        valueTreeState.setReverbParameter (channelIndex, id, value);
    }

    /** Get effects channel parameter. Resolves on the channel's non-instanced
        children, so it answers nothing for FxEq1/2, FxDyn1/2, EQ bands and
        delay taps - those have typed accessors on the state for the reason
        getEffectParameter documents. */
    juce::var getEffectParam (int channelIndex, const juce::String& paramName) const
    {
        auto id = mapParamNameToIdentifier (paramName);
        return valueTreeState.getEffectParameter (channelIndex, id);
    }

    /** Set effects channel parameter WITHOUT link-group propagation. A GUI
        edit should go through getEffectEdit() instead; this is for the
        internal writes that must reach one channel only. */
    void setEffectParam (int channelIndex, const juce::String& paramName, const juce::var& value)
    {
        auto id = mapParamNameToIdentifier (paramName);
        valueTreeState.setEffectParameter (channelIndex, id, value);
    }

    //==============================================================================
    // Channel Management (backward compatible API)
    //==============================================================================

    void setNumInputChannels (int numChannels)
    {
        valueTreeState.setNumInputChannels (numChannels);
    }

    void setNumOutputChannels (int numChannels)
    {
        valueTreeState.setNumOutputChannels (numChannels);
    }

    void setNumReverbChannels (int numChannels)
    {
        valueTreeState.setNumReverbChannels (numChannels);
    }

    void setNumEffectChannels (int numChannels)
    {
        valueTreeState.setNumEffectChannels (numChannels);
    }

    int getNumInputChannels() const { return valueTreeState.getNumInputChannels(); }
    int getNumOutputChannels() const { return valueTreeState.getNumOutputChannels(); }
    int getNumReverbChannels() const { return valueTreeState.getNumReverbChannels(); }
    int getNumEffectChannels() const { return valueTreeState.getNumEffectChannels(); }

    void updateHardwareChannelCount (int hwInputs, int hwOutputs)
    {
        valueTreeState.updateHardwareChannelCount (hwInputs, hwOutputs);
    }

    //==============================================================================
    // ValueTree Access (backward compatible API)
    //==============================================================================

    juce::ValueTree getRootTree() { return valueTreeState.getState(); }
    juce::ValueTree getConfigTree() { return valueTreeState.getConfigState(); }
    juce::ValueTree getInputTree() { return valueTreeState.getInputsState(); }
    juce::ValueTree getOutputTree() { return valueTreeState.getOutputsState(); }
    juce::ValueTree getReverbTree() { return valueTreeState.getReverbsState(); }
    juce::ValueTree getEffectTree() { return valueTreeState.getEffectsState(); }

    //==============================================================================
    // Save (backward compatible API)
    //==============================================================================
    // The matching load wrappers were deleted: they had no callers, and they
    // reached WFSFileManager's import primitives from outside the GUI layer that
    // now preflights channel identity before every load. The primitives gate on
    // their own too, so a future caller would be refused rather than mis-map -
    // but a wrapper nobody uses is only a way to bypass the dialog by accident.
    //==============================================================================

    bool saveCompleteConfig (const juce::File& file)
    {
        return fileManager.exportCompleteConfig (file);
    }

    bool saveSystemConfig (const juce::File& file)
    {
        return fileManager.exportSystemConfig (file);
    }

    bool saveSnapshot (const juce::File& file, bool includeInput, bool includeOutput, bool includeConfig)
    {
        // If includeConfig is false, we just save input/output
        if (!includeInput && !includeOutput && includeConfig)
        {
            return fileManager.exportSystemConfig (file);
        }
        if (includeInput)
        {
            return fileManager.exportInputConfig (file);
        }
        if (includeOutput)
        {
            return fileManager.exportOutputConfig (file);
        }
        return fileManager.exportCompleteConfig (file);
    }

    //==============================================================================
    // Direct Access to New System
    //==============================================================================

    /** Get direct access to the new WFSValueTreeState */
    WFSValueTreeState& getValueTreeState() { return valueTreeState; }
    const WFSValueTreeState& getValueTreeState() const { return valueTreeState; }

    /** Get direct access to the file manager */
    WFSFileManager& getFileManager() { return fileManager; }
    const WFSFileManager& getFileManager() const { return fileManager; }

    /** Get the parameter dirty tracker */
    ParameterDirtyTracker& getDirtyTracker() { return dirtyTracker; }
    const ParameterDirtyTracker& getDirtyTracker() const { return dirtyTracker; }

    /** Get the cluster-wide parameter editing engine (modifier-driven
        propagation of user edits to other inputs of the same cluster) */
    ClusterParamEdit& getClusterEdit() { return clusterEdit; }

    /** Get the array-bypass editing gate for output parameters (Ctrl/Cmd
        during a user edit limits the change to the edited output instead of
        propagating to its array) */
    ArrayParamEdit& getArrayEdit() { return arrayEdit; }

    /** Get the effects link-group editing funnel (Ctrl/Cmd during a user edit
        limits the change to the edited effects channel instead of propagating
        to the rest of its link group) */
    EffectParamEdit& getEffectEdit() { return effectEdit; }

    /** Get undo manager for the active domain */
    juce::UndoManager* getUndoManager() { return valueTreeState.getUndoManager(); }

    /** Get undo manager for a specific domain */
    juce::UndoManager* getUndoManagerForDomain (UndoDomain domain) { return valueTreeState.getUndoManagerForDomain (domain); }

    /** Get active undo manager (alias) */
    juce::UndoManager* getActiveUndoManager() { return valueTreeState.getActiveUndoManager(); }

private:
    WFSValueTreeState valueTreeState;
    WFSFileManager fileManager;
    ParameterDirtyTracker dirtyTracker;
    ClusterParamEdit clusterEdit { valueTreeState };
    ArrayParamEdit arrayEdit { valueTreeState };
    EffectParamEdit effectEdit { valueTreeState };

    //==============================================================================
    // Parameter Name Mapping
    //==============================================================================

    /** Map old-style parameter names to new Identifiers */
    static juce::Identifier mapParamNameToIdentifier (const juce::String& paramName)
    {
        // Direct mapping - most names are the same
        // Handle special cases for old naming conventions

        // Show section
        if (paramName == "ShowName") return WFSParameterIDs::showName;
        if (paramName == "ShowLocation") return WFSParameterIDs::showLocation;

        // I/O section
        if (paramName == "InputChannels") return WFSParameterIDs::inputChannels;
        if (paramName == "OutputChannels") return WFSParameterIDs::outputChannels;
        if (paramName == "ReverbChannels") return WFSParameterIDs::reverbChannels;
        if (paramName == "ProcessingEnabled") return WFSParameterIDs::runDSP;
        if (paramName == "ProcessingAlgorithm") return WFSParameterIDs::algorithmDSP;
        if (paramName == "ProcessingAlgorithmDevice") return WFSParameterIDs::algorithmDeviceId;
        if (paramName == "GpuPipelineDepth") return WFSParameterIDs::gpuPipelineDepth;

        // Stage section
        if (paramName == "StageShape") return WFSParameterIDs::stageShape;
        if (paramName == "StageWidth") return WFSParameterIDs::stageWidth;
        if (paramName == "StageDepth") return WFSParameterIDs::stageDepth;
        if (paramName == "StageHeight") return WFSParameterIDs::stageHeight;
        if (paramName == "StageDiameter") return WFSParameterIDs::stageDiameter;
        if (paramName == "DomeElevation") return WFSParameterIDs::domeElevation;
        if (paramName == "StageOriginWidth") return WFSParameterIDs::originWidth;
        if (paramName == "StageOriginDepth") return WFSParameterIDs::originDepth;
        if (paramName == "StageOriginHeight") return WFSParameterIDs::originHeight;
        if (paramName == "SpeedOfSound") return WFSParameterIDs::speedOfSound;
        if (paramName == "Temperature") return WFSParameterIDs::temperature;

        // Master section
        if (paramName == "MasterLevel") return WFSParameterIDs::masterLevel;
        if (paramName == "SystemLatency") return WFSParameterIDs::systemLatency;
        if (paramName == "HaasEffect") return WFSParameterIDs::haasEffect;

        // Network section
        if (paramName == "CurrentIPv4" || paramName == "NetworkCurrentIP") return WFSParameterIDs::networkCurrentIP;
        if (paramName == "UdpPort" || paramName == "NetworkRxUDPport") return WFSParameterIDs::networkRxUDPport;
        if (paramName == "TcpPort" || paramName == "NetworkRxTCPport") return WFSParameterIDs::networkRxTCPport;
        if (paramName == "NetworkInterface") return WFSParameterIDs::networkInterface;

        // ADM-OSC section — new nested structure, no flat config params
        // Legacy names kept for migration only (resolved via ValueTree directly)

        // Tracking section
        if (paramName == "TrackingEnabled") return WFSParameterIDs::trackingEnabled;
        if (paramName == "TrackingProtocol") return WFSParameterIDs::trackingProtocol;
        if (paramName == "TrackingPort") return WFSParameterIDs::trackingPort;
        if (paramName == "TrackingOffsetX") return WFSParameterIDs::trackingOffsetX;
        if (paramName == "TrackingOffsetY") return WFSParameterIDs::trackingOffsetY;
        if (paramName == "TrackingOffsetZ") return WFSParameterIDs::trackingOffsetZ;
        if (paramName == "TrackingScaleX") return WFSParameterIDs::trackingScaleX;
        if (paramName == "TrackingScaleY") return WFSParameterIDs::trackingScaleY;
        if (paramName == "TrackingScaleZ") return WFSParameterIDs::trackingScaleZ;
        if (paramName == "TrackingFlipX") return WFSParameterIDs::trackingFlipX;
        if (paramName == "TrackingFlipY") return WFSParameterIDs::trackingFlipY;
        if (paramName == "TrackingFlipZ") return WFSParameterIDs::trackingFlipZ;

        // UI section
        if (paramName == "StreamDeckEnabled") return WFSParameterIDs::streamDeckEnabled;
        if (paramName == "SamplerEnabled") return WFSParameterIDs::samplerEnabled;
        if (paramName == "SamplerBlockSerial") return WFSParameterIDs::samplerBlockSerial;
        if (paramName == "LightpadSensitivity") return WFSParameterIDs::lightpadSensitivity;
        // Was unmapped, so it became Identifier("ColorScheme") and landed in <IO>,
        // while the MCP surface advertised the real id, "colorScheme". Two
        // properties, two homes, one of them read by nobody.
        if (paramName == "ColorScheme") return WFSParameterIDs::colorScheme;

        // Default: use the parameter name directly as identifier
        return juce::Identifier (paramName);
    }

    /** Set config parameter by determining section from param name */
    void setConfigParamBySection (const juce::String& paramName, const juce::Identifier& id, const juce::var& value)
    {
        auto config = valueTreeState.getConfigState();
        if (!config.isValid())
            return;

        // Determine which section based on param name prefix or known params
        juce::ValueTree targetSection;

        if (paramName.startsWith ("Show") || id == WFSParameterIDs::showName || id == WFSParameterIDs::showLocation)
            targetSection = config.getChildWithName (WFSParameterIDs::Show);
        else if (paramName.startsWith ("Stage") || paramName.startsWith ("Origin") ||
                 paramName == "DomeElevation" || paramName == "SpeedOfSound" || paramName == "Temperature")
            targetSection = config.getChildWithName (WFSParameterIDs::Stage);
        else if (paramName.startsWith ("Master") || paramName == "SystemLatency" || paramName == "HaasEffect"
                 || paramName == "GpuPipelineDepth" || paramName == "ProcessingAlgorithmDevice")
            targetSection = config.getChildWithName (WFSParameterIDs::Master);
        else if (paramName.startsWith ("Network") || paramName.startsWith ("Current") ||
                 paramName.contains ("Port") || paramName.contains ("Udp") || paramName.contains ("Tcp"))
            targetSection = config.getChildWithName (WFSParameterIDs::Network);
        else if (paramName.startsWith ("AdmOsc"))
            targetSection = config.getChildWithName (WFSParameterIDs::ADMOSC);
        else if (paramName.startsWith ("Tracking"))
            targetSection = config.getChildWithName (WFSParameterIDs::Tracking);
        else
            targetSection = config.getChildWithName (WFSParameterIDs::IO);

        if (targetSection.isValid())
            targetSection.setProperty (id, value, undoManagerForConfigEdit (id, targetSection.getProperty (id) != value));
    }

    /** The undo manager for one config write, with a step opened for it. Writes
        less than half a second apart are one edit: a dial being turned, or a
        button that sets three origins. Without a step of its own every edit
        since the last load joined one, and a single undo took them all back. */
    juce::UndoManager* undoManagerForConfigEdit (const juce::Identifier& id, bool changes)
    {
        if (! isUndoableConfigParam (id))
            return nullptr;

        if (changes)
        {
            const auto now = juce::Time::getMillisecondCounter();
            if (! configEditOpen || now - lastConfigEditMs > 500)
                valueTreeState.beginUndoTransaction ("Config " + id.toString());
            configEditOpen = true;
            admEdit.clear();
            lastConfigEditMs = now;
        }
        return valueTreeState.getUndoManager();
    }

public:
    /** The undo manager for one edit of an ADM mapping on the Network tab, which
        writes to the mapping's node itself, with a step opened for it. `control`
        names what is being moved: a drag of it is one step, and nothing else
        joins that step, least of all the last System Config edit. */
    juce::UndoManager* undoManagerForAdmEdit (const juce::String& control)
    {
        auto* undoManager = valueTreeState.getUndoManagerForDomain (UndoDomain::Config);
        const auto now = juce::Time::getMillisecondCounter();
        if (control != admEdit || now - lastConfigEditMs > 500)
            undoManager->beginNewTransaction (control);
        admEdit = control;
        configEditOpen = false;
        lastConfigEditMs = now;
        return undoManager;
    }

private:
    juce::String admEdit;   // the control whose step is open, if an ADM one is

    bool configEditOpen = false;
    juce::uint32 lastConfigEditMs = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WfsParameters)
};
