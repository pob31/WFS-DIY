#pragma once

#include <JuceHeader.h>
#include <functional>

#include "PairWriteScopes.h"
#include "../../../spatcore/control/osc/OscTransportTypes.h"

/**
    The mirror of local edits between a main and a backup processor. Stage R4
    of Documentation/redundancy-plan.md.

    What arrives from the network reaches both machines by the stream (R3).
    What an operator does at one machine's own screen, with a controller, by
    MIDI or through an assistant does not: it is a change of that machine's
    state tree and nothing else. This listens to the tree and hands each such
    change on, as bytes, for the other machine to apply. Both ways: an edit at
    the follower's screen goes up to the leader the same way.

    A CHANGE NAMES ITS NODE BY WHAT IT IS, not by where it is: each step of
    the way down from the root is a node's type and its `id` (the permanent
    number of a channel, a band, a target), or its place among the nodes of
    that type when it has no id. Two shows whose channels are not in the same
    order still agree on which channel is meant.

    NOT SENT:
      - what comes from the network or from the other machine (PairWriteScopes.h);
      - what each machine works out for itself from the same command: tracking
        and AutomOtion steps (their origin tags);
      - what belongs to the computer, not to the show: the audio patch, the
        binaural monitor, the screen's settings, compute devices, network
        interfaces, controllers (isOfThisComputer);
      - changes of the tree's SHAPE (a channel added, removed, moved). Those
        rebuild the audio engine and are made with processing stopped; they
        are the seat's to carry (R5). They are counted and told
        (onShapeChanged), so that the other machine knows it is out of step.

    Message thread: the tree is written and listened to there only.
*/
namespace Pair
{

class TreeMirror : private juce::ValueTree::Listener
{
public:
    explicit TreeMirror (juce::ValueTree rootToMirror) : root (std::move (rootToMirror))
    {
        root.addListener (this);
    }

    ~TreeMirror() override
    {
        root.removeListener (this);
    }

    /** A local edit, as bytes for apply() on the other machine. */
    std::function<void (const juce::MemoryBlock& change)> onLocalChange;

    /** The tree's shape changed here by a local edit: not sent (see above). */
    std::function<void (const juce::String& what)> onShapeChanged;

    juce::uint64 getSentTotal() const noexcept       { return sentTotal; }
    juce::uint64 getAppliedTotal() const noexcept    { return appliedTotal; }
    juce::uint64 getUnplacedTotal() const noexcept   { return unplacedTotal; }

    //==========================================================================
    /** Applies a change the other machine sent. False, with the reason, when
        it does not read or names a node this tree does not have (the two
        shows differ in shape: the seat's to mend). */
    bool apply (const void* data, size_t size, juce::String& whyNot)
    {
        juce::MemoryInputStream in (data, size, false);

        if (in.readByte() != formatVersion)
        {
            whyNot = "another version of the change's format";
            return false;
        }

        const int kind = in.readByte();
        if (kind != kindSet && kind != kindRemoved)
        {
            whyNot = "a kind of change this version does not know";
            return false;
        }

        juce::ValueTree node = root;
        juce::String way;
        const int steps = static_cast<juce::uint8> (in.readByte());

        for (int i = 0; i < steps; ++i)
        {
            const juce::Identifier type (in.readString());
            const bool byId = in.readByte() != 0;
            const auto idText = byId ? in.readString() : juce::String();
            const int place = byId ? 0 : in.readInt();

            way << "/" << type.toString() << (byId ? "#" + idText : "[" + juce::String (place) + "]");
            node = childOf (node, type, byId, idText, place);

            if (! node.isValid())
            {
                ++unplacedTotal;
                whyNot = "no node " + way + " here";
                return false;
            }
        }

        const juce::Identifier property (in.readString());
        if (in.isExhausted() && kind == kindSet)
        {
            whyNot = "a change cut short";
            return false;
        }

        // The other machine's own filter said it may travel; this one's has
        // its say too: a row of this computer is never written from outside
        if (isOfThisComputer (node, property))
        {
            whyNot = "a row of this computer";
            return false;
        }

        const PeerWriteScope fromPeer;

        if (kind == kindRemoved)
            node.removeProperty (property, nullptr);
        else
            node.setProperty (property, juce::var::readFromStream (in), nullptr);

        ++appliedTotal;
        return true;
    }

