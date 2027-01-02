#include "MCPUndoEngine.h"
#include "MCPParameterRegistry.h"
#include "MCPGenericDispatch.h"
#include "MCPChannelIds.h"
#include "MCPEffectWrites.h"
#include "MCPNodeChanges.h"
#include "MCPGeneratedToolLoader.h"
#include "../../Parameters/VarCoercion.h"
#include "../OSCProtocolTypes.h"
#include "../../Parameters/WFSValueTreeState.h"
#include <numeric>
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
        channel number that no longer belongs to a live channel.

        Scope decides how that id maps to an index (MCPChannel). The payload's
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
                if (MCPChannel::hasPermanentNumbers (rec->scope))
                {
                    const int slot = MCPChannel::slotOf (state, rec->scope, displayId);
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

    /** The same for what `param` holds. A mute row has an entry for each output
        number and grows with them: one that is missing is an output not muted. */
    bool holdsTheSame (const juce::Identifier& param, const juce::var& a, const juce::var& b)
    {
        if (param != WFSParameterIDs::inputMutes && param != WFSParameterIDs::reverbMutes && param != WFSParameterIDs::effectMutes)
            return varEqualsLoose (a, b);

        const auto x = juce::StringArray::fromTokens (a.toString(), ",", "");
        const auto y = juce::StringArray::fromTokens (b.toString(), ",", "");
        for (int i = 0; i < juce::jmax (x.size(), y.size()); ++i)
            if ((x[i].getIntValue() != 0) != (y[i].getIntValue() != 0))
                return false;
        return true;
    }

    /** One value a record wrote: where it is stored, and what it became. */
    struct Target
    {
        juce::ValueTree node;
        juce::Identifier param;
        juce::var after;
        juce::var before;

        bool isSamePlace (const Target& other) const { return node.isValid() && node == other.node && param == other.param; }
    };

    using RemovedNodes = std::vector<MCPUndoEngine::RemovedNode>;

    /** The node a record wrote to, or what took its place (RemovedNode). Invalid
        when it is gone. */
    juce::ValueTree whereItIsNow (const juce::ValueTree& node, WFSValueTreeState& state, const RemovedNodes& removed)
    {
        const auto root = state.getState();
        const auto isThere = [&root] (const juce::ValueTree& n) { return n.isValid() && n.getRoot() == root; };
        if (isThere (node))
            return node;
        for (const auto& r : removed)
            if (r.node == node && isThere (r.now))
                return r.now;
        return {};
    }

    std::vector<Target> targetsOf (const ChangeRecord& record, WFSValueTreeState& state, const RemovedNodes& removed)
    {
        std::vector<Target> targets;
        juce::ValueTree byArguments;       // for a record that has no node: fixed places, such as a sampler cell
        juce::Identifier movedProperty;
        const bool subTree = Tools::Generated::findSubTreeWrite (state, record.toolName, record.arguments, byArguments, movedProperty);

        const auto add = [&] (const juce::ValueTree& node, int channelIndex, int bandIndex, const juce::var& payload, const juce::var& beforePayload)
        {
            if (auto* obj = payload.getDynamicObject())
                for (const auto& p : obj->getProperties())
                {
                    if (subTree)
                    {
                        // A sub-write names the property itself, the record the tool's variable
                        targets.push_back ({ node, record.subWrites.empty() ? movedProperty : p.name, p.value, beforePayload[p.name] });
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
            if (sw.node.isValid())
            {
                const auto now = whereItIsNow (sw.node, state, removed);
                if (now.isValid())
                    add (now, sw.channelIndex, sw.bandIndex, sw.afterState, sw.beforeState);
                else
                    targets.push_back ({});     // gone
            }
            else
                add (sw.node, sw.channelNumber > 0 ? state.getSlotForChannelNumber (sw.channelNumber) : sw.channelIndex,
                 sw.bandIndex, sw.afterState, sw.beforeState);

        if (record.subWrites.empty() && record.undoable)
        {
            const auto slot = resolveChannelIndex (record, state, record.afterState.getDynamicObject());
            if (slot.has_value())
                add (byArguments, *slot, extractBandIndex (record), record.afterState, record.beforeState);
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
            case OriginTag::MCP:        return "AI";
            default:                    return "Unknown";
        }
    }

    /** The number of the channel a value belongs to, 0 for a global one. */
    int channelNumberOf (juce::ValueTree node)
    {
        using namespace WFSParameterIDs;
        for (; node.isValid(); node = node.getParent())
            if (node.hasType (Input) || node.hasType (Output) || node.hasType (Reverb) || node.hasType (Effect) || node.hasType (Cluster))
                return WFSVar::toInt (node.getProperty (WFSParameterIDs::id));
        return 0;
    }

    /** What an undo or redo that is refused says of the values it found changed. */
    juce::String saidOf (const juce::Array<juce::var>& drifts)
    {
        const bool allOurs = std::all_of (drifts.begin(), drifts.end(), [] (const juce::var& d) { return d["since_origin"].toString() == "AI"; });
        return juce::String (drifts.size()) + " parameter(s) "
             + (allOurs ? "changed since by a later AI call that is not part of this undo."
                        : "modified by non-MCP origin since this record. Operator should decide whether to "
                          "restore the AI's value or keep the current one.");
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
                    const ChangeRecord& earlier, WFSValueTreeState& state, const RemovedNodes& removed);

    bool groupsIntersect (const ChangeRecord& a, const ChangeRecord& b)
    {
        for (const auto& ga : a.affectedGroups)
            for (const auto& gb : b.affectedGroups)
                if (ga.channelId == gb.channelId && ga.groupName == gb.groupName)
                    return true;
        return false;
    }

    bool dependsOn (const ChangeRecord& later, const std::vector<Target>& earlierTargets,
                    const ChangeRecord& earlier, WFSValueTreeState& state, const RemovedNodes& removed)
    {
        if (groupsIntersect (earlier, later))
            return true;

        for (const auto& target : targetsOf (later, state, removed))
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
    cancelPendingUpdate();
}

void MCPUndoEngine::nodesCameOrWent (const juce::ValueTree& parent, const juce::ValueTree& child)
{
    if (! anythingToFollow)
        return;

    // A node without an id is known by its place among the others. Who wrote last
    // to one there is then not known any more: to this one, or where the others go
    // by their places too, to any of them.
    const bool byPlace = ! child.hasProperty (WFSParameterIDs::id) || child.hasType (WFSParameterIDs::SamplerSet);
    juce::String under = placeKey (parent, {});
    if (! byPlace)
        under = "|" + child.getType().toString() + child.getProperty (WFSParameterIDs::id).toString() + under;
    changedPlaces.insert (under);
    triggerAsyncUpdate();
}

namespace
{
    std::vector<juce::ValueTree> ofType (const juce::ValueTree& list, const juce::Identifier& type)
    {
        std::vector<juce::ValueTree> found;
        for (const auto& child : list)
            if (child.hasType (type))
                found.push_back (child);
        return found;
    }

    int placeOf (const std::vector<juce::ValueTree>& nodes, const juce::ValueTree& node)
    {
        return static_cast<int> (std::find (nodes.begin(), nodes.end(), node) - nodes.begin());
    }

    /** Whether they hold the same, but for what only says where they are. */
    bool isSameThing (const juce::ValueTree& a, const juce::ValueTree& b)
    {
        const auto holds = [] (const juce::ValueTree& x, const juce::ValueTree& y)
        {
            for (int i = 0; i < x.getNumProperties(); ++i)
                if (const auto name = x.getPropertyName (i);
                    name != WFSParameterIDs::id && name != WFSParameterIDs::gmShapeOrder
                    && ! varEqualsLoose (x.getProperty (name), y.getProperty (name)))
                    return false;
            return true;
        };
        return holds (a, b) && holds (b, a);
    }
}

void MCPUndoEngine::updateFollowedNodes()
{
    if (! followedChanged.exchange (false))
        return;

    followedNodes.clear();
    followedTypes.clear();
    const auto follow = [this] (const juce::ValueTree& node, bool recorded)
    {
        if (! node.isValid() || std::any_of (followedNodes.begin(), followedNodes.end(), [&node] (const Followed& f) { return f.node == node; }))
            return;
        followedNodes.push_back ({ node, recorded });
        for (auto at = node; at.isValid(); at = at.getParent())
            if (std::find (followedTypes.begin(), followedTypes.end(), at.getType()) == followedTypes.end())
                followedTypes.push_back (at.getType());
    };
    const auto look = [&] (const ChangeRecord& record)
    {
        for (const auto& sw : record.subWrites)
            follow (sw.node, true);
        return true;
    };
    undoRing.forEachReverseChronological (look);
    redoRing->forEachReverseChronological (look);

    // What no record leads to any more is forgotten
    removedNodes.erase (std::remove_if (removedNodes.begin(), removedNodes.end(), [this] (const RemovedNode& r)
                                        { return std::none_of (followedNodes.begin(), followedNodes.end(),
                                                               [&r] (const Followed& f) { return f.node == r.node; }); }),
                        removedNodes.end());
    for (const auto& r : removedNodes)
        follow (r.now, false);
}

void MCPUndoEngine::valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree& child, int index)
{
    nodesCameOrWent (parent, child);
    forgetRecordsOf (parent.getType());

    // Emptied, filled and emptied again in one go
    for (auto& r : removedNodes)
        if (! r.settled && r.refilled && r.parent == parent)
        {
            settle (r, child, index);
            followedChanged = true;
        }

    updateFollowedNodes();
    if (std::find (followedTypes.begin(), followedTypes.end(), child.getType()) == followedTypes.end())
        return;
    triggerAsyncUpdate();

    // Its place when the first of them went
    if (removal.list != parent || removal.type != child.getType())
    {
        removal = { parent, child.getType(), std::vector<int> (ofType (parent, child.getType()).size() + 1), 0 };
        std::iota (removal.places.begin(), removal.places.end(), 0);
        removal.count = static_cast<int> (removal.places.size());
    }
    int before = 0;
    for (int i = 0; i < juce::jmin (index, parent.getNumChildren()); ++i)
        before += parent.getChild (i).hasType (child.getType()) ? 1 : 0;
    int place = before;
    if (before < static_cast<int> (removal.places.size()))
    {
        place = removal.places[static_cast<size_t> (before)];
        removal.places.erase (removal.places.begin() + before);
    }

    for (const auto& [node, recorded] : followedNodes)
    {
        RemovedNode r;
        if (node == child)
        {
            r.list = parent;
            r.place = place;
            r.count = removal.count;
            r.stayed = ofType (parent, child.getType());
        }
        else if (child.getNumChildren() > 0 && node.isAChildOf (child))
        {
            const auto list = node.getParent();
            const auto beside = ofType (list, node.getType());
            r.place = placeOf (beside, node);
            r.count = static_cast<int> (beside.size());
            for (auto at = list; at != child; at = at.getParent())
            {
                r.pathTypes.insert (r.pathTypes.begin(), at.getType());
                r.pathPlaces.insert (r.pathPlaces.begin(), placeOf (ofType (at.getParent(), at.getType()), at));
            }
        }
        else
            continue;
        r.last = node;
        r.removed = child;
        r.parent = parent;
        r.removedIndex = index;

        // For the record that wrote to it, and for those that wrote to what it stood for
        bool known = false;
        for (auto& existing : removedNodes)
            if (existing.node == node || existing.now == node)
            {
                known = known || existing.node == node;
                r.node = existing.node;
                existing = r;
            }
        if (recorded && ! known)
        {
            r.node = node;
            removedNodes.push_back (r);
        }
    }
}

void MCPUndoEngine::valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child)
{
    nodesCameOrWent (parent, child);
    for (auto& r : removedNodes)
        r.refilled = r.refilled || (! r.settled && r.parent == parent);
    if (removal.list == parent)
        removal = {};
}

void MCPUndoEngine::settle (RemovedNode& r, const juce::ValueTree& leaving, int leavingFrom)
{
    using namespace WFSParameterIDs;
    r.settled = true;

    // What is where they were taken from, with the one that is just leaving
    std::vector<juce::ValueTree> children;
    for (const auto& child : r.parent)
        children.push_back (child);
    if (leaving.isValid())
        children.insert (children.begin() + juce::jlimit (0, static_cast<int> (children.size()), leavingFrom), leaving);

    std::vector<juce::ValueTree> candidates;
    if (r.list.isValid())
    {
        for (const auto& child : children)
            if (child.hasType (r.last.getType()))
                candidates.push_back (child);
    }
    else                        // something it is in was replaced: that, then down the same way
    {
        juce::ValueTree list;
        for (size_t i = 0; i < children.size(); ++i)
            if (const auto& child = children[i]; child.hasType (r.removed.getType()) && child != r.removed)
                if (child.hasProperty (id) || r.removed.hasProperty (id) ? varEqualsLoose (child.getProperty (id), r.removed.getProperty (id))
                                                                         : static_cast<int> (i) == r.removedIndex)
                    list = child;
        for (size_t i = 0; i < r.pathTypes.size() && list.isValid(); ++i)
        {
            const auto next = ofType (list, r.pathTypes[i]);
            list = r.pathPlaces[i] < static_cast<int> (next.size()) ? next[static_cast<size_t> (r.pathPlaces[i])] : juce::ValueTree();
        }
        candidates = ofType (list, r.last.getType());
    }

    // None of those that were beside it all along
    const auto isNew = [&r] (const juce::ValueTree& c) { return std::find (r.stayed.begin(), r.stayed.end(), c) == r.stayed.end(); };

    if (r.last.hasProperty (id) && ! r.last.hasType (SamplerSet))      // a network target, a channel: the one of its number
    {
        for (const auto& c : candidates)
            if (isNew (c) && varEqualsLoose (c.getProperty (id), r.last.getProperty (id)))
                r.now = c;
    }
    else
    {
        // The one that holds the same, in its own place before any other: the editor
        // puts shapes in the order they are stacked. Else the one in its place, while
        // there are as many as there were.
        const auto there = r.place < static_cast<int> (candidates.size()) ? candidates[static_cast<size_t> (r.place)] : juce::ValueTree();
        if (there.isValid() && isNew (there) && isSameThing (there, r.last))
            r.now = there;
        for (const auto& c : candidates)
            if (! r.now.isValid() && isNew (c) && isSameThing (c, r.last))
                r.now = c;
        if (! r.now.isValid() && static_cast<int> (candidates.size()) == r.count && there.isValid() && isNew (there))
            r.now = there;
    }

    r.removed = r.parent = r.list = r.last = {};
    r.stayed.clear();
}

void MCPUndoEngine::handleAsyncUpdate()
{
    for (auto& r : removedNodes)
        if (! r.settled)
        {
            settle (r);
            followedChanged = true;     // what took its place can be replaced in its turn
        }
    removal = {};

    if (! changedPlaces.empty())
    {
        const auto changed = std::exchange (changedPlaces, {});
        const juce::ScopedLock sl (lastWriterLock);
        const auto isUnderOne = [&changed] (const juce::String& key)
        {
            if (changed.count ({}) != 0)
                return true;
            for (int at = key.indexOfChar ('|'); at >= 0; at = key.indexOfChar (at + 1, '|'))
                if (changed.count (key.substring (at)) != 0)
                    return true;
            return false;
        };
        for (auto it = lastWriterByPlace.begin(); it != lastWriterByPlace.end();)
            it = isUnderOne (it->first) ? lastWriterByPlace.erase (it) : std::next (it);
    }

    const juce::ScopedLock sl (recordPlacesLock);
    recordPlaces.clear();
    recordsChanged = true;
}

void MCPUndoEngine::valueTreeChildOrderChanged (juce::ValueTree& parent, int, int newIndex)
{
    nodesCameOrWent (parent, parent.getChild (newIndex));

    // An input keeps its number wherever it is dragged. So does an output, but
    // its records hold the slots of the whole array they wrote to.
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
    if (property == WFSParameterIDs::id && treeWhosePropertyChanged.getParent().isValid())
    {
        nodesCameOrWent (treeWhosePropertyChanged.getParent(), {});      // ids are part of the keys
        if (treeWhosePropertyChanged.hasType (WFSParameterIDs::Input))
            forgetRecordsOf (WFSParameterIDs::Inputs);      // a new number on an input
    }

    // An assistant's own write, or the undo of one
    const auto origin = getCurrentOriginTag();
    if (origin == OriginTag::MCP)
    {
        anythingToFollow = true;
        const juce::ScopedLock sl (lastWriterLock);
        lastWriterByPlace[placeKey (treeWhosePropertyChanged, property)] = origin;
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

    // The newest record that wrote this very value: the same parameter of
    // another channel is not the AI's.
    juce::var aiValue;
    juce::int64 activeRecord = 0;
    {
        const auto place = placeKey (treeWhosePropertyChanged, property);
        const auto hash = place.hashCode64();
        const juce::ScopedLock sl (recordPlacesLock);
        updateRecordPlaces();

        bool recorded = false, active = false;
        for (const auto& record : recordPlaces)
        {
            const auto found = record.places.find (hash);
            if (found == record.places.end() || found->second.key != place)
                continue;
            recorded = true;
            if (record.undone)
                continue;
            active = true;
            aiValue = found->second.after;
            activeRecord = record.serial;
            break;
        }
        if (! recorded)
            return;
        {
            const juce::ScopedLock writers (lastWriterLock);
            lastWriterByPlace[place] = origin;      // for the staleness check of an undo
        }

        // Phase 5b Block 3: a non-MCP write on what an active AI record wrote is
        // noted below, and the next AI tool-call response carries it.
        if (! active)
            return;
    }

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
        [activeRecord] (const ChangeRecord& r) { return r.serial == activeRecord; });

    const int channelId = channelNumberOf (treeWhosePropertyChanged);
    aiValue = MCPValue::toClient (state, property, aiValue);
    const auto shownValue = MCPValue::toClient (state, property, newValue);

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
    note->setProperty ("current_value", shownValue);
    note->setProperty ("since_origin", originStr);

    juce::String summary;
    summary << "Operator changed " << paramName;
    if (channelId > 0)
        summary << " for channel " << channelId;
    summary << " (you set " << aiValue.toString()
            << "; current " << shownValue.toString() << ")"
            << " via " << originStr
            << " at " << juce::Time::getCurrentTime().toString (false, true);
    note->setProperty ("summary", summary);

    // De-dup: replace any existing pending notification for the same place (the
    // same parameter of the same channel, band or tap). Slider drags fire many
    // property-changed events per second, but the AI only needs the latest
    // snapshot.
    {
        const auto where = placeKey (treeWhosePropertyChanged, property);
        const juce::ScopedLock sl (notificationsLock);
        if (const int waiting = pendingNotificationPlaces.indexOf (where); waiting >= 0)
        {
            pendingNotifications.remove (waiting);
            pendingNotificationPlaces.remove (waiting);
        }
        pendingNotifications.add (juce::var (note.release()));
        pendingNotificationPlaces.add (where);
    }
}

void MCPUndoEngine::updateRecordPlaces()
{
    if (! recordsChanged.exchange (false))
        return;

    auto known = std::exchange (recordPlaces, {});
    const auto follow = [&] (const ChangeRecord& record, bool undone)
    {
        if (! record.undoable)      // what it names is no longer what it wrote to
            return true;
        const auto same = std::find_if (known.begin(), known.end(), [&] (const RecordPlaces& r)
                                        { return r.serial == record.serial; });
        if (same != known.end())
        {
            same->undone = undone;
            recordPlaces.push_back (std::move (*same));
            known.erase (same);
            return true;
        }

        RecordPlaces r;
        r.serial = record.serial;
        r.undone = undone;
        for (const auto& target : targetsOf (record, state, removedNodes))
            if (target.node.isValid())
            {
                const auto key = placeKey (target.node, target.param);
                r.places[key.hashCode64()] = { key, target.after };     // twice in one record: the last one counts
            }
        recordPlaces.push_back (std::move (r));
        return true;
    };
    redoRing->forEachReverseChronological ([&] (const ChangeRecord& r) { return follow (r, true); });
    undoRing.forEachReverseChronological ([&] (const ChangeRecord& r) { return follow (r, false); });
}

juce::Array<juce::var> MCPUndoEngine::drainPendingNotifications()
{
    const juce::ScopedLock sl (notificationsLock);
    juce::Array<juce::var> drained = std::move (pendingNotifications);
    pendingNotifications.clearQuick();
    pendingNotificationPlaces.clearQuick();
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
    for (const auto& target : targetsOf (record, state, removedNodes))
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
        if (holdsTheSame (target.param, now, left))
            continue;

        auto drift = std::make_unique<juce::DynamicObject>();
        drift->setProperty ("parameter", target.param.toString());
        drift->setProperty ("ai_value", MCPValue::toClient (state, target.param, left));
        drift->setProperty ("current_value", MCPValue::toClient (state, target.param, now));
        const juce::ScopedLock sl (lastWriterLock);
        const auto writer = lastWriterByPlace.find (key);
        drift->setProperty ("since_origin", originName (writer != lastWriterByPlace.end() ? writer->second : OriginTag::None));
        if (const int channel = channelNumberOf (target.node); channel > 0)
            drift->setProperty ("channel_id", channel);
        drifts.add (juce::var (drift.release()));
    }
    if (drifts.isEmpty())
        return UndoResult::fail ({}, {});
    auto details = std::make_unique<juce::DynamicObject>();
    details->setProperty ("drifted_parameters", juce::var (drifts));
    return UndoResult::fail ("stale_target", juce::String (isUndo ? "Cannot undo: " : "Cannot redo: ") + saidOf (drifts),
                             juce::var (details.release()));
}

//==============================================================================
void MCPUndoEngine::leaveToLastShow()
{
    handleUpdateNowIfNeeded();
    recordsChanged = true;
    undoRing.markNotUndoable ([] (const ChangeRecord&) { return true; });
    redoRing->clear();
}

UndoResult MCPUndoEngine::undoLast()
{
    handleUpdateNowIfNeeded();
    recordsChanged = true;

    // Some records document an action that cannot be reversed — session_save
    // writing the project to disk, for instance. They belong in the history
    // (the operator should see that it happened) but undo has to step over
    // them to reach the most recent record it CAN reverse.
    //
    // Every exit path below must put the skipped records back. Losing them
    // here would silently erase entries from the operator's history, so the
    // restore is factored out rather than repeated at each return.
    std::vector<ChangeRecord> skipped;
    juce::StringArray steppedOver;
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
            return UndoResult::fail ("no_history", steppedOver.isEmpty()
                                         ? juce::String ("No AI-origin changes to undo.")
                                         : "Nothing that can be undone. Not undoable: " + steppedOver.joinIntoString ("; "));
        }

        if (rec.undoable)
            break;

        steppedOver.add (rec.operatorDescription.isNotEmpty() ? rec.operatorDescription : rec.toolName);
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
        staleness.steppedOver = steppedOver;
        return staleness;
    }

    UndoResult outcome = applyReverse (rec);
    if (! outcome.success)
    {
        // Restore the record so the caller can retry — undo failure shouldn't
        // silently lose the entry.
        undoRing.push (rec);
        restoreSkipped();
        outcome.steppedOver = steppedOver;
        return outcome;
    }

    // Move the (now-reversed) record onto the redo ring so a subsequent
    // mcp.redo_last_undone_ai_change can re-apply it.
    redoRing->push (std::move (rec));
    restoreSkipped();
    outcome.steppedOver = steppedOver;
    return outcome;
}

