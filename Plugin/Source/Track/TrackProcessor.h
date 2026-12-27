#pragma once

#include <atomic>
#include <functional>
#include <mutex>
#include <juce_audio_processors/juce_audio_processors.h>
#include "../Shared/BridgeLoader.h"
#include "../Shared/VariantConfig.h"
#include "../Shared/DiagnosticLog.h"

namespace wfs::plugin
{
    enum class TrackWidget
    {
        LogSlider,        // horizontal slider, log skew, dB suffix
        LinearSlider,     // horizontal slider, linear, unit suffix
        RotaryDial,       // rotary knob
        BidirectionalBar, // horizontal slider with centre-zero visual
        Toggle,           // ON/OFF button
        TwoStateCombo     // ComboBox with two mutually-exclusive choices
    };

    struct NonPositionParamSpec
    {
        juce::String paramID;
        juce::String label;
        juce::String oscPath;
        bool isInteger;
        float minValue;
        float maxValue;
        float defaultValue;
        juce::String unit;
        TrackWidget widget;
        float skewMidpoint;   // 0 = linear; only applied for float params
    };

    const std::array<NonPositionParamSpec, 12>& getSharedTrackParams();

    /** The two stereo-image parameters, which apply only to a stereo input
        channel. Named here so the editor and the outbound guard agree on the
        set without either restating it. */
    bool isStereoImageParam (const juce::String& paramID) noexcept;

