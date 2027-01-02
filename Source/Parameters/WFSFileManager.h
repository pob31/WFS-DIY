#pragma once

#include <JuceHeader.h>
#include "WFSValueTreeState.h"
#include "InputChannelIdentity.h"
#include "ShowFileLists.h"
#include "../../spatcore/control/state/XmlPersistence.h"

#if JUCE_MAC
void setFolderIconMac (const char* folderPath);
#endif

/**
 * WFS File Manager
 *
 * Handles all file operations for saving and loading WFS configurations:
 * - Complete configuration save/load
 * - System configuration save/load
 * - Input/Output configuration save/load
 * - Snapshot management with scope filtering
 * - Automatic backup creation
 * - Project folder structure management
 *
 * Composes spatcore::control::state::XmlPersistence for the app-agnostic
 * machinery (XML file I/O with header convention, rolling backups, and the
 * merge/backfill engine). This class keeps everything WFS-shaped: the
 * section-split file layout (show/system/inputs/outputs/reverbs/effects/
 * audio_patch/network), the .wfs manifest, snapshots + scope filtering, dialogs, and the
 * WFSParameterDefaults-range merge validator injected into the core engine.
 */
class WFSFileManager
{
public:
    //==========================================================================
    // Construction
    //==========================================================================

    explicit WFSFileManager (WFSValueTreeState& state);
    ~WFSFileManager() = default;

    //==========================================================================
    // Project Folder Management
    //==========================================================================

    /** Set the project folder path */
    void setProjectFolder (const juce::File& folder);

    /** Get the current project folder */
    juce::File getProjectFolder() const { return projectFolder; }

    /** Reads a whole show from another folder into the state, exactly as
        loadCompleteConfig reads the project's own: the same merge, section by
        section, which keeps every node of the tree in place (the tabs hold
        on to them). The project folder stays what it is. For the show a
        processor takes from the other one of a pair (Network/Pair/, R5).
        Without `withAudioPatch` the file's patch is left out: the rows this
        computer has stay with their channels, which the channel lists carry
        by number (a patch from a file lands by position). */
    bool loadCompleteConfigFromFolder (const juce::File& folder, bool withAudioPatch = true);

    /** The state in memory is no longer what this folder's files hold, and was
        not read from them: the system config is not auto-saved into it until
        the show is loaded from it or stored into it. For a show taken from the
        other processor of a pair: its channel list written alone, beside this
        folder's own inputs.xml, is a project that no longer opens. */
    void holdAutoSaves() { systemConfigSynced = false; }

    /** A name no file can carry on Windows: a forbidden character, or a device
        name (NUL, COM1...) whatever follows its first dot. */
    static bool isReservedFileName (const juce::String& name);

    /** A file of the show was written, or removed, by this manager. For the
        other processor of a pair (Network/Pair/, stage R4), which keeps its
        own copy of the show: message thread, after the file is in place. */
    std::function<void (const juce::File& file, bool removed)> onShowFileChanged;

    /** A show's files are about to be read into the state, over what is there
        (`whole`: the complete show; otherwise one of its files). Not for a show
        taken from the other processor of a pair, which is the show running here. */
    std::function<void (bool whole)> onBeforeShowOpens;

    /** A snapshot is about to write the position of the input in this slot. */
    std::function<void (int slot)> onBeforePositionRecall;

    /** A copy of a snapshot file goes into the backups, before another
        processor's version of it takes its place. False when it could not. */
    bool backUpSnapshotFile (const juce::File& file) { return ! file.existsAsFile() || createBackupIn (file, getSnapshotBackupFolder()); }

    /** isUnopenedShowInFolder() may have become false: a show was opened or
        stored. In the middle of that load or store. */
    std::function<void()> onFolderShowKnown;

    /** Check if project folder is set and valid */
    bool hasValidProjectFolder() const;

    /** Create project folder structure */
    bool createProjectFolderStructure();

    /** Show folder chooser dialog to select project folder */
    void chooseProjectFolder (std::function<void (bool)> callback);

    //==========================================================================
    // Project Manifest (.wfs)
    //==========================================================================

    /** Create the .wfs manifest file inside the project folder */
    bool createProjectManifest();

    /** Get the manifest file for a given project folder (FolderName/FolderName.wfs) */
    static juce::File getManifestFile (const juce::File& folder);

    /** Get the manifest file for the current project folder */
    juce::File getManifestFile() const { return getManifestFile (projectFolder); }

    /** Resolve a .wfs file to its parent project folder (with validation) */
    static juce::File getProjectFolderFromManifest (const juce::File& wfsFile);

    /** Project manifest extension */
    static constexpr const char* projectManifestExtension = ".wfs";

    //==========================================================================
    // File Paths
    //==========================================================================

    /** Get path for complete configuration file */
    juce::File getCompleteConfigFile() const;

    /** Get path for system configuration file */
    juce::File getSystemConfigFile() const;

    /** Get path for input configuration file */
    juce::File getInputConfigFile() const;

    /** Get path for output configuration file */
    juce::File getOutputConfigFile() const;

    /** Get path for reverb configuration file */
    juce::File getReverbConfigFile() const;

    /** Get path for effects configuration file */
    juce::File getEffectsConfigFile() const;

    /** Get path for audio patch file */
    juce::File getAudioPatchFile() const;

    /** Get path for network configuration file */
    juce::File getNetworkConfigFile() const;

    /** Get backup folder */
    juce::File getBackupFolder() const;

    /** Get input snapshots folder */
    juce::File getInputSnapshotsFolder() const;

    /** Get output snapshots folder */
    juce::File getOutputSnapshotsFolder() const;

    /** Get IR files folder */
    juce::File getIRFolder() const;

    /** Get samples folder (for sampler feature) */
    juce::File getSamplesFolder() const;

    /** Get SOFA (HRTF) files folder (<project>/sofa) */
    juce::File getSofaFolder() const;

    /** Get scope templates folder (<project>/snapshots/scopes) */
    juce::File getScopeTemplatesFolder() const;

