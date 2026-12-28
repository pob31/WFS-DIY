#pragma once

#include <JuceHeader.h>
#include "MCPCompat.h"
#include "../../Parameters/WFSValueTreeState.h"

/*
    What a write really changed, for the undo.

    One MCP call can move more than the value it names: a reverb type writes its
    whole preset, an edit of a preset value makes the type Custom, a tap time
    takes over from the pattern, Apply to Array carries an EQ band to the other
    speakers. A record that holds the named value alone cannot put the rest back.

    So: copy the nodes the write can reach, write, and record every property that
    differs, on the node it is on. The undo writes those back as they were,
    without the rules that made the change (MCPUndoEngine).
*/
namespace WFSNetwork
{

class MCPNodeChanges
{
public:
    /** Before the write: a node it can change, with everything under it. */
    void watch (const juce::ValueTree& node)
    {
        if (! node.isValid() || std::any_of (watched.begin(), watched.end(),
                                             [&node] (const auto& w) { return w.node == node; }))
            return;

        Watched w { node, {} };
        for (int i = 0; i < node.getNumProperties(); ++i)
            w.before.set (node.getPropertyName (i), node.getProperty (node.getPropertyName (i)));
        watched.push_back (std::move (w));

        for (const auto& child : node)
            watch (child);
    }

    /** After it: one sub-write per node that changed. A property that was not
        there before is held as void. */
    void addTo (ChangeRecord* record) const
    {
        if (record == nullptr)
            return;

        for (const auto& w : watched)
        {
            juce::Array<juce::Identifier> names;
            for (const auto& p : w.before)
                names.add (p.name);
            for (int i = 0; i < w.node.getNumProperties(); ++i)
                names.addIfNotAlreadyThere (w.node.getPropertyName (i));

            auto before = std::make_unique<juce::DynamicObject>();
            auto after  = std::make_unique<juce::DynamicObject>();
            for (const auto& name : names)
                if (const auto now = w.node.getProperty (name); w.before[name] != now)
                {
                    before->setProperty (name, w.before[name]);
                    after->setProperty (name, now);
                    record->affectedParameters.addIfNotAlreadyThere (name.toString());
                }

            if (after->getProperties().isEmpty())
                continue;

            file (*record, w.node, juce::var (before.release()), juce::var (after.release()));
        }
    }

    /** One property of one node, whether it changed or not: a record that only
        names the node by its place in a list loses it when an earlier one goes. */
    static void addNode (ChangeRecord* record, const juce::ValueTree& node, const juce::Identifier& property, const juce::var& before)
    {
        if (record == nullptr || ! node.isValid()
            || std::any_of (record->subWrites.begin(), record->subWrites.end(), [&node] (const auto& sw) { return sw.node == node; }))
            return;

        auto was = std::make_unique<juce::DynamicObject>(), is = std::make_unique<juce::DynamicObject>();
        was->setProperty (property, before);
        is->setProperty (property, node.getProperty (property));
        record->affectedParameters.addIfNotAlreadyThere (property.toString());
        file (*record, node, juce::var (was.release()), juce::var (is.release()));
    }

private:
    static void file (ChangeRecord& record, const juce::ValueTree& node, juce::var before, juce::var after)
    {
        ChangeSubWrite sw;
        sw.node        = node;
        sw.beforeState = std::move (before);
        sw.afterState  = std::move (after);
        record.subWrites.push_back (std::move (sw));
    }

    struct Watched
    {
        juce::ValueTree node;
        juce::NamedValueSet before;
    };
    std::vector<Watched> watched;
};

//==============================================================================
/** The parameters whose write moves other inputs of the cluster (Shared Position,
    one tracked input per cluster): their positions are part of the change. */
namespace MCPClusterRules
{
    inline void watch (MCPNodeChanges& changes, WFSValueTreeState& state, const juce::Identifier& id, int channelIndex)
    {
        using namespace WFSParameterIDs;
        if (id != inputCluster && id != clusterReferenceMode && id != clusterInputOrder && id != inputTrackingActive)
            return;
        changes.watch (state.findParameterNode (id, channelIndex));
        for (int i = 0; i < state.getNumInputChannels(); ++i)
            changes.watch (state.getInputPositionSection (i));
    }
}

//==============================================================================
/** The three families of EQ band a tool can name, in one place: which node a
    band is, whether it exists, and how it is written. */
namespace MCPEqBand
{
    enum class Family { None, Output, ReverbPre, ReverbPost };

    /** None for the switches (reverbPreEQenable...), which are not per band. */
    inline Family familyOf (const juce::Identifier& id)
    {
        using namespace WFSParameterIDs;
        if (id == eqShape || id == eqFrequency || id == eqGain || id == eqQ || id == eqSlope)
            return Family::Output;
        if (id == reverbPreEQshape || id == reverbPreEQfreq || id == reverbPreEQgain || id == reverbPreEQq || id == reverbPreEQslope)
            return Family::ReverbPre;
        if (id == reverbPostEQshape || id == reverbPostEQfreq || id == reverbPostEQgain || id == reverbPostEQq || id == reverbPostEQslope)
            return Family::ReverbPost;
        return Family::None;
    }

    inline int numBands (Family family)
    {
        return family == Family::Output    ? WFSParameterDefaults::numEQBands
             : family == Family::ReverbPre ? WFSParameterDefaults::numReverbPreEQBands
                                           : WFSParameterDefaults::numReverbPostEQBands;
    }

