#pragma once

#include <JuceHeader.h>

#include "PairTreeMirror.h"

/**
    The whole show, from the processor that leads to the one that follows.
    Stage R5 of Documentation/redundancy-plan.md: the seat.

    The stream (R3) and the mirror (R4) carry what changes. They cannot carry
    where things stood before the two were linked, nor a change of the show's
    SHAPE (a channel added, removed, moved), nor mend what was missed. The
    seat does: the leader's state tree, whole, as the XML a show file holds,
    packed. The follower takes it:

      - with the SAME LAYOUT of channels, it writes only what differs, value
        by value. Nothing the audio engine is built on moves, so nothing is
        interrupted, and a seat that finds the two in step writes nothing;
      - with ANOTHER LAYOUT, it takes the tree whole, as a show opened from
        its files is taken, and the engine is rebuilt (the caller's part).

    Either way what belongs to the computer stays the computer's
    (TreeMirror::isOfThisComputer), but for the audio patch when the backup
    is set to take the main's.

    Pure: trees in, trees out. The caller applies under the scopes that keep
    its own mirror quiet.
*/
namespace Pair::Show
{

/** The tree as a show file's text, packed. */
inline juce::MemoryBlock pack (const juce::ValueTree& root)
{
    juce::MemoryBlock packed;

    if (const auto xml = root.createXml())
    {
        const auto text = xml->toString (juce::XmlElement::TextFormat().singleLine());
        juce::MemoryOutputStream out (packed, false);
        {
            juce::GZIPCompressorOutputStream zip (out, 6);
            zip.write (text.toRawUTF8(), text.getNumBytesAsUTF8());
        }
        out.flush();
    }

    return packed;
}

/** The tree a packed show holds; invalid when it does not read. Text only:
    every value comes back as a show file gives it. */
inline juce::ValueTree unpack (const void* data, size_t size)
{
    static constexpr int most = 64 * 1024 * 1024;

    juce::MemoryInputStream in (data, size, false);
    juce::GZIPDecompressorInputStream unzip (in);
    juce::MemoryBlock bytes;
    unzip.readIntoMemoryBlock (bytes, most);

    if (bytes.isEmpty() || bytes.getSize() >= static_cast<size_t> (most))
        return {};

    if (const auto xml = juce::parseXML (bytes.toString()))
        return juce::ValueTree::fromXml (*xml);

    return {};
}

/** Whether two values are the same for a show: as numbers, or as the text a
    show file would hold for them. The incoming side is always text. */
inline bool sameValue (const juce::var& a, const juce::var& b)
{
    return a.equals (b) || a.toString() == b.toString();
}

/** What names a node among its siblings: its type and its `id`. */
inline juce::String nameOf (const juce::ValueTree& node)
{
    static const juce::Identifier id ("id");
    return node.getType().toString() + "#" + node.getProperty (id).toString();
}

inline bool isAPartOfThisComputer (const juce::ValueTree& node)
{
    const auto type = node.getType().toString();
    return type == "AudioPatch" || type == "Binaural";      // (of <UI>, value by value: the tablet's pads are the show's)
}

/** Whether two shows have the same channels, of the same kinds, in the same
    order: what the audio engine is built on. */
inline bool sameLayout (const juce::ValueTree& a, const juce::ValueTree& b)
{
    static const juce::Identifier kind ("inputChannelType");

    for (const char* list : { "Inputs", "Outputs", "Reverbs", "Effects" })
    {
        const auto inA = a.getChildWithName (list), inB = b.getChildWithName (list);
        juce::StringArray namesA, namesB;

        for (const auto& child : inA)
            namesA.add (nameOf (child) + "/" + child.getProperty (kind, "mono").toString());
        for (const auto& child : inB)
            namesB.add (nameOf (child) + "/" + child.getProperty (kind, "mono").toString());

        if (namesA != namesB)
            return false;
    }

    return true;
}

/** The node of `tree` that stands where `node` stands in its own tree: the
    same way down, by type and id. Invalid when there is none. */
inline juce::ValueTree counterpartOf (const juce::ValueTree& node, const juce::ValueTree& nodesRoot, const juce::ValueTree& tree)
{
    if (node == nodesRoot)
        return tree;

    const auto parent = counterpartOf (node.getParent(), nodesRoot, tree);
    if (! parent.isValid())
        return {};

    // The n-th of that name among the siblings: sections without an id are
    // told apart by their place
    int place = 0;
    for (const auto& sibling : node.getParent())
    {
        if (sibling == node)
            break;
        if (nameOf (sibling) == nameOf (node))
            ++place;
    }

    for (const auto& candidate : parent)
        if (nameOf (candidate) == nameOf (node) && place-- == 0)
            return candidate;

    return {};
}

/** Puts into `incoming` what is this computer's and must stay so, from
    `live`: for a show taken whole. With takePatch the patch itself (which
    channel is on which hardware channel) is the incoming one's; the device
    and what it opened stay this computer's. */
inline void keepThisComputers (juce::ValueTree& incoming, const juce::ValueTree& live, bool takePatch)
{
    static const juce::StringArray patchRows { "patchData", "rows", "cols" };

    std::function<void (juce::ValueTree, const juce::ValueTree&)> walk;
    walk = [&] (juce::ValueTree node, const juce::ValueTree& liveNode)
    {
        // The computer's rows on this node: never the other computer's.
        // Where this computer has the node, its own; where it has not (a
        // channel it did not have), none, and the show's defaults stand.
        for (int i = node.getNumProperties(); --i >= 0;)
        {
            const auto property = node.getPropertyName (i);
            if (TreeMirror::isOfThisComputer (node, property))
                node.removeProperty (property, nullptr);
        }

        if (liveNode.isValid())
        {
            for (int i = 0; i < liveNode.getNumProperties(); ++i)
            {
                const auto property = liveNode.getPropertyName (i);
                if (TreeMirror::isOfThisComputer (liveNode, property))
                    node.setProperty (property, liveNode.getProperty (property), nullptr);
            }

            const juce::Identifier pads (TreeMirror::padsProperty());
            if (node.hasProperty (pads) || liveNode.hasProperty (pads))
                node.setProperty (pads, TreeMirror::valueTaken (pads, liveNode.getProperty (pads), node.getProperty (pads)), nullptr);
        }

        // The computer's own parts, whole; the rest, further down
        for (int i = node.getNumChildren(); --i >= 0;)
        {
            auto child = node.getChild (i);
            const auto liveChild = liveNode.isValid() ? counterpartOf (child, node, liveNode) : juce::ValueTree();

            if (! isAPartOfThisComputer (child))
            {
                walk (child, liveChild);
                continue;
            }

            if (! liveChild.isValid())
                continue;       // this computer has none: the incoming one will do

            auto kept = liveChild.createCopy();

            if (takePatch && child.getType().toString() == "AudioPatch")
                for (const auto& patch : child)
                    if (auto keptPatch = kept.getChildWithName (patch.getType()); keptPatch.isValid())
                        for (const auto& row : patchRows)
                            if (patch.hasProperty (row))
                                keptPatch.setProperty (row, patch.getProperty (row), nullptr);

            node.removeChild (i, nullptr);
            node.addChild (kept, i, nullptr);
        }
    };

    // A live node missing a part this computer keeps: nothing to keep
    walk (incoming, live);
}

/** What applyDifferences did. */
struct Applied
{
    int values = 0;             // properties written or taken away
    int reshaped = 0;           // nodes whose children were replaced: not a value, a piece of structure
    juce::StringArray examples; // the first few of them, by name, for the log
    std::function<bool (const juce::ValueTree& node, const juce::Identifier& property)> isMoving;   // left as it is