    /** The file a snapshot or scope-template NAME stands for in `folder`, or
        an invalid juce::File when the name is not a plain file name. Names
        arrive from OSC, the GUI and MIDI bindings and become a file name and
        nothing more: one holding a path separator or a drive colon, or one
        that resolves anywhere but directly inside `folder`, is refused.
        OSC /wfs/input/snapshot/store "../../system" used to overwrite the
        project's system.xml. */
    static juce::File getNamedXmlFile (const juce::File& folder, const juce::String& itemName);

    /** Why getNamedXmlFile refused `itemName`, as the error to show. */
    static juce::String describeUnusableName (const juce::String& itemName);

    //==========================================================================
    // Complete Configuration
    //==========================================================================

    /** Save complete configuration to project folder */
    bool saveCompleteConfig();

    /** Load complete configuration from project folder. A section file that is
        there and cannot be read stops the load before anything is applied; a
        missing one is reported and the others are loaded. */
    bool loadCompleteConfig();

    /** False, with the error set, when one of the folder's section files is
        there and cannot be read. Applies nothing: a caller about to leave the
        current project asks this first. */
    bool areSectionFilesReadable (const juce::File& folder);

    /** True once the config in memory is the current folder's: loaded from it,
        or explicitly saved to it. A project folder that was only restored at
        launch, or one whose load was refused, reads false. */
    bool isSystemConfigSynced() const { return systemConfigSynced; }

    /** True when the folder holds a show that this session has neither opened
        nor stored: a plain launch restores the last folder without its show,
        and Select Project Folder opens nothing. A store would replace that show
        with whatever is in memory, so whoever stores asks first
        (gui/StoreGuard.h) or refuses. Not isSystemConfigSynced(), which
        holdAutoSaves() clears on a backup processor whose folder was read. */
    bool isUnopenedShowInFolder() const { return ! folderShowKnown && hasValidProjectFolder() && hasSectionFiles (projectFolder); }

    /** Whether an inputs file on its own moves each input with its patch row. */
    bool doInputRowsFollowChannels() const { return inputRowsFollowChannels; }

    /** After a store of system.xml on its own: the channels of the session are
        not those of the files beside it, which it was therefore written with. */
    bool didLastStoreKeepFileLists() const { return lastStoreKeptFileLists; }

    /** What the last complete load found and the operator should hear, already
        in their language; empty for nothing. */
    juce::String getLoadNotes() const { return loadNotes.joinIntoString (" "); }

    /** Whether the folder holds any section file at all. */
    static bool hasSectionFiles (const juce::File& folder);

    /** The backups one complete save made of the files it was replacing. */
    struct CompleteBackup
    {
        juce::int64 timeMs = 0;   // of its name, read as UTC: for order and distance
        juce::File system, network, inputs, outputs, reverbs;
        juce::File effects;   // none when the project had no effects.xml yet
    };

    /** Every complete backup set, newest first. Grouped by the time in the file
        names: other saves back up single files (the exit auto-save copies
        system.xml alone), so the nth of each list are not of one save. */
    juce::Array<CompleteBackup> getCompleteBackups() const;

    /** Where the set with this system.xml copy is by now; -1 when it is not there any more. */
    int indexOfCompleteBackup (const juce::File& system) const;

    /** False, with the error set, when a file of the set cannot be read. */
    bool isBackupReadable (const CompleteBackup& set);

    /** The index of the newest set that can be read, -1 for none. Older versions
        left empty files as the newest ones after a Store on a full disk (Linux). */
    int newestReadableBackup();

    /** When the set was made, as its name says it: "2026-12-31 20:15:00". */
    static juce::String describeBackupTime (const CompleteBackup& set);

    /** Load a complete backup set, an index into getCompleteBackups(). */
    bool loadCompleteConfigBackup (int backupIndex = 0);

    /** Export complete configuration to specified file */
    bool exportCompleteConfig (const juce::File& file);

    /** Import complete configuration from specified file */
    bool importCompleteConfig (const juce::File& file);

    //==========================================================================
    // System Configuration (Config section only)
    //==========================================================================

    /** Save system configuration to project folder */
    bool saveSystemConfig();

    /** Auto-save variant used by the background/shutdown saves (sound-card settings
        persistence). Refuses to overwrite an existing system.xml in a project folder
        whose config hasn't been loaded (or explicitly saved) this session — otherwise
        selecting a work folder and starting audio before reloading would clobber the
        on-disk config with the in-memory defaults. */
    enum class AutoSave { saved, skipped, failed };
    AutoSave autoSaveSystemConfig();

    /** Load system configuration from project folder */
    bool loadSystemConfig();

    /** Load system configuration from backup */
    bool loadSystemConfigBackup (int backupIndex = 0);

    /** Export system configuration to specified file */
    bool exportSystemConfig (const juce::File& file);

    /** Import system configuration from specified file */
    bool importSystemConfig (const juce::File& file);

    //==========================================================================
    // Network Configuration (can be loaded while DSP is running)
    //==========================================================================

    /** Save network configuration to project folder */
    bool saveNetworkConfig();

    /** Load network configuration from project folder */
    bool loadNetworkConfig();

    /** Load network configuration from backup */
    bool loadNetworkConfigBackup (int backupIndex = 0);

    /** Export network configuration to specified file */
    bool exportNetworkConfig (const juce::File& file);

    /** Import network configuration from specified file */
    bool importNetworkConfig (const juce::File& file);

    //==========================================================================
    // Input Configuration
    //==========================================================================

    /** Save input configuration to project folder */
    bool saveInputConfig();

    /** Load input configuration from project folder */
    bool loadInputConfig();

    /** Load input configuration from backup */
    bool loadInputConfigBackup (int backupIndex = 0);

    /** Export input configuration to specified file */
    bool exportInputConfig (const juce::File& file);

    /** Import input configuration from specified file */
    bool importInputConfig (const juce::File& file);

    //==========================================================================
    // Output Configuration
    //==========================================================================

