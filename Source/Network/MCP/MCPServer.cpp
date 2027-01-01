#include "MCPServer.h"
#include "../OSCLogger.h"
#include "../../Parameters/WFSValueTreeState.h"
#include "../../Parameters/WFSFileManager.h"
#include "MCPGeneratedToolLoader.h"
#include "MCPParameterRegistry.h"
#include "tools/SessionTools.h"
#include "tools/InputTools.h"
#include "tools/EffectSendTools.h"
#include "tools/OutputTools.h"
#include "tools/ReverbTools.h"
#include "tools/SnapshotTools.h"
#include "tools/UndoTools.h"
#include "tools/SetParameterTool.h"
#include "tools/SetParameterBatchTool.h"
#include "tools/NudgeParameterTool.h"
#include "tools/GetParameterTool.h"
#include "tools/DescribeParametersTool.h"
#include "tools/StateInspectionTools.h"
#include "tools/StateDeltaTool.h"
#include "tools/ChannelLifecycleTools.h"
#include "tools/ReverbAutoLayoutTool.h"
#include "tools/MapShapeTools.h"
#include "tools/EffectTools.h"
#include "tools/NetworkTargetTools.h"
#include "tools/MuteTools.h"
#include "tools/ClusterPresetTools.h"
#include "tools/GradientShapeTools.h"
#include "tools/StageTools.h"
#include "tools/PatchTools.h"
#include "tools/ArrayWizardTools.h"

