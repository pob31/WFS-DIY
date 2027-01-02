#pragma once

#include <JuceHeader.h>
#include "../Helpers/SystemImport/SystemImport.h"
#include "../../ThirdParty/sqlite/sqlite3.h"

/** Speaker systems of other makers: what the readers make of a file, and what the
    import window does with it. On files made here; WFS_TEST_SYSTEM_IMPORT=<file>
    also lists what a real one gives. What is written to the outputs is in
    MainComponent::runSystemImportSelfTest. */
namespace SystemImportSelfTest
{

using namespace SystemImport;
using Check = std::function<void (bool ok, const juce::String& what)>;
using Say = std::function<void (const juce::String& line)>;

//==============================================================================
/** "Main[1]: Cluster 1*8, Cluster 2*8 | Subs: Sub 1", unticked ones in brackets. */
inline juce::String outline (const System& s)
{
    juce::StringArray groups;
    for (const auto& g : s.groups)
    {
        juce::StringArray outputs;
        for (const auto& o : g.outputs)
        {
            auto text = o.name + (o.boxes.size() > 1 ? "*" + juce::String ((int) o.boxes.size()) : juce::String());
            outputs.add (o.included ? text : "(" + text + ")");
        }
        groups.add (g.name + (g.array > 0 ? "[" + juce::String (g.array) + "]" : juce::String()) + ": " + outputs.joinIntoString (", "));
    }
    return groups.joinIntoString (" | ");
}

inline juce::String text (const Pose& p)
{
    const auto n = [] (double v) { return juce::String (std::abs (v) < 0.005 ? 0.0 : v, 2); };
    return n (p.x) + " " + n (p.y) + " " + n (p.z) + " @ " + n (p.orientation) + " / " + n (p.pitch);
}

inline int idOf (const System& s, const juce::String& name)
{
    for (const auto& g : s.groups)
        if (g.name == name)
            return g.id;
    for (const auto& g : s.groups)
        for (const auto& o : g.outputs)
            if (o.name == name)
                return o.id;
    return 0;
}

inline Pose poseNamed (const System& s, const juce::String& name)
{
    for (const auto& g : s.groups)
        for (const auto& o : g.outputs)
            if (o.name == name)
                return poseOf (o);
    return {};
}

/** An ArrayCalc project with two flown arrays of four boxes, two front fills, a
    sub array of two stacks of two, and a speaker for the recording. */
inline juce::MemoryBlock makeProject (bool withDs100, bool withGroups, const juce::String& extraSql = {})
{
    juce::String sql = R"(
        CREATE TABLE ProjectInformation (ProjectName TEXT);
        INSERT INTO ProjectInformation VALUES ('{project}');
        CREATE TABLE SourceGroups (SourceGroupId INTEGER PRIMARY KEY, Type INTEGER, Name TEXT, OrderIndex INTEGER);
        INSERT INTO SourceGroups VALUES (1, 5, 'Unused channels', -1), (2, 1, 'Cluster 1', 1), (3, 1, 'Cluster 2', 2),
                                        (4, 2, 'Front Fill', 3), (5, 3, 'SUB array 1', 4), (6, 2, 'Rec', 5);
        CREATE TABLE Cabinets (CabinetId INTEGER PRIMARY KEY, SourceGroupId INTEGER, PositionIndex INTEGER, OrderIndex INTEGER,
                               OriginX REAL, OriginY REAL, OriginZ REAL, HorizontalAngle REAL, VerticalAngle REAL);
        CREATE TABLE CabinetsAdditionalData (CabinetId INTEGER PRIMARY KEY, Name TEXT);
        INSERT INTO Cabinets VALUES (1, 1, 1, 1, 0, 0, 0, 0, 0),
            (40, 4, 1, 1, 4.25, -5.6, 0.1, -21, 10), (41, 4, 2, 1, 4.25, 5.6, 0.1, 381, 10),
            (50, 5, 1, 1, 2, -1, 7.7, 0, 0), (51, 5, 1, 2, 1, -1, 8.1, 0, 0),
            (52, 5, 2, 1, 2, 1, 7.7, 0, 0), (53, 5, 2, 2, 1, 1, 8.1, 0, 0),
            (60, 6, 1, 1, 35, 9, 0, 180, 0);
    )";
    for (int array = 0; array < 2; ++array)
        for (int box = 0; box < 4; ++box)
            sql << "INSERT INTO Cabinets VALUES (" << (20 + 10 * array + box) << ", " << (2 + array) << ", " << (box + 2) << ", 1, 2.0, "
                << (array == 0 ? -3.2 : 3.2) << ", " << (7.0 - 0.2 * box) << ", " << (array == 0 ? 10 : -10) << ", " << (-4 * box) << ");"
                << "INSERT INTO CabinetsAdditionalData VALUES (" << (20 + 10 * array + box) << ", '" << (box < 2 ? "CCL8" : "CCL12") << "');";
    if (withDs100)
        sql << R"(
            CREATE TABLE Devices (DeviceId INTEGER PRIMARY KEY, Name TEXT, RemoteIdSubnet INTEGER, RemoteIdDevice INTEGER);
            INSERT INTO Devices VALUES (7, 'DS100-B', 14, 2), (9, 'DS100-A', 14, 1);
            CREATE TABLE MatrixOutputs (DeviceId INTEGER, MatrixOutput INTEGER, Name TEXT, CabinetId INTEGER, CenterOfAudioX REAL, CenterOfAudioY REAL,
                                        CenterOfAudioZ REAL, AimingAngleHorizontal REAL, AimingAngleVertical REAL);
            INSERT INTO MatrixOutputs VALUES (9, 1, 'Cluster 1 - 01', 22, 1.95, -3.2, 6.59, 10, -6), (9, 2, 'Cluster 2 - 02', 32, 1.95, 3.2, 6.59, -10, -6),
                (9, 3, NULL, 0, 0, 0, 0, 0, 0), (9, 4, 'SUB array 1 - 04', 53, 2, 0, 8.15, 0, 0),
                (7, 1, 'Front Fill 1 - 01', 40, 4.25, -5.6, 0.1, -21, 10), (7, 2, 'Front Fill 2 - 02', 41, 4.25, 5.6, 0.1, 21, 10),
                (7, 9, 'Cluster 1 - 09', 22, 1.95, -3.2, 6.59, 10, -6);
        )";
    sql = sql.replace ("{project}", juce::String::fromUTF8 ("Th\xc3\xa9\xc3\xa2tre"));
    if (withGroups)
        sql << "CREATE TABLE FunctionGroups (FunctionGroupId INTEGER PRIMARY KEY, Name TEXT, Mode INTEGER);"
               "INSERT INTO FunctionGroups VALUES (1, 'Main', 1);"
               "CREATE TABLE FunctionGroupsPatch (FunctionGroupId INTEGER, CabinetId INTEGER);"
               "INSERT INTO FunctionGroupsPatch SELECT 1, CabinetId FROM Cabinets WHERE SourceGroupId IN (2, 3);";
    sql << extraSql;

    juce::MemoryBlock file;
    sqlite3* db = nullptr;
    if (sqlite3_open (":memory:", &db) == SQLITE_OK && sqlite3_exec (db, sql.toRawUTF8(), nullptr, nullptr, nullptr) == SQLITE_OK)
    {
        sqlite3_int64 size = 0;
        if (auto* bytes = sqlite3_serialize (db, "main", &size, 0))
        {
            file.append (bytes, (size_t) size);
            sqlite3_free (bytes);
        }
    }
    sqlite3_close (db);
    return file;
}

