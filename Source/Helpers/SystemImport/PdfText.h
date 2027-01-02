#pragma once

#include <JuceHeader.h>
#include <algorithm>
#include <map>
#include <set>
#include <string_view>
#include <vector>

/** The text of a simple PDF, by page and line: the reports that programs write
    with a small library (Soundvision uses libHaru), where a text is stored as
    its characters. Not a PDF reader: a file whose fonts have a numbering of
    their own, whose objects are packed, or that is protected gives nothing, or
    nothing that makes sense. */
namespace SystemImport::PdfText
{

struct Cell
{
    double x = 0.0;
    juce::String text;
};
using Line = std::vector<Cell>;        ///< from left to right
using Page = std::vector<Line>;        ///< from top to bottom

inline bool looksLikePdf (const juce::MemoryBlock& file)
{
    return file.getSize() >= 8 && std::memcmp (file.getData(), "%PDF-", 5) == 0;
}

namespace Detail
{
    using View = std::string_view;
    constexpr View whitespace { " \t\r\n\f\0", 6 };

    struct Object
    {
        View dictionary, stream;
    };

    inline bool isDigit (char c)        { return c >= '0' && c <= '9'; }
    inline bool isSpace (char c)        { return whitespace.find (c) != View::npos; }
    inline bool endsAName (char c)      { return isSpace (c) || View ("/<>[](){}%").find (c) != View::npos; }

    /** What follows /Key in a dictionary, from its first character on. */
    inline View valueOf (View dictionary, View key)
    {
        for (size_t at = 0; (at = dictionary.find (key, at)) != View::npos; at += key.size())
        {
            const auto rest = dictionary.substr (at + key.size());
            if (! rest.empty() && ! endsAName (rest.front()))
                continue;
            const auto start = rest.find_first_not_of (whitespace);
            return start == View::npos ? View() : rest.substr (start);
        }
        return {};
    }

    inline bool valueIs (View dictionary, View key, View name)
    {
        const auto v = valueOf (dictionary, key);
        return v.substr (0, name.size()) == name && (v.size() == name.size() || endsAName (v[name.size()]));
    }

    /** "12 0 R" or "[12 0 R 14 0 R]": the numbers of the objects. */
    inline std::vector<int> references (View value)
    {
        const bool list = ! value.empty() && value.front() == '[';
        if (list)
            value = value.substr (1, value.find (']') == View::npos ? View::npos : value.find (']') - 1);
        std::vector<int> found, numbers;
        for (size_t at = 0; at < value.size();)
        {
            if (isSpace (value[at]))
                ++at;
            else if (isDigit (value[at]))
            {
                int n = 0;
                for (; at < value.size() && isDigit (value[at]); ++at)
                    n = juce::jmin (n * 10 + (value[at] - '0'), 99999999);
                numbers.push_back (n);
            }
            else if (value[at] == 'R' && numbers.size() >= 2)
            {
                found.push_back (numbers[numbers.size() - 2]);
                numbers.clear();
                ++at;
                if (! list)
                    break;
            }
            else
                break;
        }
        return found;
    }

    inline std::map<int, Object> objectsOf (View file)
    {
        std::map<int, Object> objects;
        for (size_t at = 0; (at = file.find (" obj", at)) != View::npos;)
        {
            const size_t body = at + 4;
            // "12 0 obj": the two numbers before it
            size_t p = at;
            while (p > 0 && isDigit (file[p - 1])) --p;
            const bool generation = p < at;
            size_t q = p;
            while (q > 0 && isSpace (file[q - 1])) --q;
            size_t n = q;
            int number = 0;
            while (n > 0 && isDigit (file[n - 1]) && q - n < 8) --n;
            for (size_t i = n; i < q; ++i)
                number = number * 10 + (file[i] - '0');
            at = body;
            if (! generation || n == q || q == p)
                continue;

            const auto end = file.find ("endobj", body);
            // Only up to there: to the end of the file for every object would take for ever
            const auto inside = file.substr (body, end == View::npos ? View::npos : end - body).find ("stream");
            Object o;
            if (inside != View::npos)
            {
                const auto stream = body + inside;
                o.dictionary = file.substr (body, stream - body);
                size_t start = stream + 6;
                if (start < file.size() && file[start] == '\r') ++start;
                if (start < file.size() && file[start] == '\n') ++start;
                const auto stop = file.find ("endstream", start);
                if (stop == View::npos)
                    break;
                o.stream = file.substr (start, stop - start);
                at = stop + 9;
            }
            else
            {
                if (end == View::npos)
                    break;
                o.dictionary = file.substr (body, end - body);
                at = end + 6;
            }
            objects[number] = o;        // a later one replaces it: that is how a PDF is changed
        }
        return objects;
    }

    inline std::string unpacked (const Object& o)
    {
        constexpr size_t largest = 8 * 1024 * 1024;
        const auto filter = valueOf (o.dictionary, "/Filter");
        if (filter.empty())
            return std::string (o.stream.substr (0, largest));
        if (filter.substr (0, 32).find ("/FlateDecode") == View::npos)
            return {};
        juce::MemoryInputStream packed (o.stream.data(), o.stream.size(), false);
        juce::GZIPDecompressorInputStream inflated (&packed, false, juce::GZIPDecompressorInputStream::zlibFormat);
        std::string text;
        std::vector<char> block (65536);
        for (int got; text.size() < largest && (got = inflated.read (block.data(), (int) block.size())) > 0;)
            text.append (block.data(), (size_t) got);
        return text;
    }

