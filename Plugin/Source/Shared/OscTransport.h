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

        /** False when the port cannot be had or nobody knows the name. A name is
            looked up here, which can take seconds when it is not known. */
        bool connect (const juce::String& host, int udpPort);
        /** The port alone, for a destination nobody knows yet: another transport can
            share it, and connectHere() gives it its own later. Sends nothing. */
        bool open();
        /** The destination of an open port, by its numeric address. The port stays. */
        bool connectHere (const juce::String& numericAddress, int udpPort);
        /** A second destination for the same messages, FROM THE PORT `first`
            sends from. The app knows whose moves they are by that port, and of
            two processors that mirror each other either may be the one that
            reports them back. `first` must stay open for as long as this
            one is connected: disconnect this one first. */
        bool connectSharing (OscTransport& first, const juce::String& host, int udpPort);

        void disconnect();
        bool isConnected() const { return connected.load(); }

        /** The numeric address the messages go to; empty when not connected. */
        juce::String getAddress() const { std::lock_guard<std::mutex> sl (lock); return address; }

        /** The UDP port our messages leave from, 0 when not connected. The app is
            told it, to know them from those of other programs on this computer. */
        int getSourcePort() const { return sourcePort.load(); }

        bool sendInt    (const juce::String& oscPath, int channelId, int value);
        /** <channel> <value>, or the value alone when channelId is below 0. */
        bool sendFloat  (const juce::String& oscPath, int channelId, float value);
        bool sendFloat  (const juce::String& oscPath, int channelId, float value, float rampSeconds);

        /** Three values, after the channel, or alone when channelId is below 0
            (ADM-OSC, where the address names it). */
        bool sendFloats3 (const juce::String& oscPath, int channelId, float v1, float v2, float v3);

        /** Whether OSC takes this as an address: it starts with a slash and has no
            space in it. JUCE throws for any other, and in a DAW that takes the
            whole project down: nothing is sent to one. */
        static bool isAddress (const juce::String& oscPath);

    private:
        /** With the lock held. */
        template <typename... Values>
        bool sendTo (const juce::String& oscPath, Values... values);

        mutable std::mutex lock;
        juce::String address;
        std::unique_ptr<juce::DatagramSocket> socket;    // before the sender, which borrows it
        juce::OSCSender sender;
        std::atomic<int> sourcePort { 0 };
        std::atomic<bool> connected { false };
    };
}
