#include "MCPUndoEngine.h"
#include "MCPParameterRegistry.h"
#include "MCPGenericDispatch.h"
#include "MCPEffectWrites.h"
#include "MCPNodeChanges.h"
#include "MCPGeneratedToolLoader.h"
#include "../../Parameters/VarCoercion.h"
#include "../OSCProtocolTypes.h"
#include "../../Parameters/WFSValueTreeState.h"
#include <optional>
#include <vector>

namespace WFSNetwork
{

namespace
{
    /** Resolve the 0-based ValueTree channel index from a record's first
        affected_groups entry. Records produced by the Phase 1 hand-written
        tools and the Phase 2 generic dispatcher always carry exactly one
        entry; the channelId is the channel's external id for per-channel
        tools and 0 for globals. Returns -1 (= global) when there is no
        group or the channelId is 0, and nullopt when the record names an
        input channel number that no longer belongs to a live channel.

        Scope decides how that id maps to an index. Output / reverb / cluster
        ids ARE dense slot positions, but an input id is a permanent number:
        it keeps gaps after a delete and stops following slot order after a
        drag-reorder, so `displayId - 1` would reverse the write on a
        different channel than the record touched — silently. The payload's
        parameter name is the only scope evidence a record carries, and every
        producer of the legacy single-channel path writes that payload with
        the canonical variable name the registry is keyed on. An empty
        registry (unit tests) falls through to the dense mapping. */
    std::optional<int> resolveChannelIndex (const ChangeRecord& record,
                                             WFSValueTreeState& state,
                                             juce::DynamicObject* payloadObj)
    {
        if (record.affectedGroups.empty())
            return -1;
        const int displayId = record.affectedGroups.front().channelId;
        if (displayId <= 0)
            return -1;

        if (payloadObj != nullptr && payloadObj->getProperties().size() > 0)
        {
            const auto paramName = payloadObj->getProperties().getName (0).toString();
            if (const auto* rec = MCPParameterRegistry::getInstance().findByVariable (paramName))
            {
                if (rec->scope == "input")
                {
                    const int slot = state.getSlotForChannelNumber (displayId);
                    if (slot < 0)
                        return std::nullopt;
                    return slot;
                }
            }
        }

        return displayId - 1;
    }

    /** The `band` argument of an EQ tool, from 0; -1 when it has none. */
    int extractBandIndex (const ChangeRecord& record)
    {
        if (! record.arguments.isObject())
            return -1;
        auto* obj = record.arguments.getDynamicObject();
        if (obj == nullptr || ! obj->hasProperty ("band"))
            return -1;
        return static_cast<int> (obj->getProperty ("band")) - 1;
    }

    /** Numeric-aware equality for juce::var. The default `var::operator==`
        is type-strict: `var(1) != var(1.0)`, so an MCP write of `1` and a
        non-MCP write of `1.0` for the same param look like a "drift" and
        spuriously fire self-corrected notifications. Treat any pair where
        both sides are numeric (int/int64/double/bool) as a double-equality
        comparison; everything else falls back to var equality (which
        already handles strings, arrays, objects correctly). */
    bool varEqualsLoose (const juce::var& a, const juce::var& b)
    {
        // A value from a file is text until something writes it
        const auto number = [] (const juce::var& v) -> std::optional<double>
        {
            if (v.isString())
                return WFSVar::parseFiniteNumber (v.toString());
            if (v.isInt() || v.isInt64() || v.isDouble() || v.isBool())
                return static_cast<double> (v);
            return std::nullopt;
        };
        if (const auto x = number (a), y = number (b); x.has_value() && y.has_value())
            return std::abs (*x - *y) <= 1.0e-5 * juce::jmax (1.0, std::abs (*x), std::abs (*y));
        return a == b;
    }

    /** One value a record wrote: where it is stored, and what it became. */
    struct Target
    {
        juce::ValueTree node;
        juce::Identifier param;
        juce::var after;
        juce::var before;

        bool isSamePlace (const Target& other) const { return node == other.node && param == other.param; }
    };

