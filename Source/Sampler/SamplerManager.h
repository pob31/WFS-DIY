#pragma once

#include <JuceHeader.h>
#include "SamplerEngine.h"
#include "SamplerFileOps.h"
#include "SamplerData.h"
#include "../Parameters/WFSParameterIDs.h"
#include "../Parameters/WFSParameterDefaults.h"
#include "../WFSLogger.h"

/**
 * Owns per-channel SamplerEngine instances.
 * Manages sample loading, engine lifecycle, and position override output.
 *
 * Thread safety:
 *   - Audio thread calls processChannel()
 *   - Message thread calls load/configure methods
 *   - BLOCKS/MIDI thread calls pushTouchEvent()
 */
class SamplerManager
{
public:
    SamplerManager() = default;

    //==========================================================================
    /** Prepare all engines for audio processing */
    void prepare (double sampleRate, int maxBlockSize, int newNumChannels)
    {
        currentSampleRate = sampleRate;
        currentBlockSize = maxBlockSize;

        WFSLogger::getInstance().logInfo ("Sampler: prepared " + juce::String (newNumChannels)
                                          + " engines @ " + juce::String (sampleRate, 0) + " Hz");

        setNumChannels (newNumChannels);
        for (auto& engine : engines)
            if (engine != nullptr)
                engine->prepare (sampleRate, maxBlockSize);
    }

    /** One engine per input: for a channel added or removed while the device
        runs. The audio thread must be kept out. The Lightpad's thread is not:
        an engine, once made, stays where it is, and one past the count idles. */
    void setNumChannels (int newNumChannels)
    {
        const int n = juce::jlimit (0, WFSParameterDefaults::maxInputChannels, newNumChannels);
        for (int ch = 0; ch < WFSParameterDefaults::maxInputChannels; ++ch)
        {
            auto& engine = engines[static_cast<size_t> (ch)];
            if (ch < n && engine == nullptr)
            {
                engine = std::make_unique<SamplerEngine>();
                engine->prepare (currentSampleRate, currentBlockSize);
            }
            else if (ch >= n && engine != nullptr)
                engine->active = false;
        }
        numChannels.store (n, std::memory_order_release);
    }

    /** Reset all engines */
    void reset()
    {
        for (auto& engine : engines)
            if (engine != nullptr)
                engine->reset();
    }

    //==========================================================================
    /**
     * Process a single channel's audio. Overwrites the buffer data for this channel.
     * Called from the audio thread ONLY.
     *
     * @param channelIndex  WFS input channel index (0-based)
     * @param buffer        The main audio buffer
     * @param startSample   Start offset in buffer
     * @param numSamples    Number of samples to process
     */
    void processChannel (int channelIndex, juce::AudioBuffer<float>& buffer,
                         int startSample, int numSamples)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return;

        if (! engines[idx]->active)
            return;