    /** Save output configuration to project folder */
    bool saveOutputConfig();

    /** Load output configuration from project folder */
    bool loadOutputConfig();

    /** Load output configuration from backup */
    bool loadOutputConfigBackup (int backupIndex = 0);

    /** Export output configuration to specified file */
    bool exportOutputConfig (const juce::File& file);

    /** Import output configuration from specified file */
    bool importOutputConfig (const juce::File& file);

    //==========================================================================
    // Reverb Configuration
    //==========================================================================

    /** Save reverb configuration to project folder */
    bool saveReverbConfig();

    /** Load reverb configuration from project folder */
    bool loadReverbConfig();

    /** Load reverb configuration from backup */
    bool loadReverbConfigBackup (int backupIndex = 0);

    /** Export reverb configuration to specified file */
    bool exportReverbConfig (const juce::File& file);

    /** Import reverb configuration from specified file */
    bool importReverbConfig (const juce::File& file);

    //==========================================================================
    // Effects Configuration
    //==========================================================================
    // ONE DIVERGENCE FROM THE REVERB QUARTET, AND IT IS DELIBERATE: an ABSENT
    // effects.xml is SUCCESS. Every project this application has ever saved
    // predates the family, so a loader that copied importReverbConfig's
    // "missing file == false" would report a load failure on the first open of
    // every existing show. That is the cost that is always real.
    //
    // The second-order one is smaller than it looks, and is written down here
    // because the obvious reading of loadCompleteConfig overstates it: a false
    // would also clear `success` there and skip the markChannelNumbersUserOwned
    // at its tail. But applyConfigSection calls markChannelNumbersUserOwned
    // UNCONDITIONALLY at its top, before any per-family file is touched, so any
    // project carrying a system.xml with a <Config> in it - every project this
    // application has ever written - is already latched by the time the effects
    // file is read. The tail latch is the belt to that brace, not the only one.
    //
    // The exists() test therefore lives in loadEffectsConfig (and the
    // empty-backup-set test in loadEffectsConfigBackup), never in
    // importEffectsConfig: a file the caller NAMED and that is not there is a
    // genuine error, and so is a present-but-malformed one.

    /** Save effects configuration to project folder */
    bool saveEffectsConfig();

    /** Load effects configuration from project folder.

        Returns TRUE when the project has no effects.xml at all, leaving the
        family exactly as applyConfigSection built it from <IO>/effectChannels -
        do NOT force the count to zero here, because that count has by now been
        MATERIALISED into real channels and zeroing it would delete them. A file
        that IS there and cannot be read, or carries no <Effects>, is an error. */
    bool loadEffectsConfig();

    /** Load effects configuration from backup. An empty backup set is SUCCESS,
        for the same reason an absent effects.xml is: a backup folder written
        before this family existed has no effects_*.xml. */
    bool loadEffectsConfigBackup (int backupIndex = 0);

    /** Export effects configuration to specified file */
    bool exportEffectsConfig (const juce::File& file);

    /** Import effects configuration from the named file. A missing file is an
        ERROR here - the caller named it. */
    bool importEffectsConfig (const juce::File& file);

    //==========================================================================
    // Cluster LFO Presets
    //==========================================================================

    /** Export cluster LFO presets to specified file */
    bool exportClusterLFOPresets (const juce::File& file);

    /** Import cluster LFO presets from specified file */
    bool importClusterLFOPresets (const juce::File& file);

    //==========================================================================
    // Snapshots
    //==========================================================================

    //==========================================================================
    // Snapshot Scope (parameter-level, per-channel granularity)
    //==========================================================================

    /** Scope item definition - groups related parameters */
    struct ScopeItem
    {
        juce::String itemId;           // Unique identifier for this scope item
        juce::String displayName;      // Display name in UI
        juce::Identifier sectionId;    // Section this item belongs to (Position, Attenuation, etc.)
        std::vector<juce::Identifier> parameterIds;  // Parameters included in this group

        /** Effects family only: the <Effect> child node this item is the WHOLE of
            (one of the eleven module nodes, bands and taps included). Invalid for
            every input item and for the effects' property items, which their
            parameterIds describe. */
        juce::Identifier nodeType {};
    };

    /** One family's rows: its items, and the order its display sections appear in.
        The input and effect families each own one; a ScopeMatrix points at it. */
    struct ScopeItemTable
    {
        std::vector<ScopeItem> items;
        std::vector<juce::Identifier> sectionIds;

        /** sectionId -> LOC key of the section's heading in the scope window.
            A section with no entry is shown by its raw id. */
        std::vector<std::pair<juce::Identifier, juce::String>> sectionLabelKeys;

        std::vector<const ScopeItem*> itemsForSection (const juce::Identifier& sectionId) const;
        const ScopeItem* find (const juce::String& itemId) const;
        juce::String sectionLabelKey (const juce::Identifier& sectionId) const;
    };

    /** The input family's table. */
    static const ScopeItemTable& inputScopeTable();

    /** The effects family's table (plan revision 8: one snapshot file carries
        both families). Property items over the eight flat <Effect> nodes, one
        WHOLE-NODE item per module - see EffectsSnapshotScope.h for why. */
    static const ScopeItemTable& effectScopeTable();

    /** Per-item, per-channel inclusion over ONE family's table: the state machine
        the scope grid edits. Channels are live SLOTS in memory; the serializer
        writes them as each family's on-disk key. */
    struct ScopeMatrix
    {
        enum class InclusionState { AllIncluded, AllExcluded, Partial };

        explicit ScopeMatrix (const ScopeItemTable& t) noexcept : table (&t) {}

        const ScopeItemTable& getTable() const noexcept { return *table; }

        /** Per-item, per-channel inclusion state
         *  Key format: "itemId_channelIndex"
         *  Default: all items included (true) -- an ABSENT key means included
         */
        std::map<juce::String, bool> itemChannelStates;

        /** Check if a scope item is included for a channel */
        bool isIncluded (const juce::String& itemId, int channelIndex) const;