    struct Piece
    {
        double x = 0.0, y = 0.0;
        juce::String text;
    };

    /** Two bytes for a character in a <...>, one in a (...). */
    inline juce::String fromHex (View hex)
    {
        juce::String text;
        juce::juce_wchar unit = 0;
        int digits = 0;
        for (const char c : hex)
        {
            const int v = juce::CharacterFunctions::getHexDigitValue ((juce::juce_wchar) (unsigned char) c);
            if (v < 0)
                continue;
            unit = unit * 16 + (juce::juce_wchar) v;
            if (++digits == 4)
            {
                if (unit >= 32 && ! (unit >= 0xd800 && unit < 0xe000))
                    text += juce::String::charToString (unit);
                unit = 0;
                digits = 0;
            }
        }
        return text;
    }

    inline std::vector<Piece> piecesOf (View content)
    {
        std::vector<Piece> pieces;
        std::vector<double> numbers;
        double x = 0.0, y = 0.0;
        juce::String text;
        const auto number = [&numbers] (size_t fromEnd) { return numbers.size() >= fromEnd ? numbers[numbers.size() - fromEnd] : 0.0; };

        for (size_t at = 0; at < content.size();)
        {
            const char c = content[at];
            if (c == '<' && content.substr (at, 2) != "<<")
            {
                const auto end = content.find ('>', at);
                if (end == View::npos)
                    break;
                text += fromHex (content.substr (at + 1, end - at - 1));
                at = end + 1;
            }
            else if (c == '(')
            {
                int depth = 1;
                for (++at; at < content.size() && depth > 0; ++at)
                {
                    const char t = content[at];
                    if (t == '\\' && at + 1 < content.size())       { ++at; text += juce::String::charToString ((juce::juce_wchar) (unsigned char) content[at]); continue; }
                    depth += t == '(' ? 1 : t == ')' ? -1 : 0;
                    if (depth > 0)
                        text += juce::String::charToString ((juce::juce_wchar) (unsigned char) t);
                }
            }
            else if (isDigit (c) || c == '-' || c == '+' || c == '.')
            {
                const auto end = juce::jmin (content.find_first_not_of ("0123456789.+-", at), content.size());
                numbers.push_back (juce::String (content.data() + at, end - at).getDoubleValue());
                at = end;
            }
            else if (juce::CharacterFunctions::isLetter (c) || c == '\'' || c == '"')
            {
                size_t end = at + 1;
                while (end < content.size() && ! endsAName (content[end])) ++end;
                const auto op = content.substr (at, end - at);
                at = end;
                if (op == "BT")         { x = 0.0; y = 0.0; }
                else if (op == "Td" || op == "TD")  { x += number (2); y += number (1); }
                else if (op == "Tm")    { x = number (2); y = number (1); }
                else if ((op == "Tj" || op == "TJ" || op == "'" || op == "\"") && text.trim().isNotEmpty())
                    pieces.push_back ({ x, y, text.trim() });
                text.clear();
                numbers.clear();
            }
            else
                ++at;
        }
        return pieces;
    }

    inline Page linesOf (std::vector<Piece> pieces)
    {
        std::stable_sort (pieces.begin(), pieces.end(), [] (const Piece& a, const Piece& b) { return a.y > b.y; });
        Page page;
        double y = 0.0;
        for (auto& p : pieces)
        {
            if (page.empty() || y - p.y > 3.0)
            {
                page.push_back ({});
                y = p.y;
            }
            page.back().push_back ({ p.x, p.text });
        }
        for (auto& line : page)
            std::stable_sort (line.begin(), line.end(), [] (const Cell& a, const Cell& b) { return a.x < b.x; });
        return page;
    }
} // namespace Detail

inline std::vector<Page> read (const juce::MemoryBlock& file)
{
    using namespace Detail;
    constexpr size_t mostPages = 2000, largest = 64 * 1024 * 1024;
    if (file.getSize() > largest)
        return {};
    const auto objects = objectsOf ({ static_cast<const char*> (file.getData()), file.getSize() });

    std::vector<Page> pages;
    std::set<int> seen;
    const std::function<void (int)> visit = [&] (int id)
    {
        const auto it = objects.find (id);
        if (it == objects.end() || pages.size() >= mostPages || seen.size() > 2 * mostPages || ! seen.insert (id).second)
            return;
        const auto& dictionary = it->second.dictionary;
        if (valueIs (dictionary, "/Type", "/Pages"))
        {
            if (seen.size() < 500 || pages.size() > 0)      // a chain of groups without a page in it is no document
                for (const int kid : references (valueOf (dictionary, "/Kids")))
                    visit (kid);
        }
        else if (valueIs (dictionary, "/Type", "/Page"))
        {
            std::string content;
            for (const int part : references (valueOf (dictionary, "/Contents")))
                if (const auto stream = objects.find (part); stream != objects.end())
                    content += unpacked (stream->second) + "\n";
            pages.push_back (linesOf (piecesOf (content)));
        }
    };
    for (const auto& [id, object] : objects)
        if (valueIs (object.dictionary, "/Type", "/Pages") && valueOf (object.dictionary, "/Parent").empty())
            visit (id);
    return pages;
}

} // namespace SystemImport::PdfText