        float* data = buffer.getWritePointer (channelIndex, startSample);
        engines[idx]->processBlock (data, numSamples);
    }

    //==========================================================================
    /** Set whether sampler is active for a given channel */
    void setChannelActive (int channelIndex, bool active)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
        {
            if (active)
                WFSLogger::getInstance().logWarning ("Sampler: cannot activate input "
                    + juce::String (channelIndex + 1) + " - only "
                    + juce::String (getNumChannels()) + " engines prepared");
            return;
        }

        auto& engine = *engines[idx];
        if (engine.active != active)
        {
            WFSLogger::getInstance().logInfo ("Sampler: input " + juce::String (channelIndex + 1)
                                              + (active ? " activated" : " deactivated"));
            if (active)
                engine.requestReset();
        }
        engine.active = active;
    }

    /** Check if sampler is active for a given channel */
    bool isChannelActive (int channelIndex) const
    {
        auto idx = static_cast<size_t> (channelIndex);
        return has (idx) && engines[idx]->active;
    }

    //==========================================================================
    /** Load cell data for a channel from ValueTree */
    void loadChannelCells (int channelIndex, const juce::ValueTree& samplerNode,
                           const juce::File& samplesFolder = {})
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return;

        std::vector<SamplerData::SampleCell> cells;
        cells.resize (WFSParameterDefaults::samplerGridCells);

        int cellsWithFile = 0, cellsLoaded = 0;

        for (int i = 0; i < samplerNode.getNumChildren(); ++i)
        {
            auto child = samplerNode.getChild (i);
            if (child.hasType (WFSParameterIDs::SamplerCell))
            {
                int id = child.getProperty ("id", -1);
                if (id >= 0 && id < WFSParameterDefaults::samplerGridCells)
                {
                    auto& cell = cells[static_cast<size_t> (id)];
                    cell.loadFromValueTree (child);

                    // Load audio data (absolute paths load without a samples folder)
                    if (! cell.relativeFilePath.isEmpty())
                    {
                        ++cellsWithFile;
                        loadAudio (samplesFolder, cell);

                        if (cell.audioBuffer != nullptr)
                            ++cellsLoaded;
                        else
                            WFSLogger::getInstance().logWarning ("Sampler: input "
                                + juce::String (channelIndex + 1) + " cell " + juce::String (id)
                                + " failed to load \"" + cell.relativeFilePath + "\" (samples folder: "
                                + (samplesFolder.isDirectory() ? samplesFolder.getFullPathName()
                                                               : juce::String ("<none>")) + ")");
                    }
                }
            }
        }

        if (cellsWithFile > 0)
            WFSLogger::getInstance().logInfo ("Sampler: input " + juce::String (channelIndex + 1)
                                              + " loaded audio for " + juce::String (cellsLoaded)
                                              + "/" + juce::String (cellsWithFile) + " cells");

        engines[idx]->loadCells (cells);

        // What no cell plays any more
        for (auto it = loadedFiles.begin(); it != loadedFiles.end();)
            it = it->second.audio.expired() ? loadedFiles.erase (it) : std::next (it);
    }

    /** Hand a channel's engine the numbers of its cells after an edit, on every
        step of a drag: loadChannelCells reads the audio files again. */
    void updateCellValues (int channelIndex, const juce::ValueTree& samplerNode)
    {
        const auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return;

        std::vector<SamplerData::SampleCell> cells (static_cast<size_t> (WFSParameterDefaults::samplerGridCells));
        for (const auto& child : samplerNode)
            if (child.hasType (WFSParameterIDs::SamplerCell))
                if (const int id = child.getProperty ("id", -1); juce::isPositiveAndBelow (id, WFSParameterDefaults::samplerGridCells))
                    cells[static_cast<size_t> (id)].loadFromValueTree (child);
        engines[idx]->updateCellValues (cells);
    }

    /** Load a set by index from the sampler ValueTree for a channel */
    void loadChannelSetFromTree (int channelIndex, const juce::ValueTree& samplerNode, int setIndex)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return;

        int setCount = 0;
        for (int i = 0; i < samplerNode.getNumChildren(); ++i)
        {
            auto child = samplerNode.getChild (i);
            if (child.hasType (WFSParameterIDs::SamplerSet))
            {
                if (setCount == setIndex)
                {
                    SamplerData::SamplerSet set;
                    set.loadFromValueTree (child);
                    WFSLogger::getInstance().logInfo ("Sampler: input " + juce::String (channelIndex + 1)
                                                      + " active set " + juce::String (setIndex)
                                                      + " (\"" + set.name + "\") has "
                                                      + juce::String ((int) set.cellIndices.size()) + " cells");
                    engines[idx]->loadSet (set);
                    return;
                }
                ++setCount;
            }
        }

        WFSLogger::getInstance().logWarning ("Sampler: input " + juce::String (channelIndex + 1)
                                             + " has no set at index " + juce::String (setIndex)
                                             + " - remote/Lightpad triggers will do nothing");
    }

    /** Load a set configuration for a channel */
    void loadChannelSet (int channelIndex, const SamplerData::SamplerSet& set)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return;

        engines[idx]->loadSet (set);
    }

    //==========================================================================
    /** Whether the audio callback runs the engines: processing or the headphones
        are on. While it does not, a pad or a preview would wait in the queue and
        play on the PA at the next start, and a note under way would go on from
        where it stopped. So nothing is taken meanwhile, and what is there ends.
        Message thread. */
    void setHeard (bool shouldBeHeard)
    {
        if (heard.exchange (shouldBeHeard) == shouldBeHeard || shouldBeHeard)
            return;
        for (int ch = 0; ch < getNumChannels(); ++ch)
            engines[static_cast<size_t> (ch)]->requestReset();
    }

    bool isHeard() const noexcept { return heard.load(); }

    //==========================================================================
    /** Trigger the next cell from the active set for a channel (message thread) */
    bool triggerNextCell (int channelIndex, float pressure)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx) || ! isHeard())
            return false;

        int cellIdx = engines[idx]->getNextCellFromSet();
        if (cellIdx < 0)
        {
            WFSLogger::getInstance().logWarning ("Sampler: trigger on input "
                + juce::String (channelIndex + 1) + " ignored - active set has no cells");
            return false;
        }

        SamplerEngine::TouchEvent event;
        event.type = SamplerEngine::TouchEvent::NoteOn;
        event.cellIndex = cellIdx;
        event.pressure = pressure;
        return engines[idx]->pushEvent (event);
    }

    /** Send a NoteOff to a channel's engine */
    bool releaseChannel (int channelIndex)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx) || ! isHeard())
            return false;

        // The engine clears the position override itself when the note's
        // fade-out ends (re-audit F4). Clearing it here, on the message
        // thread, raced the audio thread, and a tap shorter than one block
        // was cleared before its NoteOn was even drained - which then set it
        // again for good.
        SamplerEngine::TouchEvent event;
        event.type = SamplerEngine::TouchEvent::NoteOff;
        return engines[idx]->pushEvent (event);
    }

    /** Push a touch event for a channel (called from BLOCKS/MIDI thread) */
    bool pushTouchEvent (int channelIndex, const SamplerEngine::TouchEvent& event)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx) || ! isHeard())
            return false;

        return engines[idx]->pushEvent (event);
    }

    /** Update XY position delta for a channel (from Lightpad/remote movement,
        pre-scaled). Queued for the audio thread, which owns the accumulator. */
    void updatePosition (int channelIndex, float scaledDx, float scaledDy)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (has (idx) && isHeard())
        {
            SamplerEngine::TouchEvent event;
            event.type = SamplerEngine::TouchEvent::XYMove;
            event.deltaX = scaledDx;
            event.deltaY = scaledDy;
            engines[idx]->pushEvent (event);
        }
    }

    //==========================================================================
    /** Get position override for a channel (called from 50Hz message-thread timer) */
    bool getPositionOverride (int channelIndex, float& outX, float& outY, float& outZ) const
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return false;

        // A deactivated channel is no longer processed, so its engine never
        // ends the note: its override must not hold the input.
        if (! engines[idx]->active || ! isHeard())
            return false;

        if (! engines[idx]->hasPositionOverride())
            return false;

        outX = engines[idx]->getPositionX();
        outY = engines[idx]->getPositionY();
        outZ = engines[idx]->getPositionZ();
        return true;
    }

    /** Check if a channel's engine is currently playing audio. An inactive
        channel plays nothing, whatever its idle engine still holds. */
    bool isChannelPlaying (int channelIndex) const
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx) || ! isChannelActive (channelIndex) || ! isHeard())
            return false;
        return engines[idx]->isPlaying();
    }

    /** Get the cell index currently being played on a channel (-1 if none) */
    int getPlayingCellIndex (int channelIndex) const
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return -1;
        return isChannelPlaying (channelIndex) ? engines[idx]->getCurrentCellIndex() : -1;
    }

    /** Check if any channel has an active sampler */
    bool hasAnyActiveChannel() const
    {
        for (int ch = 0; ch < getNumChannels(); ++ch)
            if (engines[static_cast<size_t> (ch)]->active)
                return true;
        return false;
    }

    /** Get number of configured channels */
    int getNumChannels() const { return numChannels.load (std::memory_order_acquire); }

    /** Access file ops for import dialogs */
    SamplerFileOps& getFileOps() { return fileOps; }

    /** Get engine for a channel (for direct access, e.g., isPlaying check) */
    SamplerEngine* getEngine (int channelIndex)
    {
        auto idx = static_cast<size_t> (channelIndex);
        if (! has (idx))
            return nullptr;
        return engines[idx].get();
    }