inline juce::MemoryBlock bytesOf (const juce::String& s)   { return { s.toRawUTF8(), s.getNumBytesAsUTF8() }; }

//==============================================================================
inline void arrayCalc (const Check& check)
{
    const auto expect = [&check] (const juce::String& got, const juce::String& wanted, const juce::String& what)
    {
        check (got == wanted, got == wanted ? what : what + " - wanted \"" + wanted + "\", got \"" + got + "\"");
    };

    const auto project = makeProject (true, true);
    check (looksLikeSqlite (project), "A1: the test project is a database");
    auto r = readData (project);
    check (r.problem == Problem::none && r.system.format == "d&b ArrayCalc", "A2: it is read as an ArrayCalc project");
    expect (r.system.project, juce::String::fromUTF8 ("Th\xc3\xa9\xc3\xa2tre"), "A3: its name, accents included");
    expect (outline (r.system), "Main[1]: Cluster 1*4, Cluster 2*4 | SUB array 1: SUB array 1*4 | Front Fill[2]: Front Fill 1, Front Fill 2 | Rec: (Rec)",
            "A4: the DS100's outputs in its order, R1's groups, what it does not feed unticked, a second processor ignored");
    check (r.system.notFed == 1, "A5: and it is said that one is not fed");
    expect (text (poseNamed (r.system, "Cluster 1")), "-3.20 -1.95 6.59 @ 10.00 / -6.00", "A6: the DS100's own centre, in our axes");
    expect (text (poseNamed (r.system, "Front Fill 1")), "-5.60 -4.25 0.10 @ -21.00 / 10.00", "A7: house left is negative, outward on the left is negative");
    expect (r.system.groups[0].outputs[1].source, "DS100-A 2", "A8: where it was connected");
    expect (describeBoxes (r.system.groups[0].outputs[0]), juce::String::fromUTF8 ("4 \xc3\x97 CCL8, CCL12"), "A9: what hangs there");

    r = readData (makeProject (false, false));
    expect (outline (r.system), "Cluster[1]: Cluster 1*4, Cluster 2*4 | Front Fill[2]: Front Fill 1, Front Fill 2 | SUB array 1[3]: SUB array 1 1*2, SUB array 1 2*2 | Rec: Rec",
            "A10: without a DS100, arrays are one output each, points and subs one for each position");
    expect (text (poseNamed (r.system, "Cluster 1")), "-3.20 -2.00 6.60 @ 10.00 / -6.00", "A11: and an array is heard from its middle box");
    expect (text (poseNamed (r.system, "Front Fill 2")), "5.60 -4.25 0.10 @ 21.00 / 10.00", "A12: an angle past a full turn");

    auto cut = project;
    cut.setSize (project.getSize() / 2);
    const auto halved = readData (cut).problem;
    check (halved == Problem::damaged || halved == Problem::notRecognised || halved == Problem::none, "A13: half a file is survived");
    auto noise = project;
    juce::Random random (20270102);
    for (int round = 0; round < 200; ++round)
    {
        noise = project;
        for (int n = 0; n < 40; ++n)
            noise[100 + random.nextInt ((int) noise.getSize() - 100)] = (char) random.nextInt (256);
        readData (noise);
    }
    check (true, "A14: so are 200 damaged ones");
    auto wal = project;
    wal[18] = wal[19] = 2;
    check (readData (wal).problem == Problem::none, "A15: a project in write-ahead mode");
    check (readData (makeProject (false, false, "DROP TABLE Cabinets; CREATE VIEW Cabinets AS SELECT 1;")).problem == Problem::notRecognised,
           "A16: a view in place of the cabinets is not followed");
    check (readData (makeProject (false, false, "DELETE FROM Cabinets;")).problem == Problem::noSpeakers, "A17: no cabinets, no speakers");
}

