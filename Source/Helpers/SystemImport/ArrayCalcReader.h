#pragma once

#include "ImportedSystem.h"

namespace SystemImport
{

/** A d&b ArrayCalc / R1 project (.dbpr), which is an SQLite database.

    With a DS100 in it, its matrix outputs are the outputs: each names one
    cabinet, and the cabinets that hang or stand with it play the same. Without
    one, every line array is an output, and every position of the point sources
    and of the sub arrays. R1's function groups are the groups where there are any.

    ArrayCalc counts X from the stage into the audience and Y to the right seen
    from the audience; a horizontal angle of 0 faces the audience and a positive
    one turns towards +Y; a vertical angle is positive upwards. */
ReadResult readArrayCalc (const juce::MemoryBlock& file);

inline bool looksLikeSqlite (const juce::MemoryBlock& file)
{
    return file.getSize() >= 512 && std::memcmp (file.getData(), "SQLite format 3", 16) == 0;
}

} // namespace SystemImport