        /** Check if a parameter is included for a channel (via its scope item) */
        bool isParameterIncluded (const juce::Identifier& paramId, int channelIndex) const;

        /** Same per-item/per-channel inclusion over every item and channel. Raw
            map comparison would be wrong — an absent key and an explicit `true`
            entry both mean "included". */
        bool isEquivalentTo (const ScopeMatrix& other, int numChannels) const;

        void setIncluded (const juce::String& itemId, int channelIndex, bool included);
        void toggle (const juce::String& itemId, int channelIndex);
        void setAllItemsForChannel (int channelIndex, bool included);
        void setItemForAllChannels (const juce::String& itemId, bool included, int numChannels);
        void setSectionForAllChannels (const juce::Identifier& sectionId, bool included, int numChannels);
        void setAll (bool included, int numChannels);

        InclusionState getSectionState (const juce::Identifier& sectionId, int numChannels) const;
        InclusionState getSectionStateForChannel (const juce::Identifier& sectionId, int channelIndex) const;
        InclusionState getChannelState (int channelIndex) const;
        InclusionState getOverallState (int numChannels) const;

        void clear() { itemChannelStates.clear(); }

        /** The channels changed places: for each slot, the slot its channel was
            in, -1 for a new one (ChannelOrderWatch). A new one is included. */
        void rearrange (const std::vector<int>& cameFrom)
        {
            std::map<juce::String, bool> next;
            for (const auto& [key, included] : itemChannelStates)
                for (size_t slot = 0; slot < cameFrom.size(); ++slot)
                    if (cameFrom[slot] >= 0 && key.fromLastOccurrenceOf ("_", false, false).getIntValue() == cameFrom[slot])
                        next[makeKey (key.upToLastOccurrenceOf ("_", false, false), static_cast<int> (slot))] = included;
            itemChannelStates = std::move (next);
        }

        /** Create key string for itemId and channel */
        static juce::String makeKey (const juce::String& itemId, int channelIndex);

    private:
        const ScopeItemTable* table;
    };

    /** Where the grid of a scope keeps an effect: its slot, or for a number that is
        not live - a ghost, see serializeExtendedScope - a column past every slot. */
    static constexpr int firstGhostEffectColumn = WFSParameterDefaults::maxEffectChannels;
    static int effectScopeColumn (const WFSValueTreeState& state, int effectNumber);

    /** The two families a snapshot carries (plan revision 8), i.e. the two grids
        of its scope - which the Scope window shows first, for one. */
    enum class SnapshotFamily { Inputs, Effects };

    /** Extended scope supporting parameter-level, per-channel granularity */
    struct ExtendedSnapshotScope
    {
        /** When to apply the scope filtering */
        enum class ApplyMode { OnSave, OnRecall };
        ApplyMode applyMode = ApplyMode::OnRecall;

        /** The input grid: input items x input SLOTS (permanent numbers on disk). */
        ScopeMatrix inputs { inputScopeTable() };

        /** The effects grid: effect items x effect SLOTS (permanent numbers on disk,
            in <ExtendedScope><EffectsScope>; see effectScopeColumn). Absent there = every item included,
            which is what a snapshot written before the effects existed reads as. */
        ScopeMatrix effects { effectScopeTable() };

        using InclusionState = ScopeMatrix::InclusionState;

        /** MIDI note trigger. A note-on above the velocity threshold on
            (midiChannel, midiNote) recalls this snapshot.

            Channel is 1..16, exactly as juce::MidiMessage::getChannel() reports
            it; 0 = unbound, which is also what every pre-beta42 snapshot reads
            back as (absent attribute -> "" -> getIntValue() == 0).

            Deliberately NOT a scope item: a trigger is a property of the
            snapshot, not of an input channel, so it stays out of
            itemChannelStates and out of the channel-count-dependent machinery
            in deserializeExtendedScope(). It is also serialised on the
            <InputSnapshot> ROOT, not inside <ExtendedScope> -- see
            writeMidiBindingToRoot(). That keeps a scope TEMPLATE, which shares
            the scope serializer, from carrying a note. */
        int midiChannel = 0;    // 0 = unbound, else 1..16
        int midiNote    = 0;    // 0..127, meaningful only when midiChannel > 0

        bool hasMidiBinding() const noexcept
        {
            return midiChannel >= 1 && midiChannel <= 16
                && midiNote    >= 0 && midiNote    <= 127;
        }

        void clearMidiBinding() noexcept { midiChannel = 0; midiNote = 0; }

        //----------------------------------------------------------------------
        // The input family's table (forwarders kept so no caller had to move)
        //----------------------------------------------------------------------

        static const std::vector<ScopeItem>& getScopeItems()           { return inputScopeTable().items; }
        static const std::vector<juce::Identifier>& getSectionIds()   { return inputScopeTable().sectionIds; }
        static std::vector<const ScopeItem*> getItemsForSection (const juce::Identifier& sectionId)
        {
            return inputScopeTable().itemsForSection (sectionId);
        }

        //----------------------------------------------------------------------
        // Input-grid forwarders
        //----------------------------------------------------------------------

        bool isIncluded (const juce::String& itemId, int channelIndex) const          { return inputs.isIncluded (itemId, channelIndex); }
        bool isParameterIncluded (const juce::Identifier& paramId, int channelIndex) const { return inputs.isParameterIncluded (paramId, channelIndex); }

        void setIncluded (const juce::String& itemId, int channelIndex, bool included) { inputs.setIncluded (itemId, channelIndex, included); }
        void toggle (const juce::String& itemId, int channelIndex)                      { inputs.toggle (itemId, channelIndex); }
        void setAllItemsForChannel (int channelIndex, bool included)                    { inputs.setAllItemsForChannel (channelIndex, included); }
        void setItemForAllChannels (const juce::String& itemId, bool included, int numChannels)            { inputs.setItemForAllChannels (itemId, included, numChannels); }
        void setSectionForAllChannels (const juce::Identifier& sectionId, bool included, int numChannels)  { inputs.setSectionForAllChannels (sectionId, included, numChannels); }
        void setAll (bool included, int numChannels)                                    { inputs.setAll (included, numChannels); }

