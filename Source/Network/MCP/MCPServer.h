#pragma once

#include <JuceHeader.h>
#include "MCPLogger.h"
#include "MCPCompat.h"
#include "MCPUndoEngine.h"
#include "MCPOSCQueryAuditor.h"
#include "tools/SnapshotTools.h"
#include "tools/ClusterTransformTools.h"

class WFSValueTreeState;
class WFSFileManager;

namespace WFSNetwork
{

class OSCLogger;

/** Top-level MCP server: owns the transport, dispatcher, tool registry,
    and logger; surfaces a small lifecycle API to the rest of the app.

    Construction is cheap (no threads, no sockets). Call start() to bind
    a port and begin accepting connections; stop() drains and tears down.

    Phase 1 wiring:
      Phase 1 Block 3 — this file: constructs all five sub-components,
      wires Transport→Dispatcher, registers no tools.
      Phase 1 Block 4 — fleshes out Dispatcher with real JSON-RPC.
      Phase 1 Block 5 — populates the tool registry.
      Phase 1 Block 6 — MainComponent owns one of these and a
      NetworkTab UI controls start/stop/port. */
class MCPServer
{
public:
    static constexpr int kDefaultPort = 7400;

    MCPServer (WFSValueTreeState& state,
               WFSFileManager& fileManager,
               OSCLogger& networkLogger,
               const juce::File& generatedToolsJson,
               const juce::File& knowledgeResourcesDir);
    ~MCPServer();

    /** Start listening on the given port. Returns true if the listener
        was launched. Loopback-only by default; pass false to bind on the
        active network interface (required for remote AI clients). */
    bool start (int port = kDefaultPort, bool loopbackOnly = true);

    /** Stop the listener and drain in-flight requests. */
    void stop();

    bool isRunning() const noexcept    { return transport != nullptr && transport->isRunning(); }
    int  getBoundPort() const noexcept { return transport != nullptr ? transport->getBoundPort() : 0; }

    /** Tool registry — exposed so Phase 1 Block 5 can register the
        hand-written tools, and Phase 2 the auto-generated ones. */
    MCPToolRegistry& getToolRegistry() noexcept { return *registry; }

    /** Whether this computer follows the other one of a pair: what adds, moves
        or removes a piece of the show is then done on the other one. */
    std::function<bool()> isFollowing;

    /** Ring buffer of recent state-modifying tool calls. Phase 5 surfaces
        these via the AI-undo overlay + keyboard shortcuts; Phase 1 just
        populates it. Read-only tool calls do NOT produce records. */
    MCPChangeRecordBuffer& getChangeRecords() noexcept { return *changeRecords; }

    /** Knowledge-resource catalog (Phase 3). Populated at startup;
        consulted by the dispatcher's resources/list and resources/read
        handlers. */
    MCPResourceRegistry& getResources() noexcept { return *resourceRegistry; }

    /** Workflow-prompt catalog (Phase 4). Hand-curated set of multi-step
        templates surfaced via prompts/list and prompts/get. */
    MCPPromptRegistry& getPrompts() noexcept { return *promptRegistry; }

    /** Backend undo/redo engine (Phase 5a). Drives mcp.undo_last_ai_change
        and mcp.redo_last_undone_ai_change. Phase 5c will also call into
        this directly for the keyboard-shortcut path. */
    MCPUndoEngine& getUndoEngine() noexcept { return *undoEngine; }

    /** Phase 6 — tier enforcement. Owns confirmation tokens, the safety
        gate state, and the dry-run flag. The Network tab UI binds to
        this to show + control gate / dry-run. */
    MCPTierEnforcement& getTierEnforcement() noexcept { return *tierEnforcement; }

    /** Phase 7 — kick the OSCQuery startup cross-check. Caller passes the
        URL (typically `http://127.0.0.1:<httpPort>/`) where OSCQuery is
        bound; the auditor walks `generated_tools.json` and logs any tool
        whose declared OSC path is missing from the live tree. Safe to
        call multiple times — re-runs replace the previous audit. Pass an
        empty URL to disable / cancel. */
    void runOSCQueryAudit (const juce::String& url);

    /** Called (message thread) after a channel-lifecycle tool changes the
        channel topology (create/delete/type flip). MainComponent wires this
        to its full reconfiguration pass (handleChannelCountChange) — without
        it, MCP structural edits changed the tree but never re-prepared the
        renderer/patch runtime. */
    void setChannelTopologyChangedCallback (std::function<void()> cb)
    {
        channelTopologyChanged = std::move (cb);
    }