private:
    /** A file already in memory is not read again: every recall of a snapshot
        and every step of a set's level fader come through loadChannelCells. */
    struct LoadedFile
    {
        juce::int64 size = 0;
        juce::Time modified;
        std::weak_ptr<juce::AudioBuffer<float>> audio;      // the engines own it: they free it off the audio thread
        double sampleRate = 0.0;
        int numSamples = 0;
    };
    std::map<juce::String, LoadedFile> loadedFiles;

    void loadAudio (const juce::File& samplesFolder, SamplerData::SampleCell& cell)
    {
        const auto file = juce::File::isAbsolutePath (cell.relativeFilePath) ? juce::File (cell.relativeFilePath)
                                                                             : samplesFolder.getChildFile (cell.relativeFilePath);
        const auto size = file.getSize();
        const auto modified = file.getLastModificationTime();
        auto& known = loadedFiles[file.getFullPathName()];
        auto audio = known.audio.lock();
        if (audio == nullptr || known.size != size || known.modified != modified)
        {
            known = { size, modified, {}, 0.0, 0 };
            audio = fileOps.loadFromProject (samplesFolder, cell.relativeFilePath, known.sampleRate, known.numSamples);
            known.audio = audio;
        }
        cell.audioBuffer = audio;
        cell.sampleRate = known.sampleRate;
        cell.numSamples = known.numSamples;
    }

    std::atomic<bool> heard { true };
    double currentSampleRate = 44100.0;
    int currentBlockSize = 512;

    bool has (size_t idx) const noexcept { return idx < static_cast<size_t> (getNumChannels()); }

    std::array<std::unique_ptr<SamplerEngine>, WFSParameterDefaults::maxInputChannels> engines;
    std::atomic<int> numChannels { 0 };

    SamplerFileOps fileOps;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SamplerManager)
};