    //==========================================================================
    /** Whether a property of a node is this computer's and not the show's. */
    static bool isOfThisComputer (const juce::ValueTree& node, const juce::Identifier& property)
    {
        // Whole parts of the tree
        for (auto n = node; n.isValid(); n = n.getParent())
        {
            const auto type = n.getType().toString();
            if (type == "AudioPatch" || type == "Binaural" || type == "UI")
                return true;
        }

        static const juce::StringArray rows {
            // Config > IO and Master: the engine this computer runs, its controllers, its folders
            "algorithmDSP", "runDSP", "algorithmDeviceId", "gpuPipelineDepth",
            "DialsAndButtonsDevice", "PositionControlDevice", "QuickLongPress", "ProjectFolder",
            // Compute devices and threads
            "reverbIRGpuDevice", "reverbFDNGpuDevice", "reverbSDNGpuDevice", "reverbIRGpu", "reverbFDNGpu", "reverbSDNGpu",
            "effectsGlobalFeedGpuDevice", "effectsGlobalWorkerThreads",
            // Which of this computer's network interfaces
            "networkInterface", "networkCurrentIP", "trackingPsnInterface",
            // This computer's monitoring and controllers, kept on the channel
            "inputSolo", "lightpadZoneId"
        };

        return rows.contains (property.toString());
    }

private:
    static constexpr char formatVersion = 1;
    static constexpr char kindSet = 1, kindRemoved = 2;

    static const juce::Identifier& idProperty()
    {
        static const juce::Identifier id ("id");
        return id;
    }

    /** The child a step names: by its id among the children of that type, or
        by its place among them. */
    static juce::ValueTree childOf (const juce::ValueTree& parent, const juce::Identifier& type,
                                    bool byId, const juce::String& idText, int place)
    {
        int seen = 0;
        for (const auto& child : parent)
        {
            if (child.getType() != type)
                continue;

            if (byId ? child.getProperty (idProperty()).toString() == idText : seen == place)
                return child;
            ++seen;
        }
        return {};
    }

    /** The way down to a node, written to a stream. False when it is not under
        the root (a node being built, or taken out). */
    bool writeWay (const juce::ValueTree& node, juce::MemoryOutputStream& out) const
    {
        juce::Array<juce::ValueTree> chain;
        for (auto n = node; n.isValid() && n != root; n = n.getParent())
            chain.insert (0, n);

        if (chain.isEmpty() ? node != root : chain.getFirst().getParent() != root)
            return false;
        if (chain.size() > 255)
            return false;

        out.writeByte (static_cast<char> (chain.size()));

        for (const auto& n : chain)
        {
            out.writeString (n.getType().toString());

            if (n.hasProperty (idProperty()))
            {
                out.writeByte (1);
                out.writeString (n.getProperty (idProperty()).toString());
            }
            else
            {
                int place = 0;
                for (const auto& sibling : n.getParent())
                {
                    if (sibling == n)
                        break;
                    if (sibling.getType() == n.getType())
                        ++place;
                }
                out.writeByte (0);
                out.writeInt (place);
            }
        }
        return true;
    }

    /** Whether a write made now is one the other machine does not make by itself. */
    static bool isLocalEdit() noexcept
    {
        if (isNetworkWrite() || isPeerWrite())
            return false;

        const auto origin = spatcore::control::osc::getCurrentOriginTag();
        return origin != spatcore::control::osc::OriginTag::Tracking
            && origin != spatcore::control::osc::OriginTag::Move;
    }

    //==========================================================================
    void valueTreePropertyChanged (juce::ValueTree& node, const juce::Identifier& property) override
    {
        if (! onLocalChange || ! isLocalEdit() || isOfThisComputer (node, property))
            return;

        // A node's id is what names it: a change of it is a change of shape
        // (channels renumbered), not of a value
        if (property == idProperty())
        {
            shapeChanged ("a " + node.getType().toString() + " was given another number");
            return;
        }

        juce::MemoryOutputStream out;
        out.writeByte (formatVersion);
        out.writeByte (node.hasProperty (property) ? kindSet : kindRemoved);

        if (! writeWay (node, out))
            return;

        out.writeString (property.toString());
        if (node.hasProperty (property))
            node.getProperty (property).writeToStream (out);

        ++sentTotal;
        onLocalChange (out.getMemoryBlock());
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override
    {
        if (isLocalEdit() && ! isOfThisComputer (parent, {}))
            shapeChanged ("a " + child.getType().toString() + " was added");
    }

    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree& child, int) override
    {
        if (isLocalEdit() && ! isOfThisComputer (parent, {}))
            shapeChanged ("a " + child.getType().toString() + " was removed");
    }

    void valueTreeChildOrderChanged (juce::ValueTree& parent, int, int) override
    {
        if (isLocalEdit() && ! isOfThisComputer (parent, {}))
            shapeChanged ("the " + parent.getType().toString() + " were put in another order");
    }

    void shapeChanged (const juce::String& what)
    {
        if (onShapeChanged)
            onShapeChanged (what);
    }

    juce::ValueTree root;
    juce::uint64 sentTotal = 0, appliedTotal = 0, unplacedTotal = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TreeMirror)
};

} // namespace Pair
