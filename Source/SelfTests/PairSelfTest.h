#pragma once

#include <JuceHeader.h>
#include <functional>

#include "../Network/Pair/PairSeat.h"

/** The seat rules of a main and a backup processor (Network/Pair/PairSeat.h),
    pure: what each machine concludes, and that the two always conclude things
    that fit. WFS_TEST_PAIR=1 runs it (MainComponent::runPairSelfTest). */
namespace PairSelfTest
{

using Check = std::function<void (bool ok, const juce::String& what)>;

inline void run (const Check& check)
{
    using namespace Pair;

    // At launch
    check (atLaunch (Role::main) == State::alone,     "a main starts alone, sending");
    check (atLaunch (Role::backup) == State::waiting, "a backup starts waiting, holding");
    check (atLaunch (Role::none) == State::alone && sends (atLaunch (Role::none)), "a computer with no role sends, as ever");
    check (! sends (State::following) && ! sends (State::waiting)
               && sends (State::alone) && sends (State::leading) && sends (State::bothSending),
           "following and waiting hold; alone, leading and bothSending send");

    // Link up: every pair of declarations gives two seats that fit
    int unfit = 0;
    for (int m = 0; m < 4; ++m)
        for (int b = 0; b < 4; ++b)
        {
            const Side main { (m & 1) != 0, (m & 2) != 0 }, backup { (b & 1) != 0, (b & 2) != 0 };
            const auto ofMain = atLinkUp (Role::main, main, backup);
            const auto ofBackup = atLinkUp (Role::backup, backup, main);

            const bool oneSends = sends (ofMain) != sends (ofBackup)
                                  && (ofMain == State::leading || ofMain == State::following)
                                  && (ofBackup == State::leading || ofBackup == State::following);
            const bool bothSay = ofMain == State::bothSending && ofBackup == State::bothSending;

            if (! (oneSends || bothSay))
                ++unfit;
        }
    check (unfit == 0, "link up: the two seats fit for all 16 pairs of declarations (" + juce::String (unfit) + " do not)");

    const Side sendingFresh { true, true }, sendingAtWork { true, false }, holdingFresh { false, true }, holdingAtWork { false, false };

    check (atLinkUp (Role::main, sendingFresh, holdingFresh) == State::leading
               && atLinkUp (Role::backup, holdingFresh, sendingFresh) == State::following,
           "link up, the ordinary start: the main leads, the backup follows");
    check (atLinkUp (Role::main, sendingFresh, sendingAtWork) == State::following
               && atLinkUp (Role::backup, sendingAtWork, sendingFresh) == State::leading,
           "link up, a main that restarts while its backup carries the show follows it straight away");
    check (atLinkUp (Role::main, sendingAtWork, sendingAtWork) == State::bothSending
               && atLinkUp (Role::backup, sendingAtWork, sendingAtWork) == State::bothSending,
           "link up after both were at work on their own: two mains, until an operator chooses");
    check (atLinkUp (Role::main, sendingAtWork, holdingFresh) == State::leading
               && atLinkUp (Role::backup, holdingFresh, sendingAtWork) == State::following,
           "link up, a backup that restarts follows the main at work");
    check (atLinkUp (Role::main, holdingAtWork, holdingAtWork) == State::leading
               && atLinkUp (Role::backup, holdingAtWork, holdingAtWork) == State::following,
           "link up with nobody sending: the main takes it");

    // Link lost
    check (atLinkLost (State::following) == State::alone,   "link lost: the one that followed takes the show");
    check (atLinkLost (State::leading) == State::alone,     "link lost: the one that led goes on alone");
    check (atLinkLost (State::bothSending) == State::alone, "link lost between two mains: each alone");
    check (atLinkLost (State::waiting) == State::waiting,   "a backup that never saw its main keeps waiting");

    // Commands
    auto refusal = [] (Role role, State state, bool linked, Command command)
    {
        const auto o = onCommand (role, state, linked, command);
        return juce::String (o.refused() ? o.refusal : "");
    };

    check (refusal (Role::none, State::alone, false, Command::takeOver) == "not-paired",       "a command with no role: not-paired");
    check (refusal (Role::main, State::leading, true, Command::takeOver) == "not-holding",     "takeOver on the one that sends: not-holding");
    check (refusal (Role::backup, State::following, true, Command::handOver) == "not-sending", "handOver on the one that holds: not-sending");
    check (refusal (Role::main, State::alone, false, Command::handOver) == "not-linked",       "handOver with nobody there: not-linked");
    check (refusal (Role::main, State::leading, true, Command::keep) == "not-both-sending",    "keep outside two mains: not-both-sending");

    {
        const auto o = onCommand (Role::backup, State::following, true, Command::takeOver);
        check (! o.refused() && o.state == State::leading && o.askPeerToHold && ! o.askPeerToLead,
               "takeOver while linked: this one leads, the other is asked to hold");
    }
    {
        const auto o = onCommand (Role::backup, State::waiting, false, Command::takeOver);
        check (! o.refused() && o.state == State::alone && ! o.askPeerToHold,
               "takeOver by a backup that waits, nobody there: it sends alone");
    }
    {
        const auto o = onCommand (Role::main, State::leading, true, Command::handOver);
        check (! o.refused() && o.state == State::following && o.askPeerToLead && ! o.askPeerToHold,
               "handOver: this one follows, the other is asked to lead");
    }
    {
        const auto o = onCommand (Role::backup, State::bothSending, true, Command::keep);
        check (! o.refused() && o.state == State::leading && o.askPeerToHold,
               "keep between two mains: this one leads, the other is asked to hold");
    }

    check (onAskedToHold() == State::following && onAskedToLead() == State::leading, "asked to hold: following; asked to lead: leading");

    // What the other says, while linked
    check (atPeerSaid (Role::main, State::leading, true) == State::bothSending,   "the other says it sends while this one leads: two mains");
    check (atPeerSaid (Role::main, State::leading, false) == State::leading,      "the other says it holds while this one leads: leading");
    check (atPeerSaid (Role::backup, State::following, true) == State::following, "the other says it sends while this one follows: following");
    check (atPeerSaid (Role::main, State::following, false) == State::leading,    "both would hold: the main takes it");
    check (atPeerSaid (Role::backup, State::following, false) == State::following, "both would hold: the backup leaves it to the main");
    check (atPeerSaid (Role::backup, State::bothSending, false) == State::leading, "the other of two mains holds: this one leads");

    // Words
    check (describe (Role::main, State::alone) == "Main - alone"
               && describe (Role::main, State::leading) == "Main - sending"
               && describe (Role::main, State::following) == "Main - following"
               && describe (Role::backup, State::following) == "Backup - following"
               && describe (Role::backup, State::waiting) == "Backup - waiting"
               && describe (Role::backup, State::leading) == "Backup - sending"
               && describe (Role::backup, State::alone) == "Backup - sending"
               && describe (Role::backup, State::bothSending) == "Two mains!"
               && describe (Role::none, State::alone) == "not paired",
           "the words beside the transport are Go.dot's");

    check (juce::String (toString (State::bothSending)) == "bothSending" && roleFromString (" Backup ") == Role::backup
               && roleFromString ("x") == Role::none,
           "the state words on the wire, and a role read from text");
}

} // namespace PairSelfTest
