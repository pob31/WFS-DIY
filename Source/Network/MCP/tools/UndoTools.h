#pragma once

#include <JuceHeader.h>
#include "../MCPCompat.h"
#include "../MCPUndoEngine.h"
#include "../MCPNodeChanges.h"

namespace WFSNetwork::Tools::Undo
{

namespace detail
{
    inline juce::var changeRecordToVar (WFSValueTreeState& state, const ChangeRecord& record, int index)
    {
        auto obj = std::make_unique<juce::DynamicObject>();
        obj->setProperty ("index", index);
        obj->setProperty ("timestamp_iso",
                          record.timestamp.toISO8601 (true));
        obj->setProperty ("tool_name",            record.toolName);
        obj->setProperty ("arguments",            record.arguments);
        obj->setProperty ("operator_description", record.operatorDescription);
        // Surfaced only when false, so the common case costs nothing: the
        // record documents something undo will step over rather than revert.
        if (! record.undoable)
            obj->setProperty ("undoable", false);

        juce::Array<juce::var> params;
        for (const auto& p : record.affectedParameters)
            params.add (juce::var (p));
        obj->setProperty ("affected_parameters", juce::var (params));

        juce::Array<juce::var> groups;
        for (const auto& g : record.affectedGroups)
        {
            auto entry = std::make_unique<juce::DynamicObject>();
            entry->setProperty ("channel_id", g.channelId);
            entry->setProperty ("group_name", g.groupName);
            groups.add (juce::var (entry.release()));
        }
        obj->setProperty ("affected_groups", juce::var (groups));

        obj->setProperty ("before_state", MCPValue::payloadToClient (state, record.beforeState));
        obj->setProperty ("after_state",  MCPValue::payloadToClient (state, record.afterState));
        obj->setProperty ("origin",       juce::String ("MCP"));
        obj->setProperty ("is_self_corrected", record.isSelfCorrected);
        return juce::var (obj.release());
    }

    inline juce::var emptyObjectSchema()
    {
        auto schema = std::make_unique<juce::DynamicObject>();
        schema->setProperty ("type", "object");
        schema->setProperty ("properties", juce::var (new juce::DynamicObject()));
        schema->setProperty ("additionalProperties", false);
        return juce::var (schema.release());
    }

    /** What an undo went past to reach the change it speaks of, whether that one
        went back or not: without it the assistant takes an older change for the
        last one. */
    inline void nameSteppedOver (juce::DynamicObject& obj, const juce::StringArray& steppedOver)
    {
        if (steppedOver.isEmpty())
            return;
        juce::Array<juce::var> names;
        for (const auto& name : steppedOver)
            names.add (name);
        obj.setProperty ("stepped_over", juce::var (names));
        obj.setProperty ("note", "Newer changes that cannot be undone are still in place (stepped_over): "
                                 "tell the operator, who may have meant one of those.");
    }

