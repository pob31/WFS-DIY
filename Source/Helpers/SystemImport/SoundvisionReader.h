#pragma once

#include "ImportedSystem.h"
#include "PdfText.h"

namespace SystemImport
{

/** The report of an L-Acoustics Soundvision project (PDF). The project itself
    (.xmlp and the rest) is encrypted by its maker and is not read.

    The report lists the sources one after the other: name, position, site (the
    vertical angle, negative downwards), azimuth, and a table of the enclosures.
    A source is an output: a line array is one source, spaced speakers are one
    each. Sources that only differ by a number, or are the mirror image of one
    ("X8 2_YZ Sym"), are a group.

    Seen in Soundvision 2026.3.1: right-handed, Z up; azimuth 0 faces +Y and a
    positive one turns towards +X; a positive site looks up. The roll is not in the
    report, and an output has none: its field is round. */
inline ReadResult readSoundvisionReport (const juce::MemoryBlock& file)
{
    ReadResult result;
    const auto pages = PdfText::read (file);
    const auto isTitle = [] (const PdfText::Line& line) { return line.size() == 1 && line[0].text == "Soundvision"; };
    if (pages.empty() || std::none_of (pages.front().begin(), pages.front().end(), isTitle))
    {
        result.problem = Problem::notRecognised;
        return result;
    }

    struct Row
    {
        juce::String type;
        std::optional<double> site, top, bottom;
    };
    struct Source
    {
        juce::String name;
        std::optional<Pose> position;       // as in the report, in metres
        std::vector<Row> rows;
        bool horizontal = false;
    };
    std::vector<Source> sources;
    PdfText::Line header;

    const auto number = [] (const juce::String& text) -> std::optional<double>
    {
        const auto t = text.trim().replaceCharacter (',', '.');
        if (! t.containsAnyOf ("0123456789") || ! t.substring (0, 1).containsOnly ("0123456789+-."))
            return std::nullopt;
        const double v = t.getDoubleValue();
        return std::isfinite (v) ? std::optional<double> (v) : std::nullopt;
    };
    /** From the unit in a label, "(X; Y; Z, m)" or "(m)". */
    const auto metresPer = [] (const juce::String& label)
    {
        const auto unit = label.upToLastOccurrenceOf (")", false, false).fromLastOccurrenceOf ("(", false, false).fromLastOccurrenceOf (",", false, false).trim();
        return unit.startsWithIgnoreCase ("ft") || unit.startsWithIgnoreCase ("feet") ? 0.3048
             : unit.startsWithIgnoreCase ("in") ? 0.0254 : unit == "cm" ? 0.01 : unit == "mm" ? 0.001 : 1.0;
    };

    for (const auto& page : pages)
        for (const auto& line : page)
        {
            const auto& first = line.front().text;
            const auto after = [&first] (const char* label) { return first.fromFirstOccurrenceOf (label, false, false).trim(); };

            if (first.contains ("File name:") && result.system.project.isEmpty())
                result.system.project = after ("File name:").substring (0, 256);

            if (const auto heading = first.upToFirstOccurrenceOf ("Source:", false, false);
                first.contains ("Source:") && heading.isNotEmpty() && heading.containsOnly ("0123456789. "))
            {
                sources.push_back ({});
                sources.back().name = after ("Source:").substring (0, 256);
                continue;
            }
            if (sources.empty())
                continue;
            auto& s = sources.back();

            if (first.startsWith ("Configuration:"))
                s.horizontal = first.containsIgnoreCase ("horizontal");
            else if (first.startsWith ("Position (") && first.contains ("):"))
            {
                const auto values = juce::StringArray::fromTokens (after ("):"), ";", "");
                const double unit = metresPer (first.upToFirstOccurrenceOf ("):", true, false));
                if (values.size() == 3)
                    if (const auto x = number (values[0]), y = number (values[1]), z = number (values[2]); x && y && z)
                    {
                        auto p = s.position.value_or (Pose());
                        p.x = *x * unit;
                        p.y = *y * unit;
                        p.z = *z * unit;
                        s.position = p;
                    }
            }
            else if (first.startsWith ("Site:") && s.position)
                s.position->pitch = number (after ("Site:")).value_or (0.0);
            else if (first.startsWith ("Azimuth:") && s.position)
                s.position->orientation = number (after ("Azimuth:")).value_or (0.0);
            else if (first == "#")
                header = line;
            else if (first.length() > 1 && first[0] == '#' && first.substring (1).containsOnly ("0123456789"))
            {
                Row row;
                if (line.size() == header.size())
                    for (size_t i = 1; i < line.size(); ++i)
                    {
                        const auto& title = header[i].text;
                        const auto& value = line[i].text;
                        if (title == "Type")                        row.type = value.substring (0, 64);
                        else if (title.startsWith ("Site"))         row.site = number (value);
                        else if (title.startsWith ("Top Z"))        row.top = number (value);
                        else if (title.startsWith ("Bottom Z"))     row.bottom = number (value);
                        if (title.startsWith ("Top Z") && row.top)          *row.top *= metresPer (title);
                        if (title.startsWith ("Bottom Z") && row.bottom)    *row.bottom *= metresPer (title);
                    }
                else if (line.size() > 1)
                    row.type = line[1].text.substring (0, 64);
                s.rows.push_back (row);
            }
        }

    //==========================================================================
    auto& system = result.system;
    system.format = "L-Acoustics Soundvision";

    const auto stem = [] (juce::String name)
    {
        if (name.endsWith (" Sym"))
            name = name.upToLastOccurrenceOf ("_", false, false);
        return withoutCount (name);
    };
    std::map<juce::String, int> named;
    for (const auto& s : sources)
        named[stem (s.name)] += s.position ? 1 : 0;

    const auto inOurAxes = [] (const Pose& p)
    {
        return Pose { -p.x, -p.y, p.z, wrapDegrees (-p.orientation), juce::jlimit (-90.0, 90.0, wrapDegrees (p.pitch)) };
    };

    for (const auto& s : sources)
    {
        if (! s.position)
            continue;
        Output output;
        output.name = s.name;
        for (size_t i = 0; i < juce::jmax ((size_t) 1, s.rows.size()); ++i)
        {
            Box box;
            box.place = (int) i;
            box.pose = inOurAxes (*s.position);
            if (i < s.rows.size())
            {
                const auto& row = s.rows[i];
                box.model = row.type;
                // The position is the source's own; the table has the height and the angle of each box
                if (s.rows.size() > 1 && ! s.horizontal && row.top && row.bottom)
                    box.pose.z = (*row.top + *row.bottom) * 0.5;
                if (s.rows.size() > 1 && row.site)
                    box.pose.pitch = juce::jlimit (-90.0, 90.0, wrapDegrees (*row.site));
            }
            output.boxes.push_back (box);
        }
        output.id = system.newId();
        const auto common = stem (s.name);
        system.groupNamed (common.isNotEmpty() && named[common] > 1 ? common : s.name).outputs.push_back (std::move (output));
    }

    // The report goes by when a source was made, mirror images last: a row of
    // speakers across the stage is wanted from left to right
    for (auto& g : system.groups)
    {
        double left = 0.0, right = 0.0, front = 0.0, back = 0.0;
        for (size_t i = 0; i < g.outputs.size(); ++i)
        {
            const auto p = poseOf (g.outputs[i]);
            left  = i == 0 ? p.x : juce::jmin (left, p.x);
            right = i == 0 ? p.x : juce::jmax (right, p.x);
            front = i == 0 ? p.y : juce::jmin (front, p.y);
            back  = i == 0 ? p.y : juce::jmax (back, p.y);
        }
        if (right - left > back - front)
            std::stable_sort (g.outputs.begin(), g.outputs.end(), [] (const Output& a, const Output& b) { return poseOf (a).x < poseOf (b).x; });
    }

    if (system.groups.empty())
        result.problem = Problem::noSpeakers;
    system.setDefaults();
    return result;
}

} // namespace SystemImport
