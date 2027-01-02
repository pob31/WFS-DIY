#pragma once

#include <JuceHeader.h>

/** Two audio interfaces that do not exist, for WFS_TEST_DEVICE_LOSS: one that
    can be taken away, refuse to open or stop asking for sound, and one the
    system falls back to. And a microphone, which is an input only. They play
    when pump() is called, on the caller's thread, and never by themselves. */
class FakeAudioDevices : public juce::AudioIODeviceType
{
public:
    static constexpr const char* typeName = "Self-test";
    static constexpr const char* show = "Show interface";
    static constexpr const char* laptop = "Laptop speakers";
    static constexpr const char* microphone = "Microphone";

    struct Behaviour
    {
        bool listed = true;         // the show's interface is in the list
        bool opens = true;          // and opens when asked to
        bool keepsAsking = true;    // its driver goes on calling back
        bool laptopKeepsAsking = true;  // and the other one's
        bool resetInVain = false;   // its driver has closed it and left the object there
        bool separate = false;      // inputs and outputs are chosen apart, and the microphone exists
        bool microphoneListed = true;
        int tries = 0;              // to open it
        // What each of the two calls back, while it plays: [0] the show's, [1] the laptop's
        std::atomic<juce::AudioIODeviceCallback*> callbacks[2] {};
        juce::AudioIODevice* devices[2] {};
    };

    explicit FakeAudioDevices (Behaviour& b) : juce::AudioIODeviceType (typeName), behaviour (b) {}

    void scanForDevices() override {}
    juce::StringArray getDeviceNames (bool inputs) const override
    {
        auto names = behaviour.listed ? juce::StringArray { laptop, show } : juce::StringArray { laptop };
        if (inputs && behaviour.separate && behaviour.microphoneListed)
            names.add (microphone);
        return names;
    }
    int getDefaultDeviceIndex (bool) const override { return 0; }
    int getIndexOfDevice (juce::AudioIODevice* device, bool) const override
    {
        return device != nullptr ? getDeviceNames (false).indexOf (device->getName()) : -1;
    }
    bool hasSeparateInputsAndOutputs() const override { return behaviour.separate; }
    juce::AudioIODevice* createDevice (const juce::String& output, const juce::String& input) override
    {
        const auto name = output.isNotEmpty() ? output : input;
        return getDeviceNames (output.isEmpty()).contains (name) ? new Device (name, behaviour) : nullptr;
    }

    /** What the system says when a device comes or goes. */
    void listChanged() { callDeviceChangeListeners(); }

    /** Whichever plays asks for some blocks, if it still does. */
    static void pump (Behaviour& b, int blocks = 2)
    {
        for (const int which : { 0, 1 })
            if (which == 1 ? b.laptopKeepsAsking : b.keepsAsking)
                pump (b, which, blocks);
    }

private:
    static void pump (Behaviour& b, int which, int blocks)
    {
        auto* callback = b.callbacks[which].load();
        auto* device = b.devices[which];
        if (callback == nullptr || device == nullptr)
            return;
        // As a driver does: the channels it was opened with, and no others
        const int size = device->getCurrentBufferSizeSamples();
        const int ins = device->getActiveInputChannels().countNumberOfSetBits(),
                  outs = device->getActiveOutputChannels().countNumberOfSetBits();
        juce::AudioBuffer<float> in (ins, size), out (outs, size);
        in.clear();
        for (int i = 0; i < blocks; ++i)
            callback->audioDeviceIOCallbackWithContext (in.getArrayOfReadPointers(), ins, out.getArrayOfWritePointers(), outs, size, {});
    }

    static constexpr int channels = 8;

    class Device : public juce::AudioIODevice
    {
    public:
        Device (const juce::String& called, Behaviour& b) : juce::AudioIODevice (called, FakeAudioDevices::typeName), behaviour (b), isTheShows (called == FakeAudioDevices::show)
        {
            behaviour.devices[isTheShows ? 0 : 1] = this;
        }
        ~Device() override
        {
            close();
            if (auto& mine = behaviour.devices[isTheShows ? 0 : 1]; mine == this)
                mine = nullptr;
        }

        juce::StringArray getOutputChannelNames() override { return names(); }
        juce::StringArray getInputChannelNames() override { return names(); }
        juce::Array<double> getAvailableSampleRates() override { return { 48000.0, 96000.0 }; }
        juce::Array<int> getAvailableBufferSizes() override { return { 128, 256, 512 }; }
        int getDefaultBufferSize() override { return 512; }

        juce::String open (const juce::BigInteger& in, const juce::BigInteger& out, double rate, int size) override
        {
            close();
            if (isTheShows)
            {
                ++behaviour.tries;
                behaviour.resetInVain = false;
            }
            error = isTheShows && ! (behaviour.opens && behaviour.listed) ? "it is in use" : "";
            if (error.isEmpty())
            {
                sampleRate = rate;
                bufferSize = size;
                inputs = in;
                outputs = out;
                inputs.setRange (channels, juce::jmax (0, inputs.getHighestBit() + 1 - channels), false);
                outputs.setRange (channels, juce::jmax (0, outputs.getHighestBit() + 1 - channels), false);
                opened = true;
            }
            return error;
        }
        void close() override { stop(); opened = false; }
        bool isOpen() override { return opened && ! (isTheShows && behaviour.resetInVain); }
        void start (juce::AudioIODeviceCallback* wanted) override
        {
            if (! opened || wanted == nullptr)
                return;
            wanted->audioDeviceAboutToStart (this);
            callback = wanted;
            behaviour.callbacks[isTheShows ? 0 : 1] = wanted;
        }
        void stop() override
        {
            behaviour.callbacks[isTheShows ? 0 : 1] = nullptr;
            if (auto* last = std::exchange (callback, nullptr))
                last->audioDeviceStopped();
        }
        bool isPlaying() override { return callback != nullptr; }
        juce::String getLastError() override { return error; }
        int getCurrentBufferSizeSamples() override { return bufferSize; }
        double getCurrentSampleRate() override { return sampleRate; }
        int getCurrentBitDepth() override { return 24; }
        juce::BigInteger getActiveOutputChannels() const override { return outputs; }
        juce::BigInteger getActiveInputChannels() const override { return inputs; }
        int getOutputLatencyInSamples() override { return 0; }
        int getInputLatencyInSamples() override { return 0; }

    private:
        static juce::StringArray names()
        {
            juce::StringArray all;
            for (int i = 1; i <= channels; ++i)
                all.add (juce::String (i));
            return all;
        }

        Behaviour& behaviour;
        const bool isTheShows;
        bool opened = false;
        juce::AudioIODeviceCallback* callback = nullptr;
        juce::String error;
        double sampleRate = 0.0;
        int bufferSize = 0;
        juce::BigInteger inputs, outputs;
    };

    Behaviour& behaviour;
};