    void note (const juce::ValueTree& node, const juce::String& what)
    {
        if (examples.size() < 4)
            examples.add ((node.getParent().isValid() ? nameOf (node.getParent()) + "/" : juce::String()) + nameOf (node) + " " + what);
    }
};

/** Makes `live` hold what `incoming` holds, writing only what differs, and
    never what is this computer's. For two shows with the same layout. A node
    whose children are not the same on both sides (bands, shapes, presets:
    never channels, the caller saw to that) has them replaced. */
inline void applyDifferences (juce::ValueTree live, const juce::ValueTree& incoming, bool takePatch, Applied& applied)
{
    static const juce::StringArray patchRows { "patchData", "rows", "cols" };

    // Values
    for (int i = 0; i < incoming.getNumProperties(); ++i)
    {
        const auto property = incoming.getPropertyName (i);
        if (TreeMirror::isOfThisComputer (live, property))
            continue;

        // On its way here, by a timed fade both computers run: the other one's
        // value of a moment ago would be taken for a hand on it, and stop the fade
        if (applied.isMoving != nullptr && applied.isMoving (live, property))
            continue;

        const auto wanted = TreeMirror::valueTaken (property, live.getProperty (property), incoming.getProperty (property));
        if (! live.hasProperty (property) || ! sameValue (live.getProperty (property), wanted))
        {
            applied.note (live, property.toString() + " (" + live.getProperty (property).toString().substring (0, 24) + " -> "
                                    + wanted.toString().substring (0, 24) + ")");
            live.setProperty (property, wanted, nullptr);
            ++applied.values;
        }
    }

    for (int i = live.getNumProperties(); --i >= 0;)
    {
        const auto property = live.getPropertyName (i);
        if (! incoming.hasProperty (property) && ! TreeMirror::isOfThisComputer (live, property)
            && property.toString() != TreeMirror::padsProperty())
        {
            applied.note (live, property.toString() + " (taken away)");
            live.removeProperty (property, nullptr);
            ++applied.values;
        }
    }

    // Children: the computer's own parts are left out of the comparison
    auto names = [] (const juce::ValueTree& node)
    {
        juce::StringArray out;
        for (const auto& child : node)
            if (! isAPartOfThisComputer (child))
                out.add (nameOf (child));
        return out;
    };

    // THE ROOT AND ITS SECTIONS KEEP THEIR NODES. The tabs took hold of them
    // when they were made (Config, Inputs, Outputs...) and never look for
    // them again: a section swapped for a copy would leave them showing the
    // one that is gone. There, a piece the other computer has more is added,
    // one it has not is left, and the ones both have are gone into. (Two
    // versions of the app; the channels themselves are the same by now.)
    const bool sameChildren = names (live) == names (incoming);
    const bool heldByTabs = ! live.getParent().isValid() || ! live.getParent().getParent().isValid();

    if (! sameChildren && heldByTabs)
    {
        juce::StringArray seen;
        juce::Array<juce::ValueTree> inOrder;       // this computer's pieces, in the order the other one has them
        juce::Array<juce::ValueTree> added;

        for (const auto& child : incoming)
        {
            if (isAPartOfThisComputer (child))
                continue;

            const auto name = nameOf (child);
            int place = 0;
            for (const auto& earlier : seen)
                if (earlier == name)
                    ++place;
            seen.add (name);

            juce::ValueTree mine;
            for (const auto& candidate : live)
                if (! isAPartOfThisComputer (candidate) && nameOf (candidate) == name && place-- == 0)
                {
                    mine = candidate;
                    break;
                }

            if (mine.isValid())
            {
                applyDifferences (mine, child, takePatch, applied);
                inOrder.add (mine);
            }
            else
            {
                auto piece = child.createCopy();
                keepThisComputers (piece, {}, takePatch);
                live.appendChild (piece, nullptr);
                applied.note (piece, "(added)");
                ++applied.reshaped;
                inOrder.add (piece);
                added.add (piece);
            }
        }

        // The same order as on the other computer: moved, which keeps each
        // node the node it is. (A part made on first use, the cluster LFO
        // presets, is not at the same place on two computers.)
        int at = 0, moved = 0;
        for (const auto& piece : inOrder)
        {
            while (at < live.getNumChildren() && isAPartOfThisComputer (live.getChild (at)))
                ++at;

            const int from = live.indexOf (piece);
            if (from >= 0 && from != at)
            {
                live.moveChild (from, at, nullptr);
                if (! added.contains (piece))
                    ++moved;        // (a piece that was just added is counted already)
            }
            ++at;
        }

        if (moved > 0)
        {
            applied.note (live, "(its pieces in the other computer's order)");
            ++applied.reshaped;
        }
    }
    else if (! sameChildren)
    {
        // The other computer's pieces, with this computer's own rows put
        // back where it had the same piece, and none where it had not
        const auto before = live.createCopy();

        for (int i = live.getNumChildren(); --i >= 0;)
            if (! isAPartOfThisComputer (live.getChild (i)))
                live.removeChild (i, nullptr);

        int at = 0;
        juce::StringArray putIn;

        for (const auto& child : incoming)
        {
            if (isAPartOfThisComputer (child))
                continue;

            auto piece = child.createCopy();
            const auto name = nameOf (piece);

            // The piece this computer had under that name, the n-th for the n-th
            int place = 0;
            for (const auto& earlier : putIn)
                if (earlier == name)
                    ++place;
            putIn.add (name);

            juce::ValueTree same;
            for (const auto& candidate : before)
                if (! isAPartOfThisComputer (candidate) && nameOf (candidate) == name && place-- == 0)
                {
                    same = candidate;
                    break;
                }

            keepThisComputers (piece, same, takePatch);
            live.addChild (piece, at++, nullptr);
        }

        applied.note (live, "(its pieces)");
        ++applied.reshaped;
        return;
    }

    // The same children in the same order: each with its own
    int liveIndex = 0, incomingIndex = 0;
    while (sameChildren && liveIndex < live.getNumChildren() && incomingIndex < incoming.getNumChildren())
    {
        auto liveChild = live.getChild (liveIndex);
        const auto incomingChild = incoming.getChild (incomingIndex);

        if (isAPartOfThisComputer (liveChild))        { ++liveIndex; continue; }
        if (isAPartOfThisComputer (incomingChild))    { ++incomingIndex; continue; }

        applyDifferences (liveChild, incomingChild, takePatch, applied);
        ++liveIndex;
        ++incomingIndex;
    }

    // The patch itself, when this computer takes the other's
    if (takePatch)
    {
        auto livePatch = live.getChildWithName ("AudioPatch");
        const auto incomingPatch = incoming.getChildWithName ("AudioPatch");

        for (const auto& patch : incomingPatch)
            if (auto mine = livePatch.getChildWithName (patch.getType()); mine.isValid())
                for (const auto& row : patchRows)
                    if (patch.hasProperty (row) && ! sameValue (mine.getProperty (row), patch.getProperty (row)))
                    {
                        applied.note (mine, row + " (the patch)");
                        mine.setProperty (row, patch.getProperty (row), nullptr);
                        ++applied.values;
                    }
    }
}

/** The first tag of an XML text: where it starts, where its name ends, and one
    past its '>'. JUCE writes a '>' inside a value as an entity. */
struct FirstTag
{
    size_t start = 0, nameEnd = 0, end = 0;

