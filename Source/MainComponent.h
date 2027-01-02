#pragma once

#include <JuceHeader.h>
#include <optional>
#include <map>
#include <set>
#include <array>
#include "../spatcore/wfs/InputBufferAlgorithm.h"
#if WFS_GPU_NATIVE
#include "../spatcore/wfs/NativeGpuWfsAlgorithm.h"
#include "../spatcore/wfs/NativeGpuOutputBufferAlgorithm.h"
#endif
#include "../spatcore/wfs/OutputBufferAlgorithm.h"
#include "DSP/WFSCalculationEngine.h"
#include "DSP/CoreAudioDeviceDiagnostics.h"
#include "DSP/LFOProcessor.h"
#include "Automation/AutomOtionProcessor.h"
#include "../spatcore/dsp/InputSpeedLimiter.h"
#include "DSP/LiveSourceTamerEngine.h"
#include "DSP/TestSignalGenerator.h"
#include "../spatcore/io/DeviceHost.h"
#include "../spatcore/rt/SteadyTime.h"
#include "../spatcore/io/DeviceIoCallback.h"
#include "DSP/StereoChannelManager.h"
#include "Helpers/StereoImageGeometry.h"
#include "DSP/BinauralCalculationEngine.h"
#include "DSP/BinauralProcessor.h"
#include "DSP/HeadTrackerManager.h"
#include "DSP/EffectsHost.h"
#include "MidiSnapshotTrigger.h"
#include "../spatcore/reverb/ReverbEngine.h"
#include "DSP/ReverbIRLoader.h"
#include "../spatcore/reverb/ReverbFeedThread.h"
#include "../spatcore/reverb/ReverbReturnProcessor.h"
#include "../spatcore/dsp/OutputEQProcessor.h"
#include "../spatcore/rt/SharedInputRingBuffer.h"
#include "../spatcore/rt/AudioWorkgroupCoordinator.h"
#include "WfsParameters.h"
#include "gui/HelpCard.h"
#include "Accessibility/TTSManager.h"
#include "gui/StatusBar.h"
#include "Network/Pair/PairManager.h"
#include "Network/Pair/PairShow.h"
#include "Network/Pair/PairTreeMirror.h"
#include "Network/Pair/PairDigest.h"
#include "Helpers/ControlClock.h"
#include "gui/UpdateBanner.h"
#include "gui/SystemConfigTab.h"
#include "gui/NetworkTab.h"
#include "gui/DeviceLossStrip.h"
#include "gui/OutputsTab.h"
#include "gui/InputsTab.h"
#include "gui/snapshots/SnapshotSession.h"
#include "gui/ClustersTab.h"
#include "gui/ReverbTab.h"
#include "gui/effects/EffectsTab.h"
#include "gui/TabIndex.h"
#include "gui/MapTab.h"
#include "gui/AudioInterfaceWindow.h"
#include "gui/MapTabWindow.h"
#include "gui/MapTabPlaceholder.h"
#include "gui/NetworkLogWindow.h"
#include "gui/MCPUndoOverlay.h"
#include "gui/PressLayer.h"
#include "gui/MCPHistoryWindow.h"
#include "gui/LevelMeterWindow.h"
#include "gui/ColorScheme.h"
#include "DSP/LevelMeteringManager.h"
#include "gui/WfsLookAndFeel.h"
#include "gui/GettingStartedWizard.h"
#include "gui/HeadTrackerSetupWindow.h"
#include "Network/OSCManager.h"
#include "Network/MCP/MCPServer.h"
#include "../spatcore/controllers/streamdeck/StreamDeckManager.h"
#include "Controllers/DialsAndButtons/pages/PatchWindowPages.h"
#include "Controllers/PositionControl/ControllerManager.h"
#include "../spatcore/controllers/lightpad/LightpadManager.h"
#if JUCE_MAC
 #include "../spatcore/controllers/touch/macos/MacHidTouchManager.h"
 #include "gui/MacTouchPanelsWindow.h"
#endif
#include "GradientMap/GradientMapEvaluator.h"
#include "GradientMap/GradientMapData.h"
#include "Sampler/SamplerManager.h"

//==============================================================================
/**
 * Custom TabbedComponent that announces tab changes for screen reader accessibility
 */
class AccessibleTabbedComponent : public juce::TabbedComponent
{
public:
    AccessibleTabbedComponent(juce::TabbedButtonBar::Orientation orientation)
        : juce::TabbedComponent(orientation) {}

    /** Optional callback fired when the active tab changes */
    std::function<void(int)> onTabChanged;

    void currentTabChanged(int newCurrentTabIndex, const juce::String& newCurrentTabName) override
    {
        juce::TabbedComponent::currentTabChanged(newCurrentTabIndex, newCurrentTabName);

        if (onTabChanged)
            onTabChanged(newCurrentTabIndex);

        // Announce tab change for screen readers (only if name is valid)
        if (newCurrentTabName.isNotEmpty())
        {
            juce::String announcement = newCurrentTabName + " tab";
            TTSManager::getInstance().announceImmediate(
                announcement,
                juce::AccessibilityHandler::AnnouncementPriority::medium);
        }
    }
};

