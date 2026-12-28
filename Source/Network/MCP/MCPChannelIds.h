#pragma once

#include <JuceHeader.h>
#include "../../Parameters/WFSValueTreeState.h"

/*
    From the number a client names a channel by to the slot the state is read
    and written through, and back.

    An input and an output have permanent numbers: the list can have gaps after
    a delete and stops following the numbers after a drag, so `id - 1` would
    address another channel, silently, with the caller's own number echoed back.
    Reverbs, effects and clusters are numbered by their place.
*/
namespace WFSNetwork::MCPChannel
{

/** The slot of the channel `id` names, -1 when there is none.
    @param kind  "input", "output"... - a registry scope, or an argument name
                 such as "output_id"

    Naming a channel by a permanent number makes that number an external
    reference, which the client quotes back in its next call. So the numbers are
    latched here, before the lookup: a drag in between would otherwise hand the
    number to another channel. */
inline int slotOf (WFSValueTreeState& state, const juce::String& kind, int id)
{
    const bool input = kind.startsWith ("input");
    if (! input && ! kind.startsWith ("output"))
        return id - 1;

    state.markChannelNumbersUserOwned ("MCP tool naming an " + juce::String (input ? "input" : "output") + " by number");
    return input ? state.getSlotForChannelNumber (id) : state.getSlotForOutputNumber (id);
}

/** Whether its channels are known by a permanent number. */
inline bool hasPermanentNumbers (const juce::String& kind)
{
    return kind.startsWith ("input") || kind.startsWith ("output");
}

} // namespace WFSNetwork::MCPChannel