juce::Array<int> MCPUndoEngine::previewUndo (int recordIndex)
{
    handleUpdateNowIfNeeded();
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

    const auto targets = targetsOf (target, state, removedNodes);
    indices.add (recordIndex);
    for (int i = recordIndex + 1; i < total; ++i)
    {
        ChangeRecord later;
        // Non-undoable records never join a chain either — they have no
        // affected parameters to restore, and dragging one along would
        // remove it from the history for nothing.
        if (undoRing.peekAt (i, later) && later.undoable && dependsOn (later, targets, target, state, removedNodes))
            indices.add (i);
    }

    return indices;
}

UndoResult MCPUndoEngine::undoByIndex (int recordIndex)
{
    handleUpdateNowIfNeeded();
    recordsChanged = true;

    // Distinguish "no such record" from "that record can't be undone", so
    // the caller gets an accurate reason rather than a misleading range error.
    {
        ChangeRecord target;
        if (undoRing.peekAt (recordIndex, target) && ! target.undoable)
            return UndoResult::fail ("not_undoable",
                                     "Record " + juce::String (recordIndex) + " ("
                                     + target.toolName + ") cannot be reversed: the action cannot, "
                                     "what it changed is gone, or another show was opened since.");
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
                                      { return r.serial == rec.serial; });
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
            "Cannot undo batch: " + saidOf (allDrifts),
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
    handleUpdateNowIfNeeded();
    recordsChanged = true;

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
    recordsChanged = true;      // last: the rings are as they will be read
    followedChanged = true;
    anythingToFollow = true;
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
                    return "that effect channel is no longer live";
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
        if (! node.isValid())
            return "what this change was made to no longer exists";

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
        // A gradient, sampler or target tool: on its node, with the hooks that
        // rebuild what the engine keeps of it
        {
            juce::ValueTree node;
            juce::Identifier property;
            juce::String error;
            if (Tools::Generated::findSubTreeWrite (state, record.toolName, record.arguments, node, property))
            {
                if (! record.subWrites.empty() && record.subWrites.front().node.isValid())
                    node = whereItIsNow (record.subWrites.front().node, state, removedNodes);
                if (! node.isValid())
                    return "what this change was made to no longer exists";
                if (Tools::Generated::replaySubTreeWrite (state, record.toolName, record.arguments,
                                                          isUndo ? record.beforeState : record.afterState, error, node))
                    return error;
            }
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
                    const auto err = sw.node.isValid() ? applyToNode (whereItIsNow (sw.node, state, removedNodes), payloadObj)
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
                    const auto err = sw.node.isValid() ? applyToNode (whereItIsNow (sw.node, state, removedNodes), payloadObj)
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