//==============================================================================
/*
    This component lives inside our window, and this is where you should put all
    your controls and content.
*/
class MainComponent  : public juce::AudioAppComponent,
                         private juce::Timer,
                         private juce::ChangeListener,
                         private ColorScheme::Manager::Listener
{
public:
    //==============================================================================
    MainComponent();
    ~MainComponent() override;

    //==============================================================================
    void prepareToPlay (int samplesPerBlockExpected, double sampleRate) override;
    void getNextAudioBlock (const juce::AudioSourceChannelInfo& bufferToFill) override;
    void releaseResources() override;

    //==============================================================================
    void paint (juce::Graphics& g) override;
    void resized() override;

    // Keyboard handling
    bool keyPressed(const juce::KeyPress& key) override;

    void startAudioEngine();
    void saveSettings();
    void timerCallback() override;
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;
    void colorSchemeChanged() override;

    // Routing matrix access
    void setDelay(int inputChannel, int outputChannel, float delayMs);
    void setLevel(int inputChannel, int outputChannel, float level);
    float getDelay(int inputChannel, int outputChannel) const;
    float getLevel(int inputChannel, int outputChannel) const;

    // Audio device access (for crash handler)
    juce::AudioDeviceManager& getDeviceManager() { return deviceManager; }

    // Processing state query (for quit confirmation)
    bool isProcessingActive() const { return processingEnabled && audioEngineStarted; }

    /** Processing, and something to hear of it: a device that plays, and not a
        substitute held silent (what the other machine of a pair has to know). */
    bool isProcessingHeard();

    /** Open a project from its folder (auto-loads config). `unattended`: nobody
        asked for this just now (a launch that opens the last show, or one
        started with --unattended), so a question is not put: a project whose
        system.xml and inputs.xml disagree is left closed and the log says why. */
    void openProjectFromFile (const juce::File& projectFolder, bool unattended = false);

    /** A show's config is in memory: one was loaded, or stored, since the app
        was launched. False for the default session a plain launch starts in. */
    bool isShowOpen() { return parameters.getFileManager().isSystemConfigSynced(); }

    /** A line for whoever is at the screen, or comes to it. */
    void sayInStatusBar (const juce::String& text, int forMs)
    {
        if (statusBar != nullptr)
            statusBar->showTemporaryMessage (text, forMs);
    }

    /** Why a show that comes late (a launch whose folder was not there yet) is
        not to be opened over what runs here; empty when it may be. */
    juce::String whyNotOpenOver() const;

    /** The project folder's name in the window's title, and whether its show has
        been opened: where a store goes is nowhere else on the main screen. */
    void showProjectInTitle();

    /** The single recall-by-name seam: the Inputs tab long-press, the OSC
        address /wfs/input/snapshot/load and a MIDI note all land here.

        Message thread only. Non-reentrant -- a recall requested while one is
        running is dropped, which is what protects ParameterDirtyTracker's
        begin/endSuppression pair (a plain non-nesting bool).

        External triggers (fromMidi / fromOsc) create no undo entry, so a
        cue-driven show does not bury the operator's own edits. */
    bool recallSnapshotByName (const juce::String& snapshotName,
                               bool fromMidi = false,
                               bool fromOsc = false);

    /** Rebuild and republish the (channel, note) -> snapshot binding index. */
    void refreshMidiSnapshotBindings();

    /** Write one cue into Go.dot and say what came of it through `show`:
        created, updated, refused with Go.dot's reason, or no answer (Go.dot's
        docs/godot-authoring-protocol-0.1.md). Message thread. */
    void writeCueToGoDot (const WFSNetwork::GoDot::Cue& cue, std::function<void (const juce::String&)> show);

    /** The snapshot's in-scope parameters as one Go.dot cue, updating the cue
        it wrote before (its identifier is kept in the snapshot file). */
    void exportSnapshotToGoDot (const juce::String& snapshotName,
                                const WFSFileManager::ExtendedSnapshotScope& scope,
                                const juce::ValueTree& inputsData,
                                const juce::ValueTree& effectsData);

    /** The Go.dot cue identifier a snapshot keeps for its per-parameter cue or
        its load cue: the one in its file, else a new one written there first,
        so a send that is never answered and is tried again updates one cue. */
    juce::String goDotCueIdFor (const juce::String& snapshotName, bool loadCue);

    // Audio Interface Window
    void openAudioInterfaceWindow();
    void setupPatchWindowStreamDeck (PatchWindowPages::PatchCallbacks& cb,
                                     PatchWindowPages::PatchStateQueries& q);

    // Detachable Map Window
    void detachMapTab();
    void attachMapTab();

    // Network Log Window
    void openNetworkLogWindow();

    // AI History Window (Phase 5d) — persistent navigator over the MCP
    // change-record + redo rings; complements the transient toast overlay.
    void openMCPHistoryWindow();

    // Level Meter Window
    void openLevelMeterWindow();

    // Getting Started Wizard
    void openGettingStartedWizard();
    void closeGettingStartedWizard();

    // Update notification
    void showUpdateBanner (const juce::String& version, const juce::String& url);

    // Gradient Map Support
    void updateGradientMapStageBounds();
    void rebuildGradientMapForInput (int channelIndex);
    void rebuildAllGradientMaps();

private:
    //==============================================================================
    // Your private member variables go here...
    // audioSetupComp moved to AudioInterfaceWindow
    juce::ToggleButton processingToggle;

    juce::Label numInputsLabel;
    juce::Label numOutputsLabel;
    juce::Slider numInputsSlider;
    juce::Slider numOutputsSlider;

    juce::Label algorithmLabel;
    juce::ComboBox algorithmSelector;

    // Parameter management system. Declared before everything that holds a
    // reference into it - the snapshot session, the tabs, the Map, the windows
    // - so that it is destroyed after all of them: members go in reverse order,
    // and the tabs' destructors reach into it (InputsTab clears the cluster
    // edit's hook, OutputsTab the array edit's).
    WfsParameters parameters;

    // The snapshot row's model, actions and Scope window, shared by the Inputs
    // and Effects tabs (one snapshot file carries both families). Declared
    // BEFORE tabbedComponent so it outlives the rows the tabs own; shutdown()
    // closes its window early in the destructor.
    std::unique_ptr<SnapshotSession> snapshotSession;

    // Main tabbed interface with status bar
    AccessibleTabbedComponent tabbedComponent { juce::TabbedButtonBar::TabsAtTop };
    StatusBar* statusBar = nullptr;  // Owned by container component
    SystemConfigTab* systemConfigTab = nullptr;  // Owned by TabbedComponent
    NetworkTab* networkTab = nullptr;
    OutputsTab* outputsTab = nullptr;
    InputsTab* inputsTab = nullptr;
    ClustersTab* clustersTab = nullptr;
    ReverbTab* reverbTab = nullptr;
    EffectsTab* effectsTab = nullptr;
    std::unique_ptr<MapTab> mapTab;                          // Owned here, not by TabbedComponent
    std::unique_ptr<MapTabWindow> mapTabWindow;              // Non-null when map is detached
    std::unique_ptr<MapTabPlaceholder> mapTabPlaceholder;    // Shown in the Map tab slot when it is detached

    std::unique_ptr<AudioInterfaceWindow> audioInterfaceWindow;
    std::unique_ptr<NetworkLogWindow> networkLogWindow;
    std::unique_ptr<MCPHistoryWindow> mcpHistoryWindow;
    std::unique_ptr<LevelMeterWindow> levelMeterWindow;
    std::unique_ptr<LevelMeteringManager> levelMeteringManager;
    std::unique_ptr<GettingStartedWizard> gettingStartedWizard;
    std::unique_ptr<UpdateBanner> updateBanner;
    std::unique_ptr<PairBanner> pairBanner;     // a main + backup pair with something to say
    std::unique_ptr<DeviceLossStrip> deviceLossStrip;

    // The audio interface the operator chose, as the device manager keeps it,
    // while another output, or none, is open in its place
    struct LostDevice
    {
        juce::String type, name;            // the one that is gone; empty: nothing is lost
        juce::String output, input;         // the two that were chosen; input only when it is an interface of its own
        std::unique_ptr<juce::XmlElement> state;
        bool playOn = false;                // the operator agreed to the substitute, or to go on without the input
        bool stillOpen = false;             // the input went and the device did not stop: it is opened anew when that is back
        juce::String playsOnType;           // the output in its place that the operator agreed to, as it was last open:
        juce::AudioDeviceManager::AudioDeviceSetup playsOn;     // opened again if it stops. No output name: none is known
        int playsOnTriesInVain = 0;         // to open that again, or the output without its input
        bool listed = false;                // at the last look: there, whether or not it opens
        int triesInVain = 0;                // since it was listed
        int secondsToNextLook = 0;
    };
    LostDevice lostDevice;
    bool chosenDeviceWasOpen = false;       // false again while the operator chooses another by hand
    uint32_t audioBlocksSeen = 0;
    int secondsWithoutABlock = 0;
    std::atomic<bool> substituteHeldSilent { false };

    /** The device's rate and block size; of one that is not there, or that says
        0 (a JACK server that has gone), 48 kHz and 512. */
    struct DeviceFormat { bool usable = false; double sampleRate = 48000.0; int blockSize = 512; };
    DeviceFormat getDeviceFormat() const;

    /** The devices the operator chose; `input` only when it is an interface of its own. */
    struct ChosenDevice { juce::String type, name, input; bool isCurrent = false; };     // isCurrent: no other is in its place, open or not
    ChosenDevice getChosenDevice();
    struct Listed { bool output = false, input = true; };
    Listed whatIsListed (const juce::String& type, const juce::String& output, const juce::String& input) const;
    void noteLostDevice (const ChosenDevice& chosen, const juce::String& name);
    juce::String openWithoutInput();        // the chosen output alone; what was wrong, if something was
    void rememberWhatPlays();               // the output in the interface's place, once the operator agreed to it
    juce::String openWhatPlayedOn();        // that one, or the output without its input, after it has stopped; what was wrong
    bool isAgreedSubstitute() const;        // what is open in its place may be heard
    void playOnWithoutLostDevice();         // the operator's word
    bool isADeviceOpen() const;             // and not only there: a driver that reset itself in vain is there
    void followAudioDevice();               // after every change of the device or of the list
    void watchAudioDevice();                // once a second: what no message tells of
    void showLostDevice();
    void reopenLostDevice (bool onTheClock);
    void deviceChosenByHand();              // just before another one is opened in the Audio Interface window
    std::atomic<int> nonFiniteSource { -1 };    // a render source that sent NaN or infinity, for the log

    /** What the pair says of itself, to the banner, the status bar and the Network tab. */
    void showPairStatus();
    int lastWizardStepIndex = 0;

    // Custom LookAndFeel for centralized widget theming
    std::unique_ptr<WfsLookAndFeel> wfsLookAndFeel;

    // Global tooltip window for hover tooltips
    std::unique_ptr<juce::TooltipWindow> tooltipWindow;

    // Threaded processing architecture
    enum class ProcessingAlgorithm
    {
        InputBuffer,   // Read-time delays (current/original approach)
        OutputBuffer   // Write-time delays (alternative approach)
#if WFS_GPU_NATIVE
        , NativeGpuWfs          // Native GPU WFS delay-and-sum, gather (Metal/CUDA)
        , NativeGpuOutputBuffer // Native GPU WFS, scatter / write-time (Metal/CUDA)
#endif
    };

    ProcessingAlgorithm currentAlgorithm = ProcessingAlgorithm::InputBuffer;
    std::string currentDeviceId = "cpu";   // compute device for the GPU algorithm paths ("cpu"/"hip:0"/...)
    // User-visible input channel count: the parameter/addressing identity
    // (ValueTree, OSC, snapshots, patch rows, Map markers, meters).
    int numInputChannels = 4;

    // Renderer source count: rows of the WFS matrices, channels of
    // patchedInputBuffer, the count every algorithm/GPU backend is prepared
    // with. A mono channel is one render source; a stereo-pair channel is six
    // (primary slot + 5 derived slices appended past the visible inputs), per
    // spatcore::wfs::RenderSourceMap. Always recomputed alongside
    // numInputChannels; equal to it while no stereo channels exist.
    int numRenderSources = 4;

    // The retained slot map behind numRenderSources. Rebuilt only by
    // recomputeRenderSourceCount(), inside a ScopedAudioStructureChange, so
    // the audio callback may read it without synchronization. Initialized
    // to a valid EMPTY map: a default-constructed RenderSourceMap zero-fills
    // firstDerivedSlot, which would read as "derived slots at row 0".
    spatcore::wfs::RenderSourceMap renderSourceMap = []
    {
        spatcore::wfs::RenderSourceMap m;
        spatcore::wfs::RenderSourceMap::buildIdentity (0, m);
        return m;
    }();

    int numOutputChannels = 4;
    // Declared before the thread-owning members so it is destroyed AFTER them
    // (members destruct in reverse order) — workers may touch it while stopping.
    AudioWorkgroupCoordinator workgroupCoordinator;
    InputBufferAlgorithm inputAlgorithm;
    OutputBufferAlgorithm outputAlgorithm;
#if WFS_GPU_NATIVE
    NativeGpuWfsAlgorithm nativeGpuAlgorithm;
    NativeGpuOutputBufferAlgorithm nativeGpuOutputAlgorithm;
    int gpuPipelineStatTick = 0;          // 5 ms timer ticks -> 1 s underrun-stat cadence
    uint32_t gpuUnderrunsLogged = 0;      // last pipeline underrun total surfaced in the log
    int lastReverbGpuMode = 0;   // ReverbEngine::ReverbGpuStatus::Mode
    static constexpr int gpuFallbackMessageMs = 30000;
    juce::uint32 gpuFallbackShownMs = 0;   // 0 = never
    uint32_t reverbGpuUnderrunsLogged = 0; // last reverb-pump underrun total surfaced in the log
#endif
    int reverbLivenessTick = 0;           // 5 ms timer ticks -> 1 s reverb-liveness cadence
    uint32_t reverbLastBlockCount = 0;    // reverb engine block counter at the previous check
    int reverbStalledSeconds = 0;         // consecutive checks without a new reverb block

    int effectsUnderrunTick = 0;          // 5 ms timer ticks -> 1 s effects-underrun cadence
    uint64_t effectsUnderrunsLogged = 0;  // last effects-return underrun total surfaced in the log

    // Device-list bookkeeping for changeListenerCallback(): "Audio device
    // changed" alone does not say WHAT changed when the current device is the
    // same one, which is what a mid-show hub re-enumeration looks like.
    bool audioDeviceListsKnown = false;
    juce::StringArray knownInputDeviceNames, knownOutputDeviceNames;
    void logAudioDeviceListChanges();

    // macOS: HAL-level view of the open device (clock source, measured rate,
    // overloads, exclusive access). An empty shell elsewhere.
    CoreAudioDeviceDiagnostics coreAudioDiagnostics;
    // Device layer. deviceManager comes from AudioAppComponent, but its
    // AudioSourcePlayer is bypassed entirely: that player caps the callback
    // buffer at 128 channels, which silently kills every hardware channel above
    // it — metering, test tones and audio alike. ioCallback drives this
    // component's AudioSource methods directly instead, with a buffer indexed
    // by hardware channel so the patch matrix's column numbers are the real
    // connector numbers. deviceHost owns the open/restore policy that makes
    // "all channels enabled" actually stick.
    spatcore::io::DeviceHost deviceHost { deviceManager, WFSValueTreeState::maxHardwarePatchChannels };
    spatcore::io::DeviceIoCallback ioCallback { *this, WFSValueTreeState::maxHardwarePatchChannels };

    bool audioCallbacksAttached = false;
    std::atomic<bool> processingEnabled { false };
    std::atomic<bool> audioEngineStarted { false };
    std::atomic<double> currentDeviceSampleRate { 48000.0 };

    /** THE ONE RULE FOR RESHAPING WHAT THE AUDIO CALLBACK READS (audit
        2026-09-28, A1-A4): every change to a structure the callback touches -
        the channel and render-source counts, the render-source map, the
        routing matrices, the shared rings, the algorithm processors, the
        attenuation and EQ banks, the binaural processor's buffers - happens
        inside one of these scopes.

        The scope is raised under the device's callback lock, which JUCE holds
        for the whole of every block: taking it waits out a block already
        running, and every block after sees the count and outputs silence
        until the last scope ends. Nothing is ever done under the lock itself,
        so the device thread is held up only for the increment. Worker threads
        that read the same structures are not stopped by this; the teardown
        joins them (stopProcessingForConfigurationChange).

        Message thread only. Nests. */
    struct ScopedAudioStructureChange
    {
        explicit ScopedAudioStructureChange (MainComponent& owner);
        ~ScopedAudioStructureChange();

        MainComponent& owner;
        JUCE_DECLARE_NON_COPYABLE (ScopedAudioStructureChange)
    };

    std::atomic<int> audioStructureChanges { 0 };

    // Blocks the callback ran in full, and blocks it spent silent behind a
    // ScopedAudioStructureChange. Relaxed counters for the self-test
    // (WFS_TEST_ENGINE_RECONFIG), which proves the gate from both sides.
    std::atomic<uint32_t> audioBlocksProcessed { 0 };
    std::atomic<uint32_t> audioBlocksHeldOut { 0 };
    std::atomic<uint32_t> audioStructureScopesEntered { 0 };   // every scope, for the same self-test

    /** What the render-source map is built from. Comparing two of these says
        whether a rebuild would change the map, without touching it: a load
        with an unchanged layout (every snapshot recall) must not reshape
        anything the callback reads. */
    struct RenderSourceLayout
    {
        std::array<uint8_t, spatcore::wfs::RenderSourceMap::kMaxInputChannels> channelTypes {};
        int numInputs  = -1;    // -1: nothing built yet
        int numEffects = -1;

        bool operator== (const RenderSourceLayout& other) const
        {
            return numInputs == other.numInputs && numEffects == other.numEffects
                && channelTypes == other.channelTypes;
        }
        bool operator!= (const RenderSourceLayout& other) const { return ! (*this == other); }
    };

    /** The layout the tree describes now, for numInputChannels inputs. */
    RenderSourceLayout readRenderSourceLayout (int numInputs);

    /** The layout renderSourceMap was last built from. */
    RenderSourceLayout builtRenderSourceLayout;

    // Tracks previous sampler-playing state per input for transition detection
    // in the 50Hz remote-sender timer (message thread only).
    std::vector<uint8_t> prevSamplerPlaying;
    std::atomic<bool> soloReverbs { false };
    std::atomic<bool> muteReverbPre  { false };
    std::atomic<bool> muteReverbPost { false };

    // Effects: session-only, set by nothing until the Effects tab and its OSC
    // verbs exist. soloEffects is a calculation-engine mask on the direct rows
    // (only the effect returns reach the speakers); muteEffectsPre silences
    // the feed into every chain while the chains keep running, read on the
    // audio thread exactly as muteReverbPre is.
    std::atomic<bool> soloEffects { false };
    std::atomic<bool> muteEffectsPre { false };

    // Network OSC management
    std::unique_ptr<WFSNetwork::OSCManager> oscManager;

    // This computer's part in a main + backup pair; idle with no role set
    Pair::Manager pairManager;
    bool pairBannerPending = false;     // showPairStatus: the banner follows a moment later

    // Stage R4: local edits of this machine's state go to the other one, and
    // the other one's are applied here
    std::unique_ptr<Pair::TreeMirror> pairTreeMirror;
    void applyPairTreeBatch (const char* batch, int batchSize);
    juce::uint32 pairTreeSaidMs = 0;    // the last time a change that could not be applied was said
    juce::uint32 pairShapeSaidMs = 0;   // and a change of shape here
    int pairTreeUnsaid = 0;             // how many since

    // What is not in the state tree and the other machine must do too
    struct PairArrayMuteListener : ArrayMuteState::Listener
    {
        explicit PairArrayMuteListener (MainComponent& o) : owner (o) {}
        void arrayMuteChanged (int arrayId, bool muted) override;
        MainComponent& owner;
    };
    PairArrayMuteListener pairArrayMutes { *this };
    void applyPairCommand (const juce::OSCMessage& message);
    void applyPairFile (const juce::String& action, const juce::String& path, const juce::MemoryBlock& packed);
    void pairShowFileChanged (const juce::File& file, bool removed);
    void pairTransportAsked (bool effects, AutomOtionProcessor::Asked what, int slot);
    void pollPairFlags();
    void applyPairSwitches (int flags);

    // Stage R6: the follower's processing runs with the leader's
    void pollPairProcessing();                          // from the timer
    void applyPairProcessing (bool on, bool withAShow);                 // the leader's, taken by the one that follows
    int pairProcessingSaid = -1;                        // this machine's processing as last told or taken; -1 not looked at yet
    int pairLeaderProcessing = -1;                      // the leader's as last heard, for the one that follows
    juce::uint32 pairProcessingCheckMs = 0;             // when a start asked by the leader is checked; 0: not due
    bool pairProcessingKeptHere = false;                // switched at this follower's own screen, against the leader's: a show taken does not undo it

    // Stage R5, in step: the leader's summary of its show, the follower's verdict
    void pollPairStep();                                    // from the timer: twice a second

    // The second seat: what is pressed at each computer of a pair is shown at
    // the other, and not to be pressed there (gui/PressLayer.h). A control
    // travels as its PLACE in the window - the tab, the channel that tab
    // shows, the way down to the control - never as a parameter, so no table
    // of which control edits what is needed.
    void pollPairPresses();                                 // from the timer: ten times a second
    juce::String pressPlaceOf (juce::Component& control);   // empty for what has no place to say
    juce::Component* pressControlAt (const juce::String& place);
    int pressContextOfTab (int tabIndex) const;             // the channel that tab shows, or 0
    juce::StringArray pairPressesSent, pairPressesHeard;
    juce::uint32 pairPressesSentMs = 0, pairPressesHeardMs = 0, pairPressesPolledMs = 0;
    juce::uint32 pairPressRefusedSaidMs = 0;
    std::vector<juce::Component*> pairHeldShown;    // compared, never used: what the layer was last given for the other seat
    bool pairPressesForTest = false;                // what is "heard" was put there by runPressLayerTest, with no pair
    static void stampSeatOrder (juce::Component& parent);   // each child's place among its siblings, whatever comes to the front later
    void applyPairStepFrame (const juce::OSCMessage& message);
    std::vector<std::pair<juce::String, juce::var>> pairValuesForControllers();    // /wfs/pair/<name> (stage R7, W2)
    void pairCommandFromNetwork (const juce::String& command, const juce::String& senderIP);
    void pairRealignFromScreen();

    // The second seat: a cue asked for at the screen of the computer that follows is
    // written by the one that sends, which is the one QLab and Go.dot talk to
    bool pairPassExportUp (const juce::String& kind, const std::function<void (juce::OSCMessage&)>& fill);
    void pairExportForTheOther (const juce::OSCMessage& message);
    bool pairExportIsForTheOther = false;           // while a cue asked by the other computer is set off
    /** What is said of the cue being set off, now and when it is done: here, and
        at the other computer when it was asked there. */
    std::function<void (const juce::String&)> exportVoice();
    static std::function<void (const juce::String&)> sayQLabFailed (std::function<void (const juce::String&)> say);
    juce::uint32 exportSaidMs = 0;                  // when the last of it was shown
    static constexpr int exportSaidForMs = 3000;
    juce::uint32 pairSeatSentMs = 0;                // when the show last went to the other machine
    juce::uint32 pairCommandLogMs = 0;              // the log of commands from the network: a few lines, then one every two seconds
    int pairCommandLogBudget = 6;
    juce::uint32 pairValuesPushedMs = 0;
    juce::String pairPeerShowLogged;
    juce::uint32 pairPortsLookedMs = 0;
    int pairBesideBits();                                   // the array mutes and the four switches, as the seat says them
    void pairScanMedia();                                   // the show's IR, sample and SOFA files, listed on a thread of its own
    void pairMediaScanned (const juce::File& folder, const juce::StringArray& entries);
    std::unique_ptr<Pair::ShowDigest> pairDigest;           // made when a pair links, gone when the role is
    juce::uint32 pairStepSaidMs = 0;
    Pair::ShowDigest::Sums pairLeaderSums;                  // the leader's last summary, for the one that follows
    int pairLeaderQuietMs = 0, pairLeaderBits = 0;
    juce::String pairLeaderSummaryFolder;
    juce::uint32 pairLeaderSummaryAtMs = 0;                 // 0: none yet
    bool pairLeaderSummaryNew = false;
    int pairStepState = -1;                                 // what the last comparison at rest found: 1 the same, 0 not, -1 none yet
    juce::String pairStepDiffers;
    int pairStepMisses = 0;                                 // comparisons in a row that did not agree
    juce::String pairStepAskedFor;                          // the sections the show was last asked for, and when
    juce::uint32 pairStepAskedMs = 0;
    juce::uint32 pairStepComparedMs = 0, pairStepRestlessSaidMs = 0;
    int pairStepLogged = -2;
    juce::String pairStepLoggedWhat;
    int pairPeerStepLogged = -2;
    juce::String pairPeerStepLoggedWhat;
    juce::String pairPeerDevice;                            // the follower's audio device, xruns and CPU as last told (for R7)
    int pairPeerXruns = -1, pairPeerCpu = -1;
    void pairForgetPeerStep();                              // the other one is not known to say anything
    juce::uint32 pairPeerSilentSinceMs = 0;                 // since when the follower makes no sound while this one does; 0: it does
    juce::StringArray pairMediaMine, pairMediaTheirs, pairMediaSent, pairMediaMissing;
    bool pairMediaMineKnown = false, pairMediaTheirsKnown = false, pairMediaScanning = false, pairMediaToSend = true, pairMediaCompareDue = false;
    juce::uint32 pairMediaScannedMs = 0;
    juce::File pairMediaFolder;                             // the show folder the list is of
    bool pairTrackingOn = false;                            // the show's tracking switch, as the numbers were last worked out with
    juce::uint32 pairPeerVerdictAtMs = 0;                   // when the one that follows last said its verdict; 0: never

    // Stage R5, the seat: the leader's whole show for the one that follows
    void pollPairSeat();                                    // from the timer: what is due
    void pairWantSeat (int delayMs, const juce::String& why);       // the leader's: send the show, a moment from now
    void pairAskRealign (const juce::String& why);          // the follower's: ask for it
    void pairSendSeat();
    void applyPairSeat (const juce::OSCMessage& message);
    void pairSendSnapshotList();
    void pairSendSnapshotFile (const juce::File& file, bool removed);
    void applyPairSnapshotList (const juce::OSCMessage& message);
    juce::String pairShowFolderName() const;
    bool pairSeatWanted = false;
    juce::uint32 pairSeatDueMs = 0;
    juce::String pairSeatWhy;
    bool pairWasFollowing = false;          // linked and following at the last look
    bool pairSeatAwaited = false;           // asked for the show, and none has come since: asked again
    int pairAsksUnanswered = 0;             // how many times in a row
    int pairTakesFailed = 0;                // shows that could not be taken, in a row: asked again twice, no more
    struct PairTake { bool ok = false; bool applied = false; juce::String why; };
    PairTake pairTakeShowWhole (juce::ValueTree incoming, bool takePatch);
    static juce::String pairPathIn (const juce::File& file, const juce::File& folder);
    static bool isAPairSnapshotPath (const juce::String& path);
    juce::StringArray pairFilesWanted;      // snapshot files the other machine asked for, sent one a tick
    juce::uint32 pairSnapshotsRefreshMs = 0;    // when the lists that show the snapshots are looked at again; 0: not due
    struct PairPrint { juce::int64 size = 0; juce::int64 modified = 0; juce::String print; };
    std::map<juce::String, PairPrint> pairPrints;       // a snapshot file's fingerprint, kept while the file is what it was
    juce::String pairPrintOf (const juce::File& file);
    juce::uint32 pairRealignAskedMs = 0;
    juce::String pairRealignWhy;            // asked as soon as two seconds have passed since the last asking
    juce::MemoryBlock pairSeatParts;        // the parts of a seat as they come
    int pairSeatNextPart = 0;
    juce::String pairLeaderFolder;          // the leader's show folder, as its last seat or list said
    bool pairFolderSaid = false;            // that the two folders differ, once
    juce::uint64 pairGapsSeen = 0;
    int pairBreaksSeen = 0;
    int pairFlagsSaid = -1;             // the mute and solo switches as last told or heard: bit 0 Solo Reverbs, 1 Mute Pre, 2 Mute Post, 3 Solo Effects
    juce::StringArray pairStoresPending;    // sections stored in this turn of the message loop, told together

    // How long past the link's timeout a following machine keeps what it holds
    // back: a leader that is there and acts on nothing (a show being opened)
    // may be gone when it stops, and what arrived meanwhile is then this
    // machine's to act on. The ring is bounded by count and size anyway.
    static constexpr int pairHoldBackExtraMs = 15000;

    // MCP server (AI control surface — Phase 1 Block 3 skeleton).
    // Started after the audio engine + parameter system are ready; the
    // NetworkTab UI surfaces start/stop/port in Phase 1 Block 6.
    std::unique_ptr<WFSNetwork::MCPServer> mcpServer;

    // Phase 5c: growing-toast overlay rendering AI-undo records. Owned
    // here so it can sit on top of the tab interface; positioned via
    // resized().
    std::unique_ptr<MCPUndoOverlay> mcpUndoOverlay;

    // What is being pressed, dimmed and boxed: one layer over the whole window
    std::unique_ptr<PressLayer> pressLayer;
    std::function<void()> pressLayerTestStep;

    // Stream Deck+ physical controller
    std::unique_ptr<StreamDeckManager> streamDeckManager;
    std::weak_ptr<bool> effectsEditOnMapDeckState;   // what its Edit on Map button shows

   #if JUCE_MAC
    // External USB multitouch panels: macOS flattens them to one pointer, so
    // spatcore reads their HID reports and hands each finger to JUCE as a
    // touch source (needs the canUseTouch JUCE patch and Input Monitoring).
    std::unique_ptr<spatcore::controllers::MacHidTouchManager> macTouchManager;

    // System Config > Touch Screens, and the "touch the circle" overlays that
    // assign each panel to its display. The overlays come up by themselves,
    // once per panel and session, when a panel has no display while two or
    // more are connected.
    std::unique_ptr<MacTouchPanelsWindow> touchPanelsWindow;
    std::unique_ptr<TouchIdentifySession> touchIdentify;
    std::set<juce::String> touchIdentifyOffered;
    void startTouchIdentify();
   #endif

    // Input controllers (SpaceMouse, joystick, gamepad)
    std::unique_ptr<ControllerManager> controllerManager;

    // ROLI Lightpad Block controllers
    std::unique_ptr<LightpadManager> lightpadManager;

    // MIDI note -> snapshot recall. Owned here, next to the other controller
    // managers, NOT by AudioInterfaceWindow (which is stopped-only and lazily
    // constructed, so a listener living there would be absent during a show).
    std::unique_ptr<MidiSnapshotTrigger> midiSnapshotTrigger;
    bool snapshotRecallInProgress = false;   // message thread only

    // The binding index follows the snapshot files, so it is rebuilt when the
    // folder changes outside the app too (a rename or copy in Explorer).
    juce::int64 snapshotFolderSignature = 0;
    int snapshotFolderPollTick = 0;          // 5 ms timer ticks -> 1 s poll
    void reportMidiPortState (MidiSnapshotTrigger::PortState previous,
                              MidiSnapshotTrigger::PortState current);

    // WFS calculation engine (computes delays, levels, HF attenuation)
    std::unique_ptr<WFSCalculationEngine> calculationEngine;

    // Binaural solo monitoring
    std::unique_ptr<BinauralCalculationEngine> binauralCalcEngine;
    std::unique_ptr<BinauralProcessor> binauralProcessor;

    // Head-orientation sources for the binaural HRTF modes ("manual" +
    // future USB trackers). Declared after binauralProcessor: destroyed
    // first is fine — the processor's worker is stopped in our destructor
    // before members go away, and sources must outlive the running worker.
    std::unique_ptr<HeadTrackerManager> headTrackerManager;
    std::unique_ptr<HeadTrackerSetupWindow> headTrackerSetupWindow;   // Head Tracking > Set up boards; asks the manager
    juce::String lastAppliedHeadTrackerSource;
    juce::uint32 lastHeadTrackerRebindMs = 0;   // rate-limits the re-bind probe
    juce::uint32 headTrackerRetryMs = 500;      // grows while the tracker will not open
    bool binauralNoDeviceWarned = false;   // one warning per enable attempt without a device

    // Shared input ring buffers (written by audio callback, read by algorithm + reverb thread)
    std::vector<std::unique_ptr<SharedInputRingBuffer>> sharedInputBuffers;

    // Reverb-return taps for the binaural monitor (written by the audio
    // callback post node-trim, read by the binaural worker with its own
    // cursors; the engine's SPSC node rings must never be double-read)
    std::vector<std::unique_ptr<SharedInputRingBuffer>> sharedReverbReturnBuffers;

    // Reverb feed thread (computes reverb feeds off the audio callback)
    std::unique_ptr<ReverbFeedThread> reverbFeedThread;

    // Reverb return -> speaker distribution (delay + air absorption + level,
    // consuming the return matrices the calculation engine already produced)
    ReverbReturnProcessor reverbReturnProcessor;

    // Reverb engine (thread-based DSP processing)
    std::unique_ptr<ReverbEngine> reverbEngine;

    // Reads the IR file off the message thread (re-audit B4). Declared after
    // reverbEngine, which it feeds, so it is destroyed first.
    std::unique_ptr<ReverbIRLoader> reverbIRLoader;

    // The effects engine host (spatcore's EffectsEngine plus the cook, the pop
    // and the config). Declared AFTER the calculation engine and the shared
    // rings, so it is destroyed before both: the engine caches raw pointers
    // into the rings and the feed matrices (see EffectsHost.h).
    std::unique_ptr<EffectsHost> effectsHost;
    bool effectsTraceEnabled = false;      // WFS_EFFECTS_TRACE: one telemetry block per second in the log
    int effectsTraceTick = 0;
    uint32_t lastLoggedEffectCycleMask = 0;
    juce::AudioBuffer<float> reverbFeedBuffer;    // numReverbs channels, accumulates per-node feed sums
    juce::AudioBuffer<float> reverbReturnBuffer;  // numReverbs channels, receives wet reverb output
    std::vector<float> reverbFeedTemp;            // Temporary per-sample feed accumulation
    int reverbSRRatio = 1;                       // systemSR / reverbSR (integer, 1 = no conversion)
    juce::AudioBuffer<float> reverbDownsampleBuf; // downsampled feed buffer
    juce::AudioBuffer<float> reverbUpsampleBuf;   // downsampled return buffer
    std::vector<float> reverbUpsampleLast;          // per reverb: the last sample of the block before
#if REVERB_DIAGNOSTICS
    std::unique_ptr<ReverbDiagnosticReporter> reverbDiagReporter;
#endif

    // LFO processor for input position modulation
    std::unique_ptr<LFOProcessor> lfoProcessor;

    // AutomOtion processor for programmed input position movement
    std::unique_ptr<AutomOtionProcessor> automOtionProcessor;
    // The same processor over the effect returns. Its movements never reach the
    // tree: they are published as an offset the calculation engine adds.
    std::unique_ptr<AutomOtionProcessor> effectOtomoProcessor;
    // The LFO over the effect returns, in the same offset mode: its offsets go
    // to the engine's second slot and add to the AutomOtion's.
    std::unique_ptr<LFOProcessor> effectLfoProcessor;

    // Input speed limiter for smooth position movement
    std::unique_ptr<InputSpeedLimiter> speedLimiter;
    ChannelOrderWatch speedLimiterChannelOrder, samplerChannelOrder;

    /** The effects changed places: the scope of the next snapshot and the marks of
        what was edited go by place, and follow. False `sameShow` only looks. */
    void followEffectOrder (bool sameShow);
    /** Where the effect the Effects tab shows is in the list, -1 for none. */
    int getShownEffectSlot() const;
    std::vector<std::pair<juce::ValueTree, int>> effectsSeen;   // node and number, by slot

    // Gradient map evaluators (one per input channel, bitmap-based O(1) lookup)
    std::vector<std::unique_ptr<GradientMapEvaluator>> gradientMapEvaluators;

    // Per-channel sampler engine manager
    std::unique_ptr<SamplerManager> samplerManager;

    // Track last remote position timestamp per channel for auto-stop recording
    // Key: channelIndex, Value: timestamp in milliseconds
    std::map<int, juce::int64> remoteWaypointTimestamps;
    static constexpr int remoteWaypointTimeoutMs = 500;  // Auto-stop after 500ms of no positions

    // Track last sent composite deltas to Remote targets
    // Key: inputIndex (0-based), Value: (deltaX, deltaY)
    std::map<int, std::pair<float, float>> lastSentCompositeDeltas;

    // /remote/vis/* mirroring: matrix recalcs mark this pending; timerCallback
    // drains it at most every visSendIntervalMs (trailing edge, so the final
    // state of a drag always goes out), and repeats the current state once
    // nothing has gone to every tablet for visKeepaliveIntervalMs, so a static
    // scene still recovers a tablet that lost a send. lastVisSendMs is on
    // Time::getMillisecondCounter and compared by unsigned subtraction, which
    // stays correct across the counter's ~49.7-day wrap and ignores wall-clock
    // steps (an int64 holding that counter would stop the drain after a wrap).
    bool visSendPending = false;
    juce::uint32 lastVisSendMs = 0;
    static constexpr int visSendIntervalMs = 100;
    static constexpr int visKeepaliveIntervalMs = 2000;

    // Send /remote/vis/config + outputArrays, /remote/vis/selection and the
    // delays+levels rows for the current selection (and per-tablet pinned
    // channels) to connected Remote targets. targetIndex == -1 sends to all
    // and restarts the keepalive. Message thread only.
    void sendVisualisationToRemotes(int targetIndex = -1);

    // Live Source Tamer engine for per-speaker gain reduction
    std::unique_ptr<LiveSourceTamerEngine> lsTamerEngine;

    // Test signal generator for audio interface testing
    std::unique_ptr<TestSignalGenerator> testSignalGenerator;

    // Audio patch matrices: hardware channel → WFS channel mappings
    // inputPatchMap[hardwareChannel] = wfsChannel (-1 if unmapped)
    std::vector<int> inputPatchMap;
    // outputPatchMap[wfsChannel] = hardwareChannel (-1 if unmapped)
    std::vector<int> outputPatchMap;
    // Row-keyed hardware columns for stereo-pair rows: the two patched
    // columns sorted ascending (lower = L), -1 when unpatched. Rebuilt by
    // loadAudioPatches() alongside inputPatchMap.
    std::vector<int> inputPatchPrimaryHw;
    std::vector<int> inputPatchSecondaryHw;
    // Temporary buffers for patch application
    juce::AudioBuffer<float> patchedInputBuffer;
    // Raw L/R of stereo-pair channels, 2 channels per stereo ordinal
    // (2k = L, 2k+1 = R). Written only by applyInputPatch(); the
    // decomposition stage is the sole writer of the channels' slots in
    // patchedInputBuffer, so no aliasing is possible inside process().
    juce::AudioBuffer<float> stereoRawBuffer;
    // Stereo-pair decomposition backends (pass-through in Phase 0)
    std::unique_ptr<StereoChannelManager> stereoChannelManager;

    // Both arrays below are message-thread state: refreshStereoSliceGeometry()
    // on the 50 Hz timer is the only writer and the MapTab callback the only
    // reader, both on that same thread, so neither carries synchronization —
    // the discipline the LFO/sampler Map callbacks already follow. They are
    // indexed by channel SLOT, so recomputeRenderSourceCount() must clear them
    // whenever the slots are rebuilt.

    // Per-channel automatic spread axis, carried across ticks so
    // WFSStereoImage::followAxis() can rate-limit how fast it turns. Retaining
    // it is the whole point: it is what stops a source crossing the middle of an
    // in-the-round rig from whipping its legs around and swapping left for
    // right, without the exit snap the old hold-inside-a-disc version had.
    std::array<WFSStereoImage::AxisFollower, WFSParameterDefaults::maxInputChannels> stereoAxisState {};

    // Timestamp of the last refreshStereoSliceGeometry() pass, so the axis rate
    // limit runs on measured time. A hardcoded 20 ms would under-rotate exactly
    // when the message thread has stalled, which is when the anchor has moved
    // furthest. Negative until the first pass.
    double lastStereoAxisTickMs = -1.0;

    // Sub-degree remainder of Space Mouse Shift+twist on the stereo axis
    // (the axis offset is an integer; a 50 Hz tick is often < 1 degree).
    float stereoAxisControllerAccum = 0.0f;

    // Absolute stage-metre leg positions, cached from the very offsets the
    // engine was handed on the same tick. The Map reads these instead of
    // recomputing, so it cannot draw an image the renderer is not producing.
    // Stays invalid for mono channels and for a stereo channel not yet placed.
    struct StereoImageLegs { bool valid = false; juce::Point<float> left, right; };
    std::array<StereoImageLegs, WFSParameterDefaults::maxInputChannels> stereoImageLegs {};

    // Set when a slot rebuild throws away legs that were valid, and consumed by
    // the next refreshStereoSliceGeometry(). Without it, retiring the LAST
    // stereo channel is invisible to the refresh — it early-outs on a mono-only
    // show — and the Map would keep the bar it last painted for ever.
    bool stereoImageLegsDirty = false;

    juce::AudioBuffer<float> patchedOutputBuffer;
    juce::AudioBuffer<float> wfsOutputBuffer;  // Algorithm writes here, then single remap to HW outputs

    // Drawn on the Map, and not in the tree: it has to be told when they end too
    bool samplerWasPlaying = false, effectWasMoving = false;

    // Routing matrix: delays[inputChannel * numOutputChannels + outputChannel]
    std::vector<float> delayTimesMs;
    // Gain matrix: levels[inputChannel * numOutputChannels + outputChannel]
    std::vector<float> levels;
    // HF attenuation matrix (dB): hfAttenuation[inputChannel * numOutputChannels + outputChannel]
    std::vector<float> hfAttenuation;

    // Floor Reflection matrices: [inputChannel * numOutputChannels + outputChannel]
    std::vector<float> frDelayTimesMs;   // Extra delay for reflected path (ms)
    std::vector<float> frLevels;         // Linear gain for reflected signal
    std::vector<float> frHFAttenuation;  // HF attenuation for reflected path (dB)

    // Random generator with ramping and exponential smoothing (temporary for testing)
    std::vector<float> targetDelayTimesMs;      // Current ramp targets (updated every tick)
    std::vector<float> targetLevels;            // Current ramp targets (updated every tick)
    std::vector<float> targetFRLevels;          // FR level ramp targets (FR fades in/out like direct)
    std::vector<float> finalTargetDelayTimesMs; // Final destination for 1-second ramp
    std::vector<float> finalTargetLevels;       // Final destination for 1-second ramp
    std::vector<float> startDelayTimesMs;       // Starting values for 1-second ramp
    std::vector<float> startLevels;             // Starting values for 1-second ramp
    float delaySmoothingFactor = 0.03f;          // ~100ms time constant (slow for Doppler-free delay changes)
    float levelSmoothingFactor = 0.05f;          // ~50ms time constant (faster for levels, less artifact-prone)
    int timerTicksSinceLastRandom = 0;
    ControlClock controlClock;          // how long each 50 Hz tick really stands for (Helpers/ControlClock.h)
    const int rampDurationTicks = 200;          // 1 second at 5ms per tick
    int patchSaveCountdown = 0;                 // Debounce timer for auto-saving patch (0 = idle)
    bool patchSaveFailing = false;              // The last patch auto-save failed (logged once, retried)
    juce::Random random;

    // Master level gain (smoothed for click-free operation).
    // Linear (not Multiplicative): the dB->gain target reaches exactly 0 at the
    // -92 dB floor, and Multiplicative smoothing cannot ramp to/from 0 (it produces
    // a NaN burst -> loud crack on the PA; the JUCE guard is only a debug jassert).
    std::atomic<float> masterLevelGainTarget { 1.0f };
    juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear> masterLevelGain;

    // Per-output attenuation (smoothed, click-free). Targets live in an atomic[]
    // because std::atomic is not movable and can't go in a std::vector. The
    // SmoothedValue array is audio-thread-only.
    std::unique_ptr<std::atomic<float>[]> outputAttenuationTargets;
    int outputAttenuationTargetsCount = 0;
    // Linear smoothing: target reaches 0 at the -92 dB floor; Multiplicative would
    // NaN when ramping from 0 (raising an output off the bottom) -> loud crack.
    std::vector<juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear>> outputAttenuationGains;

    // Per-output 6-band parametric EQ. Sized via prepare() inside
    // resizeOutputAttenuation(); coefficients pushed from timerCallback.
    OutputEQProcessor outputEQProcessor;

    // Per-reverb return attenuation (smoothed). Applied to each reverb's wet output
    // signal before mixing into WFS outputs, so the reverb engine runs at full level
    // internally but contributes less to the mix.
    std::unique_ptr<std::atomic<float>[]> reverbAttenuationTargets;
    int reverbAttenuationTargetsCount = 0;
    // Linear smoothing: same reason as outputAttenuationGains (0 at the -92 dB floor).
    std::vector<juce::SmoothedValue<float, juce::ValueSmoothingTypes::Linear>> reverbAttenuationGains;

    // Track device type and device name changes
    juce::String lastSavedDeviceType;
    juce::String lastSavedDeviceName;

    // IR parameter change tracking (avoid redundant pushes every timer tick)
    std::optional<juce::String> lastPushedIRName;   // ir/ folder and stored name
    std::optional<juce::String> lastPushedIRKey;    // the file itself: path, size, time; empty = no IR
    bool irRecheckPending = false;                  // a reload may have replaced the file
    float lastPushedIRTrim = -1.0f;
    double reverbExtraDelayLoggedMs = 0.0;      // what the log has said of ReverbEngine::getExtraDelayMs()
    float lastPushedIRLength = -1.0f;

    // Binaural SOFA (HRTF) set tracking: the 50 Hz poll reloads/re-cooks when
    // the file|sampleRate|blockSize key changes; loads run on a detached
    // thread and publish back through the message thread (alive-guarded).
    juce::String lastPushedSofaKey;
    std::atomic<bool> sofaLoadInProgress { false };
    std::shared_ptr<bool> sofaLoadAlive = std::make_shared<bool> (true);
    void updateBinauralSofaSet();
    juce::File resolveBinauralSofaFile (const juce::String& fileName, double sampleRate) const;

    // Algorithm type change tracking for session logging
    int lastLoggedAlgoType = -1;

    // Xrun detection for session logging
    int lastXRunCount = 0;
    bool deviceRestoreComplete = false;  // Prevents saving fallback device during startup

    // The audio device as the settings held it when the app was launched, and
    // how many times opening it was tried (the try at launch included).
    juce::String launchDeviceStateXml, launchDeviceType, launchDeviceName;
    int launchDeviceTries = 0;

    // The operator went to the audio settings: the saved device is not tried
    // again behind them, whatever they left there (another device, or none)
    bool savedDeviceRetriesEnded = false;

    /** Opens the device saved at the last exit, at launch. On an unattended
        launch a device that is not there yet is tried again a few times,
        further apart each time: an app started at login can be up before the
        driver or the interface is. An attended launch tries once, as before. */
    void openSavedAudioDevice();
    bool tryOpenSavedAudioDevice (juce::String& whyNot);

    void attachAudioCallbacksIfNeeded();
    void resizeRoutingMatrices();

    /** Recompute numRenderSources from numInputChannels and the channel types.
        Must run whenever numInputChannels is assigned — the renderer dimension
        may never drift from the channel dimension it derives from. The map
        itself is rebuilt only when its layout changed, and then only inside a
        ScopedAudioStructureChange (it takes its own; the caller holds the one
        that also covers the matrices sized from it). */
    void recomputeRenderSourceCount();

    /** Hidden diagnostic (WFS_TEST_CHANNEL_LIST=1): drives the structural
        channel ops (append, delete-with-gap, type flip, gap reuse, budgets),
        asserts the fresh-session renumbering and then the stable-number
        invariants after every step and logs PASS/FAIL lines to the session
        log. */
    void runChannelListSelfTest();

    /** Hidden diagnostic (WFS_TEST_CHANNEL_ORDER=1): outputs put in another
        order, added and taken out, on states of its own (ChannelOrderSelfTest)
        and then on the live engine, which has to follow. */
    void runChannelOrderSelfTest();

    /** Hidden diagnostic (WFS_TEST_SHOW_FILES=1): what a folder holds after
        stores and auto-saves, and what opening it gives (ShowFilesSelfTest). */
    void runShowFilesSelfTest();

    /** Hidden diagnostic (WFS_TEST_HEADTRACK_SETUP=1): new boards made into
        head trackers, without one (HeadTrackerBoardsSelfTest). */
    void runHeadTrackerBoardsSelfTest();

    /** Hidden diagnostic (WFS_TEST_SYSTEM_IMPORT=1, or the path of a file, which
        is then listed too): speaker systems of other makers, read and rearranged
        (SystemImportSelfTest), then written to the live outputs. */
    void runSystemImportSelfTest (const juce::String& file);

    /** Hidden diagnostic (WFS_TEST_DEVICE_LOSS=1): the audio interface goes,
        refuses to open again, comes back, or stops asking for sound. With two
        interfaces that do not exist (FakeAudioDevices). */
    void runDeviceLossSelfTest();

    /** Hidden diagnostic (WFS_TEST_STEREO_GEOMETRY=1): drives the pure
        WFSStereoImage mapping — no audio device, no GUI, no ValueTree — and
        asserts the invariants the stereo image is sold on: a width that means
        the same distance at every bearing, an exactly null image at width 0, a
        latch that holds through the origin, and the axis-offset sign and
        composition rules. Logs PASS/FAIL lines to the session log. */
    void runStereoGeometrySelfTest();

    /** Hidden diagnostic (WFS_TEST_MAP_SHAPES=1): the Map's drawn shapes and
        their tablet encoding, pure (no session state touched): XML round trip
        with string-typed properties, wholesale list replacement, the gradient
        conversions (an open line closes, a 2-point line has no gradient form),
        freehand simplification, re-centring, and the /remote/map/* chunking
        staying under one datagram. Logs PASS/FAIL lines to the session log. */
    void runMapShapesSelfTest();

    /** WFS_TEST_LAUNCH_OPTIONS=1 - how a command line is read (LaunchOptions):
        the show with and without quotes, options before and after it, an
        option this version does not know. Pure: touches no state. */
    void runLaunchOptionsSelfTest();

    /** WFS_TEST_PAIR=1 - the seat rules of a main and a backup processor
        (Network/Pair/PairSeat.h). Pure: touches no state. */
    void runPairSelfTest();

    /** WFS_TEST_MCP_SURFACE=1 — walk the generated MCP manifest and report every
        advertised parameter the state cannot actually write. Exists because the
        write seam has no failure channel of its own: a tool whose parameter does
        not resolve used to answer ok and change nothing. */
    void runMcpSurfaceSelfTest();

    /** WFS_TEST_LS_PERSIST=1 — export the input config with the Live Source Tamer
        toggles on, clear them, import it back, and check they return. Guards the
        toggles against being put back on the never-persisted list, which once
        made a saved session reload with the tamer silently off. */
    void runLiveSourcePersistSelfTest();

    /** WFS_TEST_ARRAY_ATTEN_PERSIST=1 — the ten per-input array attenuations
        through every store and recall: an exported and re-imported input config
        (with an out-of-range file value refused), a snapshot store and recall
        with and without them in scope, a When Saving store, the scope trim's
        number-to-slot pairing, a write to a channel missing the property, and
        the typing of the tablet echo for values held as text. Restores the
        values and the project folder it touched. */
    void runArrayAttenPersistSelfTest();

    /** WFS_TEST_MUTES_PERSIST=1 — the per-input output mute lists: the list
        format and the store's guard against a bare number, one-output edits,
        an exported and re-imported input config, a snapshot store and recall,
        the QLab cues built from that snapshot (every one parsed back through the
        OSC router), the OSC argument forms, and outputs added by a count change.
        Restores the lists, the output count and the project folder it touched,
        but latches the channel numbers: run it in a throwaway session. */
    void runInputMutesPersistSelfTest();

    /** WFS_TEST_VALUE_GATES=1 — the gates of audit 2026-09-28 N2 and S1, with
        no network: the OSC and tablet value reader on constructed messages
        (a number for a bounded parameter, text for a name), the store's rule
        for strings, NaN and infinity at a bounded parameter, the clamp where
        an attenuation becomes a gain, and the snapshot-name resolver, in a
        scratch project folder. Restores the values and the project folder it
        touched, but storing its one good snapshot latches the channel
        numbers: run it in a throwaway session. */
    void runValueGatesSelfTest();

    /** WFS_TEST_ENGINE_RECONFIG=1 (with WFS_TEST_AUTOSTART_PROCESSING=1 and a
        project on the command line) — audit 2026-09-28 A1-A4, with the device
        really calling back: ScopedAudioStructureChange holds every block out
        and lets them back; a same-shape reload keeps processing and never
        raises it; a reload that changes the output count stops processing and
        leaves every buffer the callback reads at the new size; an algorithm
        switch and twenty reshape cycles, processing on and in the binaural-only
        path, keep the app alive with the shape right after every step. Ends
        with processing stopped, so the session quits without the
        running-processing prompt. Changes the session's output count on the
        way: run it in a throwaway session. */
    void runEngineReconfigSelfTest();

    /** WFS_TEST_RENDER_UI=<folder>: every main tab and the Snapshot Scope window
        (both family grids) rendered offscreen to PNG files. */
    void renderUiSnapshots (const juce::File& dir);

    /** WFS_TEST_PRESS_LAYER=<folder>: on every main tab, one control of each
        kind pressed by an injected touch (ComponentPeer::handleMouseEvent, the
        mouse is not moved), the window around it rendered to a
        PNG while the press lasts, and what was boxed written to the log. The
        touch is let go away from the control, so no button fires. The window
        stays on top of the others for the run: JUCE gives a press only to the
        window that is on top where it lands. */
    void runPressLayerTest (const juce::File& dir);     // and WFS_TEST_PAIR_PRESS, for the second seat's wire (the constructor's end)

    /** WFS_TEST_TOUCH_INJECT=1 — the gate for the macOS touch panel backend:
        two fingers injected through ComponentPeer::handleMouseEvent as JUCE
        touch sources, on the markers of inputs 1 and 2, dragged apart and
        lifted. Passes when the Map sees two distinct touch sources and each
        input follows its own finger. Restores what it touched. */
    void runTouchInjectionSelfTest();

    /** A mono row may hold at most one hardware column. Clears any extra
        columns (keeping the lowest = L) left behind when a count change
        moves the mono/stereo boundary. */
    void sanitizeMonoPatchRows();

    /** Audio thread. Runs every stereo-pair channel's decomposition backend:
        stereoRawBuffer L/R → the channel's 6 slots of patchedInputBuffer.
        Called from BOTH audio paths (WFS processing and binaural-only),
        after the AutomOtion fade and before the shared-ring publish. */
    void runStereoDecompositionStage (int startSample, int numSamples) noexcept;

    /** Audio thread. The input level meters: peak + RMS per render source,
        measured on patchedInputBuffer once the decomposition above has filled
        it. Called from BOTH audio paths, immediately after that stage.

        Here rather than inside a WFS algorithm because an input level is a
        property of the input, not of anything downstream — and the binaural-only
        path runs no algorithm at all, so anything that asked one for input
        levels read silence while audio was flowing. */
    void meterRenderSourceInputs (int startSample, int numSamples) noexcept;

    /** Re-index the calculation engine's input x effect matrices from their
        fixed 32-wide stride into the live-width block the Inputs tab reads.
        Returns the number of effects packed, 0 when there are none. */
    int packEffectVisualisationRows (std::vector<float>& delays,
                                     std::vector<float>& levels,
                                     std::vector<float>& hf) const;

    /** Audio-thread-private: how many render sources the previous block metered,
        so slots retired by a channel-count change get silenced instead of
        holding their last reading. */
    int lastMeteredRenderSources = 0;

    /** 50 Hz. Maps each stereo channel's published slice states (azimuth,
        normalized ±1) through inputStereoWidth in METRES and the channel's
        spread axis to metre offsets, pushes them into the calculation engine
        and caches the pair's legs for the Map. Reads no speaker position, so
        the result means the same thing on every array shape.

        Returns true when the cached legs the Map draws from actually changed
        this pass (including a channel gaining or losing them), which is the
        only signal that asks the Map to repaint for a stereo image edit. */
    bool refreshStereoSliceGeometry();
    void resizeOutputAttenuation(int numOut, double sampleRate);
    void resizeReverbAttenuation(int numReverbs, double sampleRate);
    void updateAttenuationTargets();
    void updateOutputEQ();
    void stopProcessingForConfigurationChange();
    // Builds sharedInputBuffers + reverbFeedThread and wires the binaural monitor.
    // Called from startAudioEngine() and rebuilt by prepareToPlay() after a device
    // restart (releaseResources() tears these down; this re-creates them).
    void setupSharedInputFeed(int blockSize, double sampleRate);
    // One binaural reverb tap per reverb node. The binaural worker must be
    // stopped and the callback held out: both hold raw pointers into the rings.
    void rebuildBinauralReverbTaps(int blockSize, int numReverbs);
    void loadAudioPatches();  // Load input/output patch matrices from ValueTree
    void applyInputPatch(const juce::AudioSourceChannelInfo& bufferToFill);  // Apply input patching
    void applyOutputPatch(const juce::AudioSourceChannelInfo& bufferToFill,
                          const juce::AudioBuffer<float>& wfsOutput); // Single-pass WFS→HW remap

    // Handlers for callbacks from System Config tab
    void handleProcessingChange(bool enabled);

    /** Silence what the delay lines, the rings and the reverb still hold, once
        processing has stopped. */
    void clearHeldSound();

    /** The one funnel every structural channel edit reaches - add, remove,
        move, type flip, count edit, config load. It reads all four channel
        counts (inputs, outputs, reverbs, effects) from the parameter tree
        itself: every caller used to pass three of them and every one of those
        callers read them off the same tree a moment earlier, so the arguments
        could only ever agree with the tree or be a bug. Reading here is what
        lets a new family reach the funnel without touching nine call sites. */
    void sizeCallbackBuffers();
    int callbackBlockSize = 0;     // what the device was opened with
    void handleChannelCountChange();
    void handleAlgorithmSelectionChange(int selectedId);

    /** What the show asks for: the menu's algorithm, and its device for a GPU one. */
    struct AlgorithmChoice
    {
        int id = 1;
        juce::String device;
        bool operator== (const AlgorithmChoice& o) const { return id == o.id && device == o.device; }
        bool operator!= (const AlgorithmChoice& o) const { return ! (*this == o); }
    };
    AlgorithmChoice getChosenAlgorithm() const;
    void switchAlgorithm (ProcessingAlgorithm newAlgorithm, const std::string& newDeviceId);

    /** The choice a GPU could not run, while its CPU twin runs in its place. Kept
        here and never in the show. Another choice, or the same one made again,
        clears it. */
    std::optional<AlgorithmChoice> gpuFallback;
    void setGpuFallback (std::optional<AlgorithmChoice> choiceThatFailed);
    void handleGpuDepthChange(int depthBlocks);
#if WFS_GPU_NATIVE
    /** Replace a GPU algorithm that failed with its CPU twin. True when it did. */
    bool fallBackFromFailedGpu();
    void showGpuFallback (const juce::String& reason);
#endif
    /** `recallLeavesPosition`: for a snapshot recall, whether it left this
        slot's stored position alone. Null for every other reload. */
    void handleConfigReloaded (std::function<bool (int slot)> recallLeavesPosition = nullptr);
    void applyLightpadSetup();

    /** The calculation engine's delays, levels, HF and floor reflections into
        the arrays the renderers read, and the floor reflections' filters into
        the running algorithm. The 50 Hz tick does both after a recalculation,
        and so must everything that recalculates by itself, which takes the
        dirty flag away from the tick. */
    void publishCalculatedMatrix();
    void pushFloorReflectionFilters();

    /** 50 Hz: rebuilds what is laid out over the stage when its size, shape or
        origin changed, whoever changed it. */
    void followStageGeometry();
    std::optional<std::array<float, 9>> lastStageGeometry;

    void applySamplerSetPosition (int channelIndex, const juce::ValueTree& samplerNode, int setIndex);

    /** applySamplerSetPosition, skipped when that set's position is what was
        last applied to the input: a write to a cell or to another set
        property used to snap the input back to the set's base (re-audit A5). */
    void applySamplerSetPositionIfChanged (int channelIndex, const juce::ValueTree& samplerNode, int setIndex);

    /** What a sync does with the input's position. */
    enum class SamplerPosition
    {
        apply,         // move it to the set's base: the sampler or the set was switched
        ifSetChanged,  // the same, unless the input was on this set already
        leave          // a load or a device restart: it stays where it is
    };

    /** {set, x, y, z} of a sampler set, or nothing past the last one. */
    static std::optional<std::array<float, 4>> readSamplerSetPosition (const juce::ValueTree& samplerNode, int setIndex);

    /** Take the active set's position as applied, without moving the input. */
    void noteSamplerSetPosition (int channelIndex);

    /** Brings SamplerManager in line with an input's STORED sampler state:
        active or not, and the stored active set loaded. `reloadCells` reads the cells' audio again (a load, a device
        restart); otherwise only a channel becoming active does. */
    void syncSamplerChannel (int slot, bool reloadCells, SamplerPosition position);

    /** Syncs every input samplerSyncPending holds (the timer, and the self-test). */
    void drainSamplerSync();

    /** Inputs whose stored samplerActive or active set changed - by OSC, MCP,
        a QLab or Go.dot cue, a recall - waiting for the timer to sync them.
        Those writes changed the tree alone: nothing told SamplerManager, so a
        set cue was not heard (re-audit A1). Coalesced so a load that writes
        many inputs syncs each once. */
    struct SamplerStateWatcher final : juce::ValueTree::Listener
    {
        explicit SamplerStateWatcher (MainComponent& o) : owner (o) {}
        void valueTreePropertyChanged (juce::ValueTree& node, const juce::Identifier& property) override;
        void valueTreeChildAdded (juce::ValueTree& parent, juce::ValueTree&) override          { noteGradientMap (parent); }
        void valueTreeChildRemoved (juce::ValueTree& parent, juce::ValueTree&, int) override   { noteGradientMap (parent); }
        void valueTreeChildOrderChanged (juce::ValueTree& parent, int, int) override           { noteGradientMap (parent); }
        void noteGradientMap (const juce::ValueTree& node);
        MainComponent& owner;
    };
    std::unique_ptr<SamplerStateWatcher> samplerStateWatcher;
    std::set<int> samplerSyncPending;
    std::set<int> gradientMapsPending;      // slots whose gradient map changed in the tree
    void drainGradientMaps();
    int deckBuiltTab = -1, deckBuiltSlot = -1;      // what the Stream Deck's page was made for
    int slotOnDeck (int mainTab, int channelNumber) const;
    void refreshDeckIfMoved();
    std::set<int> samplerBaseApplied;       // of those pending: the set's place is written already
    std::map<int, std::array<float, 4>> lastAppliedSamplerSetPosition;   // slot -> {set, x, y, z}

    bool editedHere = false;                // something of the show was edited at this computer since launch
    bool stoppedForTheLayout = false;       // processing: by a change of the channels, not by the operator
    juce::uint64 pairLeaderPatch = 0;       // what the leader's audio patch comes to; 0 for not said
    bool pairOwnPatchSaid = false;
    juce::uint64 pairPatchSum();
    bool pairPassRecallUp (const juce::String& snapshotName, bool withScope, bool fromMidi = false);
    void pairRecallNoteSentUp (juce::uint32 otherActedAtMs);    // taken over: what the other one was asked and did not do
    struct NoteSentUp { juce::String snapshot; juce::uint32 atMs = 0; };
    NoteSentUp pairNoteSentUp;                              // the last MIDI note's snapshot that was asked of the leader
    void pairRefuseShape (const juce::String& what);
    juce::uint32 pairShapeRefusedMs = 0;
    void applySamplerControllerMode (int mode);
    std::map<int, int> buildZoneToInputMap() const;

    /** One Lightpad zone feeds one input. A partially scoped snapshot recall can
        restore a zone onto a channel while another still holds it, and
        buildZoneToInputMap would then silently keep the highest slot. Lowest slot
        keeps the zone; later claimants are cleared and logged — the same rule as
        dedupeInputPatchColumns, so a half-repaired session cannot contradict
        itself. */
    void resolveLightpadZoneCollisions();
    void resendRemotePadConfig();
    /** Auto-diagonal companion for stereo pairs: rows with a patched L and no
        R get the next hardware column when it is free everywhere. Heuristic,
        never steals a claimed column, leaves fully unpatched rows alone. */
    void autoPatchStereoRightColumns();

    /** A hardware input feeds at most one channel. Clears later claims on a
        column an earlier row already holds (lowest row wins, matching
        sanitizeMonoPatchRows' within-row rule) and logs each one. The
        interactive editor upholds this; a patchData string merged in from a
        file does not, and loadAudioPatches would resolve it last-writer-wins
        with one channel silently fed by two. */
    void dedupeInputPatchColumns();

    /** The full patch repair pass, in the one order both callers use:
        row count → mono capacity → column uniqueness → stereo R companion.
        Every step is idempotent and no-ops on a well-formed patch, so the
        load path and the channel-count path can both run it unconditionally. */
    void repairInputPatchAfterLoad();

    void repaintActiveTab();

    // Keyboard handling helpers
    enum class ChannelSelectionMode { None, Input, Output, Reverb };
    ChannelSelectionMode channelSelectionMode = ChannelSelectionMode::None;
    juce::String channelNumberBuffer;
    juce::int64 channelSelectionStartTime = 0;
    static constexpr int channelSelectionTimeoutMs = 5000;

    // Help card cycling (H key)
    int helpCycleIndex = -1;
    int helpCycleStartIndex = -1;  // Anchor where the current cycle began — cycle closes when advancing would return here
    std::vector<HelpCardButton*> helpCycleButtons;
    void resetHelpCycle();
    void cycleHelpCards();

    bool isTextEditorFocused() const;
    void startChannelSelection(ChannelSelectionMode mode);
    void cancelChannelSelection();
    void confirmChannelSelection();
    void cycleChannel(int delta);
    void nudgeInputPosition(int axis, float delta, int inputOverride = -1);  // axis: 0=X, 1=Y, 2=Z
    void nudgeOutputPosition(int axis, float delta);  // axis: 0=X, 1=Y, 2=Z
    void nudgeReverbPosition(int axis, float delta);  // axis: 0=X, 1=Y, 2=Z

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