    /** Translate an UndoResult from MCPUndoEngine into the ToolResult shape
        the MCP dispatcher expects. Phase 5b: when the engine refuses with
        `stale_target`, surface the staleness details in the success
        envelope (with `is_stale: true`) instead of raising a generic tool
        error. The AI gets to read the drift report and ask the operator. */
    inline ToolResult toolResultFromUndo (WFSValueTreeState& state, const UndoResult& outcome)
    {
        if (outcome.success)
        {
            auto obj = std::make_unique<juce::DynamicObject>();
            obj->setProperty ("operator_description", outcome.operatorDescription);
            obj->setProperty ("before_applied",       MCPValue::payloadToClient (state, outcome.beforeApplied));
            obj->setProperty ("after_applied",        MCPValue::payloadToClient (state, outcome.afterApplied));
            obj->setProperty ("records_affected",     outcome.recordsAffected);
            nameSteppedOver (*obj, outcome.steppedOver);
            return ToolResult::ok (juce::var (obj.release()));
        }

        // Stale-target: return as a structured ok result with is_stale flag,
        // so the AI can surface the drift to the operator instead of treating
        // it as a hard tool error.
        if (outcome.errorCode == "stale_target")
        {
            auto obj = std::make_unique<juce::DynamicObject>();
            obj->setProperty ("is_stale",         true);
            obj->setProperty ("refusal_reason",   outcome.errorMessage);
            obj->setProperty ("staleness",        outcome.details);
            nameSteppedOver (*obj, outcome.steppedOver);
            return ToolResult::ok (juce::var (obj.release()));
        }

        return ToolResult::error (outcome.errorCode, outcome.steppedOver.isEmpty()
                                      ? outcome.errorMessage
                                      : outcome.errorMessage + " This is an older change: the newer ones cannot be undone and are still in place: "
                                            + outcome.steppedOver.joinIntoString ("; "));
    }
}

//==============================================================================
// mcp.undo_last_ai_change — Phase 5a real implementation
//==============================================================================

inline juce::var buildUndoSchema()
{
    auto idx = std::make_unique<juce::DynamicObject>();
    idx->setProperty ("type", "integer");
    idx->setProperty ("minimum", 0);
    idx->setProperty ("description",
        "Optional. Index into the undo ring buffer (0 = oldest, size-1 = newest). "
        "Omit to undo the most recent record. When set, performs targeted undo: "
        "the target record AND any later records whose affected_groups intersect "
        "are reversed together as a batch. Use mcp_get_ai_change_history to read "
        "the buffer first if you need to find a specific record.");

    auto props = std::make_unique<juce::DynamicObject>();
    props->setProperty ("record_index", juce::var (idx.release()));

    auto schema = std::make_unique<juce::DynamicObject>();
    schema->setProperty ("type", "object");
    schema->setProperty ("properties", juce::var (props.release()));
    schema->setProperty ("additionalProperties", false);
    return juce::var (schema.release());
}

inline ToolDescriptor describeUndo (MCPUndoEngine& engine)
{
    ToolDescriptor d;
    d.name        = "mcp_undo_last_ai_change";
    d.description = "Undo a previous AI-initiated state change. With no arguments, "
                    "reverses only the most recent change that can be undone; newer ones "
                    "that cannot (undoable: false in the history, such as a save, a shift of "
                    "channels, or a change to an output that was deleted since) stay and are "
                    "named in the reply's `stepped_over`. With "
                    "`record_index`, performs targeted undo: reverses the record at "
                    "that index AND any later records whose affected_groups intersect, "
                    "as a single batch. Read-only tool calls do NOT generate undo "
                    "records. Returns no_history if nothing to undo, or invalid_index "
                    "for an out-of-range record_index.";
    d.inputSchema   = buildUndoSchema();
    d.modifiesState = false;  // The undo engine handles its own change-record bookkeeping
                              // (it pushes the undone record onto the redo ring); the
                              // dispatcher should NOT also push a generic record for
                              // this call. Keep modifiesState=false to skip that.
    d.tier        = 1;  // undo / redo are how operators escape Tier 2 confirmations
    d.handler = [&engine] (const juce::var& args, ChangeRecord*) -> ToolResult
    {
        // Optional record_index argument routes between undoLast (no arg) and
        // undoByIndex (targeted with dependency chasing).
        if (args.isObject())
        {
            auto* obj = args.getDynamicObject();
            // null is "not given"; anything else has to be an index, or the
            // oldest change there is, index 0, would go back
            if (obj != nullptr && ! Args::missing (*obj, "record_index"))
            {
                juce::String code, message;
                const auto idx = Args::wholeNumber (obj->getProperty ("record_index"), "record_index", 0,
                                                    std::numeric_limits<int>::max(), code, message);
                if (! idx.has_value())
                    return ToolResult::error (code, message);
                return detail::toolResultFromUndo (engine.getState(), engine.undoByIndex (*idx));
            }
        }
        return detail::toolResultFromUndo (engine.getState(), engine.undoLast());
    };
    return d;
}

//==============================================================================
// mcp.redo_last_undone_ai_change — Phase 5a real implementation
//==============================================================================

inline ToolDescriptor describeRedo (MCPUndoEngine& engine)
{
    ToolDescriptor d;
    d.name        = "mcp_redo_last_undone_ai_change";
    d.description = "Re-apply the most recently undone AI change. The redo stack is "
                    "cleared whenever a new state-modifying tool call lands (standard "
                    "undo/redo semantics), so redo is only available immediately after "
                    "an undo. Returns no_redo if nothing to redo.";
    d.inputSchema   = detail::emptyObjectSchema();
    d.modifiesState = false;  // same rationale as describeUndo
    d.tier        = 1;
    d.handler = [&engine] (const juce::var&, ChangeRecord*) -> ToolResult
    {
        return detail::toolResultFromUndo (engine.getState(), engine.redoLast());
    };
    return d;
}

//==============================================================================
// mcp.get_ai_change_history — fully implemented (read-only over the ring buffer)
//==============================================================================

inline juce::var buildHistorySchema()
{
    auto limit = std::make_unique<juce::DynamicObject>();
    limit->setProperty ("type", "integer");
    limit->setProperty ("minimum", 1);
    limit->setProperty ("maximum", 100);
    limit->setProperty ("description", "Max number of records to return (newest last). Omit for all.");

    auto compact = std::make_unique<juce::DynamicObject>();
    compact->setProperty ("type", "boolean");
    compact->setProperty ("default", true);
    compact->setProperty ("description",
        "Defaults to true: each record is collapsed to {index, timestamp_iso, "
        "operator_description}, which is what a 'what did I just do' scan "
        "needs. Pass false for the full records - arguments, before_state, "
        "after_state, affected_parameters and affected_groups - when you "
        "actually need to reconstruct state.");

    auto props = std::make_unique<juce::DynamicObject>();
    props->setProperty ("limit",   juce::var (limit.release()));
    props->setProperty ("compact", juce::var (compact.release()));

    auto schema = std::make_unique<juce::DynamicObject>();
    schema->setProperty ("type", "object");
    schema->setProperty ("properties", juce::var (props.release()));
    schema->setProperty ("additionalProperties", false);
    return juce::var (schema.release());
}

namespace detail
{
    inline juce::var changeRecordToCompactVar (const ChangeRecord& record, int index)
    {
        auto obj = std::make_unique<juce::DynamicObject>();
        obj->setProperty ("index",                index);
        obj->setProperty ("timestamp_iso",        record.timestamp.toISO8601 (true));
        obj->setProperty ("operator_description", record.operatorDescription);
        if (! record.undoable)
            obj->setProperty ("undoable", false);
        return juce::var (obj.release());
    }
}

inline ToolDescriptor describeGetHistory (WFSValueTreeState& state, MCPChangeRecordBuffer& buffer)
{
    ToolDescriptor d;
    d.name        = "mcp_get_ai_change_history";
    d.description = "Read the AI change-record ring buffer - every state-modifying tool "
                    "call this MCP server has executed in the last 100 entries. Useful "
                    "for explaining 'what did I just do?' in voice flows. Read-only. "
                    "Returns compact records by default (index, timestamp, "
                    "operator_description); pass compact=false for the full records "
                    "including arguments and before/after state.";
    d.inputSchema   = buildHistorySchema();
    d.modifiesState = false;
    d.tier        = 1;  // read-only
    d.handler = [&state, &buffer] (const juce::var& args, ChangeRecord*) -> ToolResult
    {
        int limit = -1;
        // Must match the schema `default` above: the schema value is only a
        // hint to the client, this is what actually applies when the caller
        // omits the argument.
        bool compact = true;
        if (args.isObject())
        {
            auto* obj = args.getDynamicObject();
            if (obj != nullptr)
            {
                juce::String code, message;
                if (! Args::missing (*obj, "limit"))
                {
                    const auto asked = Args::wholeNumber (obj->getProperty ("limit"), "limit", 1, 100, code, message);
                    if (! asked.has_value())
                        return ToolResult::error (code, message);
                    limit = *asked;
                }
                if (! Args::missing (*obj, "compact"))
                    compact = static_cast<bool> (obj->getProperty ("compact"));
            }
        }

        // The index is the one mcp_undo_last_ai_change takes: its place in the
        // whole history, not in the part asked for.
        int firstIndex = 0;
        auto records = buffer.getRecent (limit, &firstIndex);

        juce::Array<juce::var> serialized;
        for (int i = 0; i < (int) records.size(); ++i)
        {
            if (compact)
                serialized.add (detail::changeRecordToCompactVar (records[(size_t) i], firstIndex + i));
            else
                serialized.add (detail::changeRecordToVar (state, records[(size_t) i], firstIndex + i));
        }

        auto result = std::make_unique<juce::DynamicObject>();
        result->setProperty ("records", juce::var (serialized));
        result->setProperty ("count", serialized.size());
        result->setProperty ("buffer_capacity", buffer.capacity());
        result->setProperty ("compact", compact);
        return ToolResult::ok (juce::var (result.release()));
    };
    return d;
}

} // namespace WFSNetwork::Tools::Undo
