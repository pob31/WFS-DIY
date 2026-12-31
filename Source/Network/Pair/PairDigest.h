#pragma once

#include <JuceHeader.h>
#include "PairShow.h"
#include "PairTreeMirror.h"

/*
    Whether two processors hold the same show (stage R5, the summary and the
    verdict).

    The leader says every half second what its show comes to, section by
    section; the follower works out the same of its own and answers whether
    the two agree. Neither sends the show for that: each keeps one number for
    every section, and works a section out again only after something in it
    changed, channel by channel.

    Left out of the numbers:
      - what is the computer's and not the show's (TreeMirror::isOfThisComputer,
        Show::isAPartOfThisComputer): the patch, the monitoring, the screen;
      - what each computer works out from its own input: the offset and the
        rotation of an input that follows a tracker (Digest::isATrackersValue,
        through `leftOut`, set by the app).

    A value is counted as the number it reads as, so that 1, 1.0 and the text
    "1.0" a show file holds are the same value on both sides.

    Message thread only, as the tree itself.
*/
namespace Pair
{

namespace Digest
{
    using LeftOut = std::function<bool (const juce::ValueTree& node, const juce::Identifier& property)>;

    inline juce::uint64 mix (juce::uint64 sum, const void* data, size_t size) noexcept
    {
        const auto* p = static_cast<const unsigned char*> (data);
        for (size_t i = 0; i < size; ++i)
        {
            sum ^= p[i];
            sum *= 1099511628211ull;
        }
        return sum;
    }

    inline juce::uint64 mix (juce::uint64 sum, const juce::String& text) noexcept
    {
        const auto utf8 = text.toRawUTF8();
        return mix (sum, utf8, std::strlen (utf8) + 1);     // with its end: "ab","c" is not "a","bc"
    }

    inline juce::uint64 mix (juce::uint64 sum, juce::uint64 other) noexcept
    {
        return mix (sum, &other, sizeof (other));
    }

    constexpr juce::uint64 start = 1469598103934665603ull;

    /** Whether a text is a number written out, as a show file writes one. */
    inline bool readsAsANumber (const juce::String& text) noexcept
    {
        if (text.isEmpty() || text.length() > 40 || ! text.containsOnly ("0123456789+-.eE") || ! text.containsAnyOf ("0123456789"))
            return false;

        // One number and nothing after it: "1-2" and "1.2.3" are names
        auto p = text.getCharPointer();
        juce::CharacterFunctions::readDoubleValue (p);
        return p.isEmpty();
    }

    /** One value, as what it is worth: whole numbers exactly, the others to
        the precision a float carries (a slider's 0.1 is 0.100000001 on the
        computer that moved it and "0.1" in a file). */
    inline juce::uint64 ofValue (const juce::var& value) noexcept
    {
        const bool number = value.isInt() || value.isInt64() || value.isBool() || value.isDouble();
        const auto text = number ? juce::String() : value.toString();

        if (! number && ! readsAsANumber (text))
            return mix (mix (start, juce::uint64 (1)), text);

        const double d = number ? static_cast<double> (value) : text.getDoubleValue();
        float f = std::isfinite (d) ? static_cast<float> (d) : 0.0f;

        // Whole once rounded to a float: 2.9999999999999996 is 3, as the show
        // file that says "3.0" has it. (Beyond what a float holds exactly,
        // whole numbers are counted as they are: a colour, an address.)
        if (std::isfinite (d) && std::abs (d) < 16777216.0 && f == std::floor (f))
            return mix (mix (start, juce::uint64 (2)), static_cast<juce::uint64> (static_cast<juce::int64> (f)));

        if (std::isfinite (d) && d == std::floor (d) && std::abs (d) < 9.0e15)
            return mix (mix (start, juce::uint64 (2)), static_cast<juce::uint64> (static_cast<juce::int64> (d)));

        juce::uint32 bits = 0;
        std::memcpy (&bits, &f, sizeof (bits));
        return mix (mix (start, juce::uint64 (std::isfinite (d) ? 3 : 4)), juce::uint64 (bits));
    }

    /** What a node comes to, with everything under it. The order of a node's
        properties does not count (two computers do not write them in the same
        order); the order of its children does (it is the order of the channels). */
    inline juce::uint64 of (const juce::ValueTree& node, const LeftOut& leftOut)
    {
        juce::uint64 properties = 0;

        for (int i = 0; i < node.getNumProperties(); ++i)
        {
            const auto property = node.getPropertyName (i);
            if (TreeMirror::isOfThisComputer (node, property) || (leftOut != nullptr && leftOut (node, property)))
                continue;

            properties += mix (mix (start, property.toString()), ofValue (TreeMirror::valueCounted (property, node.getProperty (property))));
        }

        auto sum = mix (mix (start, node.getType().toString()), properties);

        for (const auto& child : node)
            if (! Show::isAPartOfThisComputer (child))
                sum = mix (sum, of (child, leftOut));

        return sum;
    }

