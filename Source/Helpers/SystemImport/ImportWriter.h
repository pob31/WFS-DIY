#pragma once

#include "ImportedSystem.h"
#include "../../Parameters/WFSParameterDefaults.h"
#include "../../Parameters/WFSParameterIDs.h"
#include "../../Parameters/WFSValueTreeState.h"

/** From an imported system to the outputs of the show. */
namespace SystemImport
{

struct PlannedOutput
{
    int id = 0;                 ///< of the Output it is
    juce::String name;
    int array = 0;
    Pose pose;                  ///< as it will be stored
    bool moved = false;         ///< further out than an output can be, and held at that limit
};

/** The ticked outputs in the order of the list, where the placement puts them. */
inline std::vector<PlannedOutput> planOutputs (const System& system, const Placement& placement)
{
    using namespace WFSParameterDefaults;
    const auto toMillimetre = [] (double metres) { return std::round (metres * 1000.0) / 1000.0; };

    std::vector<PlannedOutput> planned;
    for (const auto& g : system.groups)
        for (const auto& o : g.outputs)
        {
            if (! o.included)
                continue;
            PlannedOutput p;
            p.id = o.id;
            p.name = o.name;
            p.array = g.array;
            p.pose = placement.apply (poseIn (g, o));
            for (auto* v : { &p.pose.x, &p.pose.y, &p.pose.z })
            {
                const double held = juce::jlimit ((double) outputPositionMin, (double) outputPositionMax, toMillimetre (*v));
                p.moved = p.moved || std::abs (held - *v) > 0.01;
                *v = held;
            }
            p.pose.orientation = juce::jlimit (outputOrientationMin, outputOrientationMax, juce::roundToInt (p.pose.orientation));
            p.pose.pitch = juce::jlimit (outputPitchMin, outputPitchMax, juce::roundToInt (p.pose.pitch));
            planned.push_back (p);
        }
    return planned;
}

/** Name, array, position and aim of the outputs from a slot on; nothing else of
    theirs is touched. One undo step of the Outputs tab. The outputs have to be
    there: false, and nothing written, if there are not enough. */
inline bool writeOutputs (WFSValueTreeState& state, int firstSlot, const std::vector<PlannedOutput>& planned)
{
    if (planned.empty() || firstSlot < 0 || firstSlot + (int) planned.size() > state.getNumOutputChannels())
        return false;

    using namespace WFSParameterIDs;
    auto* um = state.getUndoManagerForDomain (UndoDomain::Output);
    um->beginNewTransaction ("Import speaker system");
    int slot = firstSlot;
    for (const auto& p : planned)
    {
        auto channel = state.getOutputChannelSection (slot);
        auto position = state.getOutputPositionSection (slot);
        ++slot;
        if (! channel.isValid() || ! position.isValid())
            continue;
        channel.setProperty (outputName, p.name, um);
        channel.setProperty (outputArray, p.array, um);
        position.setProperty (outputPositionX, static_cast<float> (p.pose.x), um);
        position.setProperty (outputPositionY, static_cast<float> (p.pose.y), um);
        position.setProperty (outputPositionZ, static_cast<float> (p.pose.z), um);
        position.setProperty (outputOrientation, juce::roundToInt (p.pose.orientation), um);
        position.setProperty (outputPitch, juce::roundToInt (p.pose.pitch), um);
    }
    um->beginNewTransaction();
    return true;
}

} // namespace SystemImport
