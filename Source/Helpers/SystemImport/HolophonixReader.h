#pragma once

#include "ImportedSystem.h"
#include "../../../spatcore/control/osc/NetworkJson.h"
#include <map>
#include <set>

namespace SystemImport
{

/** An Amadeus Holophonix preset (.hol): JSON, whose "hol" object maps OSC-like
    addresses ("/speaker/12/azim") to lists of values.

    A speaker is placed by azimuth (0 upstage, clockwise), elevation and distance
    from the origin. It faces the origin unless its automatic orientation is off;
    then pan and tilt turn it. Those two are not documented by Amadeus: pan 0 is
    read as facing the audience and counterclockwise as positive, tilt as positive
    downwards, which is what the 3D view's axes and the presets at hand say.

    The groups may overlap ("Dome", "ALL"): a group that holds all of another one
    is left aside, and each speaker goes to the smallest of the others it is in. */
inline ReadResult readHolophonix (const juce::MemoryBlock& file)
{
    ReadResult result;
    const auto json = spatcore::control::osc::parseNetworkJson (file.toString());
    const auto* root = json.getDynamicObject();
    const auto* hol = root != nullptr ? root->getProperty ("hol").getDynamicObject() : nullptr;
    if (hol == nullptr)
    {
        result.problem = file.toString().contains ("\"hol\"") ? Problem::damaged : Problem::notRecognised;
        return result;
    }

    struct Speaker
    {
        juce::String name, model;
        std::optional<double> azimuth, elevation, distance, pan, tilt;
        bool faceOrigin = true;
        int output = 0;
    };
    struct SpeakerGroup
    {
        juce::String name;
        std::set<int> speakers;
    };
    std::map<int, Speaker> speakers;
    std::map<int, SpeakerGroup> groups;
    auto& system = result.system;
    system.format = "Holophonix";

    const auto first = [] (const juce::var& v) { return v.isArray() ? (v.size() > 0 ? v[0] : juce::var()) : v; };
    const auto number = [] (const juce::var& v) -> std::optional<double>
    {
        if (! (v.isDouble() || v.isInt() || v.isInt64()) || ! std::isfinite (static_cast<double> (v)))
            return std::nullopt;
        return static_cast<double> (v);
    };

    for (const auto& entry : hol->getProperties())
    {
        const auto parts = juce::StringArray::fromTokens (entry.name.toString().substring (1), "/", "");
        const auto value = first (entry.value);
        if (parts.size() == 2 && parts[0] == "preset" && parts[1] == "name")
            system.project = value.toString().substring (0, 256);
        if (parts.size() < 3 || ! parts[1].containsOnly ("0123456789") || parts[1].length() > 6)
            continue;
        const int id = parts[1].getIntValue();
        const auto what = parts.joinIntoString ("/", 2);

        if (parts[0] == "speaker")
        {
            auto& s = speakers[id];
            if (what == "name")                                 s.name = value.toString().trim().substring (0, 256);
            else if (what == "azim")                            s.azimuth = number (value);
            else if (what == "elev")                            s.elevation = number (value);
            else if (what == "dist")                            s.distance = number (value);
            else if (what == "view3D/autoOrientation")          s.faceOrigin = static_cast<bool> (value);
            else if (what == "view3D/pan")                      s.pan = number (value);
            else if (what == "view3D/tilt")                     s.tilt = number (value);
            else if (what == "view3D/file3D")                   s.model = value.toString().fromLastOccurrenceOf ("/", false, false)
                                                                                  .upToLastOccurrenceOf (".", false, false).substring (0, 64);
            else if (what == "routing/output/1/master")         s.output = juce::jlimit (0, 99999, static_cast<int> (number (value).value_or (0.0)));
        }
        else if (parts[0] == "speakergroup")
        {
            auto& g = groups[id];
            if (what == "name")
                g.name = value.toString().trim().substring (0, 256);
            else if (what == "soundElementsIds" && entry.value.isArray())
                for (const auto& element : *entry.value.getArray())
                    if (const auto text = element.toString(); text.startsWith ("speaker") && text.substring (7).containsOnly ("0123456789"))
                        g.speakers.insert (text.substring (7).getIntValue());
        }
    }

    //==========================================================================
    // Without a place it is not a speaker: what is left of one that was deleted
    for (auto it = speakers.begin(); it != speakers.end();)
        it = it->second.distance && it->second.azimuth ? std::next (it) : speakers.erase (it);
    if (speakers.empty())
    {
        result.problem = Problem::noSpeakers;
        return result;
    }

    for (auto& [id, g] : groups)
        for (auto it = g.speakers.begin(); it != g.speakers.end();)
            it = speakers.count (*it) != 0 ? std::next (it) : g.speakers.erase (it);
    const auto holdsAnother = [&groups] (const SpeakerGroup& g)
    {
        return std::any_of (groups.begin(), groups.end(), [&g] (const auto& other)
        {
            const auto& inner = other.second.speakers;
            return ! inner.empty() && inner.size() < g.speakers.size()
                && std::includes (g.speakers.begin(), g.speakers.end(), inner.begin(), inner.end());
        });
    };
    std::map<int, const SpeakerGroup*> groupOf;
    for (const auto& [id, g] : groups)
        if (! holdsAnother (g))
            for (const int s : g.speakers)
                if (auto& held = groupOf[s]; held == nullptr || g.speakers.size() < held->speakers.size())
                    held = &g;

    // In the order of the processor's outputs
    std::vector<std::pair<int, const Speaker*>> ordered;
    for (const auto& [id, s] : speakers)
        ordered.push_back ({ id, &s });
    std::stable_sort (ordered.begin(), ordered.end(), [] (const auto& a, const auto& b)
    {
        const auto place = [] (const auto& s) { return s.second->output > 0 ? s.second->output : 100000; };
        return place (a) < place (b);
    });

    std::map<const SpeakerGroup*, int> made;
    for (const auto& [id, s] : ordered)
    {
        const double azimuth = juce::degreesToRadians (wrapDegrees (*s->azimuth));
        const double elevation = juce::degreesToRadians (wrapDegrees (s->elevation.value_or (0.0)));
        const double distance = *s->distance;

        Box box;
        box.model = s->model;
        box.pose.x = distance * std::cos (elevation) * std::sin (azimuth);
        box.pose.y = distance * std::cos (elevation) * std::cos (azimuth);
        box.pose.z = distance * std::sin (elevation);
        if (s->faceOrigin)
        {
            const double across = std::hypot (box.pose.x, box.pose.y);
            box.pose.orientation = across < 0.001 ? 0.0 : wrapDegrees (juce::radiansToDegrees (std::atan2 (-box.pose.x, box.pose.y)));
            box.pose.pitch = distance < 0.001 ? 0.0 : juce::radiansToDegrees (std::atan2 (-box.pose.z, across));
        }
        else
        {
            double pan = s->pan.value_or (0.0), pitch = wrapDegrees (-s->tilt.value_or (0.0));
            if (std::abs (pitch) > 90.0)        // over the top: it faces the other way
            {
                pitch = (pitch > 0.0 ? 180.0 : -180.0) - pitch;
                pan += 180.0;
            }
            box.pose.orientation = wrapDegrees (pan);
            box.pose.pitch = pitch;
        }

        Output output;
        output.id = system.newId();
        output.name = s->name.isNotEmpty() ? s->name : juce::String (id);
        if (s->output > 0)
            output.source = juce::String (s->output);
        output.boxes.push_back (box);

        const auto* from = groupOf.count (id) != 0 ? groupOf[id] : nullptr;
        if (made.count (from) == 0)
            made[from] = system.addGroup (from != nullptr ? from->name : juce::String()).id;
        system.findGroup (made[from])->outputs.push_back (std::move (output));
    }
    system.numberArrays();
    return result;
}

} // namespace SystemImport
