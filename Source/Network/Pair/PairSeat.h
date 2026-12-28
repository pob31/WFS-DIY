#pragma once

#include <JuceHeader.h>

/**
    A main and a backup processor: who sends, who holds.

    The plan is Documentation/redundancy-plan.md; the words and the rules are
    Go.dot's own (its namespace draft, section 58), so that the two products
    behave alike.

    A machine either SENDS (it acts on what controllers send it and talks to its
    targets) or HOLDS (it follows the other and stays quiet). Its seat says which,
    and why:

      alone        sends, the other is not there (a main with no backup, or
                   either machine once the link is lost)
      leading      sends, the other follows
      following    holds, the other sends
      waiting      holds, a backup that has not seen its main yet
      bothSending  sends, and so does the other: the link came back after both
                   had been on their own. It stays so until an operator chooses.

    Everything here is pure: no clock, no socket. PairManager feeds it.
*/
namespace Pair
{

enum class Role { none, main, backup };

enum class State { alone, leading, following, waiting, bothSending };

inline bool sends (State state) noexcept
{
    return state == State::alone || state == State::leading || state == State::bothSending;
}

inline const char* toString (Role role) noexcept
{
    switch (role)
    {
        case Role::main:    return "main";
        case Role::backup:  return "backup";
        case Role::none:    break;
    }
    return "none";
}

inline Role roleFromString (const juce::String& text) noexcept
{
    const auto t = text.trim().toLowerCase();
    return t == "main" ? Role::main : t == "backup" ? Role::backup : Role::none;
}

/** The state words on the wire and in OSCQuery, as Go.dot spells them. */
inline const char* toString (State state) noexcept
{
    switch (state)
    {
        case State::leading:      return "leading";
        case State::following:    return "following";
        case State::waiting:      return "waiting";
        case State::bothSending:  return "bothSending";
        case State::alone:        break;
    }
    return "alone";
}

/** What a machine says beside its transport: "Backup - following". English, for
    the log; the screen has its own, translated. */
inline juce::String describe (Role role, State state)
{
    if (role == Role::none)
        return "not paired";

    if (state == State::bothSending)
        return "Two mains!";

    const char* doing = state == State::alone     ? "alone"
                      : state == State::following ? "following"
                      : state == State::waiting   ? "waiting"
                                                  : "sending";

    // A backup on its own sends: "Backup - sending" says more than "alone"
    if (role == Role::backup && state == State::alone)
        doing = "sending";

    return juce::String (role == Role::main ? "Main" : "Backup") + " - " + doing;
}

//==============================================================================
/** The seat a machine starts in, before it has heard the other. A main sends;
    a backup holds, says so, and offers to take over. */
inline State atLaunch (Role role) noexcept
{
    return role == Role::backup ? State::waiting : State::alone;
}

/** What each side says of itself when the link comes up. */
struct Side
{
    bool sending = false;

    /** Launched, never linked, nothing applied: it has nothing to lose, so it
        follows a machine that is already at work (a main that restarts while its
        backup carries the show). */
    bool fresh = true;
};

/** The seat of `me` once the two have met. Both sides work it out from the same
    two declarations and come to answers that fit: one sends and one holds, or
    both say that both send. */
inline State atLinkUp (Role myRole, Side me, Side peer) noexcept
{
    if (me.sending != peer.sending)
        return me.sending ? State::leading : State::following;

    if (me.sending)     // and so does the other
    {
        if (me.fresh != peer.fresh)
            return me.fresh ? State::following : State::leading;

        if (! me.fresh)
            return State::bothSending;      // both have been at work: an operator chooses
    }

    // Both fresh, or neither sending: the main's by role
    return myRole == Role::main ? State::leading : State::following;
}

/** The link is lost: whoever followed or shared takes the show on its own. A
    backup still waiting for a main it never saw keeps waiting. */
inline State atLinkLost (State state) noexcept
{
    return state == State::waiting ? State::waiting : State::alone;
}

/** The other machine says what it does now, while the link is up. Two that send
    are two mains; two that hold are settled by role. */
inline State atPeerSaid (Role myRole, State state, bool peerSending) noexcept
{
    if (state == State::waiting)
        return peerSending ? State::following : (myRole == Role::main ? State::leading : State::waiting);

    if (sends (state))
        return peerSending ? State::bothSending : State::leading;

    // I hold
    if (peerSending)
        return State::following;

    return myRole == Role::main ? State::leading : State::following;
}

//==============================================================================
/** An operator's command, or the same asked by the other machine. */
enum class Command { takeOver, handOver, keep };

inline const char* toString (Command command) noexcept
{
    switch (command)
    {
        case Command::handOver:  return "handOver";
        case Command::keep:      return "keep";
        case Command::takeOver:  break;
    }
    return "takeOver";
}

struct Outcome
{
    State state = State::alone;
    const char* refusal = nullptr;      // why not, or nullptr when it is done
    bool askPeerToHold = false;         // what the other is told, when it is there
    bool askPeerToLead = false;

    bool refused() const noexcept { return refusal != nullptr; }
};

/** What a command does on the machine it is given to. The refusals are Go.dot's. */
inline Outcome onCommand (Role role, State state, bool linked, Command command) noexcept
{
    Outcome out;
    out.state = state;

    if (role == Role::none)
    {
        out.refusal = "not-paired";
        return out;
    }

    switch (command)
    {
        case Command::takeOver:
            if (sends (state))      { out.refusal = "not-holding"; return out; }
            out.state = linked ? State::leading : State::alone;
            out.askPeerToHold = linked;
            return out;

        case Command::handOver:
            if (! sends (state))    { out.refusal = "not-sending"; return out; }
            if (! linked)           { out.refusal = "not-linked"; return out; }
            out.state = State::following;
            out.askPeerToLead = true;
            return out;

        case Command::keep:
            if (state != State::bothSending) { out.refusal = "not-both-sending"; return out; }
            out.state = State::leading;
            out.askPeerToHold = true;
            return out;
    }

    return out;
}

/** The other machine asks this one to hold (it took over, or keeps the show) or
    to lead (it hands over). Only with the link up: the answer is the seat. */
inline State onAskedToHold() noexcept { return State::following; }
inline State onAskedToLead() noexcept { return State::leading; }

} // namespace Pair
