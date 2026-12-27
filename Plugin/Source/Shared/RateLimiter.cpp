#include "RateLimiter.h"

namespace wfs::plugin
{
    RateLimiter::RateLimiter() = default;

    RateLimiter::~RateLimiter()
    {
        stopTimer();
    }

    void RateLimiter::setSendFunction (SendFn fn)
    {
        std::lock_guard<std::mutex> sl (lock);
        sendFn = std::move (fn);
    }

    void RateLimiter::setSendTripleFunction (SendTripleFn fn)
    {
        std::lock_guard<std::mutex> sl (lock);
        sendTripleFn = std::move (fn);
    }

    void RateLimiter::setWindowHz (double hz)
    {
        windowHz = juce::jlimit (1.0, 500.0, hz);
        if (isTimerRunning())
            startTimerHz (static_cast<int> (windowHz));
    }

    void RateLimiter::post (const juce::String& path,
                            int channelId,
                            float value,
                            float epsilon)
    {
        {
            std::lock_guard<std::mutex> sl (lock);
            auto& e = entries[path][channelId];
            e.pending    = value;
            e.epsilon    = epsilon;
            e.hasPending = true;
        }

        startIfNeeded();
    }

    void RateLimiter::postTriple (const juce::String& path, int channelId, float v1, float v2, float v3, float epsilon)
    {
        {
            std::lock_guard<std::mutex> sl (lock);
            auto& e = triples[path][channelId];
            e.pending    = { v1, v2, v3 };
            e.epsilon    = epsilon;
            e.hasPending = true;
        }

        startIfNeeded();
    }

    void RateLimiter::startIfNeeded()
    {
        // Start the timer lazily on first post — avoids a running timer
        // during host scan, which some strict live-sound hosts (e.g.
        // Live Professor) treat as a scan failure.
        if (! isTimerRunning())
            startTimerHz (static_cast<int> (windowHz));
    }

    template <typename Map>
    static void forget (Map& sent, int channelId)
    {
        for (auto& [path, perChan] : sent)
            for (const int key : { channelId, -channelId })   // below 0: the path names the channel
                if (const auto e = perChan.find (key); e != perChan.end())
                    e->second.hasLast = false;
    }

    void RateLimiter::forgetSentTriples (int channelId)
    {
        std::lock_guard<std::mutex> sl (lock);
        forget (triples, channelId);
    }

    void RateLimiter::noteRemoteValue (const juce::String& path, int channelId, float value)
    {
        std::lock_guard<std::mutex> sl (lock);
        auto& e = entries[path][channelId];
        e.lastSent = value;
        e.hasLast  = true;
    }

    void RateLimiter::forgetSentValues()
    {
        std::lock_guard<std::mutex> sl (lock);
        for (auto& [path, perChan] : entries)
            for (auto& [chan, e] : perChan)
                e.hasLast = false;
        for (auto& [path, perChan] : triples)
            for (auto& [chan, e] : perChan)
                e.hasLast = false;
    }

    void RateLimiter::forgetSentValues (int channelId)
    {
        std::lock_guard<std::mutex> sl (lock);
        forget (entries, channelId);
        forget (triples, channelId);
    }

    void RateLimiter::timerCallback()
    {
        std::vector<std::tuple<juce::String, int, float>> toSend;
        std::vector<std::tuple<juce::String, int, std::array<float, 3>>> triplesToSend;
        {
            std::lock_guard<std::mutex> sl (lock);
            for (auto& [path, perChan] : entries)
            {
                for (auto& [chan, e] : perChan)
                {
                    if (! e.hasPending)
                        continue;

                    const bool isFirst     = ! e.hasLast;
                    const float delta      = std::abs (e.pending - e.lastSent);
                    const bool changed     = isFirst || delta > e.epsilon;

                    if (changed)
                    {
                        toSend.emplace_back (path, chan, e.pending);
                        e.lastSent   = e.pending;
                        e.hasLast    = true;
                    }
                    e.hasPending = false;
                }
            }

            for (auto& [path, perChan] : triples)
            {
                for (auto& [chan, e] : perChan)
                {
                    if (! e.hasPending)
                        continue;
                    e.hasPending = false;

                    bool changed = ! e.hasLast;
                    for (size_t i = 0; i < 3; ++i)
                        changed = changed || std::abs (e.pending[i] - e.lastSent[i]) > e.epsilon;
                    if (changed)
                    {
                        triplesToSend.emplace_back (path, chan, e.pending);
                        e.lastSent = e.pending;
                        e.hasLast  = true;
                    }
                }
            }
        }

        if (sendFn)
            for (auto& [path, chan, val] : toSend)
                sendFn (path, chan, val);

        if (sendTripleFn)
            for (auto& [path, chan, v] : triplesToSend)
                sendTripleFn (path, chan, v[0], v[1], v[2]);
    }
}
