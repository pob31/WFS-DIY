#pragma once

#include <JuceHeader.h>
#include <atomic>
#include <map>
#include <set>
#include <unordered_map>
#include <vector>
#include "MCPCompat.h"
#include "../OSCProtocolTypes.h"

class WFSValueTreeState;

namespace WFSNetwork
{

/** Outcome of an undo or redo invocation. */
struct UndoResult
{
    bool success = false;
    juce::String operatorDescription;  // human-readable summary, surfaced to the AI
    juce::var beforeApplied;           // values that were displaced by this undo
    juce::var afterApplied;            // values that were written back into the tree
    juce::String errorCode;            // populated on failure: "no_history", "no_redo",
                                       //                       "internal_error", "stale_target", ...
    juce::String errorMessage;
    juce::var details;                 // structured payload for staleness reports etc.
    int recordsAffected = 0;           // 1 for the simple case; >1 for batch undo
    juce::StringArray steppedOver {};  // newer changes that cannot be undone, as the operator knows them

    static UndoResult ok (juce::String desc, juce::var before, juce::var after, int affected = 1)
    {
        return { true, std::move (desc), std::move (before), std::move (after), {}, {}, {}, affected, {} };
    }
    static UndoResult fail (juce::String code, juce::String msg, juce::var data = {})
    {
        return { false, {}, {}, {}, std::move (code), std::move (msg), std::move (data), 0, {} };
    }
};

/** Backend engine for AI-undo / AI-redo execution against the MCP change-
    record ring buffer. Phase 1 populated the buffer; Phase 5a (this class)
    makes the previously-stub `mcp.undo_last_ai_change` and
    `mcp.redo_last_undone_ai_change` tools actually move state.

    Threading: callers MUST already be on the JUCE message thread inside
    an OriginTagScope of MCP. The dispatcher's runOnMessageThread wrapper
    sets both up before invoking the undo-tool handler, so the standard
    MCP path is fine. The future Phase 5c keyboard-shortcut path is also
    fine since keyboard events arrive on the message thread; that path
    just needs to wrap its call site in OriginTagScope { MCP }.

    Doing a second message-thread hop here would deadlock — the message
    thread can't process the inner callAsync while waiting on its
    completion event.

    Phase 5b layers staleness detection and cross-actor notifications on
    top of this primitive; Phase 5c adds the toast overlay that calls
    `undoByIndex` (Block 2) for per-row clicks. */
class MCPUndoEngine : public MCPUndoHooks,
                      private juce::ValueTree::Listener,
                      private juce::AsyncUpdater
{
public:
    MCPUndoEngine (WFSValueTreeState& state, MCPChangeRecordBuffer& undoRing);
    ~MCPUndoEngine() override;

    /** Undo the newest record on the undo ring. Reverses its writes, then
        moves the record onto the internal redo ring. */
    UndoResult undoLast();

    WFSValueTreeState& getState() { return state; }

    /** Targeted undo: reverse the record at `recordIndex` (0 = oldest,
        size-1 = newest), AND any later records in the buffer whose
        `affected_groups` intersect the target's. The chain is reversed in
        reverse-chronological order (newest first) and pushed onto the
        redo ring as a single batch — `redoLast()` re-applies the whole
        chain atomically. Use `previewUndo` to find out which records
        would be affected without actually doing the reversal. */
    UndoResult undoByIndex (int recordIndex);

    /** Read-only: returns the indices (into the current undo ring snapshot)
        of records that would be reversed by `undoByIndex(recordIndex)` —
        the target plus any later dependents whose groups intersect.
        Phase 5c's toast overlay calls this on hover over a × button to
        highlight the rows that would go away. */
    juce::Array<int> previewUndo (int recordIndex);

    /** Re-apply the newest record on the redo ring. Writes its `after_state`
        and moves the record back onto the undo ring. If the popped record
        is part of a batch (redoBatchId != 0), all consecutive batch
        members are popped and re-applied in chronological order. */
    UndoResult redoLast();

    /** Another show is opened: what was changed in the last one is still on the
        record, but not to be taken back from this one. */
    void leaveToLastShow();

    /** Called by the dispatcher whenever a new state-modifying tool call
        lands. Standard undo/redo semantics: a fresh action invalidates any
        pending redo history. */
    void onNewStateModifyingRecord() override;

    /** Read-only count of records currently on the redo ring. Useful for
        the AI to know whether redo is available. */
    int redoableCount() const;

    /** Phase 5d: thread-safe copy of the redo ring for the AI History
        window. Ordering matches `MCPChangeRecordBuffer::getRecent` —
        oldest first, newest last. The newest entry is the next one
        `redoLast()` would re-apply, so callers rendering a unified
        timeline should place it adjacent to the cursor divider. */
    std::vector<ChangeRecord> getRedoStackSnapshot() const;

    /** Phase 5b Block 3: drain the pending cross-actor notifications.
        Returns + clears the queue under lock. The dispatcher calls this
        when assembling each tool-call response and, if non-empty, attaches
        the array to the result envelope as `notifications`.
        Each entry is a juce::var containing a DynamicObject with fields:
        type, summary, parameter, channel_id, ai_value, current_value,
        since_origin. */
    juce::Array<juce::var> drainPendingNotifications() override;

private:
    /** Apply a record's `before_state` to the tree (= reversal). */
    UndoResult applyReverse (const ChangeRecord& record);

    /** Apply a record's `after_state` to the tree (= re-apply / redo). */
    UndoResult applyForward (const ChangeRecord& record);

    /** Shared write logic. `isUndo == true` writes the record's
        beforeState (reversal); `isUndo == false` writes its afterState
        (re-apply). Honors the batch `subWrites` payload when non-empty:
        each entry carries its own channel/band coordinates and its own
        before/after. For undo of a batch, subWrites are walked in
        REVERSE chronological order so that overlapping params on the
        same channel settle on the earliest captured value; redo walks
        in chronological order. Caller is on the message thread.
        Returns an error string on failure (empty on success). */
    juce::String writePayloadHere (const ChangeRecord& record, bool isUndo);

    /** Phase 5b: staleness check. Returns an UndoResult::fail with
        errorCode "stale_target" when a value the record wrote is no longer
        what the record left there (for a redo: what it found there), whoever
        changed it since, and "target_gone" when the place itself no longer
        exists. Returns an empty Optional-equivalent (i.e. UndoResult{} with
        success=false but errorCode=="") when nothing is stale — caller should
        proceed. `chain` carries, over the records of one chain in the order they
        will be applied, what each leaves for the next. */
    UndoResult checkStalenessOrEmpty (const ChangeRecord& record, bool isUndo = true,
                                      std::map<juce::String, juce::var>* chain = nullptr) const;

    /** ValueTree::Listener override — fires for any property change on
        the root state tree or any child. Updates the lastWriter map, and
        notes for the assistant what an operator changed of its own. */
    void valueTreePropertyChanged (juce::ValueTree& treeWhosePropertyChanged,
                                   const juce::Identifier& property) override;

    /** Records name their channels by id. A channel that is removed frees its
        id for another one, and a renumbering hands them round: what a record
        wrote to is then no longer what its id finds, so it leaves undo. */
    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree& child, int index) override;
    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override;
    void valueTreeChildOrderChanged (juce::ValueTree& parent, int oldIndex, int newIndex) override;
    void forgetRecordsOf (const juce::Identifier& container);