    std::vector<Target> targetsOf (const ChangeRecord& record, WFSValueTreeState& state)
    {
        std::vector<Target> targets;
        // A shape, a sampler set or a target is replaced by its editor, a recall
        // or a delete: the one the arguments name now is the one meant
        juce::ValueTree moved;
        juce::Identifier movedProperty;
        const bool subTree = Tools::Generated::findSubTreeWrite (state, record.toolName, record.arguments, moved, movedProperty);

        const auto add = [&] (const juce::ValueTree& node, int channelIndex, int bandIndex, const juce::var& payload, const juce::var& beforePayload)
        {
            if (auto* obj = payload.getDynamicObject())
                for (const auto& p : obj->getProperties())
                {
                    if (subTree)
                    {
                        targets.push_back ({ moved, movedProperty, p.value, beforePayload[p.name] });
                        continue;
                    }
                    const auto family = MCPEqBand::familyOf (p.name);
                    auto where = node.isValid() ? node
                               : family != MCPEqBand::Family::None ? MCPEqBand::node (state, family, channelIndex, bandIndex)
                                                                   : state.findParameterNode (p.name, channelIndex);
                    if (where.isValid())
                        targets.push_back ({ where, p.name, p.value, beforePayload[p.name] });
                }
        };

        for (const auto& sw : record.subWrites)
            add (sw.node, sw.channelNumber > 0 ? state.getSlotForChannelNumber (sw.channelNumber) : sw.channelIndex,
                 sw.bandIndex, sw.afterState, sw.beforeState);

        if (record.subWrites.empty() && record.undoable)
        {
            const auto slot = resolveChannelIndex (record, state, record.afterState.getDynamicObject());
            if (slot.has_value())
                add ({}, *slot, extractBandIndex (record), record.afterState, record.beforeState);
        }
        return targets;
    }

    juce::String originName (OriginTag origin)
    {
        switch (origin)
        {
            case OriginTag::UI:         return "UI";
            case OriginTag::OSC:        return "OSC";
            case OriginTag::Tracking:   return "Tracking";
            case OriginTag::Snapshot:   return "Snapshot";
            case OriginTag::LFO:        return "LFO";
            case OriginTag::Move:       return "Move";
            case OriginTag::Automation: return "Automation";
            default:                    return "Unknown";
        }
    }

    /** What tells one stored value from all others, as long as it exists. */
    juce::String placeKey (juce::ValueTree node, const juce::Identifier& param)
    {
        juce::String key = param.toString();
        for (auto parent = node.getParent(); parent.isValid(); node = parent, parent = node.getParent())
            key << "|" << (node.hasProperty (WFSParameterIDs::id) ? node.getType().toString() + node.getProperty (WFSParameterIDs::id).toString()
                                                                  : juce::String (parent.indexOf (node)));
        return key;
    }

    /** Phase 5a's dependency rule: a later record "depends on" an earlier one
        when they wrote to the same stored value, or share a parameter group on
        the same channel - so undoing the earlier one rolls back the entire
        trajectory. The group alone missed what a record writes outside it: one
        row for all of an effect's sends, a whole array of speakers. */
    bool dependsOn (const ChangeRecord& later, const std::vector<Target>& earlierTargets,
                    const ChangeRecord& earlier, WFSValueTreeState& state);

    bool groupsIntersect (const ChangeRecord& a, const ChangeRecord& b)
    {
        for (const auto& ga : a.affectedGroups)
            for (const auto& gb : b.affectedGroups)
                if (ga.channelId == gb.channelId && ga.groupName == gb.groupName)
                    return true;
        return false;
    }

    bool dependsOn (const ChangeRecord& later, const std::vector<Target>& earlierTargets,
                    const ChangeRecord& earlier, WFSValueTreeState& state)
    {
        if (groupsIntersect (earlier, later))
            return true;

        for (const auto& target : targetsOf (later, state))
            if (std::any_of (earlierTargets.begin(), earlierTargets.end(),
                             [&target] (const Target& t) { return t.isSamePlace (target); }))
                return true;
        return false;
    }
}

//==============================================================================
MCPUndoEngine::MCPUndoEngine (WFSValueTreeState& s, MCPChangeRecordBuffer& undo)
    : state (s),
      undoRing (undo),
      redoRing (std::make_unique<MCPChangeRecordBuffer> (undo.capacity()))
{
    // Phase 5b: subscribe to ValueTree property changes for staleness
    // detection. The state's addListener registers us against the root
    // tree, so we get callbacks for every nested property change too.
    state.addListener (this);
}

MCPUndoEngine::~MCPUndoEngine()
{
    state.removeListener (this);
}

void MCPUndoEngine::valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int)
{
    forgetRecordsOf (parent.getType());
}

void MCPUndoEngine::valueTreeChildOrderChanged (juce::ValueTree& parent, int, int)
{
    // An input keeps its number wherever it is dragged; the other families'
    // ids are their places.
    if (! parent.hasType (WFSParameterIDs::Inputs))
        forgetRecordsOf (parent.getType());
}