inline void holophonix (const Check& check)
{
    const auto expect = [&check] (const juce::String& got, const juce::String& wanted, const juce::String& what)
    {
        check (got == wanted, got == wanted ? what : what + " - wanted \"" + wanted + "\", got \"" + got + "\"");
    };
    const juce::String preset = R"({ "hol": { "/preset/name": ["Ring"],
        "/speaker/1/name": ["Right"], "/speaker/1/azim": [90], "/speaker/1/elev": [0], "/speaker/1/dist": [5], "/speaker/1/routing/output/1/master": [4],
        "/speaker/2/name": ["Front"], "/speaker/2/azim": [0], "/speaker/2/elev": [45], "/speaker/2/dist": [10], "/speaker/2/routing/output/1/master": [1],
        "/speaker/3/name": ["Fill"], "/speaker/3/azim": [-90], "/speaker/3/elev": [0], "/speaker/3/dist": [2], "/speaker/3/routing/output/1/master": [2],
        "/speaker/3/view3D/autoOrientation": [false], "/speaker/3/view3D/pan": [-17], "/speaker/3/view3D/file3D": ["speaker/Holophonix/C 15.glb"],
        "/speaker/4/name": ["Top"], "/speaker/4/azim": [0], "/speaker/4/elev": [90], "/speaker/4/dist": [8], "/speaker/4/routing/output/1/master": [3],
        "/speaker/4/view3D/autoOrientation": [false], "/speaker/4/view3D/tilt": [90],
        "/speaker/9/name": ["Gone"],
        "/speakergroup/1/name": ["Ring"], "/speakergroup/1/soundElementsIds": ["speaker1", "speaker2"],
        "/speakergroup/2/name": ["Fills"], "/speakergroup/2/soundElementsIds": ["speaker3", "speaker9", "d2m1"],
        "/speakergroup/3/name": ["ALL"], "/speakergroup/3/soundElementsIds": ["speaker1", "speaker2", "speaker3", "speaker4"] }, "ae": [] })";

    const auto r = readData (bytesOf (preset));
    check (r.problem == Problem::none && r.system.format == "Holophonix" && r.system.project == "Ring", "H1: a preset is read");
    expect (outline (r.system), "Ring[1]: Front, Right | Fills: Fill | : Top", "H2: in the order of its outputs, in the smallest groups, without ALL and what is gone");
    expect (text (poseNamed (r.system, "Right")), "5.00 0.00 0.00 @ -90.00 / 0.00", "H3: azimuth 90 is on the right, and it faces the middle");
    expect (text (poseNamed (r.system, "Front")), "0.00 7.07 7.07 @ 0.00 / -45.00", "H4: azimuth 0 is upstage, and it looks down to the middle");
    expect (text (poseNamed (r.system, "Fill")), "-2.00 0.00 0.00 @ -17.00 / 0.00", "H5: turned by hand");
    expect (text (poseNamed (r.system, "Top")), "0.00 0.00 8.00 @ 0.00 / -90.00", "H6: tilted straight down");
    expect (r.system.groups[1].outputs[0].boxes[0].model, "C 15", "H7: the model its picture is of");

    check (readData (bytesOf (preset.dropLastCharacters (20))).problem == Problem::damaged, "H8: a preset that is cut off");
    check (readData (bytesOf ("{ \"hol\": {} }")).problem == Problem::noSpeakers, "H9: a preset without speakers");
    check (readData (bytesOf ("{ \"other\": 1 }")).problem == Problem::notRecognised, "H10: another JSON file");
    check (readData (bytesOf ("<xml/>")).problem == Problem::notRecognised, "H11: another file");
    check (readData ({}).problem == Problem::notRecognised, "H12: an empty file");
    check (readData (bytesOf ("{ \"hol\": " + juce::String::repeatedString ("[", 100000))).problem == Problem::damaged, "H13: a file that nests without end");
}

