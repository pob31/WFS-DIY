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
        @param binauralFirst  first output of the headphones' pair, from 0; -1 for none */
    inline void growRows (juce::StringArray& rows, int numRows, int numHardwareOutputs, int binauralFirst)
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

        for (int r = rows.size(); r < numRows; ++r)
        {
            int column = sharedOffset && isFree (r + offset) ? r + offset : -1;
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
