#pragma once

#include "ArrayCalcReader.h"
#include "HolophonixReader.h"
#include "SoundvisionReader.h"

/**
    Loudspeaker systems of other makers, read into the outputs: d&b ArrayCalc
    projects, reports of L-Acoustics Soundvision, Holophonix presets.

    To add one: a reader that fills in a System, in the coordinates of WFS-DIY,
    and a line in readFile() that knows its files by their content. Extensions
    are only for the file dialog.
*/
namespace SystemImport
{

inline constexpr const char* fileWildcards = "*.dbpr;*.hol;*.pdf;*.xmlp";

inline ReadResult readData (const juce::MemoryBlock& data)
{
    if (looksLikeSqlite (data))
        return readArrayCalc (data);
    if (PdfText::looksLikePdf (data))
        return readSoundvisionReport (data);

    size_t at = 0;
    while (at < data.getSize() && (juce::CharacterFunctions::isWhitespace (data[at]) || (unsigned char) data[at] >= 0x80))
        ++at;       // and past a byte order mark
    if (at < data.getSize() && data[at] == '{')
        return readHolophonix (data);

    return { Problem::notRecognised, {} };
}

inline ReadResult readFile (const juce::File& file)
{
    constexpr juce::int64 largest = 512 * 1024 * 1024;      // projects are some 10 MB
    juce::MemoryBlock data;
    if (! file.existsAsFile() || file.getSize() > largest || ! file.loadFileAsData (data))
        return { Problem::cannotRead, {} };

    auto result = readData (data);
    // Encrypted, so there is nothing in it to know it by but the name
    if (result.problem == Problem::notRecognised && file.hasFileExtension ("xmlp;xmls;xmlc;xmlv"))
        result.problem = Problem::encryptedSoundvision;
    return result;
}

} // namespace SystemImport