void MCPUndoEngine::forgetRecordsOf (const juce::Identifier& container)
{
    const juce::String family = container == WFSParameterIDs::Inputs  ? "input"
                              : container == WFSParameterIDs::Outputs ? "output"
                              : container == WFSParameterIDs::Reverbs ? "reverb"
                              : container == WFSParameterIDs::Effects ? "effect" : juce::String();
    if (family.isEmpty())
        return;

    const auto names = [&family] (const ChangeRecord& record)
    {
        const bool onChannels = std::any_of (record.affectedGroups.begin(), record.affectedGroups.end(),
                                             [] (const auto& group) { return group.channelId > 0; })
                             || std::any_of (record.subWrites.begin(), record.subWrites.end(),
                                             [] (const auto& write) { return write.channelIndex >= 0; });
        for (const auto& parameter : record.affectedParameters)
        {
            // An effect's send row has a column for each input number
            if (family == "input" && parameter.startsWith ("effectSend"))
                return true;
            if (! onChannels)
                continue;
            if (parameter.startsWith (family))
                return true;

            // A name of no family ("eqGain") may be this one's
            if (! (parameter.startsWith ("input") || parameter.startsWith ("output") || parameter.startsWith ("reverb")
                   || parameter.startsWith ("effect") || parameter.startsWith ("cluster")))
                return true;
        }
        return false;
    };

    undoRing.markNotUndoable (names);
    const auto redoable = redoRing->getRecent (-1);
    if (std::any_of (redoable.begin(), redoable.end(), names))
        redoRing->clear();
}

void MCPUndoEngine::valueTreePropertyChanged (juce::ValueTree& treeWhosePropertyChanged,
                                               const juce::Identifier& property)
{
    // A new number on an input
    if (property == WFSParameterIDs::id && treeWhosePropertyChanged.hasType (WFSParameterIDs::Input))
        forgetRecordsOf (WFSParameterIDs::Inputs);

    // An assistant's own write, or the undo of one: its place is worth following
    // from here on. Taken down as it happens, on the message thread, where the
    // tree may be read; a record is filed on the server's.
    const auto origin = getCurrentOriginTag();
    if (origin == OriginTag::MCP)
    {
        const juce::ScopedLock sl (lastWriterLock);
        const auto place = placeKey (treeWhosePropertyChanged, property);
        recordedPlaces.insert (place);
        lastWriterByPlace[place] = origin;
        return;
    }

    // Thousands of writes a second while sources move, and nearly all of them
    // are of nothing an assistant ever touched
    {
        const juce::ScopedLock sl (lastWriterLock);
        if (recordedParameters.count (property.toString()) == 0)
            return;
    }

    const auto newValue = treeWhosePropertyChanged.getProperty (property);
    const auto paramName = property.toString();

    // Update the last-writer cache (for staleness detection on undo).
    {
        const juce::ScopedLock sl (lastWriterLock);
        const auto place = placeKey (treeWhosePropertyChanged, property);
        if (recordedPlaces.count (place) == 0)
            return;     // of another channel
        lastWriterByPlace[place] = origin;
    }

    // Phase 5b Block 3: cross-actor notifications. When a non-MCP write
    // lands on a parameter that an active AI record touched, accumulate a
    // notification so the next AI tool-call response carries it.
    // MCP-origin writes (we caused them) and writes that don't touch
    // any parameter the AI has recorded have returned above.

    // Find the most recent record (newest first) that mentions this param.
    // If found, capture the AI's value for the human-readable summary,
    // and remember its timestamp so Block 4 can mark it self-corrected.
    // Iterate under the ring buffer's lock (no full-buffer copy) — this
    // path can fire 60Hz × N params during slider drags.
    juce::var aiValue;
    int channelId = 0;
    juce::Time activeRecordTimestamp;
    bool foundActiveRecord = false;
    undoRing.forEachReverseChronological (
        [&] (const ChangeRecord& rec) -> bool
        {
            if (rec.affectedParameters.contains (paramName))
            {
                // The same parameter of another channel is not the AI's
                const auto targets = targetsOf (rec, state);
                const auto target = std::find_if (targets.begin(), targets.end(), [&] (const Target& t)
                                                  { return t.isSamePlace ({ treeWhosePropertyChanged, property, {} }); });
                if (target == targets.end())
                    return true;

                aiValue = target->after;
                if (! rec.affectedGroups.empty())
                    channelId = rec.affectedGroups.front().channelId;
                activeRecordTimestamp = rec.timestamp;
                foundActiveRecord = true;
                return false;  // stop iteration
            }
            return true;
        });
    if (! foundActiveRecord)
        return;

    // Coincidence: operator dragged but landed on the AI's value. No
    // notification — the AI's last write is still effectively in place.
    // Loose-numeric equality so var(1) and var(1.0) match.
    if (varEqualsLoose (newValue, aiValue))
        return;

    // Phase 5b Block 4: mark the matching record self-corrected so Phase 5c's
    // toast can drop it from the active-undo row list. The record stays in
    // the ring buffer (and in mcp.get_ai_change_history) — only its toast
    // presence goes away.
    undoRing.markMatchingAsSelfCorrected (
        [&activeRecordTimestamp] (const ChangeRecord& r)
    {
        return r.timestamp == activeRecordTimestamp;
    });

    // Translate origin enum → human label.
    juce::String originStr;
    switch (origin)
    {
        case OriginTag::UI:         originStr = "UI";         break;
        case OriginTag::OSC:        originStr = "OSC";        break;
        case OriginTag::Tracking:   originStr = "Tracking";   break;
        case OriginTag::Snapshot:   originStr = "Snapshot";   break;
        case OriginTag::LFO:        originStr = "LFO";        break;
        case OriginTag::Move:       originStr = "Move";       break;
        case OriginTag::Automation: originStr = "Automation"; break;
        case OriginTag::None:       originStr = "Unknown";    break;
        default:                    originStr = "Unknown";    break;
    }

    auto note = std::make_unique<juce::DynamicObject>();
    note->setProperty ("type", "operator_override");
    note->setProperty ("parameter", paramName);
    if (channelId > 0)
        note->setProperty ("channel_id", channelId);
    note->setProperty ("ai_value", aiValue);
    note->setProperty ("current_value", newValue);
    note->setProperty ("since_origin", originStr);

    juce::String summary;
    summary << "Operator changed " << paramName;
    if (channelId > 0)
        summary << " for channel " << channelId;
    summary << " (you set " << aiValue.toString()
            << "; current " << newValue.toString() << ")"
            << " via " << originStr
            << " at " << juce::Time::getCurrentTime().toString (false, true);
    note->setProperty ("summary", summary);

    // De-dup: replace any existing pending notification for the same param.
    // Slider drags fire many property-changed events per second, but the AI
    // only needs the latest snapshot.
    {
        const juce::ScopedLock sl (notificationsLock);
        for (int i = pendingNotifications.size() - 1; i >= 0; --i)
        {
            if (auto* existingObj = pendingNotifications.getReference (i).getDynamicObject())
            {
                if (existingObj->getProperty ("parameter").toString() == paramName)
                {
                    pendingNotifications.remove (i);
                    break;
                }
            }
        }
        pendingNotifications.add (juce::var (note.release()));
    }
}

