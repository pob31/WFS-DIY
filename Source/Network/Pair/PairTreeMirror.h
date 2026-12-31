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

    /** The tree's shape changed here by a local edit, or a show's files were
        read into it: not sent (see above). */
    std::function<void (const juce::String& what)> onShapeChanged;

    /** Whether anybody takes the changes now. Asked before a change is put
        into bytes: a processor that is not half of a pair pays nothing. */
    std::function<bool()> isWanted;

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

        const auto propertyName = in.readString();
        if (propertyName.isEmpty() || (in.isExhausted() && kind == kindSet))
        {
            whyNot = "a change cut short";
            return false;
        }

        const juce::Identifier property (propertyName);

        // What names a node, or says how many there are, is the tree's shape
        if (isOfTheShape (property))
        {
            whyNot = "a change of the show's shape";
            return false;
        }

        // A plain value only: a number, a switch, a text. juce::var reads an
        // array of as many elements as nine bytes care to announce.
        if (kind == kindSet && ! holdsAPlainValue (in))
        {
            whyNot = "a value that is not a number, a switch or a text";
            return false;
        }

        // The other machine's own filter said it may travel; this one's has
        // its say too: a row of this computer is never written from outside
        const auto value = kind == kindSet ? juce::var::readFromStream (in) : juce::var();
        if (isOfThisComputer (node, property))
        {
            whyNot = "a row of this computer";
            return false;
        }

        const PeerWriteScope fromPeer;

        if (kind == kindRemoved && property.toString() != padsProperty())
            node.removeProperty (property, nullptr);
        else
            node.setProperty (property, valueTaken (property, node.getProperty (property), value), nullptr);

        ++appliedTotal;
        return true;
    }

    //==========================================================================
    /** Whether a property of a node is this computer's and not the show's. */
    static bool isOfThisComputer (const juce::ValueTree& node, const juce::Identifier& property)
    {
        // The tablet's sampler pads are the show's, on the network as its
        // tablets are: whether the sampler is on, the grid the tablet shows, and
        // whether the pads are the tablet's (see valueTaken)
        const auto name = property.toString();
        if (name == "samplerEnabled" || name == "RemotePadGridLayout" || name == padsProperty())
            return false;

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
            // The ports it listens on: the two may differ, and each tells the
            // other (`/pair/ports`). Written over from the other computer, this
            // one stopped listening where its controllers send.
            "networkRxUDPport", "networkRxTCPport", "networkOscQueryPort",
            // This computer's monitoring, kept on the channel
            "inputSolo"
        };

        return rows.contains (property.toString());
    }

    /** Whether a property is part of the tree's shape: a node's number, or
        how many channels there are. Those follow the nodes, never by themselves. */
    static bool isOfTheShape (const juce::Identifier& property)
    {
        static const juce::StringArray rows { "id", "inputChannels", "outputChannels", "reverbChannels", "effectChannels" };
        return rows.contains (property.toString());
    }

    /** What drives the sampler: 0 nothing, 1 a Lightpad, 2 the tablet's pads.
        Of the show is only whether it is the tablet's; a Lightpad is on this
        computer's USB. */
    static const char* padsProperty() noexcept      { return "SamplerControllerMode"; }

    /** The value a property has here after the other computer's was taken: that
        one, but for the sampler's controller, where a computer on its own
        Lightpad stays there unless the pads are the tablet's. */
    static juce::var valueTaken (const juce::Identifier& property, const juce::var& here, const juce::var& theirs)
    {
        if (property.toString() != padsProperty())
            return theirs;
        if (static_cast<int> (theirs) == 2)
            return 2;
        return static_cast<int> (here) == 2 ? 0 : static_cast<int> (here);
    }

    /** What of a value is the show's, for comparing the two. */
    static juce::var valueCounted (const juce::Identifier& property, const juce::var& value)
    {
        return property.toString() != padsProperty() ? value : juce::var (static_cast<int> (value) == 2 ? 2 : 0);
    }

    /** Something of the show was edited at this machine, linked or not: not by
        the network, the other machine, a tracker, a movement or a file. */
    std::function<void()> onEditHere;

private:
    static constexpr char formatVersion = 1;
    static constexpr char kindSet = 1, kindRemoved = 2;

    static bool isPlain (const juce::var& value) noexcept
    {
        return value.isVoid() || value.isInt() || value.isInt64() || value.isBool() || value.isDouble() || value.isString();
    }

    /** Looks at the value a stream is about to give, without taking it:
        juce::var's own format is a length, then a kind (1 int, 2 and 3 a
        switch, 4 a double, 5 a text, 6 a 64-bit int; 7 is an array, 8 bytes). */
    static bool holdsAPlainValue (juce::MemoryInputStream& in)
    {
        const auto at = in.getPosition();
        const int length = in.readCompressedInt();
        const int kind = length > 0 ? in.readByte() : 0;
        const bool plain = length == 0 || (kind >= 1 && kind <= 6 && length <= in.getNumBytesRemaining() + 1 && length <= (1 << 20));
        in.setPosition (at);
        return plain;
    }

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
        if (isNetworkWrite() || isPeerWrite() || isShowLoad())
            return false;

        const auto origin = spatcore::control::osc::getCurrentOriginTag();
        return origin != spatcore::control::osc::OriginTag::Tracking
            && origin != spatcore::control::osc::OriginTag::Move;
    }

    //==========================================================================
    void valueTreePropertyChanged (juce::ValueTree& node, const juce::Identifier& property) override
    {
        if (onEditHere && isLocalEdit() && ! isOfThisComputer (node, property))
            onEditHere();

        if (! onLocalChange || (isWanted && ! isWanted()))
            return;

        if (duringAShowLoad())
            return;

        if (! isLocalEdit() || isOfThisComputer (node, property))
            return;

        // What names a node or counts them is the tree's shape, not a value
        if (isOfTheShape (property))
        {
            shapeChanged (property == idProperty() ? "a " + node.getType().toString() + " was given another number"
                                                    : "the number of channels changed");
            return;
        }

        // A plain value only (see apply)
        if (node.hasProperty (property) && ! isPlain (node.getProperty (property)))
        {
            ++unsentTotal;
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

    /** A show's files being read into the state: told once, at the first
        thing the load changes, and left to the seat. */
    bool duringAShowLoad()
    {
        if (! isShowLoad() || isNetworkWrite() || isPeerWrite())
        {
            loadTold = false;
            return false;
        }

        if (! loadTold)
            shapeChanged ("a show's files were opened");
        loadTold = true;
        return true;
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override
    {
        if (duringAShowLoad())
            return;
        if (isLocalEdit() && ! isOfThisComputer (parent, {}))
            shapeChanged ("a " + child.getType().toString() + " was added");
    }

    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree& child, int) override
    {
        if (duringAShowLoad())
            return;
        if (isLocalEdit() && ! isOfThisComputer (parent, {}))
            shapeChanged ("a " + child.getType().toString() + " was removed");
    }

    void valueTreeChildOrderChanged (juce::ValueTree& parent, int, int) override
    {
        if (duringAShowLoad())
            return;
        if (isLocalEdit() && ! isOfThisComputer (parent, {}))
            shapeChanged ("the " + parent.getType().toString() + " were put in another order");
    }

    void shapeChanged (const juce::String& what)
    {
        if (onEditHere && isLocalEdit())
            onEditHere();
        if (onShapeChanged)
            onShapeChanged (what);
    }

    juce::ValueTree root;
    juce::uint64 sentTotal = 0, appliedTotal = 0, unplacedTotal = 0, unsentTotal = 0;
    bool loadTold = false;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TreeMirror)
};

} // namespace Pair
