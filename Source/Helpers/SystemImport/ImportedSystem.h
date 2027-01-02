#pragma once

#include <JuceHeader.h>
#include <algorithm>
#include <cmath>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

/**
    A loudspeaker system read from another maker's file, on its way into the
    outputs: what the readers fill in, what the import window rearranges, and
    what is finally written.

    Three levels. A GROUP becomes an output array (or none), an OUTPUT becomes
    one output channel, and the BOXES of an output are the cabinets that play its
    signal: one for a point source, all of them for a line array that is fed as
    one. Merging and splitting moves boxes between outputs; nothing is ever lost,
    only left out with its tick.

    Everything is in the coordinates of WFS-DIY from the reader on: metres, +X to
    the right seen from the audience, +Y upstage, +Z up; orientation 0 faces the
    audience (-Y) and 90 faces +X; pitch is positive upwards.
*/
namespace SystemImport
{

struct Pose
{
    double x = 0.0, y = 0.0, z = 0.0;
    double orientation = 0.0, pitch = 0.0;      // degrees
};

inline double wrapDegrees (double degrees)
{
    if (! std::isfinite (degrees))
        return 0.0;
    const double wrapped = std::remainder (degrees, 360.0);
    return wrapped <= -180.0 ? wrapped + 360.0 : wrapped;
}

/** The name without the number at its end: "X8 1" and "X8 2" are "X8". Digits
    that belong to a short word, a model, stay. */
inline juce::String withoutCount (const juce::String& name)
{
    const juce::String separators (" -_#");
    const auto head = name.trim().trimCharactersAtEnd ("0123456789");
    if (head.isNotEmpty() && separators.containsChar (head.getLastCharacter()))
        return head.trimCharactersAtEnd (separators);
    const auto word = head.substring (head.lastIndexOfAnyOf (separators) + 1);
    return word.length() > 3 ? head : name.trim();
}

struct Box
{
    juce::String model;
    Pose pose;
    int place = 0;          ///< boxes with the same place hang or stand together (a position of a sub array)
};

struct Output
{
    int id = 0;
    juce::String name;
    juce::String source;            ///< where it was connected in that system, e.g. "DS100-A 12"
    bool included = true;
    std::vector<Box> boxes;
    std::optional<Pose> given;      ///< where that system says the boxes sound from, while they are together as they were
};

struct Group
{
    int id = 0;
    juce::String name;
    int array = 0;                  ///< 0 = single outputs, 1-10 = the output array they become
    /** The pitch of an output is not how its speaker hangs: it turns the field of
        the sources that the output plays, which lies behind it. A flown array
        that looks down at the audience would lose the front of the stage by it, so
        its outputs are level; in a dome, which looks at one point from all around,
        the two are the same. */
    bool asHung = false;
    std::vector<Output> outputs;
};

//==============================================================================
/** Boxes hanging or standing above each other: a line array. */
inline bool isColumn (const std::vector<Box>& boxes)
{
    if (boxes.size() < 3)
        return false;
    double x = 0.0, y = 0.0, top = boxes.front().pose.z, bottom = top;
    for (const auto& b : boxes)
    {
        x += b.pose.x / (double) boxes.size();
        y += b.pose.y / (double) boxes.size();
        top = std::max (top, b.pose.z);
        bottom = std::min (bottom, b.pose.z);
    }
    double widest = 0.0;
    for (const auto& b : boxes)
        widest = std::max (widest, std::hypot (b.pose.x - x, b.pose.y - y));
    return widest * 2.0 < top - bottom;
}

/** Where boxes that play one signal are heard from. A line array: its middle box,
    as d&b does it for the DS100; anything else: the middle of them all. It aims
    where the boxes aim on average. */
inline Pose commonPose (const std::vector<Box>& boxes)
{
    if (boxes.empty())
        return {};
    if (boxes.size() == 1)
        return boxes.front().pose;

    const double share = 1.0 / (double) boxes.size();
    Pose pose;
    double east = 0.0, north = 0.0, pitch = 0.0;
    for (const auto& b : boxes)
    {
        pose.x += b.pose.x * share;
        pose.y += b.pose.y * share;
        pose.z += b.pose.z * share;
        pitch  += b.pose.pitch * share;
        const double yaw = juce::degreesToRadians (b.pose.orientation);
        east  += std::sin (yaw);
        north -= std::cos (yaw);
    }
    // Boxes that face away from each other have no direction in common
    pose.orientation = std::hypot (east, north) * share < 0.05 ? boxes.front().pose.orientation
                                                               : wrapDegrees (juce::radiansToDegrees (std::atan2 (east, -north)));
    pose.pitch = pitch;

    if (isColumn (boxes))
    {
        auto sorted = boxes;
        std::stable_sort (sorted.begin(), sorted.end(), [] (const Box& a, const Box& b) { return a.pose.z > b.pose.z; });
        const auto& middle = sorted[sorted.size() / 2].pose;
        pose.x = middle.x;
        pose.y = middle.y;
        pose.z = middle.z;
    }
    return pose;
}

inline Pose poseOf (const Output& output)
{
    return output.given ? *output.given : commonPose (output.boxes);
}

/** As the output is to have it: level, unless its group is as hung. */
inline Pose poseIn (const Group& group, const Output& output)
{
    auto pose = poseOf (output);
    if (! group.asHung)
        pose.pitch = 0.0;
    return pose;
}

/** "8 x CCL8, CCL12", or the model alone for one box. */
inline juce::String describeBoxes (const Output& output)
{
    juce::StringArray models;
    for (const auto& b : output.boxes)
        if (b.model.isNotEmpty())
            models.addIfNotAlreadyThere (b.model);
    const auto names = models.joinIntoString (", ");
    if (output.boxes.size() < 2)
        return names;
    return (juce::String ((int) output.boxes.size()) + juce::String::fromUTF8 (" \xc3\x97 ") + names).trim();
}

//==============================================================================
/** Where the other system's origin lies in this show. */
struct Placement
{
    bool mirrored = false;              ///< left and right swapped
    double rotation = 0.0;              ///< degrees, counterclockwise seen from above
    double x = 0.0, y = 0.0, z = 0.0;   ///< then moved by this