juce::Array<juce::var> MCPUndoEngine::drainPendingNotifications()
{
    const juce::ScopedLock sl (notificationsLock);
    juce::Array<juce::var> drained = std::move (pendingNotifications);
    pendingNotifications.clearQuick();
    return drained;
}

UndoResult MCPUndoEngine::checkStalenessOrEmpty (const ChangeRecord& record, bool isUndo, std::map<juce::String, juce::var>* chain) const
{
    juce::Array<juce::var> drifts;

    // What is stored now against what this record left there (or, for a redo,
    // found there), whoever wrote last: an undo is a write of ours too, and
    // hides the operator's value it has just put back.
    std::map<juce::String, juce::var> own;
    auto& expected = chain != nullptr ? *chain : own;
    // A record can hold one place twice (a batch, and what its rules moved):
    // it found the first `before` there and left the last `after`
    std::map<juce::String, Target> places;
    for (const auto& target : targetsOf (record, state))
    {
        if (! target.node.isValid())
            return UndoResult::fail ("target_gone", juce::String (isUndo ? "Cannot undo: " : "Cannot redo: ")
                                                        + "what this change was made to no longer exists.");
        const auto [it, isNew] = places.try_emplace (placeKey (target.node, target.param), target);
        if (! isNew)
            it->second.after = target.after;
    }
    for (const auto& [key, target] : places)
    {
        const auto& left = isUndo ? target.after : target.before;
        const auto known = expected.find (key);
        const auto now = known != expected.end() ? known->second : target.node.getProperty (target.param);
        expected[key] = isUndo ? target.before : target.after;
        if (varEqualsLoose (now, left))
            continue;

        auto drift = std::make_unique<juce::DynamicObject>();
        drift->setProperty ("parameter", target.param.toString());
        drift->setProperty ("ai_value", left);
        drift->setProperty ("current_value", now);
        const juce::ScopedLock sl (lastWriterLock);
        const auto writer = lastWriterByPlace.find (key);
        drift->setProperty ("since_origin", originName (writer != lastWriterByPlace.end() ? writer->second : OriginTag::None));
        if (! record.affectedGroups.empty())
            drift->setProperty ("channel_id", record.affectedGroups.front().channelId);
        drifts.add (juce::var (drift.release()));
    }
    if (drifts.isEmpty())
        return UndoResult::fail ({}, {});
    auto details = std::make_unique<juce::DynamicObject>();
    details->setProperty ("drifted_parameters", juce::var (drifts));
    return UndoResult::fail ("stale_target", juce::String (isUndo ? "Cannot undo: " : "Cannot redo: ") + juce::String (drifts.size())
                             + " parameter(s) modified by non-MCP origin since this record. "
                               "Operator should decide whether to restore the AI's value or keep the current one.",
                             juce::var (details.release()));
}

