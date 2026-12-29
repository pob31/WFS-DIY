#pragma once

#include <JuceHeader.h>

/**
    How much time a control tick stands for.

    Movements (LFO, AutomOtion, the speed limit, the cluster LFOs) are stepped
    from a timer that is meant to fire every 20 ms. It does not: it runs late
    when the message thread is busy, and a little slow or fast by the
    computer's own timer, which is not the same on two computers. Stepped by a
    fixed 20 ms, a movement of ten seconds then takes eleven, and a main and a
    backup processor that started it together end it apart (stage R8 of
    Documentation/redundancy-plan.md). OSCParameterRamper has stepped fades by
    the time that really passed since it was found stretching them.

    advance() gives the time since the last tick. What one tick cannot take
    (more than `mostAtOnce`, so that a stall does not become one jump of the
    source) is owed to the next ones; more than `forgetAfter` owed is a
    computer that slept, and is dropped.

    Pure: the clock is passed in.
*/
class ControlClock
{
public:
    explicit ControlClock (double nominalSeconds = 0.02, double mostAtOnceSeconds = 0.1, double forgetAfterSeconds = 2.0)
        : nominal (nominalSeconds), mostAtOnce (mostAtOnceSeconds), forgetAfter (forgetAfterSeconds) {}

    /** The seconds this tick stands for, `nowMs` being a millisecond clock that never goes back. */
    float advance (double nowMs) noexcept
    {
        owed += lastMs >= 0.0 ? juce::jmax (0.0, (nowMs - lastMs) * 0.001) : nominal;
        lastMs = nowMs;

        if (owed > forgetAfter)
            owed = nominal;

        const double taken = juce::jmin (owed, mostAtOnce);
        owed -= taken;
        return static_cast<float> (taken);
    }

    void reset() noexcept
    {
        lastMs = -1.0;
        owed = 0.0;
    }

private:
    double nominal, mostAtOnce, forgetAfter;
    double lastMs = -1.0;
    double owed = 0.0;
};