    Pose apply (Pose p) const
    {
        if (mirrored)
        {
            p.x = -p.x;
            p.orientation = -p.orientation;
        }
        const double a = juce::degreesToRadians (rotation);
        const double turnedX = p.x * std::cos (a) - p.y * std::sin (a);
        const double turnedY = p.x * std::sin (a) + p.y * std::cos (a);
        p.x = turnedX + x;
        p.y = turnedY + y;
        p.z += z;
        p.orientation = wrapDegrees (p.orientation + rotation);
        return p;
    }
};

//==============================================================================
struct System
{
    juce::String format;            ///< "d&b ArrayCalc", ...
    juce::String project;           ///< the name inside the file, if it has one
    int notFed = 0;                 ///< outputs left unticked because that system's processor does not feed them
    std::vector<Group> groups;

    //==========================================================================
    int newId()                     { return ++lastId; }

    Group& addGroup (const juce::String& name)
    {
        groups.push_back ({});
        groups.back().id = newId();
        groups.back().name = name;
        return groups.back();
    }

    /** The group of that name, made if there is none yet. */
    Group& groupNamed (const juce::String& name)
    {
        for (auto& g : groups)
            if (g.name == name)
                return g;
        return addGroup (name);
    }

    Group* findGroup (int id)
    {
        for (auto& g : groups)
            if (g.id == id)
                return &g;
        return nullptr;
    }

    Output* findOutput (int id)
    {
        for (auto& g : groups)
            for (auto& o : g.outputs)
                if (o.id == id)
                    return &o;
        return nullptr;
    }

    int countIncluded() const
    {
        int count = 0;
        for (const auto& g : groups)
            count += countIncluded (g);
        return count;
    }