    /** What a tracker writes, on each computer from that computer's own
        tracker input: the offset of an input that follows one, and its
        rotation (PSN, RTTrP). The input's own position is the show's. */
    inline bool isATrackersValue (const juce::ValueTree& node, const juce::Identifier& property)
    {
        static const juce::Identifier ox ("inputOffsetX"), oy ("inputOffsetY"), oz ("inputOffsetZ"), rotation ("inputRotation"),
                                      active ("inputTrackingActive"), position ("Position");

        if (property != ox && property != oy && property != oz && property != rotation)
            return false;

        // The switch is on the input's Position; the rotation is on a part beside it
        const auto holder = node.hasProperty (active) ? node : node.getParent().getChildWithName (position);
        return static_cast<int> (holder.getProperty (active, 0)) != 0;
    }

    inline juce::String asText (juce::uint64 sum)
    {
        return juce::String::toHexString (static_cast<juce::int64> (sum));
    }
}

/** The numbers of one show, kept up to date at little cost. */
class ShowDigest : private juce::ValueTree::Listener
{
public:
    explicit ShowDigest (juce::ValueTree rootToWatch) : root (std::move (rootToWatch))
    {
        root.addListener (this);
        lastChangeMs = juce::Time::getMillisecondCounter();
    }

    ~ShowDigest() override
    {
        root.removeListener (this);
    }

    /** What is left out beyond the computer's own rows. Set once. */
    Digest::LeftOut leftOut;

    /** Every change that counts, as "Node/property": for finding out what
        keeps a show from coming to rest, or what one computer writes that
        the other does not. Not set in a show. */
    std::function<void (const juce::String& what)> onCounted;

    /** One name and one number for each section of the show, in the order of
        the names (two computers may hold their sections in another order). */
    struct Sums
    {
        juce::StringArray names;
        juce::Array<juce::uint64> sums;

        /** The sections that are not the same in the two, or that only one has. */
        juce::StringArray differingFrom (const Sums& other) const
        {
            juce::StringArray out;
            for (int i = 0; i < names.size(); ++i)
            {
                const int at = other.names.indexOf (names[i]);
                if (at < 0 || other.sums[at] != sums[i])
                    out.add (names[i]);
            }
            for (const auto& name : other.names)
                if (! names.contains (name))
                    out.add (name);
            return out;
        }
    };

    /** The numbers as they are now. Only what changed since the last call is
        worked out again. */
    const Sums& get()
    {
        if (layoutStale)
            rebuild();

        bool any = false;

        for (auto& section : sections)
        {
            if (section.itemsStale)
            {
                section.items.clear();
                for (const auto& child : section.node)
                    if (! Show::isAPartOfThisComputer (child))
                        section.items.push_back ({ child, 0, true });
                section.itemsStale = false;
                section.stale = true;
            }

            if (! section.stale)
                continue;

            // The section's own values, then each of its pieces in order: the
            // same number Digest::of gives for the whole of it
            juce::uint64 properties = 0;
            for (int i = 0; i < section.node.getNumProperties(); ++i)
            {
                const auto property = section.node.getPropertyName (i);
                if (TreeMirror::isOfThisComputer (section.node, property) || (leftOut != nullptr && leftOut (section.node, property)))
                    continue;
                properties += Digest::mix (Digest::mix (Digest::start, property.toString()),
                                           Digest::ofValue (TreeMirror::valueCounted (property, section.node.getProperty (property))));
            }

            auto sum = Digest::mix (Digest::mix (Digest::start, section.node.getType().toString()), properties);

            for (auto& item : section.items)
            {
                if (item.stale)
                {
                    item.sum = Digest::of (item.node, leftOut);
                    item.stale = false;
                    ++itemsWorkedOut;
                }
                sum = Digest::mix (sum, item.sum);
            }

            section.sum = sum;
            section.stale = false;
            any = true;
        }

        if (any || sums.names.size() != static_cast<int> (sections.size()))
        {
            // By name: the n-th of a name is "Name", "Name#2"...
            sums.names.clear();
            sums.sums.clear();
            juce::StringArray seen;

            for (const auto& section : sections)
            {
                const auto type = section.node.getType().toString();
                int count = 1;
                for (const auto& earlier : seen)
                    if (earlier == type)
                        ++count;
                seen.add (type);
                sums.names.add (count == 1 ? type : type + "#" + juce::String (count));
                sums.sums.add (section.sum);
            }
        }

        return sums;
    }