//==============================================================================
UndoResult MCPUndoEngine::undoLast()
{
    // Some records document an action that cannot be reversed — session_save
    // writing the project to disk, for instance. They belong in the history
    // (the operator should see that it happened) but undo has to step over
    // them to reach the most recent record it CAN reverse.
    //
    // Every exit path below must put the skipped records back. Losing them
    // here would silently erase entries from the operator's history, so the
    // restore is factored out rather than repeated at each return.
    std::vector<ChangeRecord> skipped;
    auto restoreSkipped = [&]
    {
        // Pushed oldest-first so the newest ends up back on top.
        for (auto it = skipped.rbegin(); it != skipped.rend(); ++it)
            undoRing.push (std::move (*it));
        skipped.clear();
    };

    ChangeRecord rec;
    for (;;)
    {
        if (! undoRing.popBack (rec))
        {
            restoreSkipped();
            return UndoResult::fail ("no_history", "No AI-origin changes to undo.");
        }

        if (rec.undoable)
            break;

        skipped.push_back (std::move (rec));
    }

    // Phase 5b: refuse if a non-MCP origin drifted an affected parameter.
    UndoResult staleness = checkStalenessOrEmpty (rec);
    if (staleness.errorCode.isNotEmpty())
    {
        if (staleness.errorCode == "target_gone")
            rec.undoable = false;       // for good: the next undo steps over it
        undoRing.push (std::move (rec));
        restoreSkipped();
        return staleness;
    }

    UndoResult outcome = applyReverse (rec);
    if (! outcome.success)
    {
        // Restore the record so the caller can retry — undo failure shouldn't
        // silently lose the entry.
        undoRing.push (rec);
        restoreSkipped();
        return outcome;
    }

    // Move the (now-reversed) record onto the redo ring so a subsequent
    // mcp.redo_last_undone_ai_change can re-apply it.
    redoRing->push (std::move (rec));
    restoreSkipped();
    return outcome;
}

juce::Array<int> MCPUndoEngine::previewUndo (int recordIndex) const
{
    juce::Array<int> indices;

    const int total = undoRing.size();
    if (recordIndex < 0 || recordIndex >= total)
        return indices;

    ChangeRecord target;
    if (! undoRing.peekAt (recordIndex, target))
        return indices;

    // A record for an irreversible action can't head a reversal chain.
    if (! target.undoable)
        return indices;

    const auto targets = targetsOf (target, state);
    indices.add (recordIndex);
    for (int i = recordIndex + 1; i < total; ++i)
    {
        ChangeRecord later;
        // Non-undoable records never join a chain either — they have no
        // affected parameters to restore, and dragging one along would
        // remove it from the history for nothing.
        if (undoRing.peekAt (i, later) && later.undoable && dependsOn (later, targets, target, state))
            indices.add (i);
    }

    return indices;
}