        InclusionState getSectionState (const juce::Identifier& sectionId, int numChannels) const          { return inputs.getSectionState (sectionId, numChannels); }
        InclusionState getSectionStateForChannel (const juce::Identifier& sectionId, int channelIndex) const { return inputs.getSectionStateForChannel (sectionId, channelIndex); }
        InclusionState getChannelState (int channelIndex) const                         { return inputs.getChannelState (channelIndex); }
        InclusionState getOverallState (int numChannels) const                          { return inputs.getOverallState (numChannels); }

        static juce::String makeKey (const juce::String& itemId, int channelIndex)      { return ScopeMatrix::makeKey (itemId, channelIndex); }

        //----------------------------------------------------------------------
        // Whole-scope operations
        //----------------------------------------------------------------------

        /** Semantic equality: same apply mode, same MIDI binding and the same
            inclusion across every item and channel of BOTH grids - the effects
            grid over numEffects channels. */
        bool isEquivalentTo (const ExtendedSnapshotScope& other, int numInputs, int numEffects) const;

        /** Initialize with all items included for all channels of both grids */
        void initializeDefaults (int numChannels);

        /** Return a copy of this scope with global-master gates folded in.
            When samplerMasterOn is false, every `sampler_<ch>` key is forced
            to excluded so callers cannot accidentally include sampler data. */
        ExtendedSnapshotScope withGlobals (bool samplerMasterOn, int numChannels) const;
    };

    /** Delete an input snapshot */
    bool deleteInputSnapshot (const juce::String& snapshotName);

    /** Get list of available input snapshots */
    juce::StringArray getInputSnapshotNames() const;

    /** The identifier of the Go.dot cue this snapshot has written - its
        per-parameter cue, or with `loadCue` its load cue - kept on the
        snapshot's root so a later export updates that cue (Go.dot's authoring
        protocol). Empty when it has written none. */
    juce::String getSnapshotGoDotCueId (const juce::String& snapshotName, bool loadCue);

    /** Keep a Go.dot cue identifier on the snapshot's root. */
    bool setSnapshotGoDotCueId (const juce::String& snapshotName, bool loadCue, const juce::String& cueId);

    /** The root attribute each identifier lives in: godotCueId, godotLoadCueId. */
    static juce::Identifier goDotCueIdAttribute (bool loadCue);

    /** Get default snapshot name (timestamp) */
    static juce::String getDefaultSnapshotName();

    /** One snapshot's MIDI trigger binding. */
    struct MidiBinding
    {
        int channel = 0;
        int note = 0;
        juce::String snapshotName;
    };

    /** Every bound snapshot in the project, in snapshot-name order ignoring
        case (which makes the winner of a duplicate deterministic and identical
        on every machine).

        Reads only the OUTER document element of each file -- which is exactly
        why the binding lives on the root rather than inside <ExtendedScope>.
        Cheap enough to call on every scope-editor keystroke. */
    std::vector<MidiBinding> scanSnapshotMidiBindings() const;

    /** Changes whenever an input snapshot file is added, removed, renamed or
        rewritten -- inside the app or not. Built from the directory listing
        alone (name, size, modification time), so it is cheap to poll. */
    juce::int64 getInputSnapshotsFolderSignature() const;

    /** Fired at the end of setProjectFolder(). One choke point for every call
        site so MIDI binding-index invalidation is not duplicated. */
    std::function<void()> onProjectFolderChanged;

    //==========================================================================
    // Snapshot Scope Operations
    //==========================================================================

    /** Save a new snapshot with extended scope - the inputs AND, since plan
        revision 8, the effects: one file carries both families. Also latches
        channel-number ownership: the file keys its <Input> entries by permanent
        channel number, so those numbers stop being reassignable the moment it is
        written. <Effect> entries are keyed by dense id. */
    /** True if `propertyId` is carried by an input snapshot — i.e. it appears in
        some ScopeItem's parameterIds, or in the <Channel> table.

        Exists for the coverage self-test. A property that lives on an <Input>
        child node and is in NEITHER place is silently absent from every
        snapshot, and because save and recall consult the same tables the
        omission is symmetric and a round-trip test stays green. That is exactly
        how the AutomOtion polar destination went unnoticed. */
    static bool isPropertyCoveredBySnapshotScope (const juce::Identifier& propertyId);

    bool saveInputSnapshotWithExtendedScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope);

    /** Load an input snapshot with extended scope */
    bool loadInputSnapshotWithExtendedScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope);

    /** Get extended scope from snapshot file */
    ExtendedSnapshotScope getExtendedSnapshotScope (const juce::String& snapshotName) const;

    /** Save extended scope to snapshot file (updates scope only, not parameters) */
    bool setExtendedSnapshotScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope);

    /** Rewrite an existing snapshot's embedded scope in place (with backup),
        without re-capturing live values. When the new scope's apply mode is
        OnSave, the stored input data is additionally trimmed down to the new
        scope — removal only: values absent from the file cannot be re-added. */
    bool updateInputSnapshotScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope);

    /** Trim every <Input> entry of a stored snapshot's <Inputs> node to the scope,
        in place (removal only). Entries are keyed by permanent channel NUMBER and
        the scope by live SLOT, so numberToSlot pairs them, as recall does. An entry
        whose number no live channel carries (the ghost of a deleted channel) is
        left whole: there is no slot to read its scope from, and recall skips it. */
    static void trimSnapshotInputsToScope (juce::ValueTree inputs, const ExtendedSnapshotScope& scope,
                                           const std::function<int (int)>& numberToSlot);

    /** Current value of the global sampler master switch (Config > UI > samplerEnabled). */
    bool isSamplerMasterOn() const;

    //==========================================================================
    // Scope Templates (grid-only presets, stored in <project>/snapshots/scopes)
    //==========================================================================

    /** Save the grid (itemChannelStates) as a named template. Overwrites silently. */
    bool saveScopeTemplate (const juce::String& templateName, const ExtendedSnapshotScope& scope);

    /** Load a template's grid into target.itemChannelStates.
        applyMode and everything else in target are left untouched. */
    bool loadScopeTemplateGrid (const juce::String& templateName, ExtendedSnapshotScope& target);

    /** Get list of available scope templates */
    juce::StringArray getScopeTemplateNames() const;

    /** Delete a scope template */
    bool deleteScopeTemplate (const juce::String& templateName);

    //==========================================================================
    // Backup Management
    //==========================================================================

    /** Copy a section file (system, network, inputs, ...) into the backups
        folder before it is saved over. True when the copy was made or there
        is no file yet; false, with the error set, when it exists and could
        not be copied. A save must stop on false. */
    bool createBackup (const juce::File& file);

    /** The same into `backupFolder`: snapshots and scope templates keep their
        backups apart from the section files (getSnapshotBackupFolder,
        getTemplateBackupFolder). */
    bool createBackupIn (const juce::File& file, const juce::File& backupFolder);

    /** backups/snapshots and backups/templates. A snapshot backup used to sit
        among the section backups, where one named "inputs..." was listed as
        an inputs.xml backup and Reload Input Backup could load it. */
    juce::File getSnapshotBackupFolder() const;
    juce::File getTemplateBackupFolder() const;

    /** Get list of backups for a file type */
    juce::Array<juce::File> getBackups (const juce::String& fileType) const;

    /** How many backups of one file stay, however old. */
    static constexpr int backupsKept = 50;

    /** Which of these backups to keep: those of the last 24 hours, the newest
        `backupsKept`, and the last one of each of the newest `backupsKept`
        days, so that a day of many saves does not push out the shows before
        it. `times` are the ones in their names, newest first. */
    static std::vector<bool> chooseBackupsToKeep (const std::vector<juce::int64>& times, juce::int64 now);

    /** Delete what that leaves over: of the project's own files, where a
        complete set stays or goes as one, and of one snapshot or template.
        Only files a save has named, `<name>_yyyymmdd_hhmmss[_mmm]`, are looked
        at. A save calls these once its own backup is made. */
    void tidySectionBackups();
    void tidyBackupsOf (const juce::File& file, const juce::File& backupFolder);

    /** Get backup timestamp */
    static juce::String getBackupTimestamp();

    //==========================================================================
    // Error Handling
    //==========================================================================

    /** Get last error message */
    juce::String getLastError() const { return lastError; }

    /** Clear last error */
    void clearError() { lastError.clear(); }

    //==========================================================================
    // File Extensions
    //==========================================================================

    static constexpr const char* completeConfigExtension = ".xml";
    static constexpr const char* systemConfigExtension = ".xml";
    static constexpr const char* networkConfigExtension = ".xml";
    static constexpr const char* inputConfigExtension = ".xml";
    static constexpr const char* outputConfigExtension = ".xml";
    static constexpr const char* reverbConfigExtension = ".xml";
    static constexpr const char* effectsConfigExtension = ".xml";
    static constexpr const char* audioPatchExtension = ".xml";
    static constexpr const char* snapshotExtension = ".xml";

    //==========================================================================
    // Channel identity gate (pre-load check)
    //==========================================================================
    // Position is not identity. mergeTreeRecursive matches <Input> children by
    // permanent NUMBER, applyInputChannelInventory rebuilds the list by NUMBER
    // (retyping a live channel to whatever type the file's same-numbered channel
    // has), and patchData rows land by POSITION. So loading a file whose
    // (position <-> number <-> type) relation differs from the session's crosses
    // parameter sets by number and hardware inputs by slot, in opposite
    // directions at once - and a hand-rebuilt arrangement that LOOKS identical
    // is no protection, because the merge never looks at position. These read a
    // file's channel identity WITHOUT applying it and say, before the load,
    // whether that would happen.
    //
    // Three layers. The preflights are pure (const, no setError, no latch) and
    // are what the GUI asks before deciding to show a dialog. The gate inside
    // the three import primitives is the safety net no caller can bypass: an
    // unsafe load with neither a bypass nor a one-shot clearance for that exact
    // file is REFUSED, loudly, rather than applied. Complete project loads
    // check the pair (system.xml against inputs.xml - the only thing that can
    // go wrong there) and run their inner loads under a bypass.

    enum class LoadKind { systemConfig, inputConfig, completeConfig, projectPair };

    /** The live session compared with what `file` describes. */
    InputChannelIdentityDiff preflightChannelIdentity (const juce::File& file, LoadKind kind) const;

    /** system.xml's inventory compared with inputs.xml's <Input> nodes - a
        complete load of a consistent pair is safe whatever the session looks
        like, so the pair is the only thing to check. Falls back to system vs
        session when inputs.xml is unreadable (the load then degenerates to a
        system-only one). */
    InputChannelIdentityDiff preflightProjectChannelIdentity (const juce::File& systemFile,
                                                              const juce::File& inputsFile) const;

    /** The live session compared with a snapshot's entries: which numbers have
        no live channel (they will be skipped) and whose hardware-input
        fingerprint disagrees with the live patch (a different configuration, or
        a re-cable). */
    InputChannelIdentityDiff preflightSnapshotChannelIdentity (const juce::String& snapshotName) const;

    /** The one rule for "may this proceed without the operator's say-so". */
    bool isChannelIdentitySafe (const InputChannelIdentityDiff& diff, LoadKind kind) const;

    /** One-shot permission for the next primitive call on exactly `file`,
        granted by the GUI once the operator confirmed. Consumed by that call. */
    void grantChannelIdentityClearance (const juce::File& file);

    /** RAII: every primitive called inside passes the gate. Complete loads hold
        one around their inner per-file loads; the self-test holds one around the
        phases that load deliberately mismatching files. */
    struct ScopedChannelIdentityBypass
    {
        explicit ScopedChannelIdentityBypass (WFSFileManager& fm) : owner (fm) { ++owner.channelIdentityBypassDepth; }
        ~ScopedChannelIdentityBypass()                                           { --owner.channelIdentityBypassDepth; }
        WFSFileManager& owner;
    };

    /** One line for the log / status bar. */
    static juce::String summariseChannelIdentityDiff (const InputChannelIdentityDiff& diff);

    /** After loadInputSnapshotWithExtendedScope: the entry numbers that had no
        live channel and were skipped. Recall used to be silent about them. */
    const std::vector<int>& getLastRecallSkippedNumbers() const { return lastRecallSkippedNumbers; }

    /** After loadInputSnapshotWithExtendedScope: the <Effect> ids the snapshot
        carries beyond the live effect count, which were skipped (and stay in the
        file, applying again once the channel exists). */
    const std::vector<int>& getLastRecallSkippedEffectIds() const { return lastRecallSkippedEffectIds; }