    static int countIncluded (const Group& g)
    {
        return (int) std::count_if (g.outputs.begin(), g.outputs.end(), [] (const Output& o) { return o.included; });
    }

    /** What a reader ends with. */
    void setDefaults()
    {
        numberArrays();
        chooseTilts();
    }

    /** A dome has speakers overhead, that look (almost) straight down. In one, all
        is as hung but what looks one way, as the arrays in front do. Without one,
        all is level. */
    void chooseTilts()
    {
        constexpr double overhead = -60.0;
        bool dome = false;
        for (const auto& g : groups)
            for (const auto& o : g.outputs)
                dome = dome || poseOf (o).pitch <= overhead;

        for (auto& g : groups)
        {
            bool overheadHere = false;
            double east = 0.0, north = 0.0;
            for (const auto& o : g.outputs)
            {
                const auto pose = poseOf (o);
                overheadHere = overheadHere || pose.pitch <= overhead;
                east  += std::sin (juce::degreesToRadians (pose.orientation)) / (double) g.outputs.size();
                north += std::cos (juce::degreesToRadians (pose.orientation)) / (double) g.outputs.size();
            }
            const bool oneWay = std::hypot (east, north) > 0.8;
            g.asHung = dome && (overheadHere || ! oneWay);
        }
    }

    /** Arrays 1 to 10 for the groups that have several outputs to write; single
        outputs for the others, for what comes after the tenth, and for speakers
        that were in no group at all (a group without a name). */
    void numberArrays()
    {
        int next = 1;
        for (auto& g : groups)
            g.array = countIncluded (g) > 1 && g.name.isNotEmpty() && next <= mostArrays ? next++ : 0;
    }

    //==========================================================================
    // What the window does. `ids` are of outputs or of groups; a group stands for
    // all its outputs. Each says whether anything changed.

    /** The ids of the outputs that `ids` stand for, in the order of the list. */
    std::vector<int> outputsIn (const std::vector<int>& ids) const
    {
        std::vector<int> found;
        for (const auto& g : groups)
            for (const auto& o : g.outputs)
                if (contains (ids, g.id) || contains (ids, o.id))
                    found.push_back (o.id);
        return found;
    }

    bool setIncluded (const std::vector<int>& ids, bool included)
    {
        bool changed = false;
        for (const int id : outputsIn (ids))
        {
            auto* o = findOutput (id);
            changed = changed || o->included != included;
            o->included = included;
        }
        return changed;
    }

    bool rename (int id, const juce::String& name)
    {
        const auto text = name.trim();
        auto* g = findGroup (id);
        auto* o = findOutput (id);
        auto* held = g != nullptr ? &g->name : o != nullptr ? &o->name : nullptr;
        if (held == nullptr || text.isEmpty() || *held == text)
            return false;
        *held = text;
        return true;
    }

    bool setArray (int groupId, int array)
    {
        auto* g = findGroup (groupId);
        array = juce::jlimit (0, mostArrays, array);
        if (g == nullptr || g->array == array)
            return false;
        g->array = array;
        return true;
    }

    /** The groups among `ids`: level, or as hung. */
    bool setAsHung (const std::vector<int>& ids, bool asHung)
    {
        bool changed = false;
        for (auto& g : groups)
            if (contains (ids, g.id))
                changed = std::exchange (g.asHung, asHung) != asHung || changed;
        return changed;
    }

    /** All their boxes on one output, in the place of the first of them. */
    bool merge (const std::vector<int>& ids)
    {
        const auto merging = outputsIn (ids);
        if (merging.size() < 2)
            return false;

        Output merged = *findOutput (merging.front());
        // A whole group that becomes one output is known by the group's name
        for (const auto& g : groups)
            if (contains (ids, g.id) && g.outputs.size() == merging.size() && g.outputs.front().id == merging.front())
                merged.name = g.name;
        merged.given.reset();
        merged.boxes.clear();
        merged.included = false;
        juce::StringArray sources;
        int place = 0;
        for (const int id : merging)
        {
            auto* o = findOutput (id);
            merged.included = merged.included || o->included;
            if (o->source.isNotEmpty())
                sources.add (o->source);
            // One place for each, so that splitting finds the outputs there were
            for (auto box : o->boxes)
            {
                box.place = place;
                merged.boxes.push_back (box);
            }
            ++place;
        }
        merged.source = sources.joinIntoString (", ");

        *findOutput (merging.front()) = merged;
        takeOut ({ merging.begin() + 1, merging.end() });
        return true;
    }