UndoResult MCPUndoEngine::undoByIndex (int recordIndex)
{
    // Distinguish "no such record" from "that record can't be undone", so
    // the caller gets an accurate reason rather than a misleading range error.
    {
        ChangeRecord target;
        if (undoRing.peekAt (recordIndex, target) && ! target.undoable)
            return UndoResult::fail ("not_undoable",
                                     "Record " + juce::String (recordIndex) + " ("
                                     + target.toolName + ") documents an action that "
                                     "cannot be reversed.");
    }

    const auto preview = previewUndo (recordIndex);
    if (preview.isEmpty())
        return UndoResult::fail ("invalid_index",
                                 "Record index " + juce::String (recordIndex) + " out of range.");

    // The chain, newest first: chain[0] is the newest of the preview and
    // chain.back() the target. Copies: nothing leaves the history until it is
    // known that the undo can go ahead.
    std::vector<ChangeRecord> chain;
    chain.reserve (static_cast<size_t> (preview.size()));
    for (int i = preview.size() - 1; i >= 0; --i)
    {
        ChangeRecord rec;
        if (! undoRing.peekAt (preview[i], rec))
            return UndoResult::fail ("internal_error", "Buffer changed during undo");
        chain.push_back (std::move (rec));
    }

    // Phase 5b: staleness check across the entire chain. If any record's
    // affected parameters drifted by a non-MCP origin, refuse the whole batch.
    juce::Array<juce::var> allDrifts;
    std::map<juce::String, juce::var> expected;
    for (const auto& rec : chain)       // newest first, as they will be undone
    {
        UndoResult st = checkStalenessOrEmpty (rec, true, &expected);
        if (st.errorCode == "target_gone")
        {
            // For good, as in undoLast(): out of the way of what came before it
            undoRing.markNotUndoable ([&rec] (const ChangeRecord& r)
                                      { return r.timestamp == rec.timestamp && r.toolName == rec.toolName; });
            return st;
        }
        if (st.errorCode == "stale_target")
        {
            if (auto* obj = st.details.isObject() ? st.details.getDynamicObject() : nullptr)
            {
                const auto driftsVar = obj->getProperty ("drifted_parameters");
                if (driftsVar.isArray())
                    for (const auto& d : *driftsVar.getArray())
                        allDrifts.add (d);
            }
        }
    }
    if (! allDrifts.isEmpty())
    {
        auto details = std::make_unique<juce::DynamicObject>();
        details->setProperty ("drifted_parameters", juce::var (allDrifts));
        return UndoResult::fail (
            "stale_target",
            "Cannot undo batch: " + juce::String (allDrifts.size())
                + " parameter(s) modified by non-MCP origin since the targeted record(s).",
            juce::var (details.release()));
    }

    // Out of the history now, from the newest down so the indices stay right.
    // Their writes must not find them there and mark them corrected.
    for (int i = preview.size() - 1; i >= 0; --i)
    {
        ChangeRecord removed;
        undoRing.removeAt (preview[i], removed);
    }

    const int batchId = (chain.size() > 1) ? nextBatchId++ : 0;

    // Reverse in reverse-chronological order (newest first). Stamp the batch
    // id so redoLast can later re-apply atomically.
    juce::String combinedDesc;
    juce::String firstError;
    size_t failedAt = chain.size();   // == chain.size() means "no failure"
    for (size_t i = 0; i < chain.size(); ++i)
    {
        chain[i].redoBatchId = batchId;
        const auto err = writePayloadHere (chain[i], /* isUndo */ true);
        if (err.isNotEmpty())
        {
            firstError = err;
            failedAt   = i;
            break;
        }
        if (combinedDesc.isNotEmpty())
            combinedDesc << " | ";
        combinedDesc << "Undid: " << chain[i].operatorDescription;
    }

    if (failedAt != chain.size())
    {
        // Partial failure: roll the tree forward by re-applying the
        // afterState of every record we already reversed (and the one
        // that just failed, best-effort) so the tree is back to its
        // pre-undoByIndex state. Walk in chronological order — oldest of
        // the affected slice first (chain[failedAt]) up to newest
        // (chain[0]) — so overlapping params settle on the most recent
        // value. Errors during recovery are swallowed: this is the
        // best we can do, and the buffer is restored regardless so the
        // operator can retry from the AI side.
        for (size_t i = failedAt + 1; i-- > 0; )
            (void) writePayloadHere (chain[i], /* isUndo */ false);

        // Every record back where it was, oldest first. At the end they would
        // be the first ones the next undo tries, over newer changes.
        for (int i = 0; i < preview.size(); ++i)
        {
            auto& rec = chain[chain.size() - 1 - (size_t) i];
            rec.redoBatchId = 0;
            undoRing.insertAt (preview[i], std::move (rec));
        }

        return UndoResult::fail ("internal_error", firstError);
    }

    // Push to the redo ring in chronological order (oldest first), so the
    // newest of the batch ends up at the back where redoLast will see it
    // first.
    for (auto it = chain.rbegin(); it != chain.rend(); ++it)
        redoRing->push (std::move (*it));

    return UndoResult::ok (combinedDesc, juce::var(), juce::var(), preview.size());
}

UndoResult MCPUndoEngine::redoLast()
{
    ChangeRecord rec;
    if (! redoRing->popBack (rec))
        return UndoResult::fail ("no_redo", "No undone AI changes available to redo.");

    // Solo record (no batch) — same path as before.
    if (rec.redoBatchId == 0)
    {
        if (auto stale = checkStalenessOrEmpty (rec, false); stale.errorCode.isNotEmpty())
        {
            if (stale.errorCode != "target_gone")   // nothing brings that one back, and it would block the ones below
                redoRing->push (rec);
            return stale;
        }
        UndoResult outcome = applyForward (rec);
        if (! outcome.success)
        {
            redoRing->push (rec);
            return outcome;
        }
        undoRing.push (std::move (rec));
        return outcome;
    }

    // Batch: pop all consecutive members of the same batch from the back
    // of the redo ring.
    const int batchId = rec.redoBatchId;
    std::vector<ChangeRecord> batch;
    batch.push_back (std::move (rec));

    while (true)
    {
        ChangeRecord peek;
        if (! redoRing->peekAt (redoRing->size() - 1, peek))
            break;
        if (peek.redoBatchId != batchId)
            break;
        if (! redoRing->popBack (peek))
            break;
        batch.push_back (std::move (peek));
    }

    std::map<juce::String, juce::var> expected;
    for (auto it = batch.rbegin(); it != batch.rend(); ++it)
        if (auto stale = checkStalenessOrEmpty (*it, false, &expected); stale.errorCode.isNotEmpty())
        {
            if (stale.errorCode != "target_gone")
                for (auto back = batch.rbegin(); back != batch.rend(); ++back)      // oldest first, as they lay
                    redoRing->push (std::move (*back));
            return stale;
        }

    // batch[0] is newest (we popped from the back first); apply in
    // chronological order (oldest first) by walking in reverse.
    juce::String combinedDesc;
    for (auto it = batch.rbegin(); it != batch.rend(); ++it)
    {
        const auto err = writePayloadHere (*it, /* isUndo */ false);
        if (err.isNotEmpty())
        {
            // Restore everything we touched and bail out.
            for (auto back = batch.rbegin(); back != batch.rend(); ++back)
                redoRing->push (std::move (*back));
            return UndoResult::fail ("internal_error", err);
        }
        if (combinedDesc.isNotEmpty())
            combinedDesc << " | ";
        combinedDesc << "Redid: " << it->operatorDescription;
    }

    // Push back to the undo ring in chronological order — oldest-first iteration
    // means the newest ends up at the back.
    for (auto it = batch.rbegin(); it != batch.rend(); ++it)
        undoRing.push (std::move (*it));

    return UndoResult::ok (combinedDesc, juce::var(), juce::var(), static_cast<int> (batch.size()));
}

