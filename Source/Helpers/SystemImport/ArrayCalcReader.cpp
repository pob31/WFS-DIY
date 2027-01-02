#include "ArrayCalcReader.h"
#include "../../../ThirdParty/sqlite/sqlite3.h"

#include <map>
#include <set>

namespace SystemImport
{
namespace
{

/** A database in memory, read only. The file may come from anywhere: a query
    that does not end is stopped, and nothing in the file is trusted to run. */
class Database
{
public:
    explicit Database (const juce::MemoryBlock& file) : bytes (file)
    {
        auto* data = static_cast<unsigned char*> (bytes.getData());
        // A project kept in write-ahead mode cannot be opened from memory; read
        // as the plain kind, it is what was last written into the file itself
        // (sqlite.org/c3ref/deserialize.html).
        if (data[18] == 2) data[18] = 1;
        if (data[19] == 2) data[19] = 1;

        if (sqlite3_open_v2 (":memory:", &db, SQLITE_OPEN_READWRITE, nullptr) != SQLITE_OK)
            return;
        sqlite3_db_config (db, SQLITE_DBCONFIG_DEFENSIVE, 1, nullptr);
        sqlite3_db_config (db, SQLITE_DBCONFIG_ENABLE_VIEW, 0, nullptr);
        sqlite3_db_config (db, SQLITE_DBCONFIG_ENABLE_TRIGGER, 0, nullptr);
        sqlite3_progress_handler (db, 1000, [] (void* self) { return ++static_cast<Database*> (self)->steps > mostSteps ? 1 : 0; }, this);

        const auto size = static_cast<sqlite3_int64> (bytes.getSize());
        open = sqlite3_deserialize (db, "main", data, size, size, SQLITE_DESERIALIZE_READONLY) == SQLITE_OK;
    }

    ~Database()     { sqlite3_close (db); }

    struct Row
    {
        sqlite3_stmt* statement;
        int integer (int column) const          { return sqlite3_column_int (statement, column); }
        double number (int column) const
        {
            const double v = sqlite3_column_double (statement, column);
            return std::isfinite (v) ? v : 0.0;
        }
        juce::String text (int column) const
        {
            const auto* t = reinterpret_cast<const char*> (sqlite3_column_text (statement, column));
            const int length = sqlite3_column_bytes (statement, column);
            return t == nullptr ? juce::String() : juce::String::fromUTF8 (t, juce::jmin (length, 256)).trim();
        }
    };

    /** Calls back for every row. False if the table or a column is not there, or
        the file ends in the middle of it. */
    bool read (const char* sql, const std::function<void (const Row&)>& onRow)
    {
        if (! open)
            return false;
        sqlite3_stmt* statement = nullptr;
        if (sqlite3_prepare_v2 (db, sql, -1, &statement, nullptr) != SQLITE_OK)
            return false;
        int result = SQLITE_ROW, rows = 0;
        while ((result = sqlite3_step (statement)) == SQLITE_ROW && ++rows <= mostRows)
            onRow ({ statement });
        sqlite3_finalize (statement);
        return result == SQLITE_DONE;
    }

    bool hasTable (const char* name)
    {
        bool found = false;
        read ("SELECT name FROM sqlite_master WHERE type = 'table'", [&] (const Row& r) { found = found || r.text (0) == name; });
        return found;
    }

private:
    static constexpr int mostRows = 20000;
    static constexpr int mostSteps = 200000;    // of 1000 instructions each

