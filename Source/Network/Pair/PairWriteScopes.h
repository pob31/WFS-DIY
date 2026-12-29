#pragma once

/**
    Whose write this is, for the mirror of local edits between a main and a
    backup processor (PairTreeMirror.h, stage R4 of
    Documentation/redundancy-plan.md).

    The origin tags of the parameter system cannot say it: only sliders are
    tagged as the operator's, and the writes an OSC handler defers (a queued
    update, a fade's steps) carry no tag at all. So two markers of this
    stage's own, per thread, counted so that they nest:

      NetworkWriteScope   the write comes from a message that arrived from the
                          network. The other machine got the same message, by
                          the stream or by itself, and makes the same write:
                          it is not sent.
      PeerWriteScope      the write is the other machine's edit being applied
                          here: it is not sent back.

      ShowLoadScope       the write is a show's files being read into the
                          state. That is not an edit: a backup that opens its
                          own copy of the show must not put its saved values
                          on the main's live ones, and a show opened on the
                          leader is the seat's to carry whole (R5).

    A write that both machines make from the same message and that is sent
    all the same is not always harmless: a snapshot recalled by a cue, sent
    over as edits, lands on the other machine after the values the same cue
    set next, and puts them back. Every write an incoming message causes,
    now or later, must sit under a NetworkWriteScope.
*/
namespace Pair
{

inline thread_local int networkWriteDepth = 0;
inline thread_local int peerWriteDepth = 0;
inline thread_local int showLoadDepth = 0;

struct NetworkWriteScope
{
    NetworkWriteScope() noexcept    { ++networkWriteDepth; }
    ~NetworkWriteScope() noexcept   { --networkWriteDepth; }
    NetworkWriteScope (const NetworkWriteScope&) = delete;
    NetworkWriteScope& operator= (const NetworkWriteScope&) = delete;
};

struct PeerWriteScope
{
    PeerWriteScope() noexcept       { ++peerWriteDepth; }
    ~PeerWriteScope() noexcept      { --peerWriteDepth; }
    PeerWriteScope (const PeerWriteScope&) = delete;
    PeerWriteScope& operator= (const PeerWriteScope&) = delete;
};

struct ShowLoadScope
{
    ShowLoadScope() noexcept        { ++showLoadDepth; }
    ~ShowLoadScope() noexcept       { --showLoadDepth; }
    ShowLoadScope (const ShowLoadScope&) = delete;
    ShowLoadScope& operator= (const ShowLoadScope&) = delete;
};

inline bool isNetworkWrite() noexcept   { return networkWriteDepth > 0; }
inline bool isPeerWrite() noexcept      { return peerWriteDepth > 0; }
inline bool isShowLoad() noexcept       { return showLoadDepth > 0; }

} // namespace Pair