void MCPUndoEngine::onNewStateModifyingRecord()
{
    if (ChangeRecord newest; undoRing.peekAt (undoRing.size() - 1, newest))
    {
        const juce::ScopedLock sl (lastWriterLock);
        for (const auto& name : newest.affectedParameters)
            recordedParameters.insert (name);
    }

    redoRing->clear();
}

int MCPUndoEngine::redoableCount() const
{
    return redoRing->size();
}

std::vector<ChangeRecord> MCPUndoEngine::getRedoStackSnapshot() const
{
    return redoRing->getRecent (-1);
}

//==============================================================================
UndoResult MCPUndoEngine::applyReverse (const ChangeRecord& record)
{
    const auto err = writePayloadHere (record, /* isUndo */ true);
    if (err.isNotEmpty())
        return UndoResult::fail ("internal_error", err);

    juce::String desc = "Undid: " + record.operatorDescription;
    return UndoResult::ok (std::move (desc), record.afterState, record.beforeState, 1);
}

UndoResult MCPUndoEngine::applyForward (const ChangeRecord& record)
{
    const auto err = writePayloadHere (record, /* isUndo */ false);
    if (err.isNotEmpty())
        return UndoResult::fail ("internal_error", err);

    juce::String desc = "Redid: " + record.operatorDescription;
    return UndoResult::ok (std::move (desc), record.beforeState, record.afterState, 1);
}

