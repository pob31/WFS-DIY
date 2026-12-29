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

    A write the other machine makes anyway and that is sent all the same does
    no harm (the same value twice). One that is not sent and that the other
    machine does not make is the two out of step. When in doubt, no scope.
*/
namespace Pair
{

inline thread_local int networkWriteDepth = 0;
inline thread_local int peerWriteDepth = 0;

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

inline bool isNetworkWrite() noexcept   { return networkWriteDepth > 0; }
inline bool isPeerWrite() noexcept      { return peerWriteDepth > 0; }

} // namespace Pair