    /** Every output with several boxes into one output for each place they are
        at, or for each box where that says nothing. */
    bool split (const std::vector<int>& ids)
    {
        bool changed = false;
        for (const int id : outputsIn (ids))
            for (auto& g : groups)
                for (size_t at = 0; at < g.outputs.size(); ++at)
                    if (g.outputs[at].id == id && g.outputs[at].boxes.size() > 1)
                    {
                        const auto whole = g.outputs[at];
                        auto parts = partsOf (whole.boxes);
                        std::vector<Output> outputs;
                        for (auto& boxes : parts)
                        {
                            Output part;
                            part.id = outputs.empty() ? whole.id : newId();
                            part.name = whole.name + " " + juce::String ((int) outputs.size() + 1);
                            part.source = whole.source;
                            part.included = whole.included;
                            part.boxes = std::move (boxes);
                            outputs.push_back (std::move (part));
                        }
                        g.outputs.erase (g.outputs.begin() + (std::ptrdiff_t) at);
                        g.outputs.insert (g.outputs.begin() + (std::ptrdiff_t) at, outputs.begin(), outputs.end());
                        at += outputs.size() - 1;
                        changed = true;
                    }
        return changed;
    }

    /** Into one group, in the place of the first group they come from. */
    bool gather (const std::vector<int>& ids)
    {
        const auto moving = outputsIn (ids);
        if (moving.empty())
            return false;

        size_t at = 0;
        while (! holds (groups[at], moving.front()))
            ++at;
        const auto& first = groups[at];
        if (first.outputs.size() == moving.size() && holdsAll (first, moving))
            return false;       // it is one already

        // All of the first group is among them: that group goes on, with the others in it
        const bool grows = std::all_of (first.outputs.begin(), first.outputs.end(),
                                        [&moving] (const Output& o) { return contains (moving, o.id); });
        Group gathered;
        gathered.id = grows ? first.id : newId();
        gathered.name = grows ? first.name : findOutput (moving.front())->name;
        gathered.array = grows ? first.array : 0;
        gathered.asHung = first.asHung;
        if (gathered.array == 0 && moving.size() > 1)
            gathered.array = freeArray();
        // What stays of the first group keeps its place if it begins with an output that stays
        const bool after = ! grows && first.outputs.front().id != moving.front();

        for (const int id : moving)
            gathered.outputs.push_back (*findOutput (id));
        for (auto& g : groups)
            removeFrom (g, moving);
        groups.insert (groups.begin() + (std::ptrdiff_t) (after ? at + 1 : at), std::move (gathered));
        dropEmptyGroups();
        return true;
    }

    /** The outputs, in the order they are in, to before the one with the id
        `before` in that group; 0 for its end. */
    bool moveOutputs (const std::vector<int>& ids, int groupId, int before)
    {
        const auto moving = outputsIn (ids);
        auto* target = findGroup (groupId);
        if (target == nullptr || moving.empty())
            return false;

        // What the place is counted from must stay itself
        if (before != 0)
        {
            auto it = std::find_if (target->outputs.begin(), target->outputs.end(), [before] (const Output& o) { return o.id == before; });
            while (it != target->outputs.end() && contains (moving, it->id))
                ++it;
            before = it == target->outputs.end() ? 0 : it->id;
        }

        const auto orderBefore = order();
        std::vector<Output> taken;
        for (const int id : moving)
            taken.push_back (*findOutput (id));
        for (auto& g : groups)
            removeFrom (g, moving);
        const auto it = std::find_if (target->outputs.begin(), target->outputs.end(), [before] (const Output& o) { return o.id == before; });
        target->outputs.insert (it, taken.begin(), taken.end());
        dropEmptyGroups();
        return order() != orderBefore;
    }