namespace WFSNetwork
{

MCPServer::MCPServer (WFSValueTreeState& state,
                      WFSFileManager& fileMgr,
                      OSCLogger& networkLogger,
                      const juce::File& generatedToolsJson,
                      const juce::File& knowledgeResourcesDir)
    : valueTreeState (state),
      fileManager (fileMgr),
      generatedToolsJsonPath (generatedToolsJson)
{
    mcpLogger        = std::make_unique<MCPLogger> (networkLogger);
    registry         = std::make_unique<MCPToolRegistry>();
    changeRecords    = std::make_unique<MCPChangeRecordBuffer>();
    undoEngine       = std::make_unique<MCPUndoEngine> (state, *changeRecords);
    resourceRegistry = std::make_unique<MCPResourceRegistry> (knowledgeResourcesDir);
    promptRegistry   = std::make_unique<MCPPromptRegistry>();
    tierEnforcement  = std::make_unique<MCPTierEnforcement>();

    // Server identity for the MCP `initialize` response. These are the
    // literals the core dispatcher used to hard-code — moved here verbatim
    // (byte-identical wire output) when the dispatcher went app-agnostic.
    ServerIdentity identity;
    identity.name    = "WFS-DIY";
    identity.version = juce::String (ProjectInfo::versionString);
    // Welcome / quick-start surfaced to the model as system context on
    // connect, so an AI lands oriented instead of having to discover the
    // surface from scratch. ASCII only.
    identity.instructions =
        "WFS-DIY, a Wave Field Synthesis spatial audio app. "
        "Parameters: call `mcp_describe_parameters` with no arguments for a "
        "group overview, then re-call with a filter to drill in. It is the "
        "source of truth - check it before guessing a parameter name. "
        "Writing: `wfs_set_parameter` for one value, "
        "`wfs_set_parameter_batch` for several (atomic, one undo entry, one "
        "confirmation), `wfs_nudge_parameter` for relative moves. Values are "
        "validated against the registry. Per-parameter tools named "
        "`<area>_set_<param>` also exist and remain callable, but are not "
        "listed - each parameter record names its `tool_name`. "
        "Undo: `mcp_undo_last_ai_change`; `mcp_get_ai_change_history` for "
        "the log. "
        "Tiers: tier-1 runs immediately; tier-2 needs a confirm token OR an "
        "open operator window; tier-3 needs the safety gate open (which also "
        "covers tier-2 - the gate is the operator's superset trust window). "
        "Both windows auto-close after 5 minutes and are operator-only. "
        "For the full tool catalog, the scope/domain vocabulary and the "
        "read-side tools, read resource `wfs://knowledge/tool_catalog`; "
        "before building effects, read `wfs://knowledge/effects`. "
        "For guided workflows call `prompts/list`.";

    dispatcher       = std::make_unique<MCPDispatcher> (std::move (identity),
                                                        *registry, *changeRecords,
                                                        *undoEngine,
                                                        *resourceRegistry, *promptRegistry,
                                                        *tierEnforcement,
                                                        *mcpLogger);
    transport        = std::make_unique<MCPTransport> (*mcpLogger);

    mcpLogger->logInfo ("Loaded " + juce::String (resourceRegistry->size())
                        + " knowledge resources from " + knowledgeResourcesDir.getFullPathName());
    mcpLogger->logInfo ("Loaded " + juce::String (promptRegistry->size())
                        + " workflow prompts (inline catalog)");

    // Parameter registry — parses generated_tools.json once into the
    // singleton consumed by mcp_describe_parameters and by the
    // wfs_set_parameter whitelist. Must run before either tool is
    // registered, but can run before or after the loader pass.
    MCPParameterRegistry::getInstance().loadFromManifest (generatedToolsJson, *mcpLogger);

    // Phase 2 — register the auto-generated tool surface FIRST. The
    // hand-written tools registered below silently overwrite by name,
    // so when a Phase-1 hand-written tool collides with a generated one
    // (input.set_attenuation today), the hand-written version wins
    // (preserves its richer operator description).
    Tools::Generated::loadGeneratedTools (*registry, state, generatedToolsJson, *mcpLogger,
                                          &channelTopologyChanged, &gradientMapChanged,
                                          &samplerChanged);

    // Phase 1 hand-written tools — registered after the generated set so
    // that any name collision keeps the hand-written variant.
    registry->registerTool (Tools::Session::describe (state));

    // A main and a backup processor: what this one is, read only
    {
        ToolDescriptor d;
        d.name        = "pair_get_status";
        d.description = "Read what this processor is in a main + backup pair: its role (none, main, backup), its state "
                        "(alone, leading, following, waiting, bothSending), whether the link to the other computer is up, "
                        "whether this is the one that sends (the one to control), whether the two hold the same show and "
                        "what differs, its alarm and whether processing runs on each. The same names and values as the "
                        "OSCQuery nodes under /wfs/pair. Read-only: there is no tool to take over or hand over.";
        auto schema = std::make_unique<juce::DynamicObject>();
        schema->setProperty ("type", "object");
        schema->setProperty ("properties", juce::var (new juce::DynamicObject()));
        schema->setProperty ("additionalProperties", false);
        d.inputSchema   = juce::var (schema.release());
        d.modifiesState = false;
        d.tier          = 1;
        d.handler = [provider = &pairStatus] (const juce::var&, ChangeRecord*) -> ToolResult
        {
            auto result = std::make_unique<juce::DynamicObject>();
            if (*provider)
                for (const auto& [name, value] : (*provider)())
                    result->setProperty (juce::Identifier (name), value);
            else
                result->setProperty ("role", "none");
            return ToolResult::ok (juce::var (result.release()));
        };
        registry->registerTool (std::move (d));
    }
    // Full-session save — the only headless path to persist a project
    // (every other saveCompleteConfig caller is a UI button). Tier 2.
    // Added for the control-replay harnesses (docs/architecture/
    // control-replay-harness.md); useful to any MCP client that wants
    // its changes to survive a restart.
    registry->registerTool (Tools::Session::describeSave (fileMgr));
    registry->registerTool (Tools::Input::describeSetName (state));
    registry->registerTool (Tools::Mutes::askingForTheLastOutput (state, "input", Tools::Input::describeSetOutputMute (state)));
    registry->registerTool (Tools::Input::describeSetCartesian (state));
    registry->registerTool (Tools::Input::describeSetAttenuation (state));
    // An input's sends into the effects: one cell of the effect's packed rows
    // (the generated surface leaves the send rows and cells out on purpose).
    registry->registerTool (Tools::EffectSend::describeSetLevel (state));
    registry->registerTool (Tools::EffectSend::describeSetOn (state));
    registry->registerTool (Tools::EffectSend::describeGet (state));

    // The effect channels beyond one value per tool: a whole-effect read, the
    // module order and switches, effect-to-effect sends and the tail flush.
    // Their parameters are the generated effect_* tools (WFS-UI_effects.csv).
    registry->registerTool (Tools::Effect::describeGet            (state));
    registry->registerTool (Tools::Effect::describeSetChainOrder  (state));
    registry->registerTool (Tools::Effect::describeSetModuleOn    (state));
    registry->registerTool (Tools::Effect::describeSetFxSendLevel (state));
    registry->registerTool (Tools::Effect::describeSetFxSendOn    (state));
    registry->registerTool (Tools::Effect::describeClear          (state, &effectClear));
    registry->registerTool (Tools::Output::describeSetCartesian (state));
    registry->registerTool (Tools::Reverb::describeSetCartesian (state));
    registry->registerTool (Tools::Snapshot::describe (fileMgr));
    // Preparing snapshots, never recalling one (a recall is a cue: the operator's).
    registry->registerTool (Tools::Snapshot::describeStore      (&snapshotActions));
    registry->registerTool (Tools::Snapshot::describeUpdate     (fileMgr, &snapshotActions));
    registry->registerTool (Tools::Snapshot::describeDelete     (fileMgr, &snapshotActions));
    registry->registerTool (Tools::Snapshot::describeGetScope   (fileMgr, state));
    registry->registerTool (Tools::Snapshot::describeSetScope   (fileMgr, state, &snapshotActions));
    registry->registerTool (Tools::Snapshot::describeExportCues (fileMgr, &snapshotActions));

    // Phase 2 Block 3 — generic escape-hatch tool. Lets the AI hit a
    // parameter the auto-generated surface didn't cover. Trusted-caller
    // semantics: no clamping, exact variable names required.
    registry->registerTool (Tools::SetParameter::describe (state));

    // Batch primitive — atomic multi-write with one undo entry. Mirrors
    // wfs_set_parameter's per-entry shape; pre-validates everything,
    // then applies and records as a single ChangeRecord with subWrites.
    registry->registerTool (Tools::SetParameterBatch::describe (state));

    // Relative-adjustment counterpart to wfs_set_parameter. The generated
    // per-parameter nudge tools are unlisted, so this is the discoverable
    // route for "a bit louder" style requests.
    registry->registerTool (Tools::NudgeParameter::describe (state));

    // High-level placement: classifies speaker topology and writes reverb
    // positions/orientations/pitch in one atomic batch. SDN-aware (chaotic
    // standoff to avoid metallic ringing). See
    // Documentation/MCP/specs/REVERB_AUTO_LAYOUT_*.md for the full spec.
    registry->registerTool (Tools::ReverbAutoLayout::describe (state));

    // Read-side counterparts to the write API. wfs_get_parameter +
    // wfs_get_parameters mirror wfs_set_parameter / batch shapes.
    registry->registerTool (Tools::GetParameter::describeSingle (state));
    registry->registerTool (Tools::GetParameter::describeBatch (state));

    // Read-only registry tool — surfaces every known parameter so the AI
    // can plan writes from the schema instead of guessing. Must come after
    // MCPParameterRegistry::loadFromManifest above.
    registry->registerTool (Tools::DescribeParameters::describeTool());

    // Read-only deep-state tools — globals + per-channel full dump,
    // complementing session_get_state's per-channel summary.
    registry->registerTool (Tools::StateInspection::describeGlobalState (state));
    registry->registerTool (Tools::StateInspection::describeChannelFull (state));

    // Server-wide delta-since-last-call snapshot. Lets the AI notice
    // when state drifted under it (operator UI, OSC, automation, etc.).
    registry->registerTool (Tools::StateDelta::describe (state));

    // Channel lifecycle — tier-2 wrappers that bump the global channel
    // counts by 1 (auto-gen `system_i_o_set_*_channels` is tier 3 because
    // it accepts arbitrary counts). Lets the AI script "create channel
    // then write to it" flows from a blank session.
    for (const auto& kind : { juce::String ("input"),
                               juce::String ("output"),
                               juce::String ("reverb"),
                               juce::String ("effect") })
    {
        registry->registerTool (Tools::ChannelLifecycle::describeCreate (state, kind, &channelTopologyChanged));
        registry->registerTool (Tools::ChannelLifecycle::describeDelete (state, kind, &channelTopologyChanged));
    }
    // NOTE: no in-place mono/stereo flip tool — a channel's data (patch
    // columns, width, decomposition) cannot meaningfully follow a type
    // change, so composition is edited through counts / create+delete.

    // The two input COUNT tools, shadowing the generated pair of the same names
    // (registered above, so these win). The generated stereo one wrote a
    // parameter setParameter ignores and changed nothing; the generated mono one
    // was labelled "Mono Inputs" but set the TOTAL, removed by highest number
    // rather than by display order, and never re-prepared the engine. See the
    // block comment in ChannelLifecycleTools.h.
    registry->registerTool (Tools::ChannelLifecycle::describeSetCount (state, false, &channelTopologyChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeSetCount (state, true,  &channelTopologyChanged));

    // Input display order and permanent numbers - the Arrange list's drag and
    // the identity dialog's relabel, which were GUI-only.
    registry->registerTool (Tools::ChannelLifecycle::describeInputMove     (state, &channelTopologyChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeInputReorder  (state, &channelTopologyChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeInputRenumber (state, &channelTopologyChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeMove (state, "output", &channelTopologyChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeMove (state, "effect", &channelTopologyChanged));

    // The Map tab's drawn outline shapes (<Config><MapShapes>). The tablet only
    // receives them, so these are the only writers besides the Map tab editor.
    registry->registerTool (Tools::MapShapes::describeList   (state));
    registry->registerTool (Tools::MapShapes::describeAdd    (state));
    registry->registerTool (Tools::MapShapes::describeEdit   (state));
    registry->registerTool (Tools::MapShapes::describeDelete (state));
    registry->registerTool (Tools::MapShapes::describeClear  (state));

    // The Network tab's target table: a fresh session has none, and the
    // generated network_set_t_s* tools can only edit a target that exists.
    registry->registerTool (Tools::NetworkTarget::describeList   (state));
    registry->registerTool (Tools::NetworkTarget::describeCreate (state));
    registry->registerTool (Tools::NetworkTarget::describeDelete (state));

    // Per-output mutes: one output of a reverb or effect return (inputs have
    // input_set_output_mute), and the tabs' mute macros applied to the row.
    registry->registerTool (Tools::Mutes::describeSetOutputMute (state, "reverb"));
    registry->registerTool (Tools::Mutes::describeSetOutputMute (state, "effect"));
    for (const auto& kind : { juce::String ("input"), juce::String ("reverb"), juce::String ("effect") })
        registry->registerTool (Tools::Mutes::describeApplyMuteMacro (state, kind));

    // The 16 cluster LFO preset slots, by their own number (the generated
    // name tool took cluster_id 1-10 as the slot).
    registry->registerTool (Tools::ClusterPresets::describeList    (state));
    registry->registerTool (Tools::ClusterPresets::describeSetName (state));
    registry->registerTool (Tools::ClusterPresets::describeGet     (state));
    registry->registerTool (Tools::ClusterPresets::describeStore   (state));
    registry->registerTool (Tools::ClusterTransform::describe      (state, &clusterTransform));

    // Gradient-map shapes: the generated tools edit one that exists; these make,
    // remove, switch and stack them, and rebuild the map as the editor does.
    registry->registerTool (Tools::GradientShapes::describeList (state));
    registry->registerTool (Tools::GradientShapes::describeAdd  (state, &gradientMapChanged));
    registry->registerTool (Tools::GradientShapes::describeEdit (state, &gradientMapChanged));

    // System Config's Scale / Fit / Shift after a stage change, and the effects'
    // Reset Return Positions.
    registry->registerTool (Tools::Stage::describeScaleInputs    (state));
    registry->registerTool (Tools::Stage::describeShift          (state));
    registry->registerTool (Tools::Stage::describeEffectRelayout (state));

    // The audio patch (stopped-only writes), the Wizard of OutZ, a sampler set's cue.
    registry->registerTool (Tools::Patch::describeGet (state));
    registry->registerTool (Tools::Patch::describeSet (state, &patchChanged));
    registry->registerTool (Tools::ArrayWizard::describe (state));
    registry->registerTool (Tools::Snapshot::describeSamplerSetCue (state, &snapshotActions));

    // Sampler set create/delete. The 17 generated input_sampler_set_set_* tools
    // address a set by number and there was no way to make one - onAddSet is a
    // GUI button - so on a fresh input every one of them failed and stayed failed.
    registry->registerTool (Tools::ChannelLifecycle::describeSamplerSetCreate (state, &samplerChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeSamplerSetDelete (state, &samplerChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeSamplerSetCells  (state, &samplerChanged));
    registry->registerTool (Tools::ChannelLifecycle::describeSamplerPadZone   (state, &padZoneChanged));

    // Undo / redo tools — Phase 5a wires the first two to the real engine.
    // mcp.get_ai_change_history remains a read-only query over the ring buffer.
    registry->registerTool (Tools::Undo::describeUndo (*undoEngine));
    registry->registerTool (Tools::Undo::describeRedo (*undoEngine));
    registry->registerTool (Tools::Undo::describeGetHistory (undoEngine->getState(), *changeRecords));

    // What adds, moves or removes a piece of the show on a computer that follows
    // another one of a pair is put back a moment later: refused, not answered as done
    registry->wrapHandlers ([this] (const ToolDescriptor& tool) -> std::function<ToolResult (const juce::var&, ChangeRecord*)>
    {
        static const juce::StringArray pieces { "map_shape_add", "map_shape_edit", "map_shapes_clear", "input_gradient_shape_add",
                                                "input_gradient_shape_arrange", "input_sampler_set_set_cells", "input_renumber", "input_reorder",
                                                "input_sampler_create_set", "input_sampler_delete_set" };
        const bool shape = pieces.contains (tool.name)
                           || (! tool.name.startsWith ("snapshot_")
                               && (tool.name.endsWith ("_create") || tool.name.endsWith ("_delete") || tool.name.endsWith ("_move")));
        if (! shape)
            return {};
        return [this, run = tool.handler] (const juce::var& args, ChangeRecord* record) -> ToolResult
        {
            if (isFollowing && isFollowing())
                return ToolResult::error ("pair_follower", "This computer follows the other one of a main and backup pair. Channels, shapes, "
                                                           "sampler sets and network targets are added, moved and removed on the computer that "
                                                           "sends (pair_get_status tells which). Nothing was changed.");
            return run (args, record);
        };
    });

    // Wire the transport's POST /mcp callback to the dispatcher.
    transport->setRequestHandler ([disp = dispatcher.get()] (const juce::String& body,
                                                             const RequestContext& context)
    {
        return disp->handleRequest (body, context);
    });
}

MCPServer::~MCPServer()
{
    stop();
}

bool MCPServer::start (int port, bool loopbackOnly)
{
    if (isRunning())
        return true;

    return transport->start (port, loopbackOnly);
}

void MCPServer::stop()
{
    if (transport != nullptr)
        transport->stop();
}

void MCPServer::runOSCQueryAudit (const juce::String& url)
{
    if (url.isEmpty())
    {
        // Caller (e.g. NetworkTab) signalled OSCQuery is no longer running;
        // stop any in-flight audit.
        oscQueryAuditor.reset();
        return;
    }

    // Recreate the auditor each time so a re-run after an OSCQuery restart
    // picks up the new URL cleanly. The previous instance's destructor
    // joins its thread (3 s timeout) so this is safe even if a prior
    // audit is still in flight — uncommon, since one audit is ~1.5 s end
    // to end.
    oscQueryAuditor = std::make_unique<MCPOSCQueryAuditor>(*mcpLogger,
                                                            valueTreeState,
                                                            generatedToolsJsonPath,
                                                            url);
    oscQueryAuditor->runAudit();
}

} // namespace WFSNetwork
