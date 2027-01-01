#pragma once

#include <JuceHeader.h>
#include "../WFSLogger.h"

/**
 * Utility for loading audio samples and managing the project samples/ folder.
 * Supports WAV, AIFF, FLAC, OGG formats via JUCE AudioFormatManager.
 */
class SamplerFileOps
{
public:
    static constexpr double maxSeconds = 1800.0;

    SamplerFileOps()
    {
        formatManager.registerBasicFormats();
    }

    /**
     * Load an audio file into a shared AudioBuffer.
     * Returns nullptr on failure.
     */
    std::shared_ptr<juce::AudioBuffer<float>> loadAudioFile (const juce::File& file,
                                                              double& outSampleRate,
                                                              int& outNumSamples)
    {
        outSampleRate = 0.0;
        outNumSamples = 0;

        if (! file.existsAsFile())
            return nullptr;

        std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor (file));
        if (reader == nullptr)
            return nullptr;

        auto numChannels = static_cast<int> (reader->numChannels);
        const auto length = reader->lengthInSamples;
        if (length <= 0 || numChannels <= 0)
            return nullptr;

        // It is held in memory whole. Half an hour is 350 MB at 48 kHz.
        if (static_cast<double> (length) > maxSeconds * reader->sampleRate)
        {
            WFSLogger::getInstance().logWarning ("Sampler: " + file.getFullPathName() + " is longer than "
                                                 + juce::String (juce::roundToInt (maxSeconds / 60.0)) + " minutes and was not loaded");
            return nullptr;
        }
        const auto numSamples = static_cast<int> (length);

        // Always store as mono (mix down if stereo+)
        auto buffer = std::make_shared<juce::AudioBuffer<float>> (1, numSamples);

        if (numChannels == 1)
        {
            reader->read (buffer.get(), 0, numSamples, 0, true, false);
        }
        else
        {
            // Mix to mono a part at a time: the file's channels are not kept
            constexpr int part = 65536;
            juce::AudioBuffer<float> temp (numChannels, juce::jmin (part, numSamples));
            auto* mono = buffer->getWritePointer (0);
            const float scale = 1.0f / static_cast<float> (numChannels);

            for (int start = 0; start < numSamples; start += part)
            {
                const int count = juce::jmin (part, numSamples - start);
                reader->read (&temp, 0, count, start, true, true);
                for (int s = 0; s < count; ++s)
                {
                    float sum = 0.0f;
                    for (int ch = 0; ch < numChannels; ++ch)
                        sum += temp.getSample (ch, s);
                    mono[start + s] = sum * scale;
                }
            }
        }

        outSampleRate  = reader->sampleRate;
        outNumSamples  = numSamples;
        return buffer;
    }

    /**
     * Copy an external file into a folder of the project: samples, impulse
     * responses, HRTF sets. Returns the file name within that folder, or an
     * empty string when it could not be copied. A file already in there, or one
     * of the same name and content, is used where it is; a name taken by
     * another file gets _1, _2 ... _999. Past that the
     * import fails: the loop used to stop on _999 and copy over it, replacing
     * a sample other cells play, and the copy's result was not checked
     * (re-audit F11).
     */
    static juce::String importSampleToProject (const juce::File& sourceFile,
                                               const juce::File& samplesFolder)
    {
        if (! sourceFile.existsAsFile() || ! samplesFolder.isDirectory())
            return {};

        if (sourceFile.getParentDirectory() == samplesFolder)
            return sourceFile.getFileName();

        auto destFile = samplesFolder.getChildFile (sourceFile.getFileName());
        for (int counter = 1; destFile.exists(); ++counter)
        {
            if (sourceFile.hasIdenticalContentTo (destFile))
                return destFile.getFileName();
            if (counter >= 1000)
                return {};
            destFile = samplesFolder.getChildFile (sourceFile.getFileNameWithoutExtension()
                                                   + "_" + juce::String (counter)
                                                   + sourceFile.getFileExtension());
        }

        // The size too: on Linux a copy onto a full disk reports success
        if (! sourceFile.copyFileTo (destFile) || destFile.getSize() != sourceFile.getSize())
        {
            destFile.deleteFile();
            return {};
        }

        return destFile.getFileName();
    }

    /**
     * Load a sample from the project samples/ folder by relative filename.
     */
    std::shared_ptr<juce::AudioBuffer<float>> loadFromProject (const juce::File& samplesFolder,
                                                                const juce::String& relativeFilePath,
                                                                double& outSampleRate,
                                                                int& outNumSamples)
    {
        if (relativeFilePath.isEmpty())
            return nullptr;

        // Imports made without a valid project folder store absolute paths —
        // load those directly so the sampler works in unsaved projects too.
        if (juce::File::isAbsolutePath (relativeFilePath))
            return loadAudioFile (juce::File (relativeFilePath), outSampleRate, outNumSamples);

        if (! samplesFolder.isDirectory())
            return nullptr;

        juce::File file = samplesFolder.getChildFile (relativeFilePath);
        return loadAudioFile (file, outSampleRate, outNumSamples);
    }

    /** Get supported file extensions as a wildcard pattern for file choosers */
    juce::String getWildcardFilter() const
    {
        return formatManager.getWildcardForAllFormats();
    }

private:
    juce::AudioFormatManager formatManager;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (SamplerFileOps)
};
