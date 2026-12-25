#pragma once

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

        RateLimiter();
        ~RateLimiter() override;

        void setSendFunction (SendFn fn);
        void setWindowHz (double hz);

        void post (const juce::String& path,
                   int channelId,
                   float value,
                   float epsilon);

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

        SendFn sendFn;
        double windowHz = 50.0;
        std::mutex lock;
        std::unordered_map<juce::String, std::unordered_map<int, Entry>> entries;
    };
}
