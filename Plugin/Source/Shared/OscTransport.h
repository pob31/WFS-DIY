#pragma once

#include <atomic>
#include <memory>
#include <mutex>
#include <juce_core/juce_core.h>
#include <juce_osc/juce_osc.h>

namespace wfs::plugin
{
    class OscTransport
    {
    public:
        OscTransport();
        ~OscTransport();

        bool connect (const juce::String& host, int udpPort);
        void disconnect();
        bool isConnected() const { return connected.load(); }

        /** The UDP port our messages leave from, 0 when not connected. The app is
            told it, to know them from those of other programs on this computer. */
        int getSourcePort() const { return sourcePort.load(); }

        bool sendInt    (const juce::String& oscPath, int channelId, int value);
        /** <channel> <value>, or the value alone when channelId is below 0. */
        bool sendFloat  (const juce::String& oscPath, int channelId, float value);
        bool sendFloat  (const juce::String& oscPath, int channelId, float value, float rampSeconds);

        /** Three-float payload with no leading channel-ID arg (for ADM-OSC, where
            the channel is embedded in the address path). */
        bool sendFloats3 (const juce::String& oscPath, float v1, float v2, float v3);

    private:
        std::mutex lock;
        std::unique_ptr<juce::DatagramSocket> socket;    // before the sender, which borrows it
        juce::OSCSender sender;
        std::atomic<int> sourcePort { 0 };
        std::atomic<bool> connected { false };
    };
}
