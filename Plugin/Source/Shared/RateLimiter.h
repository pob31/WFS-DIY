#pragma once

#include <array>
#include <functional>
#include <mutex>
#include <unordered_map>
#include <juce_core/juce_core.h>
#include <juce_events/juce_events.h>

namespace wfs::plugin
{
    class RateLimiter : private juce::Timer
    {
    public:
        using SendFn = std::function<void (const juce::String& /*path*/,
                                           int                /*channelId*/,
                                           float              /*value*/)>;

        using SendTripleFn = std::function<void (const juce::String& /*path*/, int /*channelId*/, float, float, float)>;

        RateLimiter();
        ~RateLimiter() override;

        void setSendFunction (SendFn fn);
        void setSendTripleFunction (SendTripleFn fn);
        void setWindowHz (double hz);

        void post (const juce::String& path,
                   int channelId,
                   float value,
                   float epsilon);

        /** Three values in one message (a position). As with post(), a channel
            below 0 is one the path names already. Each channel's latest triple
            goes out at the next tick, unless it repeats the last one sent. */
        void postTriple (const juce::String& path, int channelId, float v1, float v2, float v3, float epsilon);

        /** The channel has moved in the app: its next triple is sent, repeat or not. */
        void forgetSentTriples (int channelId);

        /** The app holds this value now. A post is dropped when it repeats what
            was last sent, which is only right while the app still has it: with
            the channel moved by an operator or a snapshot, automation returning
            to the last value it had sent never arrived. */
        void noteRemoteValue (const juce::String& path, int channelId, float value);

        /** Nothing is known of what the app holds (a new connection, or a lost
            one): the next post of every value is sent. */
        void forgetSentValues();

        /** The same for one channel. */
        void forgetSentValues (int channelId);

    private:
        void timerCallback() override;

        struct Entry
        {
            float pending = 0.0f;
            float lastSent = 0.0f;
            float epsilon = 0.0f;
            bool  hasPending = false;
            bool  hasLast = false;
        };

        struct Triple
        {
            std::array<float, 3> pending {}, lastSent {};
            float epsilon = 0.0f;
            bool  hasPending = false;
            bool  hasLast = false;
        };

        void startIfNeeded();

        SendFn sendFn;
        SendTripleFn sendTripleFn;
        double windowHz = 50.0;
        std::mutex lock;
        std::unordered_map<juce::String, std::unordered_map<int, Entry>> entries;
        std::unordered_map<juce::String, std::unordered_map<int, Triple>> triples;
    };
}