    class TrackProcessor  : public juce::AudioProcessor,
                            private juce::AudioProcessorValueTreeState::Listener
    {
    public:
        explicit TrackProcessor (VariantConfig cfg);
        ~TrackProcessor() override;

        const juce::String getName() const override            { return variant.productName; }
        bool   acceptsMidi() const override                    { return false; }
        bool   producesMidi() const override                   { return false; }
        bool   isMidiEffect() const override                   { return false; }
        double getTailLengthSeconds() const override           { return 0.0; }
        int    getNumPrograms() override                       { return 1; }
        int    getCurrentProgram() override                    { return 0; }
        void   setCurrentProgram (int) override                {}
        const juce::String getProgramName (int) override       { return {}; }
        void   changeProgramName (int, const juce::String&) override {}

        void prepareToPlay (double, int) override;
        void releaseResources() override;
        bool isBusesLayoutSupported (const BusesLayout&) const override;
        void processBlock (juce::AudioBuffer<float>&, juce::MidiBuffer&) override;

        /** Ours rather than the one JUCE adds, so that a bypassed Track can stop
            sending: its automation goes on reaching the parameters. */
        juce::AudioProcessorParameter* getBypassParameter() const override { return bypass; }

        bool hasEditor() const override                        { return true; }
        juce::AudioProcessorEditor* createEditor() override;

        void getStateInformation (juce::MemoryBlock& destData) override;
        void setStateInformation (const void* data, int sizeInBytes) override;

        juce::AudioProcessorValueTreeState& getState() noexcept { return state; }
        const VariantConfig& getVariant() const noexcept        { return variant; }

        int  getInputId() const;
        int  getAttenuationLaw() const;

        // --- What the app says about the channel this Track is pointed at ---
        // A permanent channel number is not an index: it may name a channel that
        // was deleted (a gap), and whether it is mono or stereo is the app's to
        // say. All three start "unknown" and stay that way until the Master has
        // actually read the app's channel list.
        enum class ChannelPresence { Unknown, Missing, Present };
        ChannelPresence getChannelPresence() const noexcept;
        bool         isChannelStereo() const noexcept  { return channelIsStereo.load(); }
        juce::String getChannelName() const;

        /** Fired on the message thread when presence, type or name changed, so an
            open editor can re-gate its controls. */
        std::function<void()> onChannelInfoChanged;

        /** Which side azimuth 0 is on: upstage, or the audience in a session saved
            by 0.0.12 or before. Two Tracks of one project can differ. */
        bool isAzimuthZeroAudience() const { return azimuthZeroIsAudience.load(); }

        const DiagnosticLog& getDiagnosticLog() const noexcept { return diagLog; }
        static juce::String  getBuildStamp();

    private:
        // All variants exchange positions with the app in Cartesian X/Y/Z
        // (that's the only coordinate system the app's OSC router accepts
        // and the only one exposed by OSCQuery). The plugin's DAW-facing
        // parameters stay in the variant's native system (R/Theta/Z for
        // Cyl, R/Theta/Phi for Sph); conversion happens at the app boundary.
        void displayToCartesian (float d0, float d1, float d2,
                                 float& x, float& y, float& z) const;
        void cartesianToDisplay (float x, float y, float z,
                                 float& d0, float& d1, float& d2) const;
        void recomputeCartesianFromDisplay();
        void updateDisplayFromCartesian();

        // Where azimuth 0 is. See the conversions in the .cpp.
        static inline const juce::Identifier azimuthZeroId { "azimuthZero" };
        std::atomic<bool> azimuthZeroIsAudience { false };
        float azimuthSide() const { return azimuthZeroIsAudience.load() ? -1.0f : 1.0f; }
        void sendCartesianPositionsToApp();

        std::atomic<float> cachedX { 0.0f };
        std::atomic<float> cachedY { 0.0f };
        std::atomic<float> cachedZ { 0.0f };

        // Last ADM position triple received from the app. Used to break
        // feedback loops: when the app echoes our outbound message back
        // (with small drift due to mapping rounding / constraints), the
        // plugin records those values, updates its display params, and
        // then parameterChanged fires a new outbound — which we must
        // suppress if it would just be an echo of what we just received.
        // NaN sentinel == "nothing received yet, never suppress".
        std::atomic<float> lastRxAdmV1 { std::numeric_limits<float>::quiet_NaN() };
        std::atomic<float> lastRxAdmV2 { std::numeric_limits<float>::quiet_NaN() };
        std::atomic<float> lastRxAdmV3 { std::numeric_limits<float>::quiet_NaN() };

        bool isAdmVariant() const noexcept
        {
            return variant.coordinateTag == "adm-cartesian"
                || variant.coordinateTag == "adm-polar";
        }

        juce::String admCombinedPath() const;  // "/adm/obj/<id>/xyz" or "/adm/obj/<id>/aed"
        void sendAdmPositionsToApp();
        static void inbound3fCallback (void* user, const char* oscPath,
                                       int channelId, double v1, double v2, double v3);
        void parameterChanged (const juce::String& paramID, float newValue) override;

        static void inboundCallback (void* user, const char* oscPath, int channelId, double value);
        static void inboundTextCallback (void* user, const char* oscPath, int channelId, const char* text);
        juce::AudioProcessorValueTreeState::ParameterLayout buildLayout() const;

        void resetChannelInfo();
        void notifyChannelInfoChanged();

        VariantConfig variant;
        juce::AudioProcessorValueTreeState state;
        juce::RangedAudioParameter* bypass = nullptr;
        bool isBypassed() const noexcept { return bypass != nullptr && bypass->getValue() >= 0.5f; }
        void sendPositionsToApp();

        WfsBridgeTrackHandle* bridgeHandle = nullptr;
        // The thread writing the app's values into the parameters, if any: what
        // it changes is not sent back. Only that thread, so that a move the DAW
        // makes at the same moment on another one still is.
        std::atomic<juce::Thread::ThreadID> applyingThread { nullptr };

        std::atomic<int>  channelPresence { 0 };   // 0 unknown, 1 missing, 2 present
        std::atomic<bool> channelIsStereo { false };
        mutable std::mutex channelNameLock;
        juce::String       channelName;

        DiagnosticLog diagLog;

        // Made once, in the constructor: the first weak reference to an object
        // creates what all the others share, and two threads must not both do it.
        juce::WeakReference<TrackProcessor> weakThis;

        JUCE_DECLARE_WEAK_REFERENCEABLE (TrackProcessor)
        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (TrackProcessor)
    };
}