    juce::MemoryBlock bytes;        // the database lives in it, so it goes last
    sqlite3* db = nullptr;
    bool open = false;
    int steps = 0;
};

//==============================================================================
enum class Kind { pointSources, lineArray, subArray };

struct Cabinet
{
    int id = 0, sourceGroup = 0;
    Box box;
};

struct SourceGroup
{
    Kind kind = Kind::pointSources;
    juce::String name;
    std::vector<Cabinet> cabinets;
};

struct Feed                         // one DS100 output
{
    int cabinet = 0, number = 0;
    juce::String name, device;
    Pose pose;
};

Pose fromArrayCalc (double x, double y, double z, double horizontal, double vertical)
{
    return { y, -x, z, wrapDegrees (horizontal), juce::jlimit (-90.0, 90.0, wrapDegrees (vertical)) };
}

double distance (const Pose& a, const Pose& b)
{
    return std::hypot (a.x - b.x, std::hypot (a.y - b.y, a.z - b.z));
}

/** The DS100 names its outputs "Front Fill 1 - 39", after the output's number. */
juce::String withoutNumber (const juce::String& name, int number)
{
    const auto head = name.upToLastOccurrenceOf ("-", false, false).trim();
    const auto tail = name.fromLastOccurrenceOf ("-", false, false).trim();
    return head.isNotEmpty() && tail.containsOnly ("0123456789") && tail.getIntValue() == number ? head : name;
}

} // namespace

//==============================================================================
ReadResult readArrayCalc (const juce::MemoryBlock& file)
{
    ReadResult result;
    Database db (file);
    if (! db.hasTable ("Cabinets") || ! db.hasTable ("SourceGroups"))
    {
        result.problem = Problem::notRecognised;
        return result;
    }

    result.system.format = "d&b ArrayCalc";
    db.read ("SELECT ProjectName FROM ProjectInformation", [&] (const auto& r) { result.system.project = r.text (0); });

    //==========================================================================
    std::map<int, SourceGroup> sourceGroups;
    std::vector<int> groupOrder;
    bool whole = db.read ("SELECT SourceGroupId, Type, Name FROM SourceGroups ORDER BY OrderIndex, SourceGroupId", [&] (const auto& r)
    {
        enum { line = 1, points = 2, subs = 3, unused = 5 };
        const int type = r.integer (1);
        if (type == unused)
            return;         // the amplifier channels nothing is connected to
        SourceGroup g;
        g.kind = type == line ? Kind::lineArray : type == subs ? Kind::subArray : Kind::pointSources;
        g.name = r.text (2);
        if (g.name.isEmpty())
            g.name = juce::String (r.integer (0));
        if (sourceGroups.emplace (r.integer (0), g).second)
            groupOrder.push_back (r.integer (0));
    });

    std::map<int, juce::String> models;     // their own table since some version
    db.read ("SELECT CabinetId, Name FROM CabinetsAdditionalData", [&] (const auto& r) { models[r.integer (0)] = r.text (1); });

    std::map<int, int> sourceGroupOf;
    whole = db.read ("SELECT CabinetId, SourceGroupId, PositionIndex, OriginX, OriginY, OriginZ, HorizontalAngle, VerticalAngle "
                     "FROM Cabinets ORDER BY SourceGroupId, PositionIndex, OrderIndex, CabinetId", [&] (const auto& r)
    {
        const auto group = sourceGroups.find (r.integer (1));
        if (group == sourceGroups.end())
            return;
        Cabinet c;
        c.id = r.integer (0);
        c.sourceGroup = r.integer (1);
        c.box.model = models[c.id];
        c.box.place = r.integer (2);
        c.box.pose = fromArrayCalc (r.number (3), r.number (4), r.number (5), r.number (6), r.number (7));
        group->second.cabinets.push_back (c);
        sourceGroupOf[c.id] = c.sourceGroup;
    }) && whole;

    if (! whole)
    {
        result.problem = Problem::damaged;
        return result;
    }

    //==========================================================================
    // R1's groups: "Main", "Frontfills", "Surround". A cabinet may be in several.
    std::map<int, juce::String> functionGroupOf;
    db.read ("SELECT p.CabinetId, g.Name FROM FunctionGroupsPatch p JOIN FunctionGroups g ON g.FunctionGroupId = p.FunctionGroupId "
             "ORDER BY g.FunctionGroupId", [&] (const auto& r)
    {
        if (r.text (1).isNotEmpty())
            functionGroupOf.emplace (r.integer (0), r.text (1));
    });

    std::vector<Feed> feeds;
    std::set<int> fed;
    db.read ("SELECT m.CabinetId, m.MatrixOutput, m.Name, d.Name, m.CenterOfAudioX, m.CenterOfAudioY, m.CenterOfAudioZ, "
             "m.AimingAngleHorizontal, m.AimingAngleVertical FROM MatrixOutputs m LEFT JOIN Devices d ON d.DeviceId = m.DeviceId "
             "WHERE m.CabinetId > 0 ORDER BY d.RemoteIdSubnet, d.RemoteIdDevice, m.DeviceId, m.MatrixOutput", [&] (const auto& r)
    {
        Feed f;
        f.cabinet = r.integer (0);
        f.number = r.integer (1);
        f.name = withoutNumber (r.text (2), f.number);
        f.device = r.text (3);
        f.pose = fromArrayCalc (r.number (4), r.number (5), r.number (6), r.number (7), r.number (8));
        // The same speakers on a second matrix output (a redundant or a second
        // processor) are still the same speakers
        if (sourceGroupOf.count (f.cabinet) != 0 && fed.insert (f.cabinet).second)
            feeds.push_back (f);
    });

    // Without them, line arrays that are only told apart by a number ("Cluster 1",
    // "Cluster 2") belong together
    const auto stem = [] (const juce::String& name) { return name.trimCharactersAtEnd ("0123456789 -_#"); };
    std::map<juce::String, int> arraysNamed;
    for (const auto& [id, g] : sourceGroups)
        if (g.kind == Kind::lineArray)
            ++arraysNamed[stem (g.name)];

    auto& system = result.system;
    const auto add = [&] (Output output, const Cabinet& reference)
    {
        const auto function = functionGroupOf.find (reference.id);
        const auto& source = sourceGroups[reference.sourceGroup];
        auto name = function != functionGroupOf.end() ? function->second : source.name;
        if (function == functionGroupOf.end() && source.kind == Kind::lineArray && stem (name).isNotEmpty() && arraysNamed[stem (name)] > 1)
            name = stem (name);
        output.id = system.newId();
        system.groupNamed (name).outputs.push_back (std::move (output));
    };

    //==========================================================================
    // What the DS100 feeds, in the order of its outputs
    std::set<int> taken;
    for (const auto& feed : feeds)
    {
        const auto& source = sourceGroups[sourceGroupOf[feed.cabinet]];
        const auto reference = *std::find_if (source.cabinets.begin(), source.cabinets.end(), [&] (const Cabinet& c) { return c.id == feed.cabinet; });

        std::vector<const Feed*> sameSource;
        for (const auto& other : feeds)
            if (sourceGroupOf[other.cabinet] == reference.sourceGroup)
                sameSource.push_back (&other);

        Output output;
        for (const auto& c : source.cabinets)
        {
            bool plays = c.id == feed.cabinet;
            if (! plays && fed.count (c.id) == 0)
            {
                if (source.kind == Kind::pointSources)
                    plays = c.box.place == reference.box.place;
                else
                {
                    // All of the array, or its part when it has several outputs
                    const Feed* nearest = nullptr;
                    double least = 0.0;
                    for (const auto* other : sameSource)
                        if (const double d = distance (other->pose, c.box.pose); nearest == nullptr || d < least)
                        {
                            nearest = other;
                            least = d;
                        }
                    plays = nearest == &feed;
                }
            }
            if (plays && taken.insert (c.id).second)
                output.boxes.push_back (c.box);
        }
        if (output.boxes.empty())
            continue;

        output.name = feed.name.isNotEmpty() ? feed.name : source.name;
        output.source = (feed.device + " " + juce::String (feed.number)).trim();
        output.given = feed.pose;
        add (std::move (output), reference);
    }

    //==========================================================================
    // The rest: everything when there is no DS100, otherwise what it does not feed
    for (const int id : groupOrder)
    {
        const auto& source = sourceGroups[id];
        std::vector<std::vector<Cabinet>> parts;
        for (const auto& c : source.cabinets)
        {
            if (taken.count (c.id) != 0)
                continue;
            const bool together = ! parts.empty() && (source.kind == Kind::lineArray || parts.back().front().box.place == c.box.place);
            if (! together)
                parts.push_back ({});
            parts.back().push_back (c);
        }
        for (size_t i = 0; i < parts.size(); ++i)
        {
            Output output;
            output.name = source.name + (parts.size() > 1 ? " " + juce::String ((int) i + 1) : juce::String());
            output.included = feeds.empty();
            system.notFed += output.included ? 0 : 1;
            for (const auto& c : parts[i])
                output.boxes.push_back (c.box);
            add (std::move (output), parts[i].front());
        }
    }

    if (system.groups.empty())
        result.problem = Problem::noSpeakers;
    system.numberArrays();
    return result;
}

} // namespace SystemImport
