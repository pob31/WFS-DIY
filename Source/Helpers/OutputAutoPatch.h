#pragma once

#include <JuceHeader.h>
#include <set>
#include <vector>

/** Patching of outputs added to a show whose patch window is not open. The same
    rule as the patch matrix (spatcore PatchMatrixComponent): follow the offset the
    existing rows share, otherwise take the next free hardware output. A new
    speaker is never put on an output that is taken - the feeds would be summed
    there - nor on the headphones' pair; with none free it stays unpatched. */
namespace OutputAutoPatch
{
    /** Append rows (comma-separated 0/1 per hardware output) up to numRows.
        @param numHardwareOutputs  the columns of the patch, 64 at least, whatever the interface has
        @param binauralFirst  first output of the headphones' pair, from 0; -1 for none
        @param openOutputs    outputs of the interface that is open, 0 when none is:
                              one of those that is free goes before one the
                              interface has not got. Not when the show already
                              uses outputs it has not got: on a laptop a show is
                              prepared for an interface with more, and the offset
                              of its speakers says where the next one is. */
    inline void growRows (juce::StringArray& rows, int numRows, int numHardwareOutputs, int binauralFirst, int openOutputs = 0)
    {
        std::vector<std::pair<int, int>> patched;   // row, column
        std::set<int> taken;
        for (int r = 0; r < rows.size(); ++r)
        {
            const auto cells = juce::StringArray::fromTokens (rows[r], ",", "");
            for (int c = 0; c < cells.size(); ++c)
                if (cells[c].getIntValue() != 0)
                {
                    patched.emplace_back (r, c);
                    taken.insert (c);
                }
        }

        const int offset = patched.empty() ? 0 : patched.front().second - patched.front().first;
        const bool sharedOffset = std::all_of (patched.begin(), patched.end(),
                                               [offset] (const auto& p) { return p.second - p.first == offset; });
        int last = taken.empty() ? -1 : *taken.rbegin();

        if (binauralFirst >= 0)
        {
            taken.insert (binauralFirst);
            taken.insert (binauralFirst + 1);
        }

        const auto isFree = [&] (int c) { return juce::isPositiveAndBelow (c, numHardwareOutputs) && taken.count (c) == 0; };

        const int open = last < openOutputs ? juce::jmin (openOutputs, numHardwareOutputs) : 0;

        for (int r = rows.size(); r < numRows; ++r)
        {
            int column = sharedOffset && isFree (r + offset) ? r + offset : -1;
            if (open > 0 && (column < 0 || column >= open))
                for (int i = 1; i <= open; ++i)
                    if (const int candidate = (juce::jmin (last, open - 1) + i) % open; isFree (candidate))
                    {
                        column = candidate;
                        break;
                    }
            for (int i = 1; column < 0 && i <= numHardwareOutputs; ++i)
                if (const int candidate = (last + i) % numHardwareOutputs; isFree (candidate))
                    column = candidate;

            juce::StringArray cells;
            for (int c = 0; c < numHardwareOutputs; ++c)
                cells.add (c == column ? "1" : "0");
            rows.add (cells.joinIntoString (","));

            if (column >= 0)
            {
                taken.insert (column);
                last = juce::jmax (last, column);
            }
        }
    }
}
