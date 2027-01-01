#pragma once

#include <JuceHeader.h>
#include "../MCPCompat.h"
#include "ToolArgs.h"
#include "../../../Parameters/WFSValueTreeState.h"
#include "../../../Parameters/WFSParameterIDs.h"
#include "../../../Parameters/WFSFileManager.h"

namespace WFSNetwork::Tools::Session
{

/** Build a JSON object summarizing one channel: { id, name, x, y, z }. */
inline juce::var summarizeInputChannel (WFSValueTreeState& state, int channelIndex)
{
    auto obj = std::make_unique<juce::DynamicObject>();
    // The AI quotes this id straight back as input_id, so it has to be the
    // permanent channel number, not the slot: input numbers may have gaps and
    // are no longer in slot order once channels are reordered or deleted.
    obj->setProperty ("id",   state.getInputChannelNumber (channelIndex));
    obj->setProperty ("name", state.getInputParameter (channelIndex, WFSParameterIDs::inputName).toString());
    obj->setProperty ("x",    state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionX));
    obj->setProperty ("y",    state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionY));
    obj->setProperty ("z",    state.getInputParameter (channelIndex, WFSParameterIDs::inputPositionZ));
    // Mono or stereo: the input_stereo_set_* tools only mean something on a
    // stereo channel, and nothing else tells a client which channels those are.
    obj->setProperty ("type", state.isInputChannelStereo (channelIndex) ? "stereo" : "mono");
    return juce::var (obj.release());
}

inline juce::var summarizeOutputChannel (WFSValueTreeState& state, int channelIndex)
{
    auto obj = std::make_unique<juce::DynamicObject>();
    obj->setProperty ("id",            state.getOutputChannelNumber (channelIndex));
    obj->setProperty ("name",          state.getOutputParameter (channelIndex, WFSParameterIDs::outputName).toString());
    obj->setProperty ("x",             state.getOutputParameter (channelIndex, WFSParameterIDs::outputPositionX));
    obj->setProperty ("y",             state.getOutputParameter (channelIndex, WFSParameterIDs::outputPositionY));
    obj->setProperty ("z",             state.getOutputParameter (channelIndex, WFSParameterIDs::outputPositionZ));
    obj->setProperty ("array",         state.getOutputParameter (channelIndex, WFSParameterIDs::outputArray));
    return juce::var (obj.release());
}

inline juce::var summarizeReverbChannel (WFSValueTreeState& state, int channelIndex)
{
    auto obj = std::make_unique<juce::DynamicObject>();
    obj->setProperty ("id",   channelIndex + 1);
    obj->setProperty ("name", state.getReverbParameter (channelIndex, WFSParameterIDs::reverbName).toString());
    obj->setProperty ("x",    state.getReverbParameter (channelIndex, WFSParameterIDs::reverbPositionX));
    obj->setProperty ("y",    state.getReverbParameter (channelIndex, WFSParameterIDs::reverbPositionY));
    obj->setProperty ("z",    state.getReverbParameter (channelIndex, WFSParameterIDs::reverbPositionZ));
    return juce::var (obj.release());
}

inline juce::var summarizeEffectChannel (WFSValueTreeState& state, int channelIndex)
{
    auto obj = std::make_unique<juce::DynamicObject>();
    obj->setProperty ("id",   state.getEffectChannelNumber (channelIndex));
    obj->setProperty ("name", state.getEffectParameter (channelIndex, WFSParameterIDs::effectName).toString());
    obj->setProperty ("x",    state.getEffectParameter (channelIndex, WFSParameterIDs::effectPositionX));
    obj->setProperty ("y",    state.getEffectParameter (channelIndex, WFSParameterIDs::effectPositionY));
    obj->setProperty ("z",    state.getEffectParameter (channelIndex, WFSParameterIDs::effectPositionZ));
    obj->setProperty ("mute", static_cast<int> (state.getEffectParameter (channelIndex, WFSParameterIDs::effectMute)) != 0);
    return juce::var (obj.release());
}

/** session.get_state — read-only summary of inputs, outputs, reverbs, and
    channel counts. Read-only; does not produce a change record. */
inline ToolResult getState (WFSValueTreeState& state)
{
    // Handing out input and output numbers commits to them: this is the tool the
    // client orients with, and it quotes the ids back on every later call.
    // Without the latch an operator reordering or deleting a channel in between
    // renumbers the very channels the client is holding.
    state.markChannelNumbersUserOwned ("MCP session.get_state");

    juce::Array<juce::var> inputs;
    for (int i = 0; i < state.getNumInputChannels(); ++i)
        inputs.add (summarizeInputChannel (state, i));

    juce::Array<juce::var> outputs;
    for (int i = 0; i < state.getNumOutputChannels(); ++i)
        outputs.add (summarizeOutputChannel (state, i));

    juce::Array<juce::var> reverbs;
    for (int i = 0; i < state.getNumReverbChannels(); ++i)
        reverbs.add (summarizeReverbChannel (state, i));

    juce::Array<juce::var> effects;
    for (int i = 0; i < state.getNumEffectChannels(); ++i)
        effects.add (summarizeEffectChannel (state, i));

    auto channelCounts = std::make_unique<juce::DynamicObject>();
    channelCounts->setProperty ("inputs",  state.getNumInputChannels());
    channelCounts->setProperty ("stereo_inputs", state.getNumStereoInputChannels());
    channelCounts->setProperty ("outputs", state.getNumOutputChannels());
    channelCounts->setProperty ("reverbs", state.getNumReverbChannels());
    channelCounts->setProperty ("effects", state.getNumEffectChannels());

    auto root = std::make_unique<juce::DynamicObject>();
    root->setProperty ("channel_counts", juce::var (channelCounts.release()));
    root->setProperty ("inputs",  juce::var (inputs));
    root->setProperty ("outputs", juce::var (outputs));
    root->setProperty ("reverbs", juce::var (reverbs));
    root->setProperty ("effects", juce::var (effects));

    return ToolResult::ok (juce::var (root.release()));
}