inline void editing (const Check& check)
{
    const auto expect = [&check] (const System& got, const juce::String& wanted, const juce::String& what)
    {
        const auto o = outline (got);
        check (o == wanted, o == wanted ? what : what + " - wanted \"" + wanted + "\", got \"" + o + "\"");
    };
    const auto start = readData (makeProject (true, true)).system;
    const auto id = [&start] (const char* name) { return idOf (start, name); };

    auto s = start;
    check (s.merge ({ id ("Main") }), "E1: a group merged");
    expect (s, "Main[1]: Main*8 | SUB array 1: SUB array 1*4 | Front Fill[2]: Front Fill 1, Front Fill 2 | Rec: (Rec)", "E2: is one output with the group's name");
    check (text (poseNamed (s, "Main")).startsWith ("0.00 -2.00 6.70 @ 0.00"), "E3: in the middle of them all: " + text (poseNamed (s, "Main")));
    check (s.split ({ idOf (s, "Main") }), "E4: and split again");
    expect (s, "Main[1]: Main 1*4, Main 2*4 | SUB array 1: SUB array 1*4 | Front Fill[2]: Front Fill 1, Front Fill 2 | Rec: (Rec)", "E5: gives the two arrays");
    check (s.split ({ idOf (s, "Main 1") }) && s.groups[0].outputs.size() == 5, "E6: an array split gives its boxes");

    s = start;
    s.split ({ id ("SUB array 1") });
    expect (s, "Main[1]: Cluster 1*4, Cluster 2*4 | SUB array 1: SUB array 1 1*2, SUB array 1 2*2 | Front Fill[2]: Front Fill 1, Front Fill 2 | Rec: (Rec)",
            "E7: a sub array split gives its positions");
    check (! s.split ({ id ("Front Fill") }), "E8: a single box does not split");
    check (! s.merge ({ id ("Cluster 1") }), "E9: one output does not merge");

    s = start;
    s.gather ({ id ("Cluster 2"), id ("Front Fill 1") });
    expect (s, "Main[1]: Cluster 1*4 | Cluster 2[3]: Cluster 2*4, Front Fill 1 | SUB array 1: SUB array 1*4 | Front Fill[2]: Front Fill 2 | Rec: (Rec)",
            "E10: gathered from two groups, with an array number of its own");
    s = start;
    s.gather ({ id ("Main"), id ("Front Fill") });
    expect (s, "Main[1]: Cluster 1*4, Cluster 2*4, Front Fill 1, Front Fill 2 | SUB array 1: SUB array 1*4 | Rec: (Rec)", "E11: a group that takes another in");
    check (! s.gather ({ id ("Main") }), "E12: a group is a group already");

    s = start;
    s.moveOutputs ({ id ("Front Fill 2") }, id ("Main"), id ("Cluster 1"));
    expect (s, "Main[1]: Front Fill 2, Cluster 1*4, Cluster 2*4 | SUB array 1: SUB array 1*4 | Front Fill[2]: Front Fill 1 | Rec: (Rec)", "E13: an output into another group");
    check (! s.moveOutputs ({ id ("Cluster 1") }, id ("Main"), id ("Cluster 1")), "E14: onto itself, nothing moves");
    s.moveOutputs ({ idOf (s, "Rec") }, id ("Main"), 0);
    check (s.groups.size() == 3, "E15: a group that is empty is gone");
    s = start;
    s.moveGroups ({ id ("Front Fill") }, id ("Main"));
    expect (s, "Front Fill[2]: Front Fill 1, Front Fill 2 | Main[1]: Cluster 1*4, Cluster 2*4 | SUB array 1: SUB array 1*4 | Rec: (Rec)", "E16: a group before another");
    s.moveGroups ({ id ("Front Fill") }, 0);
    check (s.groups.back().name == "Front Fill", "E17: and to the end");

    s = start;
    check (s.setIncluded ({ id ("Main") }, false) && s.countIncluded() == 3, "E18: a group left out");
    check (s.rename (id ("Main"), " Face ") && s.groups[0].name == "Face" && ! s.rename (id ("Main"), "  "), "E19: renamed, never to nothing");

    Placement p;
    p.mirrored = true;
    check (text (p.apply ({ 2.0, -3.0, 1.0, 30.0, -5.0 })) == "-2.00 -3.00 1.00 @ -30.00 / -5.00", "E20: mirrored");
    p = {};
    p.rotation = 90.0;
    p.z = 1.0;
    check (text (p.apply ({ 2.0, -3.0, 1.0, 30.0, -5.0 })) == "3.00 2.00 2.00 @ 120.00 / -5.00", "E21: turned, then lifted");
}

inline void run (const Check& check)
{
    arrayCalc (check);
    holophonix (check);
    editing (check);
}

/** What a real file gives, for the log. */
inline void list (const juce::File& file, const Say& say)
{
    const auto r = readFile (file);
    say (file.getFileName() + ": problem " + juce::String ((int) r.problem) + ", " + r.system.format + ", \"" + r.system.project + "\", "
         + juce::String (r.system.countIncluded()) + " outputs, " + juce::String (r.system.notFed) + " not fed");
    for (const auto& g : r.system.groups)
    {
        say ("  " + g.name + " -> array " + juce::String (g.array));
        for (const auto& o : g.outputs)
            say (juce::String (o.included ? "    [x] " : "    [ ] ") + o.name + " | " + describeBoxes (o) + " | " + o.source + " | " + text (poseOf (o))
                 + (o.given ? " | by its boxes " + text (commonPose (o.boxes)) : juce::String()));
    }
}

} // namespace SystemImportSelfTest