private:
    //==========================================================================
    // Private Members
    //==========================================================================

    WFSValueTreeState& valueTreeState;
    spatcore::control::state::XmlPersistence persistence;
    juce::File projectFolder;
    juce::String lastError;

    // True once the in-memory system config is in sync with the current project
    // folder (loaded from it, or explicitly saved to it). Gates autoSaveSystemConfig
    // so background saves can't clobber a config the user hasn't loaded yet.
    bool systemConfigSynced = false;

    // For the time of loadCompleteConfigFromFolder (..., false): the files' audio patch is not applied
    bool leavingAudioPatchOut = false;
    bool takingTheOtherComputersShow = false;       // for the time of loadCompleteConfigFromFolder

    // The show in the folder was opened, or stored, by this session
    bool folderShowKnown = false;

    // The show in the folder was opened and had no system.xml: the one in memory
    // is another show's, and is not auto-saved into it
    bool openedWithoutSystemFile = false;

    bool lastStoreKeptFileLists = false;
    juce::StringArray loadNotes;

    void markFolderShowKnown()
    {
        folderShowKnown = true;
        if (onFolderShowKnown)
            onFolderShowKnown();
    }

    /** Before a section file is written: a folder without a show gets this one. */
    void noteStoreBegins();

    /** For a system.xml written on its own: where the session has other channels
        than inputs.xml, outputs.xml or effects.xml, the list of that file, with
        its count and patch rows, takes the place of the session's. */
    void keepListsOfSectionFiles (juce::ValueTree& systemFile);

    /** After a section file was stored on its own: its list goes into the
        system.xml beside it, if that one has another. */
    bool bringListIntoSystemFile (const ShowFileLists::Family& family);

    /** On a complete load: channels that only one of the two files has. */
    void noteListsThatDiffer (const ShowFileLists::Family& family, const juce::ValueTree& section);

    bool areFilesReadable (const juce::Array<juce::File>& files);

    // Set by saveCompleteConfig while it writes: it has already backed up all
    // six section files, so createBackup must not make a second copy.
    bool sectionBackupsTaken = false;

    // Whether the last system config applied carried an <InputChannelList>.
    //
    // It decides who owns the channel list when system.xml and inputs.xml
    // disagree. WITH an inventory the config section rebuilt the exact set —
    // numbers, types, gaps — so a channel inputs.xml does not mention means the
    // two files are out of sync, and the richer, explicitly-recorded list wins.
    // WITHOUT one it could only guess a dense 1..N from the sum, so a channel
    // inputs.xml does not mention is that guess's leftover: mergeTreeRecursive
    // never removes a target child, so it would otherwise survive as a ghost
    // (save 6 channels numbered 1,2,3,4,5,7 -> the guess makes 1..6, the merge
    // appends 7, and nothing ever deletes 6) and shift every patch row after it.
    //
    // Deliberately not reset by applyInputsSection: a standalone Reload Input
    // Config after a system load must honour that load's answer.
    bool channelListFromInventory = false;

    // Whether row n of the input patch is the hardware of the n-th input. So in
    // any session, and after any system config with a list; not after one
    // without, whose rows are in the order of an inputs.xml still to come.
    bool inputRowsFollowChannels = true;

    /** The `clusterInputOrder` CSVs exactly as the last-loaded system config
        wrote them, lifted off the file BEFORE the merge.

        They cannot be applied when they arrive. The merge puts them into the live
        tree while the channel list is still the pre-load one; the reconciliation
        that follows then deletes channels (which runs remapClusterInputOrders and
        shifts tokens) and reorders them (a raw moveChild, which does not) — so the
        CSV is half-rewritten against a slot space it was never expressed in. The
        fix is to ignore whatever the merge and the remaps leave behind and write
        the file's own values back once the channel list has settled.

        Lifting must happen pre-merge: the live tree always carries
        clusterInputOrder="" on all ten clusters, so afterwards "the file had none"
        and "the file had empty" are indistinguishable.

        `numberKeyed` mirrors the file's <Clusters inputOrderKey> marker. Absent
        means a pre-marker file whose CSVs are slots — still correct to restore
        verbatim, because by flush time the live slot space equals the file's.

        Not consumed by the flush during a complete load: flushing is idempotent
        and runs at the system config's tail and again at the end of
        applyInputsSection, so a prune in the latter cannot leave a damaged CSV
        behind. Dropped when that load is over: an input file reloaded on its own
        later has no cluster orders, and put these back over the live ones. */
    struct PendingClusterOrders
    {
        bool valid = false;
        bool numberKeyed = false;
        std::map<int, juce::String> byClusterId;
    };
    PendingClusterOrders pendingClusterOrders;

    /** In scope while the system config and the inputs of one show load. */
    struct ScopedCompleteLoad
    {
        explicit ScopedCompleteLoad (WFSFileManager& m) : manager (m) { ++manager.completeLoadDepth; }
        ~ScopedCompleteLoad()
        {
            if (--manager.completeLoadDepth == 0)
                manager.pendingClusterOrders = {};
        }
        WFSFileManager& manager;
        JUCE_DECLARE_NON_COPYABLE (ScopedCompleteLoad)
    };
    int completeLoadDepth = 0;

    /** Write the lifted cluster orders back, converting numbers->slots when the
        file was number-keyed. Safe to call more than once per load. */
    void flushPendingClusterOrders();

    // Channel identity gate state. `channelIdentityClearance` is a one-shot: the
    // GUI grants it for one file after the operator confirmed, and the next
    // primitive call on that file consumes it. Keyed on the exact File so a
    // confirmation for one path can never license a load of another.
    int channelIdentityBypassDepth = 0;
    juce::File channelIdentityClearance;
    std::vector<int> lastRecallSkippedNumbers;
    std::vector<int> lastRecallSkippedEffectIds;

    /** The gate itself. True = proceed. False = refused; lastError and the log
        say why. Takes the already-parsed root so the primitive parses once. */
    bool passChannelIdentityGate (const juce::File& file, LoadKind kind, const juce::ValueTree& parsedRoot);

    /** What a parsed file says about its channel list, for `kind`. For a
        system config without an inventory, the project's own inputs.xml is
        consulted - but ONLY for the project's own system.xml: a backup or an
        imported file has no trustworthy sibling. */
    InputChannelIdentity readFileChannelIdentity (const juce::ValueTree& parsedRoot, LoadKind kind,
                                                  const juce::File& file) const;

    /** Stamp each <Input> in a saved COPY with its hardware-input fingerprint. */
    void stampHardwareFingerprints (juce::ValueTree& inputsCopy) const;

    //==========================================================================
    // Internal Methods
    //==========================================================================

    /** Write ValueTree to XML file with human-readable formatting
        (delegates to spatcore XmlPersistence, mapping failures to localized errors) */
    bool writeToXmlFile (const juce::ValueTree& tree, const juce::File& file);

    /** Read ValueTree from XML file
        (delegates to spatcore XmlPersistence, mapping failures to localized errors) */
    juce::ValueTree readFromXmlFile (const juce::File& file);

    /** Extract config section from state */
    juce::ValueTree extractConfigSection() const;

    /** Extract inputs section from state */
    juce::ValueTree extractInputsSection() const;

    /** Extract outputs section from state */
    juce::ValueTree extractOutputsSection() const;

    /** Extract reverbs section from state */
    juce::ValueTree extractReverbsSection() const;

    /** Extract effects section from state */
    juce::ValueTree extractEffectsSection() const;

    /** Extract audio patch section from state */
    juce::ValueTree extractAudioPatchSection() const;

    /** Extract network section from config */
    juce::ValueTree extractNetworkSection() const;

    /** Apply config section to state */
    bool applyConfigSection (const juce::ValueTree& config);

    /** Apply inputs section to state */
    bool applyInputsSection (const juce::ValueTree& inputs);

    /** Apply outputs section to state */
    bool applyOutputsSection (const juce::ValueTree& outputs);

    /** Apply reverbs section to state */
    bool applyReverbsSection (const juce::ValueTree& reverbs);

    /** Apply effects section to state.

        Mirrors applyOutputsSection, NOT applyReverbsSection: the count is
        re-synced from the child count after the merge. mergeTreeRecursive
        appends unmatched source children and removes none, so an effects.xml
        with more <Effect> nodes than the session has would otherwise leave
        <Effects count> and Config/IO/effectChannels lying about a list that had
        already grown - the drift getNumReverbChannels' counting loop exists to
        paper over. */
    bool applyEffectsSection (const juce::ValueTree& effects);

    /** Apply audio patch section to state */
    bool applyAudioPatchSection (const juce::ValueTree& audioPatch);

    /** Apply network section to state */
    bool applyNetworkSection (const juce::ValueTree& network);

    /** Extract input data with extended scope filtering */
    juce::ValueTree extractInputWithExtendedScope (int channelIndex, const ExtendedSnapshotScope& scope) const;

    /** Apply input data with extended scope filtering */
    bool applyInputWithExtendedScope (int channelIndex, const juce::ValueTree& inputData, const ExtendedSnapshotScope& scope);

    /** Remove out-of-scope values from a stored snapshot Input tree, in place.
        channelIndex is the live SLOT the entry's scope is read from. Used by
        trimSnapshotInputsToScope for OnSave scopes; never adds data. */
    static void trimSnapshotInputToScope (juce::ValueTree& inputData, const ExtendedSnapshotScope& scope, int channelIndex);

    /** Serialize extended scope to ValueTree */
    juce::ValueTree serializeExtendedScope (const ExtendedSnapshotScope& scope, int numChannels) const;

    /** Deserialize extended scope from ValueTree */
    ExtendedSnapshotScope deserializeExtendedScope (const juce::ValueTree& scopeTree) const;

    /** Write / read the MIDI trigger binding on the <InputSnapshot> ROOT element
        (not inside <ExtendedScope>, so the whole-folder index can find it with
        an outer-element-only XML parse, and so scope templates never carry it). */
    static void writeMidiBindingToRoot (juce::ValueTree& snapshot, const ExtendedSnapshotScope& scope);
    static void readMidiBindingFromRoot (const juce::ValueTree& snapshot, ExtendedSnapshotScope& scope);

    /** The one reading rule for a stored binding: both attributes present,
        plain digits, in range. False = unbound. */
    static bool parseMidiBinding (const juce::String& channelText, const juce::String& noteText,
                                  int& channel, int& note);

    /** Set error message */
    void setError (const juce::String& error);

    /** Brand the project folder with a custom icon (platform-specific) */
    void brandProjectFolder();

    /** Recursively merge tree including children (preserves existing properties/children not in source)
        (delegates to spatcore XmlPersistence with the WFS bounds validator injected) */
    void mergeTreeRecursive (juce::ValueTree& target, const juce::ValueTree& source,
                             juce::UndoManager* undoManager);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (WFSFileManager)
};