    WFSValueTreeState& state;
    MCPChangeRecordBuffer& undoRing;
    std::unique_ptr<MCPChangeRecordBuffer> redoRing;
    int nextBatchId = 1;  // 0 = solo; we hand out positive ids for batches

    std::map<juce::String, OriginTag> lastWriterByPlace;    // of what the assistant or a record wrote, by placeKey in the .cpp
    std::set<juce::String> recordedParameters;             // of every record so far: the ones worth following
    mutable juce::CriticalSection lastWriterLock;

public:
    /** A node a record wrote to that was taken out of the show. A recall, the shape
        editor or the Sampler tab puts another in its place in the same go: that
        one is what the record means from then on. Anything that is there later is
        not: a neighbour that moved up, or a new one. One for each such node,
        however often it is replaced. */
    struct RemovedNode
    {
        juce::ValueTree node, now;                  // now: what took its place, invalid when nothing did

        // Until the go is over
        bool settled = false, refilled = false;     // refilled: something was put there since
        juce::ValueTree removed, parent;            // what was taken out - the node, or something it is in - and from where
        int removedIndex = 0;
        std::vector<juce::Identifier> pathTypes;    // from `removed` down to the list the node is in
        std::vector<int> pathPlaces;
        juce::ValueTree list;                       // that list itself, when it stayed
        juce::ValueTree last;                       // what stood for the node when it went: itself, or its `now`
        int place = 0, count = 0;                   // its place in the list, among those of its type
        std::vector<juce::ValueTree> stayed;        // the others that were in it then
    };

private:
    std::vector<RemovedNode> removedNodes;

    struct Followed { juce::ValueTree node; bool recorded = false; };   // by a record itself, or as a `now`
    std::vector<Followed> followedNodes;
    std::vector<juce::Identifier> followedTypes;    // theirs, and of all they are in
    std::atomic<bool> followedChanged { false };
    std::atomic<bool> anythingToFollow { false };   // no assistant, no work

    /** The nodes being taken out of one list, one after the other: where the ones
        that are left were when it began. */
    struct Removal { juce::ValueTree list; juce::Identifier type; std::vector<int> places; int count = 0; };
    Removal removal;

    /** Ends of the keys that mean something else once nodes came or went. */
    std::set<juce::String> changedPlaces;

    void updateFollowedNodes();
    /** `leaving`: a node that has just left the list, from that index, and was in
        it until now: the first to go when a list is emptied once more. */
    void settle (RemovedNode&, const juce::ValueTree& leaving = {}, int leavingFrom = 0);
    /** The go is over: what took the place of what is looked for, once, and not at
        each of the thousands of nodes a recall can replace. */
    void handleAsyncUpdate() override;

    /** What each record wrote, newest record first, to know at once whether a write
        is of something the assistant set: the inputs that move write thousands of
        times a second. Worked out for the records that are new when it is next
        needed, on the message thread, where the tree may be read; for all of them
        after nodes came or went. */
    struct RecordPlaces
    {
        struct Place { juce::String key; juce::var after; };
        juce::int64 serial = 0;
        bool undone = false;                                // on the redo ring
        std::unordered_map<juce::int64, Place> places;      // by the hash of the key
    };
    std::vector<RecordPlaces> recordPlaces;
    std::atomic<bool> recordsChanged { false };             // filed on the server's thread
    juce::CriticalSection recordPlacesLock;
    void updateRecordPlaces();
    void nodesCameOrWent (const juce::ValueTree& parent, const juce::ValueTree& child);

    /** Pending cross-actor notifications (Phase 5b Block 3). Built by
        valueTreePropertyChanged when a non-MCP write lands on a parameter
        touched by an active record; drained by the dispatcher on each
        tool-call response. De-duped by parameter id — a slider drag burst
        produces a single accumulated notification, not 50 per second. */
    juce::Array<juce::var> pendingNotifications;
    juce::StringArray pendingNotificationPlaces;    // where each of them was, in the same order
    juce::CriticalSection notificationsLock;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MCPUndoEngine)
};

} // namespace WFSNetwork