    /** The groups to before the group with the id `before`; 0 for the end. */
    bool moveGroups (const std::vector<int>& ids, int before)
    {
        const auto moves = [&ids] (const Group& g) { return contains (ids, g.id); };
        auto it = std::find_if (groups.begin(), groups.end(), [before] (const Group& g) { return g.id == before; });
        while (it != groups.end() && moves (*it))
            ++it;
        before = it == groups.end() ? 0 : it->id;

        const auto orderBefore = order();
        std::vector<Group> taken;
        std::copy_if (groups.begin(), groups.end(), std::back_inserter (taken), moves);
        groups.erase (std::remove_if (groups.begin(), groups.end(), moves), groups.end());
        it = std::find_if (groups.begin(), groups.end(), [before] (const Group& g) { return g.id == before; });
        groups.insert (it, taken.begin(), taken.end());
        return order() != orderBefore;
    }

    static bool contains (const std::vector<int>& ids, int id)
    {
        return std::find (ids.begin(), ids.end(), id) != ids.end();
    }

    static constexpr int mostArrays = 10;

private:
    static bool holds (const Group& g, int outputId)
    {
        return std::any_of (g.outputs.begin(), g.outputs.end(), [outputId] (const Output& o) { return o.id == outputId; });
    }

    static bool holdsAll (const Group& g, const std::vector<int>& outputIds)
    {
        return std::all_of (outputIds.begin(), outputIds.end(), [&g] (int id) { return holds (g, id); });
    }

    static void removeFrom (Group& g, const std::vector<int>& outputIds)
    {
        g.outputs.erase (std::remove_if (g.outputs.begin(), g.outputs.end(),
                                         [&outputIds] (const Output& o) { return contains (outputIds, o.id); }),
                         g.outputs.end());
    }

    void dropEmptyGroups()
    {
        groups.erase (std::remove_if (groups.begin(), groups.end(), [] (const Group& g) { return g.outputs.empty(); }), groups.end());
    }

    void takeOut (const std::vector<int>& outputIds)
    {
        for (auto& g : groups)
            removeFrom (g, outputIds);
        dropEmptyGroups();
    }

    /** An array number no group has; 0 when they are all taken. */
    int freeArray() const
    {
        for (int n = 1; n <= mostArrays; ++n)
            if (std::none_of (groups.begin(), groups.end(), [n] (const Group& g) { return g.array == n; }))
                return n;
        return 0;
    }

    static std::vector<std::vector<Box>> partsOf (const std::vector<Box>& boxes)
    {
        std::vector<int> places;
        for (const auto& b : boxes)
            if (! contains (places, b.place))
                places.push_back (b.place);

        std::vector<std::vector<Box>> parts;
        if (places.size() < 2)
            for (const auto& b : boxes)
                parts.push_back ({ b });
        else
            for (const int place : places)
            {
                parts.push_back ({});
                std::copy_if (boxes.begin(), boxes.end(), std::back_inserter (parts.back()), [place] (const Box& b) { return b.place == place; });
            }
        return parts;
    }

    std::vector<int> order() const
    {
        std::vector<int> ids;
        for (const auto& g : groups)
        {
            ids.push_back (g.id);
            for (const auto& o : g.outputs)
                ids.push_back (o.id);
        }
        return ids;
    }

    int lastId = 0;
};

//==============================================================================
enum class Problem
{
    none,
    cannotRead,         ///< not there, not readable, or far too large
    notRecognised,      ///< not a file of a system that can be read
    damaged,            ///< one of theirs, but not whole
    noSpeakers,         ///< read, and nothing in it
    encryptedSoundvision        ///< a Soundvision project: its report can be read instead
};

struct ReadResult
{
    Problem problem = Problem::none;
    System system;
};

} // namespace SystemImport