    FirstTag (const char* text, size_t size)
    {
        size_t at = 0;
        while (at + 1 < size && ! (text[at] == '<' && text[at + 1] != '?' && text[at + 1] != '!'))
            ++at;
        if (at + 1 >= size)
            return;
        auto name = at + 1;
        while (name < size && text[name] != ' ' && text[name] != '>' && text[name] != '/' && text[name] != '\r' && text[name] != '\n')
            ++name;
        auto last = name;
        while (last < size && text[last] != '>')
            ++last;
        if (last < size)
        {
            start = at;
            nameEnd = name;
            end = last + 1;
        }
    }

    bool found() const noexcept { return end > start; }
};

/** The identifiers of the Go.dot cues made from a snapshot, on its first tag:
    written by the computer that exports, and nothing of what the snapshot holds. */
inline const juce::StringArray& cueIdAttributes()
{
    static const juce::StringArray names { "godotCueId", "godotLoadCueId" };
    return names;
}

/** A snapshot that came from the other computer, with the identifiers `kept`
    (attribute, value) written into its first tag, and not a byte else changed. */
inline juce::MemoryBlock withCueIds (const juce::MemoryBlock& text, const juce::StringPairArray& kept)
{
    const FirstTag tag (static_cast<const char*> (text.getData()), text.getSize());
    if (! tag.found() || kept.size() == 0)
        return text;

    juce::String added;
    for (const auto& name : kept.getAllKeys())
        added << " " << name << "=\"" << kept[name] << "\"";     // letters and digits: nothing to escape

    juce::MemoryBlock out (text.getData(), tag.nameEnd);
    out.append (added.toRawUTF8(), added.getNumBytesAsUTF8());
    out.append (static_cast<const char*> (text.getData()) + tag.nameEnd, text.getSize() - tag.nameEnd);
    return out;
}

/** A snapshot file's fingerprint: a 64-bit sum of what it holds, and of how
    much that is. For telling that two copies differ, not for anything that must
    resist somebody. The identifiers of its Go.dot cues do not count: two copies
    that differed by those alone were fetched and written again at every seat.
    That it has some is said, by a "+" at the end. */
inline juce::String fingerprintOf (const juce::File& file)
{
    juce::MemoryBlock bytes;
    if (! file.loadFileAsData (bytes))
        return {};

    juce::uint64 sum = 1469598103934665603ull;
    juce::int64 counted = 0;
    const auto count = [&] (const void* data, size_t size)
    {
        const auto* p = static_cast<const unsigned char*> (data);
        for (size_t i = 0; i < size; ++i)
        {
            sum ^= p[i];
            sum *= 1099511628211ull;
        }
        counted += static_cast<juce::int64> (size);
    };

    const auto* text = static_cast<const char*> (bytes.getData());
    const FirstTag tag (text, bytes.getSize());
    bool hasCueIds = false;
    count (text, tag.start);

    if (tag.found())
    {
        // By what it says: an attribute more moves the line breaks JUCE puts in
        const auto first = juce::String::fromUTF8 (text + tag.start, static_cast<int> (tag.end - tag.start - 1)).trimCharactersAtEnd ("/ ") + "/>";
        if (const auto root = juce::parseXML (first))
        {
            juce::StringArray attributes;
            for (int i = 0; i < root->getNumAttributes(); ++i)
                if (cueIdAttributes().contains (root->getAttributeName (i)))
                    hasCueIds = true;
                else
                    attributes.add (root->getAttributeName (i) + "=" + root->getAttributeValue (i));
            attributes.sort (false);
            const auto said = root->getTagName() + "\n" + attributes.joinIntoString ("\n");
            count (said.toRawUTF8(), said.getNumBytesAsUTF8());
        }
        else
        {
            count (text + tag.start, tag.end - tag.start);
        }
    }

    count (text + tag.end, bytes.getSize() - tag.end);
    return juce::String (counted) + ":" + juce::String::toHexString (static_cast<juce::int64> (sum)) + (hasCueIds ? "+" : "");
}

/** Whether the other computer's copy of a file is wanted here, by the two
    fingerprints: it holds something else, or it has the identifiers of the
    cues made from it and this one has none. */
inline bool isTheOthersWanted (const juce::String& mine, const juce::String& theirs)
{
    return mine.trimCharactersAtEnd ("+") != theirs.trimCharactersAtEnd ("+")
        || (theirs.endsWithChar ('+') && ! mine.endsWithChar ('+'));
}

} // namespace Pair::Show
