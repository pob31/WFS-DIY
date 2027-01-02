#pragma once

#include <functional>
#include <map>
#include <mutex>
#include <set>
#include <juce_audio_processors/juce_audio_processors.h>
#include <juce_osc/juce_osc.h>
#include "../Shared/BridgeLoader.h"
#include "../Shared/OscTransport.h"
#include "../Shared/OscQueryClient.h"
#include "../Shared/RateLimiter.h"
#include "../Shared/DiagnosticLog.h"
#include "../Shared/TargetProfile.h"
#include "AdmOscReceiver.h"

namespace wfs::plugin
{
    class MasterProcessor  : public juce::AudioProcessor,
                             private juce::AudioProcessorValueTreeState::Listener
    {
    public:
        MasterProcessor();
        ~MasterProcessor() override;

        const juce::String getName() const override            { return "WFS-DIY Master"; }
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

        bool hasEditor() const override                        { return true; }
        juce::AudioProcessorEditor* createEditor() override;

        void getStateInformation (juce::MemoryBlock& destData) override;
        void setStateInformation (const void* data, int sizeInBytes) override;

        juce::AudioProcessorValueTreeState& getState() noexcept { return state; }

        /** `backupHost`: the backup processor of a pair, empty when there is
            one processor. Every move then goes to both, and what the app
            reports is taken from the one of the two that sends. It is a name
            or an address, with the main's ports; "host:oscPort:httpPort" gives
            it its own. */
        bool connectToApp (const juce::String& host, int udpPort, int httpPort, int admRxPort,
                           const juce::String& backupHost = {});
        void disconnectFromApp();
        bool isConnected() const;
        int  getRegisteredTrackCount() const;
        juce::String getConnectionStatus() const;
        bool isOpenLoop() const;  // true when the active profile's flow is SendOnly

        TargetProfileRegistry&       getProfileRegistry()       noexcept { return profileRegistry; }
        const TargetProfileRegistry& getProfileRegistry() const noexcept { return profileRegistry; }

        /** Where Connect goes. Saved with the DAW project. */
        struct ConnectionSettings
        {
            juce::String host { "127.0.0.1" };
            int oscPort = 8000, httpPort = 5005, admRxPort = 4001;
            juce::String backupHost;        // the backup processor of a pair; empty: one processor
        };

        /** How names are looked up, and how often that of a processor that does
            not answer is: another address is then gone to. Set before
            connectToApp; for the tests. */
        struct NameLookup
        {
            std::function<juce::StringArray (const juce::String&)> addressesOf;     // empty: the system's
            juce::uint32 everyMs = 20000;
        };
        NameLookup nameLookup;

        /** Which of two processors the app's values are taken from: 0 the
            main, 1 the backup. Always 0 with one processor. */
        int getFeedbackSource() const noexcept { return feedbackFrom.load(); }
        ConnectionSettings getConnectionSettings() const;
        void setConnectionSettings (const ConnectionSettings&);

        /** Goes up when a project restores them, for an editor that is open. */
        int getConnectionRevision() const noexcept { return connectionRevision.load(); }

        const DiagnosticLog& getDiagnosticLog() const noexcept { return diagLog; }
        static juce::String  getBuildStamp();

    private:
        static void bridgeOutboundCallback   (void* user, const char* oscPath, int channelId, double value);
        static void bridgeOutbound3fCallback (void* user, const char* oscPath, double v1, double v2, double v3);
        static void bridgeLifecycleCallback  (void* user, int inputId, const char* variantTag, int isRegister);

        void dispatchAdmInbound (const juce::OSCMessage& msg);

        void onQueryOscPush (const juce::String& oscPath, float value);
        void onQueryStructureChanged (const juce::String& containerPath);
        void onQueryConnectionChanged (bool open);
        void requestCurrentValues();
        void applyAppValue (const juce::String& oscPath, float value);
        void sendToTracks (int inputId, const juce::String& genericPath, float value);
        std::vector<juce::String> fullPathsFor (int inputId, const juce::String& variantTag) const;
        void publishCurrentValues (const juce::var& inputTree, const std::set<int>& inputs,
                                   juce::uint32 fetchStarted);
        /** Give an ADM Track the position the app reports for its input, from the
            input's admPosition node. */
        void publishAdmPosition (int inputId, const juce::var& node,
                                 const std::function<bool (juce::uint32)>& isRecent);
        void onTrackRegistered (int inputId, const juce::String& variantTag);
        void onTrackUnregistered (int inputId);
        void subscribeInput (int inputId, const juce::String& variantTag);
        void unsubscribeInput (int inputId);

        // --- Channel inventory ---
        // What the app's input namespace currently holds. A permanent channel
        // number is not an index: the list has gaps after deletions and its
        // display order is unrelated to its numbering, so a Track cannot infer
        // from its own inputId whether that channel exists, what it is called, or
        // whether the stereo image parameters apply to it. This is the plugin's
        // equivalent of the /remote/channelList the Android remote gets.
        struct ChannelInfo { juce::String name; bool stereo = false; };
        bool refreshChannelInventory();
        void publishChannelInfo (int inputId);
        void publishChannelInfoToAllTracks();

        // refreshChannelInventory blocks on HTTP. PATH_CHANGED arrives on the
        // WebSocket's own thread, which is also the one delivering inbound OSC
        // value pushes, so fetching there would stall parameter feedback for as
        // long as the request takes -- up to the 3 s socket timeout when the app
        // has gone away, which is exactly when a notification is most likely.
        // The message thread is no better: that one freezes the DAW's UI. So the
        // refresh runs on a worker owned by this processor, which means it is
        // joined in the destructor and cannot outlive the members it touches.
        class InventoryWorker  : public juce::Thread
        {
        public:
            explicit InventoryWorker (MasterProcessor& o)
                : juce::Thread ("WFS-DIY inventory"), owner (o) {}
            void trigger()          { pending = true; notify(); }
            void run() override;
        private:
            MasterProcessor&  owner;
            std::atomic<bool> pending { false };
        };
        InventoryWorker inventoryWorker { *this };

        // Two processors, a main and a backup (the WFS-DIY repository's
        // Documentation/redundancy-plan.md, stage PL1). Moves go to both. What
        // the app reports comes from one OSCQuery connection, to the processor
        // that SENDS: each says so at /wfs/pair/sending. This worker asks both
        // every two seconds and moves the connection when the one it is on no
        // longer sends, or no longer answers, and the other one does.
        class PairWatcher  : public juce::Thread
        {
        public:
            explicit PairWatcher (MasterProcessor& o)
                : juce::Thread ("WFS-DIY pair"), owner (o) {}
            void run() override;
            std::atomic<bool> cancel { false };
        private:
            MasterProcessor& owner;
        };
        PairWatcher pairWatcher { *this };
        struct Destination
        {
            juce::String address;                   // numeric; empty while nobody knows its name
            int httpPort = 0;
            juce::String name;                      // when it was given by name: looked up again by the watcher
            int udpPort = 0;
        };
        Destination destinations[2];                // 0 the main, 1 the backup; set by connectToApp, then the watcher's thread
        std::atomic<bool> watchesFeedback { false };    // values are taken from the app (not an open-loop profile)
        void lookUpNames();                         // the watcher's thread
        bool answers (int which, juce::var* sending = nullptr);     // that processor is there, and what it says of sending, if it does
        juce::uint32 lastLookupMs = 0;
        std::atomic<int> feedbackFrom { 0 };
        bool sendsAt (int which);                   // whether that processor says it sends (the watcher's thread)
        void moveFeedbackTo (int which);            // the watcher's thread
        void resubscribeAll();

        static juce::AudioProcessorValueTreeState::ParameterLayout buildLayout();
        static const std::vector<juce::String>& sharedNonPositionPaths();
        static const std::vector<juce::String>& positionPathsFor (const juce::String& variantTag);

        juce::AudioProcessorValueTreeState state;

        /** Connected, and not switched off by the 'enabled' parameter. */
        bool isSending() const { return isConnected() && enabled->load() >= 0.5f; }
        std::atomic<float>* enabled = nullptr;
        void parameterChanged (const juce::String& paramID, float newValue) override;

        juce::CriticalSection connectionLock;
        ConnectionSettings    connection;
        std::atomic<int>      connectionRevision { 0 };

        OscTransport    transport;
        OscTransport    backupTransport;    // the same moves, to the backup processor of a pair
        OscQueryClient  query;
        RateLimiter     rateLimiter;
        AdmOscReceiver    admReceiver;
        bool              admReceiverOpen = false;
        std::atomic<WfsBridgeMasterHandle*> bridgeHandle { nullptr };

        TargetProfileRegistry   profileRegistry;
        TargetProfileTranslator translator { profileRegistry };

        void dispatchOutEvent (const OutEvent& evt);

        // Held while a value from the app goes to the Tracks. They come from the
        // WebSocket's thread, the ADM receiver's and the worker, and a fetched
        // value must not overtake a push. Never taken with 'lock' held.
        juce::CriticalSection inboundLock;

        std::mutex  lock;
        std::map<int, juce::String> subscribedInputs;
        std::map<int, ChannelInfo>  channelInventory;   // key = permanent channel number
        bool                        inventoryKnown = false;

        // Inputs whose Tracks have not been given the app's current values yet.
        // The inventory fetch brings them: they are in the same reply.
        std::set<int>               inputsAwaitingValues;

        // When each path was last written, by the app and by a Track. A fetch's
        // reply can be older than a write made since, or just before and still
        // on its way to the app, and must not put the old value back.
        struct SentValue { juce::uint32 time = 0; float value = 0.0f; };
        std::map<juce::String, juce::uint32> lastHeard;
        std::map<juce::String, SentValue>    lastSent;
        DiagnosticLog diagLog;

        JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MasterProcessor)
    };
}