    /** Channel and band from 0; the post-EQ is global. */
    inline juce::ValueTree node (WFSValueTreeState& state, Family family, int channelIndex, int bandIndex)
    {
        switch (family)
        {
            case Family::Output:     return state.getOutputEQBand (channelIndex, bandIndex);
            case Family::ReverbPre:  return state.getReverbEQBand (channelIndex, bandIndex);
            case Family::ReverbPost: return state.getReverbPostEQBand (bandIndex);
            case Family::None:       break;
        }
        return {};
    }

    /** Empty when `id` can be written with this band on this channel, else why
        not. `band` is the caller's, from 1; 0 when it gave none. */
    inline juce::String refuse (WFSValueTreeState& state, const juce::Identifier& id, int channelIndex, int band)
    {
        const auto family = familyOf (id);
        if (family == Family::None)
            return band == 0 ? juce::String()
                             : "'" + id.toString() + "' is not an EQ band value and takes no band";

        if (band < 1 || band > numBands (family))
            return "'" + id.toString() + "' needs a band, 1 to " + juce::String (numBands (family));

        const int channels = family == Family::Output    ? state.getNumOutputChannels()
                           : family == Family::ReverbPre ? state.getNumReverbChannels() : 0;
        if (family != Family::ReverbPost && (channelIndex < 0 || channelIndex >= channels))
            return "'" + id.toString() + "' needs the number of " + (family == Family::Output ? "an output" : "a reverb")
                 + ", 1 to " + juce::String (family == Family::Output ? state.getHighestOutputNumber() : channels);

        return node (state, family, channelIndex, band - 1).isValid() ? juce::String() : "that EQ band does not exist";
    }

    /** Every node a write to this band can change: Apply to Array carries an
        output's band to the other members. */
    inline void watch (MCPNodeChanges& changes, WFSValueTreeState& state, Family family, int channelIndex, int bandIndex)
    {
        if (family == Family::Output)
            for (int o = 0; o < state.getNumOutputChannels(); ++o)
                changes.watch (state.getOutputEQBand (o, bandIndex));
        else
            changes.watch (node (state, family, channelIndex, bandIndex));
    }

    inline void write (WFSValueTreeState& state, Family family, int channelIndex, int bandIndex,
                       const juce::Identifier& id, const juce::var& value, bool thisOutputOnly)
    {
        if (family == Family::Output)
            state.setOutputEQBandParameterWithArrayPropagation (channelIndex, bandIndex, id, value, ! thisOutputOnly);
        else
            state.writeSubTreeProperty (node (state, family, channelIndex, bandIndex), id, value, state.getActiveUndoManager());
    }
}

//==============================================================================
/** Values a client gives, and is given, another way than they are stored. */
namespace MCPValue
{
    /** Empty when `value` could be read; it is then as the state stores it. */
    inline juce::String toStored (WFSValueTreeState& state, const juce::Identifier& id, int channelIndex, juce::var& value)
    {
        // Sets are counted from 1 everywhere a client meets them
        if (id == WFSParameterIDs::inputSamplerActiveSet)
        {
            const int set = static_cast<int> (value), sets = state.getNumInputSamplerSets (channelIndex);
            if (set < 1 || set > juce::jmax (1, sets))
                return "that input has " + juce::String (sets) + " sampler set(s), numbered from 1; there is no set "
                     + juce::String (set);
            value = set - 1;
        }
        // The state holds places in the list; a client knows channel numbers
        else if (id == WFSParameterIDs::clusterInputOrder)
        {
            juce::StringArray slots;
            auto numbers = juce::StringArray::fromTokens (value.toString(), ", ", "");
            numbers.removeEmptyStrings();
            for (const auto& number : numbers)
            {
                const int slot = number.containsOnly ("0123456789") ? state.getSlotForChannelNumber (number.getIntValue()) : -1;
                if (slot < 0 || static_cast<int> (state.getInputParameter (slot, WFSParameterIDs::inputCluster)) != channelIndex + 1)
                    return "'" + number + "' is not the number of an input in cluster " + juce::String (channelIndex + 1)
                         + " (clusterInputOrder is a list of input numbers, the first one leads)";
                slots.addIfNotAlreadyThere (juce::String (slot));
            }
            state.markChannelNumbersUserOwned ("MCP cluster order");
            value = slots.joinIntoString (",");
        }
        return {};
    }

    inline juce::var toClient (WFSValueTreeState& state, const juce::Identifier& id, const juce::var& stored)
    {
        if (id == WFSParameterIDs::inputSamplerActiveSet && ! stored.isVoid())
            return static_cast<int> (stored) + 1;

        if (id == WFSParameterIDs::clusterInputOrder)
        {
            juce::StringArray numbers;
            for (const auto& slot : juce::StringArray::fromTokens (stored.toString(), ",", ""))
                if (const int number = slot.trim().isNotEmpty() ? state.getInputChannelNumber (slot.getIntValue()) : 0; number > 0)
                    numbers.add (juce::String (number));
            return numbers.joinIntoString (",");
        }
        return stored;
    }

    /** The same for an object of them, as records and undo replies hold. */
    inline juce::var payloadToClient (WFSValueTreeState& state, const juce::var& payload)
    {
        auto* obj = payload.getDynamicObject();
        if (obj == nullptr)
            return payload;
        auto out = std::make_unique<juce::DynamicObject>();
        for (const auto& p : obj->getProperties())
            out->setProperty (p.name, toClient (state, p.name, p.value));
        return juce::var (out.release());
    }
}

} // namespace WFSNetwork