//==============================================================================
juce::String MCPUndoEngine::writePayloadHere (const ChangeRecord& record,
                                              bool isUndo)
{
    // Caller guarantees we're on the JUCE message thread inside an
    // OriginTagScope of MCP. Doing a second callAsync here would deadlock
    // — the dispatcher's tool-execution wait blocks the message thread,
    // and the inner lambda can never run.
    jassert (juce::MessageManager::getInstance()->isThisTheMessageThread());

    auto applyOne = [this] (int channelIndex, int bandIndex,
                              juce::DynamicObject* payloadObj) -> juce::String
    {
        if (payloadObj == nullptr)
            return "payload is not an object";

        const auto& props = payloadObj->getProperties();
        for (int i = 0; i < props.size(); ++i)
        {
            const juce::Identifier paramId = props.getName (i);
            const juce::var value = props.getValueAt (i);

            if (const auto family = MCPEqBand::familyOf (paramId); family != MCPEqBand::Family::None)
            {
                // This band alone: what Apply to Array moved has its own sub-writes
                if (! MCPEqBand::node (state, family, channelIndex, bandIndex).isValid())
                    return "that EQ band no longer exists";
                MCPEqBand::write (state, family, channelIndex, bandIndex, paramId, value, true);
            }
            else if (MCPEffect::isChannelParameter (paramId))
            {
                // The route the write took (MCPEffectWrites.h): undoing a
                // reverb type re-expands the preset it names, rather than
                // putting the id back over the other preset's values.
                if (! MCPEffect::isLive (state, channelIndex))
                    return "Effect channel " + juce::String (channelIndex + 1) + " is no longer live";
                MCPEffect::writeChannelValue (state, channelIndex, paramId, value);
            }
            else if (MCPEffect::isGlobalParameter (paramId))
            {
                WFSValueTreeState::ScopedUndoDomain scope (state, UndoDomain::Effects);
                state.setParameter (paramId, value, channelIndex);
            }
            else
                state.setParameter (paramId, value, channelIndex);
        }
        return {};
    };

    // A write on a node goes back as it was, in the undo history of its tab
    auto applyToNode = [this] (juce::ValueTree node, juce::DynamicObject* payloadObj) -> juce::String
    {
        if (payloadObj == nullptr)
            return "payload is not an object";

        auto root = node;
        while (root.getParent().isValid() && ! root.hasType (WFSParameterIDs::Effect) && ! root.hasType (WFSParameterIDs::Output)
               && ! root.hasType (WFSParameterIDs::Input))
            root = root.getParent();
        const auto domain = root.hasType (WFSParameterIDs::Effect) ? UndoDomain::Effects
                          : root.hasType (WFSParameterIDs::Output) ? UndoDomain::Output
                          : root.hasType (WFSParameterIDs::Input)  ? UndoDomain::Input : UndoDomain::Reverb;
        WFSValueTreeState::ScopedUndoDomain scope (state, domain);

        for (const auto& p : payloadObj->getProperties())
        {
            if (p.value.isVoid())
                node.removeProperty (p.name, state.getActiveUndoManager());
            else
                state.writeSubTreeProperty (node, p.name, p.value, state.getActiveUndoManager());
        }
        return {};
    };

    // The rules of the clusters once, on the state this leaves
    const WFSValueTreeState::ScopedDeferredClusterRules clusterRules (state);

    try
    {
        // A gradient, sampler or target tool: by its arguments, with the hooks
        // that rebuild what the engine keeps of it
        {
            juce::ValueTree node;
            juce::Identifier property;
            juce::String error;
            if (Tools::Generated::findSubTreeWrite (state, record.toolName, record.arguments, node, property)
                && Tools::Generated::replaySubTreeWrite (state, record.toolName, record.arguments,
                                                         isUndo ? record.beforeState : record.afterState, error))
                return error;
        }

        if (! record.subWrites.empty())
        {
            const int n = static_cast<int> (record.subWrites.size());

            // A sub-write's channelIndex is the slot the batch resolved when it
            // ran; a reorder or a delete since then has moved that channel, so
            // any sub-write carrying a permanent number is re-resolved from the
            // number instead. Resolving the whole batch BEFORE writing anything
            // keeps a since-deleted channel from leaving the reversal applied to
            // half the batch. A channelNumber of 0 means the scope addresses
            // channels by dense slot (output / reverb / cluster) or the write is
            // global, and the stored index stands.
            std::vector<int> indices (static_cast<size_t> (n));
            for (int i = 0; i < n; ++i)
            {
                const auto& sw = record.subWrites[(size_t) i];
                if (sw.channelNumber <= 0)
                {
                    indices[(size_t) i] = sw.channelIndex;
                    continue;
                }

                const int slot = state.getSlotForChannelNumber (sw.channelNumber);
                if (slot < 0)
                    return "Input channel " + juce::String (sw.channelNumber)
                           + " is no longer live";
                indices[(size_t) i] = slot;
            }

            // Walk in REVERSE order on undo so two writes that hit the same
            // paramId on the same channel settle on the earliest captured
            // before-value; in chronological order on redo so the latest
            // after-value wins.
            if (isUndo)
            {
                for (int i = n - 1; i >= 0; --i)
                {
                    const auto& sw = record.subWrites[(size_t) i];
                    auto* payloadObj = sw.beforeState.isObject()
                                         ? sw.beforeState.getDynamicObject() : nullptr;
                    const auto err = sw.node.isValid() ? applyToNode (sw.node, payloadObj)
                                                         : applyOne (indices[(size_t) i], sw.bandIndex, payloadObj);
                    if (err.isNotEmpty())
                        return "Sub-write " + juce::String (i) + " (undo): " + err;
                }
            }
            else
            {
                for (int i = 0; i < n; ++i)
                {
                    const auto& sw = record.subWrites[(size_t) i];
                    auto* payloadObj = sw.afterState.isObject()
                                         ? sw.afterState.getDynamicObject() : nullptr;
                    const auto err = sw.node.isValid() ? applyToNode (sw.node, payloadObj)
                                                         : applyOne (indices[(size_t) i], sw.bandIndex, payloadObj);
                    if (err.isNotEmpty())
                        return "Sub-write " + juce::String (i) + " (redo): " + err;
                }
            }
            return {};
        }

        // Legacy single-channel path.
        const juce::var& payload = isUndo ? record.beforeState : record.afterState;
        auto* payloadObj = payload.isObject() ? payload.getDynamicObject() : nullptr;
        if (payloadObj == nullptr)
            return "Record's payload (before/after state) is not an object";

        // A sub-tree tool's write goes back to its own node (re-audit A4).
        {
            juce::String replayError;
            if (Tools::Generated::replaySubTreeWrite (state, record.toolName, record.arguments, payload, replayError))
                return replayError;
        }

        const int recordChannelId = record.affectedGroups.empty()
                                      ? 0
                                      : record.affectedGroups.front().channelId;

        // An unresolvable input number means the channel was deleted after the
        // record was captured. Reversing at -1 would write the payload to the
        // global scope instead, so abort and let the caller surface it.
        const auto channelIndex = resolveChannelIndex (record, state, payloadObj);
        if (! channelIndex.has_value())
            return "Input channel " + juce::String (recordChannelId) + " is no longer live";

        const int bandIndex = extractBandIndex (record);

        return applyOne (*channelIndex, bandIndex, payloadObj);
    }
    catch (const std::exception& e)
    {
        return juce::String ("Reversal threw: ") + e.what();
    }
    catch (...)
    {
        return "Reversal threw unknown exception";
    }
}

} // namespace WFSNetwork