    /** The numbers as last worked out, which may be behind the show: for a
        summary that says in the same breath that the show is not at rest. */
    const Sums& last() const noexcept                    { return sums; }

    /** What is left out has changed for the whole show (tracking switched on
        or off): everything is worked out again, and the show is not at rest. */
    void everythingChanged()
    {
        layoutStale = true;
        touched ("what is left out");
    }

    /** How long ago anything that counts last changed. */
    juce::uint32 quietForMs() const noexcept
    {
        return juce::Time::getMillisecondCounter() - lastChangeMs;
    }

    /** What last changed, for the log of a show that never comes to rest. */
    const juce::String& lastChanged() const noexcept     { return lastChangedName; }

    /** How many channels and pieces were worked out again since the start: what it costs. */
    juce::uint64 getItemsWorkedOut() const noexcept      { return itemsWorkedOut; }

private:
    struct Item
    {
        juce::ValueTree node;
        juce::uint64 sum = 0;
        bool stale = true;
    };

    struct Section
    {
        juce::ValueTree node;
        juce::uint64 sum = 0;
        bool stale = true;
        bool itemsStale = true;
        std::vector<Item> items;
    };

    void rebuild()
    {
        sections.clear();
        for (const auto& child : root)
            if (! Show::isAPartOfThisComputer (child))
                sections.push_back ({ child, 0, true, true, {} });
        layoutStale = false;
        sums.names.clear();
        sums.sums.clear();
    }

    void touched (const juce::String& what)
    {
        lastChangeMs = juce::Time::getMillisecondCounter();
        lastChangedName = what;
    }

    /** The section a node is in, and the piece of that section, if any. */
    void markStale (const juce::ValueTree& changed, bool itsChildren)
    {
        if (changed == root)
        {
            layoutStale = layoutStale || itsChildren;
            return;
        }

        juce::ValueTree item, section = changed;
        while (section.getParent().isValid() && section.getParent() != root)
        {
            item = section;
            section = section.getParent();
        }

        if (section.getParent() != root || Show::isAPartOfThisComputer (section))
            return;     // not of this tree any more, or the computer's own

        for (auto& s : sections)
        {
            if (s.node != section)
                continue;

            s.stale = true;

            if (changed == section)
            {
                s.itemsStale = s.itemsStale || itsChildren;
                return;
            }

            for (auto& i : s.items)
                if (i.node == item)
                {
                    i.stale = true;
                    return;
                }

            s.itemsStale = true;    // a piece the list does not know
            return;
        }

        layoutStale = true;         // a section the list does not know
    }

    void valueTreePropertyChanged (juce::ValueTree& tree, const juce::Identifier& property) override
    {
        if (TreeMirror::isOfThisComputer (tree, property) || (leftOut != nullptr && leftOut (tree, property)))
            return;

        // (a value that decides what is left out of its node changes the node's number too)
        markStale (tree, false);
        touched (property.toString());

        if (onCounted != nullptr)
            onCounted ((tree.getParent().isValid() ? Show::nameOf (tree.getParent()) + "/" : juce::String()) + Show::nameOf (tree)
                       + "/" + property.toString() + " = " + tree.getProperty (property).toString().substring (0, 40));
    }

    void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree& child) override
    {
        if (isOfThisComputer (child))
            return;
        markStale (parent, true);
        touched (child.getType().toString() + " added");
    }

    void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree& child, int) override
    {
        if (isOfThisComputer (child) || isOfThisComputer (parent))
            return;
        markStale (parent, true);
        touched (child.getType().toString() + " removed");
    }

    void valueTreeChildOrderChanged (juce::ValueTree& parent, int, int) override
    {
        if (isOfThisComputer (parent))
            return;
        markStale (parent, true);
        touched (parent.getType().toString() + " reordered");
    }

    void valueTreeRedirected (juce::ValueTree&) override
    {
        layoutStale = true;
        touched ("the whole tree");
    }

    static bool isOfThisComputer (const juce::ValueTree& node)
    {
        for (auto n = node; n.isValid(); n = n.getParent())
            if (Show::isAPartOfThisComputer (n))
                return true;
        return false;
    }

    juce::ValueTree root;
    std::vector<Section> sections;
    Sums sums;
    bool layoutStale = true;
    juce::uint32 lastChangeMs = 0;
    juce::String lastChangedName;
    juce::uint64 itemsWorkedOut = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (ShowDigest)
};

} // namespace Pair