inline juce::var buildInputSchema()
{
    // session.get_state takes no arguments.
    auto schema = std::make_unique<juce::DynamicObject>();
    schema->setProperty ("type", "object");
    schema->setProperty ("properties", juce::var (new juce::DynamicObject()));
    schema->setProperty ("additionalProperties", false);
    return juce::var (schema.release());
}

inline ToolDescriptor describe (WFSValueTreeState& state)
{
    ToolDescriptor d;
    d.name        = "session_get_state";
    d.description = "Read-only summary of the current WFS-DIY session: "
                    "channel counts (stereo_inputs = how many of the inputs are "
                    "stereo), plus per-channel id/name/position for every input, "
                    "output, reverb and effect channel. Inputs are listed in "
                    "DISPLAY order with their permanent number as id and their "
                    "type (mono/stereo); effects carry their mute. Use this to orient "
                    "before issuing modifying tool calls. For everything on "
                    "ONE channel (orientation, pitch, EQ bands, mutes, etc.) "
                    "call session_get_channel_full instead. For globals "
                    "(stage / origin / master / binaural / network) call "
                    "session_get_global_state.";
    d.inputSchema   = buildInputSchema();
    d.modifiesState = false;
    d.tier        = 1;  // read-only
    d.handler = [&state] (const juce::var&, ChangeRecord*) -> ToolResult
    {
        return getState (state);
    };
    return d;
}

/** session.save — persist the full session to the current project folder.
    Same code path as the SystemConfig tab's Save button
    (WFSFileManager::saveCompleteConfig → system/network/inputs/outputs/
    reverbs/effects .xml, each with a rolling backup). Tier 2: it overwrites the
    operator's saved show on disk, so it needs the confirm round-trip. */
inline ToolResult save (WFSFileManager& fileManager, ChangeRecord* record)
{
    if (! fileManager.hasValidProjectFolder())
        return ToolResult::error ("no_project_folder",
                                  "No valid project folder is open - load or create a "
                                  "project before calling session_save.");

    // The operator is asked on the screen; an assistant has nobody to ask
    if (fileManager.isUnopenedShowInFolder())
        return ToolResult::error ("show_not_opened",
                                  "The project folder (" + fileManager.getProjectFolder().getFullPathName()
                                  + ") holds a show that has not been opened since the app was started. Saving would "
                                  "replace it with the present session. Ask the operator to open it (Reload Complete "
                                  "Config on the System Config tab), or to store from there if it is to be replaced.");

    if (! fileManager.saveCompleteConfig())
        return ToolResult::error ("save_failed", fileManager.getLastError());

    const auto folder = fileManager.getProjectFolder().getFullPathName();

    // Leave an audit entry. Overwriting the operator's show is one of the
    // most consequential things the AI can do, and until now it was the one
    // such action that left no trace in the history. Flagged non-undoable:
    // the record documents the write, it can't reverse it, so the undo
    // engine steps over it and it doesn't clear redo history.
    if (record != nullptr)
    {
        record->undoable = false;
        record->operatorDescription = "Saved session to " + folder
                                    + " (disk write - not undoable)";
    }

    auto result = std::make_unique<juce::DynamicObject>();
    result->setProperty ("saved", true);
    result->setProperty ("project_folder", folder);
    return ToolResult::ok (juce::var (result.release()));
}

inline ToolDescriptor describeSave (WFSFileManager& fileManager)
{
    ToolDescriptor d;
    d.name        = "session_save";
    d.description = "Save the complete current session (system, network, inputs, "
                    "outputs, reverbs, effects) to the open project folder - identical to "
                    "the operator pressing Save in the System Config tab. "
                    "Overwrites the project's config files on disk (a rolling "
                    "backup of each file is kept in backups/). Fails if no "
                    "project folder is open."
                  + juce::String (kTier2DescriptionSuffix);
    auto props = std::make_unique<juce::DynamicObject>();
    props->setProperty ("confirm", Args::confirmArg());
    d.inputSchema   = Args::schemaOf (std::move (props), {});
    // True so the dispatcher hands us a ChangeRecord and files it in the
    // history. The record is marked non-undoable inside save() — this flag
    // means "produces a record", not "can be reverted".
    d.modifiesState = true;
    d.tier        = 2;  // overwrites the saved show on disk
    d.handler = [&fileManager] (const juce::var&, ChangeRecord* record) -> ToolResult
    {
        return save (fileManager, record);
    };
    return d;
}

} // namespace WFSNetwork::Tools::Session
