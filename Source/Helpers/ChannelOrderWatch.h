#pragma once

#include <JuceHeader.h>
#include <algorithm>
#include <utility>
#include <vector>

/**
 * Tells what keeps a state per slot when the channels behind the slots have
 * changed places. A channel is known by its node: the permanent number will not
 * do, a fresh session renumbers its channels as they are dragged.
 */
class ChannelOrderWatch
{
public:
    /** Look again.
        @param channelNode  the node of the channel in a slot, invalid when empty
        @param cameFrom     on a change, for each slot the slot its channel was in
                            at the last look, -1 for a new channel or none
        @return true if the channels moved since the last look */
    template <typename NodeOfSlot>
    bool moved (int numSlots, NodeOfSlot&& channelNode, std::vector<int>& cameFrom)
    {
        std::vector<juce::ValueTree> now (static_cast<size_t> (numSlots));
        for (int i = 0; i < numSlots; ++i)
            now[static_cast<size_t> (i)] = channelNode (i);

        if (now == nodes)
            return false;

        const auto before = std::exchange (nodes, now);
        if (before.empty())
            return false;

        cameFrom.assign (now.size(), -1);
        for (size_t i = 0; i < now.size(); ++i)
        {
            const auto was = std::find (before.begin(), before.end(), now[i]);
            if (now[i].isValid() && was != before.end())
                cameFrom[i] = static_cast<int> (was - before.begin());
        }
        return true;
    }

private:
    std::vector<juce::ValueTree> nodes;
};