    /** Called (message thread) by effect_clear with a dense effect index, or -1
        for every effect: flushes the effects engine's audio state (tails,
        delay lines). MainComponent wires it to EffectsHost::requestClear, the
        same call the Effects tab's Clear and /wfs/effect/clear make. */
    void setEffectClearCallback (std::function<void (int)> cb)
    {
        effectClear = std::move (cb);
    }

    /** Called (message thread) by input_sampler_set_pad_zone with the input's
        slot and its new zone (-1 = none): MainComponent re-assigns the Lightpad
        manager and resends the Remote pad configuration, as the zone picker's
        callback does. */
    void setPadZoneChangedCallback (std::function<void (int, int)> cb)
    {
        padZoneChanged = std::move (cb);
    }

    /** The Snapshot row's store / update / delete / scope refresh and the cue
        export, for the snapshot_* tools (message thread). No recall: that is the
        operator's (Tools::Snapshot). */
    void setSnapshotActions (Tools::Snapshot::Actions actions)
    {
        snapshotActions = std::move (actions);
    }

    /** pair_get_status: what this processor is in a pair of a main and a
        backup (Network/Pair/, stage R7), as the names and values of its
        /wfs/pair/ nodes. Read only: taking over and handing over are the
        operator's and the show controllers', never an assistant's. */
    void setPairStatusProvider (std::function<std::vector<std::pair<juce::String, juce::var>>()> provider)
    {
        pairStatus = std::move (provider);
    }

    /** patch_set: the app reloads its patch maps after a write. */
    void setPatchChangedCallback (std::function<void()> cb)
    {
        patchChanged = std::move (cb);
    }

    /** cluster_transform runs the Clusters tab's own transform code. */
    void setClusterTransform (Tools::ClusterTransform::Apply apply)
    {
        clusterTransform = std::move (apply);
    }

    /** Called (message thread) with a 0-based input SLOT after a gradient-map
        write. The rasterised map is a cache: changing the tree changes what the
        editor draws, but the audio offsets keep coming from the old raster until
        something rebuilds it. The only existing caller is the editor's own save
        callback, and it rebuilds whichever channel the Inputs tab is showing —
        not the one that changed. */
    void setGradientMapChangedCallback (std::function<void (int)> cb)
    {
        gradientMapChanged = std::move (cb);
    }

    /** Called (message thread) with a 0-based input SLOT after a sampler write.
        SamplerManager holds its own copy of the cells and the active set; the
        tree is not what the audio thread reads. The existing reload path is the
        Sampler tab's own callback, which reloads whichever channel that tab is
        showing - the wrong one for a remote write. samplerCellFile in particular
        needs this, or the WAV is never read. */
    void setSamplerChangedCallback (std::function<void (int)> cb)
    {
        samplerChanged = std::move (cb);
    }

private:
    std::function<void()> channelTopologyChanged;
    std::function<void (int)> effectClear;
    std::function<void (int, int)> padZoneChanged;
    Tools::Snapshot::Actions snapshotActions;
    Tools::ClusterTransform::Apply clusterTransform;
    std::function<void()> patchChanged;
    std::function<std::vector<std::pair<juce::String, juce::var>>()> pairStatus;
    std::function<void (int)> gradientMapChanged;
    std::function<void (int)> samplerChanged;
    WFSValueTreeState& valueTreeState;
    WFSFileManager& fileManager;
    std::unique_ptr<MCPLogger> mcpLogger;
    std::unique_ptr<MCPToolRegistry> registry;
    std::unique_ptr<MCPChangeRecordBuffer> changeRecords;
    std::unique_ptr<MCPUndoEngine> undoEngine;
    std::unique_ptr<MCPResourceRegistry> resourceRegistry;
    std::unique_ptr<MCPPromptRegistry> promptRegistry;
    std::unique_ptr<MCPTierEnforcement> tierEnforcement;
    std::unique_ptr<MCPDispatcher> dispatcher;
    std::unique_ptr<MCPTransport> transport;
    std::unique_ptr<MCPOSCQueryAuditor> oscQueryAuditor;
    juce::File generatedToolsJsonPath;  // Phase 7: remembered for the auditor

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MCPServer)
};

} // namespace WFSNetwork
