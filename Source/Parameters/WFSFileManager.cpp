#include "WFSFileManager.h"
#include "WFSParameterIDs.h"
#include "WFSParameterDefaults.h"
#include "EffectsSnapshotScope.h"
#include "../MapShapes/MapShapeData.h"
#include "../AppSettings.h"
#include "../Localization/LocalizationManager.h"
#include "../Network/ADMOSCMapping.h"
#include "../Network/OSCParameterBounds.h"
#include "../Network/OSCProtocolTypes.h"
#include "../Network/Pair/PairWriteScopes.h"
#include "../WFSLogger.h"

#include <algorithm>
#include <cmath>

#if JUCE_WINDOWS
#include <Windows.h>
#endif

using namespace WFSParameterIDs;
using WFSNetwork::OriginTag;
using WFSNetwork::OriginTagScope;

//==============================================================================
// Transient toggle stripping
//==============================================================================

// The Live Source Tamer toggles (inputLSactive, inputLSpeakEnable,
// inputLSslowEnable) are deliberately NOT stripped: they are show settings, and
// LiveSourceTamerEngine reads them from the tree on every tick, so a loaded value
// engages the DSP exactly as the GUI shows it.
static void stripTransientToggles (juce::ValueTree& tree)
{
    tree.removeProperty (runDSP, nullptr);
    tree.removeProperty (binauralEnabled, nullptr);

    for (int i = 0; i < tree.getNumChildren(); ++i)
    {
        auto child = tree.getChild (i);
        stripTransientToggles (child);
    }
}

//==============================================================================
// File-load value gate (injected into the core merge engine)
//==============================================================================

// File-load value gate (mirrors the OSC entry path): for any property
// with a documented numeric range in WFSParameterDefaults.h, reject
// non-finite values and out-of-range values before they reach the
// ValueTree. Rejected properties keep their current target value (the
// app's startup default). Properties without a bounds entry — names,
// XML metadata, mute-list strings — pass through unchanged.
static std::optional<juce::var> validateFileLoadProperty (const juce::Identifier& propName,
                                                          const juce::var& v)
{
    if (auto bounds = WFSNetwork::getBounds (propName); bounds.has_value())
    {
        // Coerce to double regardless of the underlying var type:
        // ValueTree::fromXml stores XML attributes as Strings, so
        // "NaN"/"Infinity" need to round-trip through string parsing
        // to surface as non-finite here.
        const double d = static_cast<double> (v);

        if (! std::isfinite (d))
        {
            const char* kind = std::isnan (d) ? "NaN" : "Inf";
            WFSLogger::getInstance().logWarning (
                "File load: rejected " + propName.toString()
                + " (non-finite, " + kind + ")");
            return std::nullopt;
        }
        // Slopes up to 20 were stored before beta74; the filter always stopped at 1
        if (d > bounds->max && (propName == WFSParameterIDs::reverbPreEQslope || propName == WFSParameterIDs::reverbPostEQslope))
        {
            WFSLogger::getInstance().logInfo ("File load: " + propName.toString() + " " + juce::String (d, 2)
                                              + " loaded as " + juce::String (bounds->max, 2));
            return juce::var (bounds->max);
        }
        if (d < bounds->min || d > bounds->max)
        {
            WFSLogger::getInstance().logWarning (
                "File load: rejected " + propName.toString() + " ("
                + WFSNetwork::formatOutOfRangeReason (propName, d) + ")");
            return std::nullopt;
        }

        // LFO phases are circular: projects saved under the legacy 0..360
        // convention pass the compat window above; wrap them into the
        // canonical [-180, 180] here (the store interceptor would do the
        // same, but this keeps the loaded tree normalized at the source).
        if (WFSNetwork::isLFOPhaseParam (propName) && (d < -180.0 || d > 180.0))
            return juce::var (WFSParameterDefaults::wrapPhaseDegrees (juce::roundToInt (d)));
    }

    return v;
}

//==============================================================================
// Construction
//==============================================================================

WFSFileManager::WFSFileManager (WFSValueTreeState& state)
    : valueTreeState (state),
      persistence ({ "WFS Processor Configuration File",
                     WFSParameterIDs::id,
                     &validateFileLoadProperty })
{
}

//==============================================================================
// Project Folder Management
//==============================================================================

void WFSFileManager::setProjectFolder (const juce::File& folder)
{
    // A different folder means the in-memory config no longer matches what's on
    // disk there — block auto-saves until it is loaded or explicitly saved.
    if (folder != projectFolder)
    {
        systemConfigSynced = false;
        folderShowKnown = false;
        openedWithoutSystemFile = false;
    }

    projectFolder = folder;

    // Single choke point for MIDI binding-index invalidation: the snapshot
    // folder just changed, so every armed note belongs to the previous project.
    if (onProjectFolderChanged)
        onProjectFolderChanged();
}

bool WFSFileManager::hasValidProjectFolder() const
{
    return projectFolder.isDirectory();
}

bool WFSFileManager::createProjectFolderStructure()
{
    if (projectFolder.getFullPathName().isEmpty())
    {
        setError (LOC ("fileManager.errors.noProjectFolder"));
        return false;
    }

    // Create main folder
    if (!projectFolder.createDirectory())
    {
        setError (LOC ("fileManager.errors.failedCreateFolder").replace ("{path}", projectFolder.getFullPathName()));
        return false;
    }

    // Create subfolders
    getBackupFolder().createDirectory();
    getInputSnapshotsFolder().createDirectory();
    getOutputSnapshotsFolder().createDirectory();
    getScopeTemplatesFolder().createDirectory();
    getIRFolder().createDirectory();
    getSamplesFolder().createDirectory();
    getSofaFolder().createDirectory();

    // Create .wfs manifest if missing
    if (!getManifestFile().existsAsFile())
        createProjectManifest();

    return true;
}

void WFSFileManager::chooseProjectFolder (std::function<void (bool)> callback)
{
    auto chooser = std::make_shared<juce::FileChooser> (
        LOC ("fileManager.dialogs.selectProjectFolder"),
        projectFolder.exists() ? projectFolder : juce::File::getSpecialLocation (juce::File::userDocumentsDirectory),
        "*",
        true);

    chooser->launchAsync (juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectDirectories,
        [this, chooser, callback] (const juce::FileChooser& fc)
        {
            auto result = fc.getResult();
            if (result.exists())
            {
                setProjectFolder (result);
                AppSettings::setLastFolder ("lastProjectFolder", result);
                createProjectFolderStructure();
                callback (true);
            }
            else
            {
                callback (false);
            }
        });
}

//==============================================================================
// Project Manifest (.wfs)
//==============================================================================

bool WFSFileManager::createProjectManifest()
{
    if (!projectFolder.isDirectory())
        return false;

    auto manifestFile = getManifestFile();

    juce::XmlElement root ("WFSProject");
    root.setAttribute ("projectName", projectFolder.getFileName());
    root.setAttribute ("appVersion", ProjectInfo::versionString);
    root.setAttribute ("createdDate", juce::Time::getCurrentTime().toISO8601 (true));

    if (!root.writeTo (manifestFile))
        return false;

    // Brand the project folder with a custom icon
    brandProjectFolder();

    return true;
}

void WFSFileManager::brandProjectFolder()
{
#if JUCE_WINDOWS
    // Copy app icon into project folder as hidden file
    auto appDir = juce::File::getSpecialLocation (juce::File::currentExecutableFile).getParentDirectory();
    auto sourceIcon = appDir.getChildFile ("WFS-DIY.ico");

    // Fall back to the build directory icon if not installed
    if (!sourceIcon.existsAsFile())
        sourceIcon = appDir.getChildFile ("icon.ico");

    if (!sourceIcon.existsAsFile())
        return;

    auto destIcon = projectFolder.getChildFile (".wfs-icon.ico");
    if (!destIcon.existsAsFile())
        sourceIcon.copyFileTo (destIcon);

    // Hide the icon file
    SetFileAttributesW (destIcon.getFullPathName().toWideCharPointer(),
                        FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);

    // Create desktop.ini for folder icon
    auto desktopIni = projectFolder.getChildFile ("desktop.ini");
    if (!desktopIni.existsAsFile())
    {
        desktopIni.replaceWithText ("[.ShellClassInfo]\r\n"
                                    "IconResource=.wfs-icon.ico,0\r\n"
                                    "InfoTip=WFS-DIY Project\r\n");

        SetFileAttributesW (desktopIni.getFullPathName().toWideCharPointer(),
                            FILE_ATTRIBUTE_HIDDEN | FILE_ATTRIBUTE_SYSTEM);
    }

    // Set folder as system folder so Explorer reads desktop.ini
    auto folderAttrs = GetFileAttributesW (projectFolder.getFullPathName().toWideCharPointer());
    if (folderAttrs != INVALID_FILE_ATTRIBUTES)
        SetFileAttributesW (projectFolder.getFullPathName().toWideCharPointer(),
                            folderAttrs | FILE_ATTRIBUTE_SYSTEM);
#elif JUCE_MAC
    setFolderIconMac (projectFolder.getFullPathName().toRawUTF8());
#endif
}

juce::File WFSFileManager::getManifestFile (const juce::File& folder)
{
    return folder.getChildFile (folder.getFileName() + projectManifestExtension);
}

juce::File WFSFileManager::getProjectFolderFromManifest (const juce::File& wfsFile)
{
    if (!wfsFile.existsAsFile() || !wfsFile.hasFileExtension ("wfs"))
        return {};

    return wfsFile.getParentDirectory();
}

//==============================================================================
// File Paths
//==============================================================================

juce::File WFSFileManager::getCompleteConfigFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("show" + juce::String (completeConfigExtension));
}

juce::File WFSFileManager::getSystemConfigFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("system" + juce::String (systemConfigExtension));
}

juce::File WFSFileManager::getInputConfigFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("inputs" + juce::String (inputConfigExtension));
}

juce::File WFSFileManager::getOutputConfigFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("outputs" + juce::String (outputConfigExtension));
}

juce::File WFSFileManager::getReverbConfigFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("reverbs" + juce::String (reverbConfigExtension));
}

juce::File WFSFileManager::getEffectsConfigFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("effects" + juce::String (effectsConfigExtension));
}

juce::File WFSFileManager::getAudioPatchFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("audio_patch" + juce::String (audioPatchExtension));
}

juce::File WFSFileManager::getNetworkConfigFile() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("network" + juce::String (networkConfigExtension));
}

juce::File WFSFileManager::getBackupFolder() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("backups");
}

juce::File WFSFileManager::getInputSnapshotsFolder() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("snapshots").getChildFile ("inputs");
}

juce::File WFSFileManager::getOutputSnapshotsFolder() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("snapshots").getChildFile ("outputs");
}

juce::File WFSFileManager::getScopeTemplatesFolder() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("snapshots").getChildFile ("scopes");
}

namespace
{
    // Names Windows cannot use for a file: its forbidden characters and
    // control characters, and the device names (CON, PRN, AUX, NUL, COM0-9,
    // LPT0-9, superscript digits included) whatever follows the first dot.
    // Windows 11 accepts "NUL.xml" as a file, Windows 10 and older read it as
    // the device, so a snapshot of that name could not be written there, nor
    // a project holding one copied there (re-audit 2026-09-29, B5).
    bool isUnwritableOnWindows (const juce::String& itemName)
    {
        for (auto c : itemName)
            if (c < 0x20 || juce::String ("<>\"|?*").containsChar (c))
                return true;

        const auto base = itemName.upToFirstOccurrenceOf (".", false, false)
                                  .trimEnd().toUpperCase();
        if (base == "CON" || base == "PRN" || base == "AUX" || base == "NUL")
            return true;

        if (base.length() == 4 && (base.startsWith ("COM") || base.startsWith ("LPT")))
        {
            const auto last = base.getLastCharacter();
            return juce::CharacterFunctions::isDigit (last) || last == 0xB9 || last == 0xB2 || last == 0xB3;
        }
        return false;
    }

    // The temp file XmlPersistence::replaceFileContents writes beside its
    // target, ".<name>_temp<hex><ext>", survives a crash between the write and
    // the rename. It is not a snapshot: listed, it showed up in the list, and
    // sorting before its snapshot it took that snapshot's MIDI note
    // (re-audit 2026-09-29, R8). ignoreHiddenFiles cannot tell: on Windows
    // "hidden" is an attribute the file does not have.
    bool isLeftoverSaveTemp (const juce::File& file)
    {
        const auto stem = file.getFileNameWithoutExtension();
        if (! stem.startsWithChar ('.'))
            return false;

        const int at = stem.lastIndexOf ("_temp");
        if (at < 1)
            return false;

        const auto tail = stem.substring (at + 5);
        return tail.isNotEmpty() && tail.containsOnly ("0123456789abcdefABCDEF");
    }
}

juce::File WFSFileManager::getNamedXmlFile (const juce::File& folder, const juce::String& itemName)
{
    // No project folder: the folder getters return an empty File, and a name
    // joined onto it lands at the root of the current drive.
    if (folder == juce::File() || itemName.trim().isEmpty() || itemName.containsAnyOf ("/\\:")
        || isUnwritableOnWindows (itemName))
        return {};

    // "./" first: on macOS and Linux getChildFile reads a leading '~' as an
    // absolute path (a home directory), which refused every name starting
    // with one there (re-audit 2026-09-29, R6). The parent is still checked.
    const auto file = folder.getChildFile ("./" + itemName + snapshotExtension);
    return file.getParentDirectory() == folder ? file : juce::File();
}

bool WFSFileManager::isReservedFileName (const juce::String& name)
{
    return isUnwritableOnWindows (name);
}

juce::String WFSFileManager::describeUnusableName (const juce::String& itemName)
{
    return LOC (isUnwritableOnWindows (itemName) ? "fileManager.errors.reservedSnapshotName"
                                                 : "fileManager.errors.unusableSnapshotName")
               .replace ("{name}", itemName);
}

juce::File WFSFileManager::getIRFolder() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("ir");
}

juce::File WFSFileManager::getSamplesFolder() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("samples");
}

juce::File WFSFileManager::getSofaFolder() const
{
    if (! projectFolder.isDirectory()) return {};
    return projectFolder.getChildFile ("sofa");
}

//==============================================================================
// Complete Configuration
//==============================================================================

bool WFSFileManager::saveCompleteConfig()
{
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Saving complete config to " + projectFolder.getFullPathName());
    lastStoreKeptFileLists = false;

    // Every backup first, then every write (re-audit 2026-09-29, R3). A section
    // whose backup failed used to be skipped while the others were written,
    // which left files of different generations on disk, and in the backup set
    // (getCompleteBackups groups them by the time of the system.xml copy, so
    // that one goes first). Now the first backup that fails stops the
    // save before anything is written or latched, and the backups this save
    // had already made are removed again.
    {
        const juce::File sectionFiles[] = { getSystemConfigFile(), getNetworkConfigFile(),
                                            getInputConfigFile(), getOutputConfigFile(),
                                            getReverbConfigFile(), getEffectsConfigFile() };
        juce::Array<juce::File> madeThisSave;
        for (const auto& file : sectionFiles)
        {
            const auto backup = spatcore::control::state::XmlPersistence::backUpFile (file, getBackupFolder());
            if (! backup.ok)
            {
                for (auto& made : madeThisSave)
                    made.deleteFile();
                setError (LOC ("fileManager.errors.backupFailed")
                              .replace ("{file}", file.getFileName())
                              .replace ("{folder}", getBackupFolder().getFullPathName()));
                WFSLogger::getInstance().logWarning ("Backup of " + file.getFullPathName()
                                                     + " failed; nothing of the project was saved");
                return false;
            }
            if (backup.copy != juce::File())
                madeThisSave.add (backup.copy);
        }
    }
    const juce::ScopedValueSetter<bool> backupsTaken (sectionBackupsTaken, true);

    // Save all individual configuration files
    bool success = true;
    juce::StringArray errors;

    if (!saveSystemConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixSystem") + lastError);
    }

    if (!saveNetworkConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixNetwork") + lastError);
    }

    if (!saveInputConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixInputs") + lastError);
    }

    if (!saveOutputConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixOutputs") + lastError);
    }

    if (!saveReverbConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixReverbs") + lastError);
    }

    if (!saveEffectsConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixEffects") + lastError);
    }

    if (!success)
        setError (errors.joinIntoString ("; "));
    else
    {
        markFolderShowKnown();
        tidySectionBackups();
    }

    return success;
}

//==============================================================================
// One channel list in a folder (ShowFileLists.h)
//==============================================================================

void WFSFileManager::noteStoreBegins()
{
    if (! hasSectionFiles (projectFolder))
        markFolderShowKnown();
}

void WFSFileManager::keepListsOfSectionFiles (juce::ValueTree& systemFile)
{
    lastStoreKeptFileLists = false;
    const auto onDisk = persistence.readTreeFromFile (getSystemConfigFile()).tree;

    const auto keep = [&] (const ShowFileLists::Family& family, const juce::File& file)
    {
        const auto section = file.existsAsFile() ? persistence.readTreeFromFile (file).tree : juce::ValueTree();
        auto wanted = ShowFileLists::ofSectionFile (section, family);

        // No list to keep: nothing stored yet, or a file that does not read. A
        // show from before there were effects has no effects.xml, and none; a
        // reverbs.xml that reads may have none in it, as a new show has.
        const bool keepsNone = (family.section == Effects && getInputConfigFile().existsAsFile() && (section.isValid() || ! file.existsAsFile()))
                            || (family.section == Reverbs && section.getChildWithName (Reverbs).isValid());
        if (wanted.empty() && ! keepsNone)
            return;

        const auto session = ShowFileLists::ofSystemFile (systemFile, family);
        if (ShowFileLists::sameChannels (session, wanted))
            return;

        const int columns = static_cast<int> (ShowFileLists::patchOf (systemFile, family).getProperty (cols, 0));
        ShowFileLists::write (systemFile, family,
                              ShowFileLists::withRows (wanted, session, ShowFileLists::ofSystemFile (onDisk, family), columns));
        lastStoreKeptFileLists = true;
        WFSLogger::getInstance().logWarning ("The channel list has changed and the show has not been stored since: system.xml keeps the channels of "
                                             + juce::String (family.file) + " (" + ShowFileLists::describe (wanted) + "), not this session's ("
                                             + ShowFileLists::describe (session) + "). Store Complete Configuration stores them.");
    };

    keep (ShowFileLists::inputs(),  getInputConfigFile());
    keep (ShowFileLists::outputs(), getOutputConfigFile());
    keep (ShowFileLists::effects(), getEffectsConfigFile());
    keep (ShowFileLists::reverbs(), getReverbConfigFile());
}

bool WFSFileManager::bringListIntoSystemFile (const ShowFileLists::Family& family)
{
    const auto file = getSystemConfigFile();
    if (sectionBackupsTaken || ! file.existsAsFile())
        return true;

    auto systemFile = persistence.readTreeFromFile (file).tree;
    if (! ShowFileLists::ioOf (systemFile).isValid())
        return true;

    juce::ValueTree session ("SystemConfig");
    session.appendChild (extractConfigSection().createCopy(), nullptr);
    session.appendChild (extractAudioPatchSection().createCopy(), nullptr);
    const auto channels = ShowFileLists::ofSystemFile (session, family);
    if (ShowFileLists::sameChannels (ShowFileLists::ofSystemFile (systemFile, family), channels))
        return true;

    if (! createBackup (file))
        return false;
    ShowFileLists::write (systemFile, family, channels);
    WFSLogger::getInstance().logInfo ("The channels just stored in " + juce::String (family.file) + " ("
                                      + ShowFileLists::describe (channels) + ") also go into system.xml");
    return writeToXmlFile (systemFile, file);
}

void WFSFileManager::noteListsThatDiffer (const ShowFileLists::Family& family, const juce::ValueTree& section)
{
    if (completeLoadDepth == 0)
        return;

    juce::ValueTree root ("File"), session ("SystemConfig");
    root.appendChild (section.createCopy(), nullptr);
    session.appendChild (extractConfigSection().createCopy(), nullptr);
    const auto inFile = ShowFileLists::ofSectionFile (root, family), inSystem = ShowFileLists::ofSystemFile (session, family);

    const auto only = [] (const ShowFileLists::Channels& a, const ShowFileLists::Channels& b)
    {
        ShowFileLists::Channels out;
        for (const auto& c : a)
            if (std::none_of (b.begin(), b.end(), [&c] (const auto& other) { return c.isSameAs (other); }))
                out.push_back (c);
        return out;
    };
    const auto back = only (inFile, inSystem), bare = only (inSystem, inFile);
    if (back.empty() && bare.empty())
        return;

    // Opened all the same: a backup computer that refused would have no show
    WFSLogger::getInstance().logWarning ("system.xml and " + juce::String (family.file) + " disagree about the channels: "
                                         + ShowFileLists::describe (back) + " only in " + family.file
                                         + (family.patch.isNull() ? " (back in the show), " : " (back in the show, check the hardware outputs), ")
                                         + ShowFileLists::describe (bare)
                                         + " only in system.xml (with default settings)");
    loadNotes.add (LOC (family.patch.isNull() ? "fileManager.warnings.listsDifferNoPatch" : "fileManager.warnings.listsDiffer").replace ("{file}", family.file)
                       .replace ("{channels}", ShowFileLists::describe (back.empty() ? bare : back)));
}

bool WFSFileManager::loadCompleteConfig()
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        DBG ("  ERROR: No valid project folder");
        return false;
    }

    WFSLogger::getInstance().logInfo ("Loading complete config from " + projectFolder.getFullPathName());

    // Clear any previous errors
    lastError = juce::String();
    loadNotes.clear();

    // Before anything is applied. A damaged file used to be found half way: the
    // sections before it were this show's, the ones after it the last show's,
    // and the exit auto-save wrote the mixture down.
    if (! areSectionFilesReadable (projectFolder))
        return false;

    // Checked as a PAIR: a consistent system.xml + inputs.xml is safe whatever
    // the session looks like (inputs.xml overwrites everything by number after
    // the inventory rebuilt the list by number), so the only hazard is the two
    // files disagreeing with each other - which "Store System Config" on its
    // own produces trivially. The inner loads then run under a bypass: the
    // per-file gate inside importSystemConfig cannot know that a consistent
    // inputs.xml is about to follow, and would refuse a pristine session
    // opening any project at all.
    if (channelIdentityBypassDepth == 0)
    {
        if (channelIdentityClearance == getSystemConfigFile())
            channelIdentityClearance = juce::File();
        else
        {
            const auto pair = preflightProjectChannelIdentity (getSystemConfigFile(), getInputConfigFile());
            if (! isChannelIdentitySafe (pair, LoadKind::projectPair))
            {
                setError (LOC ("fileManager.errors.channelListMismatchNotConfirmed")
                              .replace ("{path}", getSystemConfigFile().getFullPathName()));
                WFSLogger::getInstance().logWarning ("Load refused: system.xml and inputs.xml disagree about the channel list ("
                                                     + summariseChannelIdentityDiff (pair) + ") and the load was not confirmed");
                return false;
            }
        }
    }
    ScopedChannelIdentityBypass innerLoadsBypass (*this);
    const ScopedCompleteLoad oneShow (*this);

    if (onBeforeShowOpens && ! takingTheOtherComputersShow)
        onBeforeShowOpens (true);
    markFolderShowKnown();
    openedWithoutSystemFile = hasSectionFiles (projectFolder) && ! getSystemConfigFile().existsAsFile();

    // Load all individual configuration files
    bool success = true;
    juce::StringArray errors;

    // Note: No undo transaction needed for config reload - changes are intentional and don't need undo

    if (!loadSystemConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixSystem") + lastError);
        DBG ("  FAILED: System - " << lastError);
    }

    if (!loadNetworkConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixNetwork") + lastError);
        DBG ("  FAILED: Network - " << lastError);
    }

    if (!loadInputConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixInputs") + lastError);
        DBG ("  FAILED: Inputs - " << lastError);
    }

    if (!loadOutputConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixOutputs") + lastError);
        DBG ("  FAILED: Outputs - " << lastError);
    }

    if (!loadReverbConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixReverbs") + lastError);
        DBG ("  FAILED: Reverbs - " << lastError);
    }

    // An absent effects.xml returns TRUE, so this does not fail a project that
    // predates the family. A false would show a load error on the first open of
    // every existing show (and would take the latch at the tail of this function
    // with it, though applyConfigSection has already latched by then). See
    // loadEffectsConfig.
    if (!loadEffectsConfig())
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixEffects") + lastError);
        DBG ("  FAILED: Effects - " << lastError);
    }

    if (!success)
        setError (errors.joinIntoString ("; "));

    // Only when something was actually read back: pointing at a NEW or empty
    // project folder loads nothing, and that session has to stay fresh — dense
    // display-order numbering while no external reference can exist yet is the
    // whole reason the latch exists. (Saving latches too, at the store funnels,
    // so a fresh session ends at its first save OR its first load.)
    if (success)
        valueTreeState.markChannelNumbersUserOwned ("complete config load");

    return success;
}

bool WFSFileManager::loadCompleteConfigFromFolder (const juce::File& folder, bool withAudioPatch)
{
    // The project folder for the time of the load, and nothing else of it:
    // whether memory matches the project's own files is what it was
    const juce::ScopedValueSetter<juce::File> elsewhere (projectFolder, folder);
    const juce::ScopedValueSetter<bool> asItWas (systemConfigSynced, systemConfigSynced);
    const juce::ScopedValueSetter<bool> knownAsItWas (folderShowKnown, folderShowKnown);
    const juce::ScopedValueSetter<bool> openedAsItWas (openedWithoutSystemFile, openedWithoutSystemFile);
    const juce::ScopedValueSetter<bool> patchOut (leavingAudioPatchOut, ! withAudioPatch);
    const juce::ScopedValueSetter<bool> fromTheOther (takingTheOtherComputersShow, true);

    // The six files were written together, from one state, a moment ago:
    // there is no pair of them to check against each other
    ScopedChannelIdentityBypass writtenTogether (*this);
    return loadCompleteConfig();
}

bool WFSFileManager::loadCompleteConfigBackup (int backupIndex)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    // Clear any previous errors
    lastError = juce::String();

    const auto sets = getCompleteBackups();
    if (! juce::isPositiveAndBelow (backupIndex, sets.size()))
    {
        setError (LOC ("fileManager.errors.backupNotFound"));
        return false;
    }
    const auto set = sets[backupIndex];

    if (! isBackupReadable (set))
        return false;

    WFSLogger::getInstance().logInfo ("Loading the complete backup of "
                                      + set.system.getFileName());
    loadNotes.clear();

    // Same pair rule as loadCompleteConfig, against the backup set.
    if (channelIdentityBypassDepth == 0)
    {
        if (channelIdentityClearance == set.system)
            channelIdentityClearance = juce::File();
        else
        {
            const auto diff = preflightProjectChannelIdentity (set.system, set.inputs);
            if (! isChannelIdentitySafe (diff, LoadKind::projectPair))
            {
                setError (LOC ("fileManager.errors.channelListMismatchNotConfirmed").replace ("{path}", set.system.getFullPathName()));
                WFSLogger::getInstance().logWarning ("Backup load refused: channel list mismatch ("
                                                     + summariseChannelIdentityDiff (diff) + ") and not confirmed");
                return false;
            }
        }
    }
    ScopedChannelIdentityBypass innerLoadsBypass (*this);
    const ScopedCompleteLoad oneShow (*this);

    bool success = true;
    juce::StringArray errors;

    // Note: No undo transaction needed for config reload - changes are intentional and don't need undo

    if (onBeforeShowOpens)
        onBeforeShowOpens (true);
    markFolderShowKnown();
    if (importSystemConfig (set.system))
        systemConfigSynced = true;
    else
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixSystem") + lastError);
    }

    if (!importNetworkConfig (set.network))
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixNetwork") + lastError);
    }

    if (!importInputConfig (set.inputs))
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixInputs") + lastError);
    }

    if (!importOutputConfig (set.outputs))
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixOutputs") + lastError);
    }

    if (!importReverbConfig (set.reverbs))
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixReverbs") + lastError);
    }

    // A set without an effects file is of a project that had none.
    if (set.effects != juce::File() && !importEffectsConfig (set.effects))
    {
        success = false;
        errors.add (LOC ("fileManager.errors.prefixEffects") + lastError);
    }

    if (!success)
        setError (errors.joinIntoString ("; "));

    // Same success-only rule as loadCompleteConfig: a backup set that restored
    // nothing must leave a fresh session's numbering alone.
    if (success)
        valueTreeState.markChannelNumbersUserOwned ("complete config backup load");

    return success;
}

bool WFSFileManager::isBackupReadable (const CompleteBackup& set)
{
    return areFilesReadable ({ set.system, set.network, set.inputs, set.outputs, set.reverbs, set.effects });
}

int WFSFileManager::newestReadableBackup()
{
    const auto sets = getCompleteBackups();
    for (int i = 0; i < sets.size(); ++i)
        if (isBackupReadable (sets[i]))
            return i;
    return -1;
}

juce::String WFSFileManager::describeBackupTime (const CompleteBackup& set)
{
    const auto stamp = set.system.getFileNameWithoutExtension().fromFirstOccurrenceOf ("_", false, false);   // yyyymmdd_hhmmss_mmm
    return stamp.substring (0, 4) + "-" + stamp.substring (4, 6) + "-" + stamp.substring (6, 8) + " "
         + stamp.substring (9, 11) + ":" + stamp.substring (11, 13) + ":" + stamp.substring (13, 15);
}

bool WFSFileManager::areFilesReadable (const juce::Array<juce::File>& files)
{
    for (const auto& file : files)
        if (file.existsAsFile() && ! readFromXmlFile (file).isValid())
        {
            WFSLogger::getInstance().logWarning ("Load refused, nothing was changed: " + lastError);
            return false;
        }
    return true;
}

static juce::Array<juce::File> sectionFilesIn (const juce::File& folder)
{
    juce::Array<juce::File> files;
    for (const auto* name : { "system", "network", "inputs", "outputs", "reverbs", "effects" })
        files.add (folder.getChildFile (juce::String (name) + WFSFileManager::systemConfigExtension));
    return files;
}

bool WFSFileManager::areSectionFilesReadable (const juce::File& folder)
{
    return areFilesReadable (sectionFilesIn (folder));
}

bool WFSFileManager::hasSectionFiles (const juce::File& folder)
{
    for (const auto& file : sectionFilesIn (folder))
        if (file.existsAsFile())
            return true;
    return false;
}

/** The time in a backup's name, `<prefix>_yyyymmdd_hhmmss[_mmm]`, with or
    without the suffix a name clash adds; -1 for any other name. Not the
    modification time: a copy keeps the source's on some systems. */
static juce::int64 backupTimeFromName (const juce::File& file, const juce::String& prefix)
{
    const auto stamp = file.getFileNameWithoutExtension().substring (prefix.length() + 1);
    const auto digits = [&stamp] (int start, int length)
    {
        const auto part = stamp.substring (start, start + length);
        return part.length() == length && part.containsOnly ("0123456789") ? part.getIntValue() : -1;
    };

    const int year = digits (0, 4), month = digits (4, 2), day = digits (6, 2);
    const int hour = digits (9, 2), minute = digits (11, 2), second = digits (13, 2);
    if (year < 0 || month < 1 || day < 1 || hour < 0 || minute < 0 || second < 0
        || stamp[8] != '_' || (stamp.length() > 15 && ! juce::String ("_ (").containsChar (stamp[15])))
        return -1;

    // As if it were UTC: this only orders and spaces them, and in the hour that
    // comes twice at the end of summer time a local time says neither
    return juce::Time (year, month - 1, day, hour, minute, second, juce::jmax (0, digits (16, 3)), false).toMilliseconds();
}

int WFSFileManager::indexOfCompleteBackup (const juce::File& system) const
{
    const auto sets = getCompleteBackups();
    for (int i = 0; i < sets.size(); ++i)
        if (sets.getReference (i).system == system)
            return i;
    return -1;
}

juce::Array<WFSFileManager::CompleteBackup> WFSFileManager::getCompleteBackups() const
{
    using Dated = std::pair<juce::int64, juce::File>;
    const auto dated = [this] (const juce::String& prefix)
    {
        std::vector<Dated> out;
        for (const auto& file : getBackups (prefix))
            if (const auto time = backupTimeFromName (file, prefix); time >= 0)
                out.emplace_back (time, file);
        std::sort (out.begin(), out.end(), [] (const Dated& a, const Dated& b) { return a.first < b.first; });
        return out;
    };

    const auto systems = dated ("system"), networks = dated ("network"), inputs = dated ("inputs"),
               outputs = dated ("outputs"), reverbs = dated ("reverbs"), effects = dated ("effects");

    // A complete save copies system.xml first and the others straight after it.
    // Generous for a slow disk; two saves this close hold the same show.
    static constexpr juce::int64 windowMs = 5000;
    const auto after = [] (const std::vector<Dated>& list, juce::int64 start)
    {
        for (const auto& [time, file] : list)
            if (time >= start)
                return time <= start + windowMs ? file : juce::File();
        return juce::File();
    };

    juce::Array<CompleteBackup> sets;
    for (auto it = systems.rbegin(); it != systems.rend(); ++it)
    {
        CompleteBackup set;
        set.timeMs  = it->first;
        set.system  = it->second;
        set.network = after (networks, set.timeMs);
        set.inputs  = after (inputs,   set.timeMs);
        set.outputs = after (outputs,  set.timeMs);
        set.reverbs = after (reverbs,  set.timeMs);
        set.effects = after (effects,  set.timeMs);

        if (set.network != juce::File() && set.inputs != juce::File()
            && set.outputs != juce::File() && set.reverbs != juce::File())
            sets.add (set);
    }
    return sets;
}

bool WFSFileManager::exportCompleteConfig (const juce::File& file)
{
    return writeToXmlFile (valueTreeState.getState(), file);
}

bool WFSFileManager::importCompleteConfig (const juce::File& file)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    auto loadedState = readFromXmlFile (file);

    if (!loadedState.isValid())
        return false;

    if (!valueTreeState.validateState (loadedState))
    {
        setError (LOC ("fileManager.errors.invalidConfigStructure"));
        return false;
    }

    // A wholesale replace brings channels and their data in together, so this
    // always passes - it is here so that "every import primitive gates" stays a
    // property of the code rather than a convention.
    if (! passChannelIdentityGate (file, LoadKind::completeConfig, loadedState))
        return false;

    // Note: No undo transaction needed for config import - changes are intentional and don't need undo
    valueTreeState.replaceState (loadedState);
    valueTreeState.enforceAllSharedClusterInvariants();
    return true;
}

//==============================================================================
// System Configuration
//==============================================================================

bool WFSFileManager::saveSystemConfig()
{
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Saving system config");

    // The backup first: a save it stops latches nothing.
    auto file = getSystemConfigFile();

    if (!createBackup (file))
        return false;
    noteStoreBegins();

    // The first save ends the fresh session: this file records the channel
    // counts, the patch and the channel inventory, so the numbers it writes are
    // durable the moment it exists — a later reload restores exactly them.
    // Latched BEFORE extraction so the property lands in this very file, and so
    // covering the session-exit auto-save, which funnels through here.
    valueTreeState.markChannelNumbersUserOwned ("system config save");

    // Create a tree with config and audio patch
    juce::ValueTree systemState ("SystemConfig");
    systemState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    systemState.appendChild (extractConfigSection().createCopy(), nullptr);
    systemState.appendChild (extractAudioPatchSection().createCopy(), nullptr);
    stripTransientToggles (systemState);

    // On its own, not with the five others: the folder keeps one channel list
    if (! sectionBackupsTaken)
        keepListsOfSectionFiles (systemState);

    bool ok = writeToXmlFile (systemState, file);
    if (ok)
    {
        systemConfigSynced = true;  // Explicit save re-syncs memory with the folder
        openedWithoutSystemFile = false;
    }
    return ok;
}

WFSFileManager::AutoSave WFSFileManager::autoSaveSystemConfig()
{
    if (!hasValidProjectFolder())
    {
        if (! systemConfigSynced)
            return AutoSave::skipped;

        // The show's disk or share is gone: not a config nobody has loaded
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return AutoSave::failed;
    }

    if (! systemConfigSynced && openedWithoutSystemFile)
    {
        WFSLogger::getInstance().logWarning ("Auto-save of system config skipped: the show was opened without its system.xml, "
                                             "and the one in memory is not its own");
        return AutoSave::skipped;
    }

    // Never clobber an existing system.xml the user hasn't loaded (or saved) this
    // session: right after selecting a work folder the in-memory state is still
    // the previous/default config. A folder with no system.xml is safe to initialise.
    if (!systemConfigSynced && getSystemConfigFile().existsAsFile())
    {
        WFSLogger::getInstance().logInfo ("Auto-save of system config skipped: config not yet loaded from this project folder");
        return AutoSave::skipped;
    }

    return saveSystemConfig() ? AutoSave::saved : AutoSave::failed;
}

bool WFSFileManager::loadSystemConfig()
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Loading system config");
    bool ok = importSystemConfig (getSystemConfigFile());
    if (ok)
        systemConfigSynced = true;
    return ok;
}

bool WFSFileManager::loadSystemConfigBackup (int backupIndex)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    auto backups = getBackups ("system");
    if (backupIndex >= 0 && backupIndex < backups.size())
    {
        bool ok = importSystemConfig (backups[backupIndex]);
        if (ok)
            systemConfigSynced = true;
        return ok;
    }

    setError (LOC ("fileManager.errors.backupNotFound"));
    return false;
}

bool WFSFileManager::exportSystemConfig (const juce::File& file)
{
    juce::ValueTree systemState ("SystemConfig");
    systemState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    systemState.appendChild (extractConfigSection().createCopy(), nullptr);
    systemState.appendChild (extractAudioPatchSection().createCopy(), nullptr);
    stripTransientToggles (systemState);

    return writeToXmlFile (systemState, file);
}

bool WFSFileManager::importSystemConfig (const juce::File& file)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    OriginTagScope originScope { OriginTag::Snapshot };

    auto loadedState = readFromXmlFile (file);
    if (!loadedState.isValid())
        return false;

    // Note: Transaction management should be done by caller (e.g., loadCompleteConfig)
    // to avoid nested transactions. Individual callers should begin their own transaction.

    bool appliedSomething = false;

    stripTransientToggles (loadedState);

    // Before anything is applied: refused unless safe, cleared, or bypassed.
    if (! passChannelIdentityGate (file, LoadKind::systemConfig, loadedState))
        return false;

    auto configTree = loadedState.getChildWithName (Config);
    if (configTree.isValid())
    {
        applyConfigSection (configTree);
        appliedSomething = true;
    }

    // (left out for a show taken from the other processor of a pair that keeps
    // its own patch: applyConfigSection has carried each row with its channel)
    auto audioPatchTree = loadedState.getChildWithName (AudioPatch);
    if (audioPatchTree.isValid() && ! leavingAudioPatchOut)
    {
        applyAudioPatchSection (audioPatchTree);
        appliedSomething = true;
    }

    if (!appliedSomething)
        setError (LOC ("fileManager.errors.noSystemDataInFile").replace ("{path}", file.getFullPathName()));

    if (appliedSomething)
    {
        // Cluster modes may have changed without a property transition event
        // (e.g. mode already 2 in both state and file): re-assert coincidence.
        valueTreeState.enforceAllSharedClusterInvariants();
        valueTreeState.clearAllUndoHistories();
    }

    return appliedSomething;
}

//==============================================================================
// Network Configuration
//==============================================================================

bool WFSFileManager::saveNetworkConfig()
{
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Saving network config");
    auto file = getNetworkConfigFile();

    if (!createBackup (file))
        return false;
    noteStoreBegins();

    juce::ValueTree networkState ("NetworkConfig");
    networkState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    networkState.appendChild (extractNetworkSection().createCopy(), nullptr);

    return writeToXmlFile (networkState, file);
}

bool WFSFileManager::loadNetworkConfig()
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Loading network config");
    return importNetworkConfig (getNetworkConfigFile());
}

bool WFSFileManager::loadNetworkConfigBackup (int backupIndex)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    auto backups = getBackups ("network");
    if (backupIndex >= 0 && backupIndex < backups.size())
        return importNetworkConfig (backups[backupIndex]);

    setError (LOC ("fileManager.errors.backupNotFound"));
    return false;
}

bool WFSFileManager::exportNetworkConfig (const juce::File& file)
{
    juce::ValueTree networkState ("NetworkConfig");
    networkState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    networkState.appendChild (extractNetworkSection().createCopy(), nullptr);

    return writeToXmlFile (networkState, file);
}

bool WFSFileManager::importNetworkConfig (const juce::File& file)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    OriginTagScope originScope { OriginTag::Snapshot };

    auto loadedState = readFromXmlFile (file);
    if (!loadedState.isValid())
        return false;

    // Note: Transaction management should be done by caller (e.g., loadCompleteConfig)
    // to avoid nested transactions. Individual callers should begin their own transaction.

    // Look for NetworkSettings container (new format)
    auto networkSettings = loadedState.getChildWithName ("NetworkSettings");
    if (networkSettings.isValid())
    {
        bool result = applyNetworkSection (networkSettings);
        if (result)
            valueTreeState.clearAllUndoHistories();
        return result;
    }

    // Fallback: try loading old format with just Network child
    auto networkTree = loadedState.getChildWithName (Network);
    if (networkTree.isValid())
    {
        // Wrap in container for applyNetworkSection
        juce::ValueTree container ("NetworkSettings");
        container.appendChild (networkTree.createCopy(), nullptr);
        bool result = applyNetworkSection (container);
        if (result)
            valueTreeState.clearAllUndoHistories();
        return result;
    }

    setError (LOC ("fileManager.errors.noNetworkDataInFile"));
    return false;
}

//==============================================================================
// Input Configuration
//==============================================================================

bool WFSFileManager::saveInputConfig()
{
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Saving input config");

    // The backup first: a save it stops latches nothing.
    auto file = getInputConfigFile();

    if (!createBackup (file))
        return false;

    noteStoreBegins();

    // Same first-save rule as saveSystemConfig: inputs.xml persists every
    // channel's number (<Input id=...>), which makes them durable on disk.
    valueTreeState.markChannelNumbersUserOwned ("input config save");

    juce::ValueTree inputState ("InputConfig");
    inputState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    inputState.appendChild (extractInputsSection().createCopy(), nullptr);
    {
        // Hardware-input fingerprint per channel, stamped into the COPY: a guard
        // for the next load, never a source to repatch from (see hwInputs).
        auto inputsCopy = inputState.getChildWithName (Inputs);
        stampHardwareFingerprints (inputsCopy);
    }
    stripTransientToggles (inputState);

    return writeToXmlFile (inputState, file) && bringListIntoSystemFile (ShowFileLists::inputs());
}

bool WFSFileManager::loadInputConfig()
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Loading input config");
    return importInputConfig (getInputConfigFile());
}

bool WFSFileManager::loadInputConfigBackup (int backupIndex)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    auto backups = getBackups ("inputs");
    if (backupIndex >= 0 && backupIndex < backups.size())
        return importInputConfig (backups[backupIndex]);

    setError (LOC ("fileManager.errors.backupNotFound"));
    return false;
}

bool WFSFileManager::exportInputConfig (const juce::File& file)
{
    juce::ValueTree inputState ("InputConfig");
    inputState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    inputState.appendChild (extractInputsSection().createCopy(), nullptr);
    {
        // Hardware-input fingerprint per channel, stamped into the COPY: a guard
        // for the next load, never a source to repatch from (see hwInputs).
        auto inputsCopy = inputState.getChildWithName (Inputs);
        stampHardwareFingerprints (inputsCopy);
    }
    stripTransientToggles (inputState);

    return writeToXmlFile (inputState, file);
}

bool WFSFileManager::importInputConfig (const juce::File& file)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    OriginTagScope originScope { OriginTag::Snapshot };

    auto loadedState = readFromXmlFile (file);
    if (!loadedState.isValid())
        return false;

    stripTransientToggles (loadedState);

    auto inputsTree = loadedState.getChildWithName (Inputs);
    if (!inputsTree.isValid())
    {
        setError (LOC ("fileManager.errors.noInputDataInFile"));
        return false;
    }

    if (! passChannelIdentityGate (file, LoadKind::inputConfig, loadedState))
        return false;

    if (onBeforeShowOpens && completeLoadDepth == 0)
        onBeforeShowOpens (false);

    bool result = applyInputsSection (inputsTree);
    if (result)
    {
        // Bulk position writes bypass setInputParameter's shared-position
        // propagation; old projects may contain diverged Shared-mode members.
        valueTreeState.enforceAllSharedClusterInvariants();
        valueTreeState.clearAllUndoHistories();
    }
    return result;
}

//==============================================================================
// Output Configuration
//==============================================================================

bool WFSFileManager::saveOutputConfig()
{
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Saving output config");
    auto file = getOutputConfigFile();

    if (!createBackup (file))
        return false;

    noteStoreBegins();
    valueTreeState.markChannelNumbersUserOwned ("output config save");

    juce::ValueTree outputState ("OutputConfig");
    outputState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    outputState.appendChild (extractOutputsSection().createCopy(), nullptr);

    return writeToXmlFile (outputState, file) && bringListIntoSystemFile (ShowFileLists::outputs());
}

bool WFSFileManager::loadOutputConfig()
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Loading output config");
    return importOutputConfig (getOutputConfigFile());
}

bool WFSFileManager::loadOutputConfigBackup (int backupIndex)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    auto backups = getBackups ("outputs");
    if (backupIndex >= 0 && backupIndex < backups.size())
        return importOutputConfig (backups[backupIndex]);

    setError (LOC ("fileManager.errors.backupNotFound"));
    return false;
}

bool WFSFileManager::exportOutputConfig (const juce::File& file)
{
    juce::ValueTree outputState ("OutputConfig");
    outputState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    outputState.appendChild (extractOutputsSection().createCopy(), nullptr);

    return writeToXmlFile (outputState, file);
}

bool WFSFileManager::importOutputConfig (const juce::File& file)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    OriginTagScope originScope { OriginTag::Snapshot };

    auto loadedState = readFromXmlFile (file);
    if (!loadedState.isValid())
        return false;

    auto outputsTree = loadedState.getChildWithName (Outputs);
    if (!outputsTree.isValid())
    {
        setError (LOC ("fileManager.errors.noOutputDataInFile"));
        return false;
    }

    bool result = applyOutputsSection (outputsTree);
    if (result)
    {
        valueTreeState.clearAllUndoHistories();
        // Array mutes are session state, not part of the file: a freshly loaded
        // output configuration starts with every array audible.
        valueTreeState.getArrayMutes().clearAll();
    }
    return result;
}

//==============================================================================
// Reverb Configuration
//==============================================================================

bool WFSFileManager::saveReverbConfig()
{
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Saving reverb config");
    auto file = getReverbConfigFile();

    if (!createBackup (file))
        return false;
    noteStoreBegins();

    juce::ValueTree reverbState ("ReverbConfig");
    reverbState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    reverbState.appendChild (extractReverbsSection().createCopy(), nullptr);

    return writeToXmlFile (reverbState, file) && bringListIntoSystemFile (ShowFileLists::reverbs());
}

bool WFSFileManager::loadReverbConfig()
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Loading reverb config");
    return importReverbConfig (getReverbConfigFile());
}

bool WFSFileManager::loadReverbConfigBackup (int backupIndex)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    auto backups = getBackups ("reverbs");
    if (backupIndex >= 0 && backupIndex < backups.size())
        return importReverbConfig (backups[backupIndex]);

    setError (LOC ("fileManager.errors.backupNotFound"));
    return false;
}

bool WFSFileManager::exportReverbConfig (const juce::File& file)
{
    juce::ValueTree reverbState ("ReverbConfig");
    reverbState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    reverbState.appendChild (extractReverbsSection().createCopy(), nullptr);

    return writeToXmlFile (reverbState, file);
}

bool WFSFileManager::importReverbConfig (const juce::File& file)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    OriginTagScope originScope { OriginTag::Snapshot };

    auto loadedState = readFromXmlFile (file);
    if (!loadedState.isValid())
        return false;

    auto reverbsTree = loadedState.getChildWithName (Reverbs);
    if (!reverbsTree.isValid())
    {
        setError (LOC ("fileManager.errors.noReverbDataInFile"));
        return false;
    }

    bool result = applyReverbsSection (reverbsTree);
    if (result)
        valueTreeState.clearAllUndoHistories();
    return result;
}

//==============================================================================
// Effects Configuration
//==============================================================================
// Transcribed from the reverb quartet above, with ONE divergence: an absent
// effects.xml is SUCCESS. See the header for why (every existing project has
// none, and a false here would leave every one of those loads unlatched).

bool WFSFileManager::saveEffectsConfig()
{
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    WFSLogger::getInstance().logInfo ("Saving effects config");
    auto file = getEffectsConfigFile();

    if (!createBackup (file))
        return false;
    noteStoreBegins();

    juce::ValueTree effectsState ("EffectsConfig");
    effectsState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    effectsState.appendChild (extractEffectsSection().createCopy(), nullptr);

    return writeToXmlFile (effectsState, file) && bringListIntoSystemFile (ShowFileLists::effects());
}

bool WFSFileManager::loadEffectsConfig()
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    if (!hasValidProjectFolder())
    {
        setError (LOC ("fileManager.errors.noValidProjectFolder"));
        return false;
    }

    // THE DIVERGENCE, and the only place it may live. A project saved before
    // this family existed has no effects.xml, and that is not a failure: it is
    // a show with no effects. Returning false here would surface a user-visible
    // load error on the first open of every existing show - that is the cost,
    // and it is enough on its own.
    //
    // It would ALSO clear `success` in loadCompleteConfig and so skip the
    // markChannelNumbersUserOwned at its tail, but that is the belt and not the
    // braces: applyConfigSection calls markChannelNumbersUserOwned
    // unconditionally at its top, so every project that has a system.xml with a
    // <Config> - every project this application has ever written - is latched
    // well before this function is reached. Do not read the tail latch as the
    // reason for the divergence; the load error is.
    //
    // Nothing is touched in this branch - in particular NOT setNumEffectChannels(0):
    // applyConfigSection has already BUILT the family from <IO>/effectChannels by
    // the time this runs, so zeroing here would delete channels the config
    // section just materialised.
    auto file = getEffectsConfigFile();
    if (! file.existsAsFile())
    {
        WFSLogger::getInstance().logInfo ("No effects.xml in this project - the effects family stays as built "
                                          "(a show saved before the family existed has none; this is not an error)");
        return true;
    }

    WFSLogger::getInstance().logInfo ("Loading effects config");
    return importEffectsConfig (file);
}

bool WFSFileManager::loadEffectsConfigBackup (int backupIndex)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    auto backups = getBackups ("effects");

    // The same rule as an absent effects.xml, against the backup set: every
    // backup folder written before this family existed holds no effects_*.xml.
    // An index out of range within a NON-empty set is still an error.
    if (backups.isEmpty())
    {
        WFSLogger::getInstance().logInfo ("No effects backups in this project - nothing to restore, which is not an error");
        return true;
    }

    if (backupIndex >= 0 && backupIndex < backups.size())
        return importEffectsConfig (backups[backupIndex]);

    setError (LOC ("fileManager.errors.backupNotFound"));
    return false;
}

bool WFSFileManager::exportEffectsConfig (const juce::File& file)
{
    juce::ValueTree effectsState ("EffectsConfig");
    effectsState.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    effectsState.appendChild (extractEffectsSection().createCopy(), nullptr);

    return writeToXmlFile (effectsState, file);
}

bool WFSFileManager::importEffectsConfig (const juce::File& file)
{
    const Pair::ShowLoadScope readingTheShow;     // not an edit: the mirror of local edits leaves it alone
    OriginTagScope originScope { OriginTag::Snapshot };

    // NO exists() test here, deliberately: the caller named this file, so a
    // missing one is a genuine error and readFromXmlFile already reports it.
    // The absent-project-file rule lives one level up, in loadEffectsConfig.
    auto loadedState = readFromXmlFile (file);
    if (!loadedState.isValid())
        return false;

    auto effectsTree = loadedState.getChildWithName (Effects);
    if (!effectsTree.isValid())
    {
        setError (LOC ("fileManager.errors.noEffectDataInFile"));
        return false;
    }

    bool result = applyEffectsSection (effectsTree);
    if (result)
        valueTreeState.clearAllUndoHistories();
    return result;
}

//==============================================================================
// Cluster LFO Presets
//==============================================================================

bool WFSFileManager::exportClusterLFOPresets (const juce::File& file)
{
    juce::ValueTree root ("ClusterLFOPresetsConfig");
    root.setProperty (WFSParameterIDs::version, "1.0", nullptr);
    root.appendChild (valueTreeState.getClusterLFOPresetsSection().createCopy(), nullptr);

    return writeToXmlFile (root, file);
}

bool WFSFileManager::importClusterLFOPresets (const juce::File& file)
{
    OriginTagScope originScope { OriginTag::Snapshot };

    auto loadedState = readFromXmlFile (file);
    if (! loadedState.isValid())
        return false;

    auto presetsTree = loadedState.getChildWithName (WFSParameterIDs::ClusterLFOPresets);
    if (! presetsTree.isValid())
    {
        setError (LOC ("fileManager.errors.noLFOPresetDataInFile"));
        return false;
    }

    // A new section with every slot at its defaults, then what the file has,
    // through the store's gate: a file with fewer slots left dead tiles, and a
    // value out of range reached the sources at the next recall.
    auto config = valueTreeState.getConfigState();
    auto existing = config.getChildWithName (WFSParameterIDs::ClusterLFOPresets);
    if (existing.isValid())
        config.removeChild (existing, nullptr);
    for (int slot = 0; slot < presetsTree.getNumChildren(); ++slot)
    {
        const auto loaded = presetsTree.getChild (slot);
        auto preset = valueTreeState.ensureClusterLFOPreset (slot);
        for (int p = 0; preset.isValid() && p < loaded.getNumProperties(); ++p)
            valueTreeState.writeSubTreeProperty (preset, loaded.getPropertyName (p), loaded.getProperty (loaded.getPropertyName (p)), nullptr);
    }
    return true;
}

//==============================================================================
// Snapshots
//==============================================================================

bool WFSFileManager::deleteInputSnapshot (const juce::String& snapshotName)
{
    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    if (file.existsAsFile())
    {
        const bool gone = file.deleteFile();
        if (gone && onShowFileChanged)
            onShowFileChanged (file, true);
        return gone;
    }

    setError (LOC ("fileManager.errors.snapshotNotFound"));
    return false;
}

juce::StringArray WFSFileManager::getInputSnapshotNames() const
{
    juce::StringArray names;
    auto folder = getInputSnapshotsFolder();

    if (folder.isDirectory())
    {
        for (auto& file : folder.findChildFiles (juce::File::findFiles, false, "*" + juce::String (snapshotExtension)))
            if (! isLeftoverSaveTemp (file))
                names.add (file.getFileNameWithoutExtension());
    }

    return names;
}

juce::String WFSFileManager::getDefaultSnapshotName()
{
    return juce::Time::getCurrentTime().formatted ("%Y%m%d_%H%M%S");
}

std::vector<WFSFileManager::MidiBinding> WFSFileManager::scanSnapshotMidiBindings() const
{
    std::vector<MidiBinding> result;

    auto folder = getInputSnapshotsFolder();
    if (! folder.isDirectory())
        return result;

    auto files = folder.findChildFiles (juce::File::findFiles, false,
                                        "*" + juce::String (snapshotExtension));
    files.removeIf ([] (const juce::File& f) { return isLeftoverSaveTemp (f); });

    // findChildFiles order is filesystem-dependent; sorting makes the winner of
    // a duplicate binding deterministic. The sort is on the snapshot NAME,
    // ignoring case, with an exact tie-break: File's own ordering is
    // case-insensitive on Windows and macOS but not on Linux, and it includes
    // the extension, which put an Explorer copy ("Cue - Copy.xml") ahead of
    // the original ("Cue.xml") and handed it the original's note.
    std::sort (files.begin(), files.end(), [] (const juce::File& a, const juce::File& b)
    {
        const auto na = a.getFileNameWithoutExtension();
        const auto nb = b.getFileNameWithoutExtension();

        if (const int c = na.compareIgnoreCase (nb); c != 0)
            return c < 0;

        return na.compare (nb) < 0;
    });

    for (const auto& file : files)
    {
        // Outer element only: root tag + attributes, a few hundred bytes, no
        // matter how many megabytes of <Inputs> follow. This is the entire
        // reason the binding lives on the root and not inside <ExtendedScope>.
        juce::XmlDocument doc (file);
        auto root = doc.getDocumentElement (true);

        if (root == nullptr || ! root->hasTagName ("InputSnapshot"))
            continue;

        MidiBinding binding;
        if (! parseMidiBinding (root->getStringAttribute (midiChannel.toString()),
                                root->getStringAttribute (midiNote.toString()),
                                binding.channel, binding.note))
            continue;  // absent, partial or garbage attributes = unbound

        binding.snapshotName = file.getFileNameWithoutExtension();
        result.push_back (std::move (binding));
    }

    return result;
}

bool WFSFileManager::parseMidiBinding (const juce::String& channelText, const juce::String& noteText,
                                       int& channel, int& note)
{
    // Both attributes, plain digits: a hand-edited file with midiNote missing
    // or written "C4" used to read as note 0, a valid note, and armed it.
    const auto ch = channelText.trim();
    const auto nt = noteText.trim();

    if (ch.isEmpty() || nt.isEmpty()
        || ! ch.containsOnly ("0123456789") || ! nt.containsOnly ("0123456789")
        || ch.length() > 3 || nt.length() > 3)
        return false;

    channel = ch.getIntValue();
    note    = nt.getIntValue();

    return channel >= 1 && channel <= 16 && note >= 0 && note <= 127;
}

juce::int64 WFSFileManager::getInputSnapshotsFolderSignature() const
{
    auto folder = getInputSnapshotsFolder();
    if (! folder.isDirectory())
        return 0;

    // Name, size and modification time of every snapshot file, from the
    // directory listing itself (no per-file stat). Order-independent, so the
    // listing order the filesystem happens to use cannot read as a change.
    juce::int64 signature = 1;
    for (const auto& entry : juce::RangedDirectoryIterator (folder, false,
                                                            "*" + juce::String (snapshotExtension),
                                                            juce::File::findFiles))
    {
        if (isLeftoverSaveTemp (entry.getFile()))
            continue;

        const auto text = entry.getFile().getFileName()
                          + "|" + juce::String (entry.getFileSize())
                          + "|" + juce::String (entry.getModificationTime().toMilliseconds());
        signature += text.hashCode64() * 31 + 7;
    }

    return signature;
}

//==============================================================================
// Snapshot Scope - Static Definitions
//==============================================================================

std::vector<const WFSFileManager::ScopeItem*>
WFSFileManager::ScopeItemTable::itemsForSection (const juce::Identifier& sectionId) const
{
    std::vector<const ScopeItem*> result;
    for (const auto& item : items)
        if (item.sectionId == sectionId)
            result.push_back (&item);
    return result;
}

const WFSFileManager::ScopeItem* WFSFileManager::ScopeItemTable::find (const juce::String& itemId) const
{
    for (const auto& item : items)
        if (item.itemId == itemId)
            return &item;
    return nullptr;
}

juce::String WFSFileManager::ScopeItemTable::sectionLabelKey (const juce::Identifier& sectionId) const
{
    for (const auto& entry : sectionLabelKeys)
        if (entry.first == sectionId)
            return entry.second;
    return {};
}

const WFSFileManager::ScopeItemTable& WFSFileManager::inputScopeTable()
{
    static const ScopeItemTable table = []
    {
        ScopeItemTable t;
        t.items = {
            // Input Section
            { "inputAttenuation", "Attenuation", Channel, { inputAttenuation } },
            { "inputDelay", "Delay/Latency", Channel, { inputDelayLatency, inputMinimalLatency } },
            // Stereo pairs: the image (how wide, along which axis). Which channels
            // ARE stereo is config-level (stereoInputChannels in System Config),
            // never per-channel state, so snapshots cannot carry or change it.
            // The itemId is the key stored in saved scope templates — it stays
            // "stereo" whatever the group grows to cover.
            { "stereo", "Stereo Image", Channel, { inputStereoWidth, inputStereoAxisOffset, inputStereoAxisLock } },
            // Map display state. Not show state in the DSP sense, but it is state the
            // operator sets by hand and would otherwise have to redo after every
            // recall. inputSolo is deliberately NOT here: it is transient monitoring.
            // inputHiddenByCluster is deliberately NOT here either — it is a cache of
            // (inputCluster, clusterInputsVisible) that ClustersTab recomputes for
            // every channel in a callAsync after any inputCluster write, so a recalled
            // value is overwritten a message-loop tick later. Snapshotting the cluster
            // toggle itself is the fix, and that is a separate change.
            { "mapDisplay", "Map Lock/Visibility", Channel, { inputMapLocked, inputMapVisible } },

            // Position Section
            { "position", "Position (XYZ)", Position, { inputPositionX, inputPositionY, inputPositionZ, inputCoordinateMode } },
            { "offset", "Offset (XYZ)", Position, { inputOffsetX, inputOffsetY, inputOffsetZ } },
            { "constraints", "Constraints", Position, { inputConstraintX, inputConstraintY, inputConstraintZ, inputConstraintDistance, inputConstraintDistanceMin, inputConstraintDistanceMax } },
            { "flip", "Flip (XYZ)", Position, { inputFlipX, inputFlipY, inputFlipZ } },
            { "cluster", "Cluster", Position, { inputCluster } },
            { "tracking", "Tracking", Position, { inputTrackingActive, inputTrackingID, inputTrackingSmooth } },
            { "speedLimit", "Speed Limit", Position, { inputMaxSpeedActive, inputMaxSpeed } },
            { "pathMode", "Path Mode", Position, { inputPathModeActive } },
            { "heightFactor", "Height Factor", Position, { inputHeightFactor } },

            // Attenuation Section
            { "attenuationLaw", "Attenuation Law", Attenuation, { inputAttenuationLaw, inputDistanceAttenuation, inputDistanceRatio } },
            { "commonAtten", "Common Atten", Attenuation, { inputCommonAtten } },

            // Directivity Section
            { "directivity", "Directivity", Directivity, { inputDirectivity, inputRotation, inputTilt } },
            { "hfShelf", "HF Shelf", Directivity, { inputHFshelf } },

            // Live Source Tamer Section
            { "lsEnable", "Enable", LiveSourceTamer, { inputLSactive } },
            { "lsRadiusShape", "Radius/Shape", LiveSourceTamer, { inputLSradius, inputLSshape } },
            { "lsFixedAtten", "Fixed Atten", LiveSourceTamer, { inputLSattenuation } },
            { "lsPeakComp", "Peak Comp", LiveSourceTamer, { inputLSpeakEnable, inputLSpeakThreshold, inputLSpeakRatio } },
            { "lsSlowComp", "Slow Comp", LiveSourceTamer, { inputLSslowEnable, inputLSslowThreshold, inputLSslowRatio } },

            // Hackoustics Section
            { "frEnable", "Enable", Hackoustics, { inputFRactive } },
            { "frAttenuation", "Attenuation", Hackoustics, { inputFRattenuation } },
            { "frLowCut", "Low Cut", Hackoustics, { inputFRlowCutActive, inputFRlowCutFreq } },
            { "frHighShelf", "High Shelf", Hackoustics, { inputFRhighShelfActive, inputFRhighShelfFreq, inputFRhighShelfGain, inputFRhighShelfSlope } },
            { "frDiffusion", "Diffusion", Hackoustics, { inputFRdiffusion } },
            { "reverbSends", "Reverb Sends", Hackoustics, { inputMuteReverbSends } },

            // LFO Section
            { "lfoEnable", "Enable/Period", LFO, { inputLFOactive, inputLFOperiod, inputLFOphase, inputLFOgyrophone } },
            { "lfoX", "LFO X", LFO, { inputLFOshapeX, inputLFOrateX, inputLFOamplitudeX, inputLFOphaseX } },
            { "lfoY", "LFO Y", LFO, { inputLFOshapeY, inputLFOrateY, inputLFOamplitudeY, inputLFOphaseY } },
            { "lfoZ", "LFO Z", LFO, { inputLFOshapeZ, inputLFOrateZ, inputLFOamplitudeZ, inputLFOphaseZ } },
            { "jitter", "Jitter", LFO, { inputJitter } },

            // AutomOtion Section
            // The destination is whatever the coordinate mode says it is, so all three
            // representations belong to ONE item. Carrying only the Cartesian triplet
            // was not merely lossy, it half-applied: inputOtomoZ is shared with the
            // cylindrical form, so recalling in cylindrical mode restored the height
            // while leaving R and Theta live, producing a destination matching neither
            // the snapshot nor the pre-recall state. AutomOtionProcessor reads the mode
            // and the polar targets at trigger time, so this is live motion, not a
            // display convenience.
            // inputOtomoPauseResume is deliberately absent: it is the run-state of a
            // motion in flight, like inputSolo, not show state.
            { "otomoDestination", "Destination", AutomOtion, { inputOtomoX, inputOtomoY, inputOtomoZ, inputOtomoAbsoluteRelative,
                                                                inputOtomoCoordinateMode, inputOtomoR, inputOtomoTheta,
                                                                inputOtomoRsph, inputOtomoPhi } },
            { "otomoMovement", "Movement", AutomOtion, { inputOtomoStayReturn, inputOtomoDuration, inputOtomoCurve, inputOtomoSpeedProfile } },
            { "otomoAudioTrigger", "Audio Trigger", AutomOtion, { inputOtomoTrigger, inputOtomoThreshold, inputOtomoReset } },

            // Mutes Section
            { "mutes", "Mutes", Mutes, { inputMutes, inputMuteMacro } },
            { "sidelines", "Sidelines", Mutes, { inputSidelinesActive, inputSidelinesFringe } },
            { "arrayAttens", "Array Attens", Mutes, { inputArrayAtten1, inputArrayAtten2, inputArrayAtten3, inputArrayAtten4, inputArrayAtten5, inputArrayAtten6, inputArrayAtten7, inputArrayAtten8, inputArrayAtten9, inputArrayAtten10 } },

            // Gradient Maps Section (subtree-based — parameterIds are layer property IDs for display, actual save/load uses subtree copy)
            { "gmLayer1", "Layer 1", GradientMaps, { gmLayerEnabled, gmLayerParam, gmLayerWhite, gmLayerBlack, gmLayerCurve, gmLayerVisible } },
            { "gmLayer2", "Layer 2", GradientMaps, { gmLayerEnabled, gmLayerParam, gmLayerWhite, gmLayerBlack, gmLayerCurve, gmLayerVisible } },
            { "gmLayer3", "Layer 3", GradientMaps, { gmLayerEnabled, gmLayerParam, gmLayerWhite, gmLayerBlack, gmLayerCurve, gmLayerVisible } },

            // Sampler Section (subtree-based — cells and sets are children, not properties)
            // lightpadZoneId rides the existing "sampler" item deliberately, rather
            // than getting an id of its own: withGlobals force-excludes the literal
            // "sampler" when the sampler master is off, and the grid hides the whole
            // Sampler section in the same condition — a separate id would stay active
            // while being invisible, so the operator could not turn it off.
            { "sampler", "Sampler", Sampler, { inputSamplerActive, inputSamplerActiveSet, lightpadZoneId } },

            // ADM-OSC Section
            { "admMapping", "ADM Mapping", ADMMapping, { inputAdmMapping } }
        };

        t.sectionIds = {
            Channel, Position, Attenuation, Directivity, LiveSourceTamer,
            Hackoustics, LFO, AutomOtion, Mutes, GradientMaps, Sampler, ADMMapping
        };

        t.sectionLabelKeys = {
            { Channel,         "snapshotScope.sections.input" },
            { Position,        "snapshotScope.sections.position" },
            { Attenuation,     "snapshotScope.sections.attenuation" },
            { Directivity,     "snapshotScope.sections.directivity" },
            { LiveSourceTamer, "snapshotScope.sections.liveSource" },
            { Hackoustics,     "snapshotScope.sections.hackoustics" },
            { LFO,             "snapshotScope.sections.lfo" },
            { AutomOtion,      "snapshotScope.sections.automOtion" },
            { Mutes,           "snapshotScope.sections.mutes" },
            { GradientMaps,    "snapshotScope.sections.gradientMaps" },
            { Sampler,         "snapshotScope.sections.sampler" },
            { ADMMapping,      "snapshotScope.sections.admMapping" }
        };
        return t;
    }();

    return table;
}

const WFSFileManager::ScopeItemTable& WFSFileManager::effectScopeTable()
{
    // The effects family: plan revision 8 (one snapshot file carries both
    // families). Property items live on the eight flat nodes and are found by
    // hasProperty, exactly like the input items; the eleven module items are
    // WHOLE NODES, keyed by node type, because FxEq1/FxEq2 and FxDyn1/FxDyn2
    // repeat their property names and the <Band>/<Tap> children repeat theirs by
    // index - see EffectsSnapshotScope.h. The display sections follow the
    // Effects tab: Channel Parameters, Chain, Post-Processing, Movements.
    //
    // Never in any item: effectSolo (monitoring) and effectOtomoPauseResume (the
    // run-state of a motion), which unlike their input twins ARE persisted in
    // the tree - so they are kept out of snapshots by omission, and phase Q of
    // the channel-list self-test says so. effectName is always carried.
    static const ScopeItemTable table = []
    {
        static const juce::Identifier Modules ("Modules");

        ScopeItemTable t;
        t.items = {
            // Effect (the Channel node)
            { "fxLevel", "Attenuation/Latency", Effect, { effectAttenuation, effectDelayLatency, effectMinimalLatency } },
            { "fxMute",  "Mute",                Effect, { effectMute } },
            { "fxLink",  "Link Group",          Effect, { effectLinkGroup, effectLinkMode } },

            // Position
            { "fxPosition",     "Position (XYZ)", Position, { effectPositionX, effectPositionY, effectPositionZ, effectCoordinateMode } },
            { "fxReturnOffset", "Return Offset",  Position, { effectReturnOffsetX, effectReturnOffsetY, effectReturnOffsetZ } },

            // Feed
            { "fxFeed", "Feed", Feed, { effectOrientation, effectAngleOn, effectAngleOff, effectPitch,
                                        effectHFdamping, effectFeedMiniLatency, effectDistanceAttenPercent } },

            // Return (the node whose C++ identifier is ReverbReturn)
            { "fxReturnLaw",   "Attenuation Law", ReverbReturn, { effectAttenuationLaw, effectDistanceAttenuation, effectDistanceRatio,
                                                                  effectCommonAtten, effectHFshelf } },
            { "fxMutes",       "Mutes",           ReverbReturn, { effectMutes, effectMuteMacro, effectMuteReverbSends } },
            { "fxArrayAttens", "Array Attens",    ReverbReturn, { effectArrayAtten1, effectArrayAtten2, effectArrayAtten3, effectArrayAtten4,
                                                                  effectArrayAtten5, effectArrayAtten6, effectArrayAtten7, effectArrayAtten8,
                                                                  effectArrayAtten9, effectArrayAtten10 } },

            // Chain
            { "fxChain", "Order/Bypass", Chain, { effectChainOrder, effectChainBypass } },

            // Modules: one whole node each (bands and taps included)
            { "fxDist",   "Distortion",       Modules, {}, FxDist },
            { "fxEq1",    "EQ 1",             Modules, {}, FxEq1 },
            { "fxEq2",    "EQ 2",             Modules, {}, FxEq2 },
            { "fxDyn1",   "Dynamics 1",       Modules, {}, FxDyn1 },
            { "fxDyn2",   "Dynamics 2",       Modules, {}, FxDyn2 },
            { "fxMod",    "Chorus / Flanger", Modules, {}, FxMod },
            { "fxPhaser", "Phaser",           Modules, {}, FxPhaser },
            { "fxTrem",   "Tremolo",          Modules, {}, FxTrem },
            { "fxReverb", "Reverb",           Modules, {}, FxReverb },
            { "fxDelay",  "Multitap Delay",   Modules, {}, FxDelay },
            { "fxCrush",  "Bitcrusher",       Modules, {}, FxCrush },

            // Sends (the Post-Processing matrix): whole rows
            { "fxSendsInputs",  "From Inputs",  Sends, { effectSendLevels, effectSendOns } },
            { "fxSendsEffects", "From Effects", Sends, { effectFxSendLevels, effectFxSendOns } },

            // LFO
            { "fxLfoEnable", "Enable/Period", LFO, { effectLFOactive, effectLFOperiod, effectLFOphase } },
            { "fxLfoX",      "LFO X",         LFO, { effectLFOshapeX, effectLFOrateX, effectLFOamplitudeX, effectLFOphaseX } },
            { "fxLfoY",      "LFO Y",         LFO, { effectLFOshapeY, effectLFOrateY, effectLFOamplitudeY, effectLFOphaseY } },
            { "fxLfoZ",      "LFO Z",         LFO, { effectLFOshapeZ, effectLFOrateZ, effectLFOamplitudeZ, effectLFOphaseZ } },

            // AutomOtion (return-only: there is no StayReturn on an effect)
            { "fxOtomoDestination",  "Destination",   AutomOtion, { effectOtomoX, effectOtomoY, effectOtomoZ, effectOtomoAbsoluteRelative,
                                                                    effectOtomoCoordinateMode, effectOtomoR, effectOtomoTheta,
                                                                    effectOtomoRsph, effectOtomoPhi } },
            { "fxOtomoMovement",     "Movement",      AutomOtion, { effectOtomoSpeedProfile, effectOtomoDuration, effectOtomoCurve } },
            { "fxOtomoAudioTrigger", "Audio Trigger", AutomOtion, { effectOtomoTrigger, effectOtomoThreshold, effectOtomoReset } },
        };

        t.sectionIds = { Effect, Position, Feed, ReverbReturn, Chain, Modules, Sends, LFO, AutomOtion };

        t.sectionLabelKeys = {
            { Effect,       "snapshotScope.sections.effect" },
            { Position,     "snapshotScope.sections.position" },
            { Feed,         "snapshotScope.sections.feed" },
            { ReverbReturn, "snapshotScope.sections.return" },
            { Chain,        "snapshotScope.sections.chain" },
            { Modules,      "snapshotScope.sections.modules" },
            { Sends,        "snapshotScope.sections.sends" },
            { LFO,          "snapshotScope.sections.lfo" },
            { AutomOtion,   "snapshotScope.sections.automOtion" }
        };
        return t;
    }();

    return table;
}

//==============================================================================
// Scope Matrix - the per-item, per-channel state machine of one family
//==============================================================================

juce::String WFSFileManager::ScopeMatrix::makeKey (const juce::String& itemId, int channelIndex)
{
    return itemId + "_" + juce::String (channelIndex);
}

bool WFSFileManager::ScopeMatrix::isIncluded (const juce::String& itemId, int channelIndex) const
{
    auto key = makeKey (itemId, channelIndex);
    auto it = itemChannelStates.find (key);
    return it == itemChannelStates.end() ? true : it->second;  // Default: included
}

bool WFSFileManager::ScopeMatrix::isParameterIncluded (const juce::Identifier& paramId, int channelIndex) const
{
    // Find which scope item contains this parameter
    for (const auto& item : table->items)
    {
        for (const auto& pid : item.parameterIds)
        {
            if (pid == paramId)
                return isIncluded (item.itemId, channelIndex);
        }
    }
    return true;  // Unknown parameters are included by default
}

bool WFSFileManager::ScopeMatrix::isEquivalentTo (const ScopeMatrix& other, int numChannels) const
{
    for (const auto& item : table->items)
        for (int ch = 0; ch < numChannels; ++ch)
            if (isIncluded (item.itemId, ch) != other.isIncluded (item.itemId, ch))
                return false;

    return true;
}

void WFSFileManager::ScopeMatrix::setIncluded (const juce::String& itemId, int channelIndex, bool included)
{
    auto key = makeKey (itemId, channelIndex);
    if (included)
        itemChannelStates.erase (key);  // Remove from map (default is included)
    else
        itemChannelStates[key] = false;
}

void WFSFileManager::ScopeMatrix::toggle (const juce::String& itemId, int channelIndex)
{
    setIncluded (itemId, channelIndex, !isIncluded (itemId, channelIndex));
}

void WFSFileManager::ScopeMatrix::setAllItemsForChannel (int channelIndex, bool included)
{
    for (const auto& item : table->items)
        setIncluded (item.itemId, channelIndex, included);
}

void WFSFileManager::ScopeMatrix::setItemForAllChannels (const juce::String& itemId, bool included, int numChannels)
{
    for (int ch = 0; ch < numChannels; ++ch)
        setIncluded (itemId, ch, included);
}

void WFSFileManager::ScopeMatrix::setSectionForAllChannels (const juce::Identifier& sectionId, bool included, int numChannels)
{
    for (const auto& item : table->items)
    {
        if (item.sectionId == sectionId)
        {
            for (int ch = 0; ch < numChannels; ++ch)
                setIncluded (item.itemId, ch, included);
        }
    }
}

void WFSFileManager::ScopeMatrix::setAll (bool included, int numChannels)
{
    if (included)
    {
        itemChannelStates.clear();  // Clear map = all included (default)
    }
    else
    {
        for (const auto& item : table->items)
        {
            for (int ch = 0; ch < numChannels; ++ch)
                setIncluded (item.itemId, ch, false);
        }
    }
}

WFSFileManager::ScopeMatrix::InclusionState
WFSFileManager::ScopeMatrix::getSectionState (const juce::Identifier& sectionId, int numChannels) const
{
    int includedCount = 0;
    int totalCount = 0;

    for (const auto& item : table->items)
    {
        if (item.sectionId == sectionId)
        {
            for (int ch = 0; ch < numChannels; ++ch)
            {
                ++totalCount;
                if (isIncluded (item.itemId, ch))
                    ++includedCount;
            }
        }
    }

    if (includedCount == 0) return InclusionState::AllExcluded;
    if (includedCount == totalCount) return InclusionState::AllIncluded;
    return InclusionState::Partial;
}

WFSFileManager::ScopeMatrix::InclusionState
WFSFileManager::ScopeMatrix::getSectionStateForChannel (const juce::Identifier& sectionId, int channelIndex) const
{
    int includedCount = 0;
    int totalCount = 0;

    for (const auto& item : table->items)
    {
        if (item.sectionId == sectionId)
        {
            ++totalCount;
            if (isIncluded (item.itemId, channelIndex))
                ++includedCount;
        }
    }

    if (includedCount == 0) return InclusionState::AllExcluded;
    if (includedCount == totalCount) return InclusionState::AllIncluded;
    return InclusionState::Partial;
}

WFSFileManager::ScopeMatrix::InclusionState
WFSFileManager::ScopeMatrix::getChannelState (int channelIndex) const
{
    int includedCount = 0;
    int totalCount = 0;

    for (const auto& item : table->items)
    {
        ++totalCount;
        if (isIncluded (item.itemId, channelIndex))
            ++includedCount;
    }

    if (includedCount == 0) return InclusionState::AllExcluded;
    if (includedCount == totalCount) return InclusionState::AllIncluded;
    return InclusionState::Partial;
}

WFSFileManager::ScopeMatrix::InclusionState
WFSFileManager::ScopeMatrix::getOverallState (int numChannels) const
{
    if (itemChannelStates.empty())
        return InclusionState::AllIncluded;

    int includedCount = 0;
    int totalCount = 0;

    for (const auto& item : table->items)
    {
        for (int ch = 0; ch < numChannels; ++ch)
        {
            ++totalCount;
            if (isIncluded (item.itemId, ch))
                ++includedCount;
        }
    }

    if (includedCount == 0) return InclusionState::AllExcluded;
    if (includedCount == totalCount) return InclusionState::AllIncluded;
    return InclusionState::Partial;
}

//==============================================================================
// Extended Snapshot Scope - whole-scope operations
//==============================================================================

bool WFSFileManager::ExtendedSnapshotScope::isEquivalentTo (const ExtendedSnapshotScope& other,
                                                            int numInputs, int numEffects) const
{
    if (applyMode != other.applyMode)
        return false;

    // The MIDI trigger is part of the scope object, so a binding-only edit must
    // register as a difference -- this is the sole gate on the scope window's
    // "Update Snapshot Scope" button, and without it such an edit is silently
    // discarded when the window closes.
    if (midiChannel != other.midiChannel || midiNote != other.midiNote)
        return false;

    return inputs.isEquivalentTo (other.inputs, numInputs)
        && effects.isEquivalentTo (other.effects, numEffects);
}

void WFSFileManager::ExtendedSnapshotScope::initializeDefaults (int numChannels)
{
    juce::ignoreUnused (numChannels);
    inputs.clear();
    effects.clear();
    applyMode = ApplyMode::OnRecall;
    clearMidiBinding();  // a fresh scope must never inherit another snapshot's note
    // All scope items default to included (missing = included convention)
}

WFSFileManager::ExtendedSnapshotScope
WFSFileManager::ExtendedSnapshotScope::withGlobals (bool samplerMasterOn, int numChannels) const
{
    ExtendedSnapshotScope eff = *this;
    if (!samplerMasterOn)
    {
        for (int ch = 0; ch < numChannels; ++ch)
            eff.setIncluded ("sampler", ch, false);
    }
    return eff;
}

//==============================================================================
// Extended Snapshot Scope - File Operations
//==============================================================================

bool WFSFileManager::saveInputSnapshotWithExtendedScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope)
{
    // The name first: a refused one writes nothing and latches nothing.
    auto folder = getInputSnapshotsFolder();
    auto file = getNamedXmlFile (folder, snapshotName);
    if (file == juce::File())
    {
        setError (folder == juce::File() ? LOC ("fileManager.errors.noProjectFolder") : describeUnusableName (snapshotName));
        return false;
    }

    // Backed up before anything is written or latched. A Store over an
    // existing name (the button, OSC /wfs/input/snapshot/store, a QLab cue)
    // replaced the snapshot with no copy kept; only Update made one, from
    // outside (re-audit 2026-09-29, S2).
    if (! createBackupIn (file, getSnapshotBackupFolder()))
        return false;

    // The one choke point for the Inputs-tab store button, the auto-store paths
    // and OSC /wfs/input/snapshot/store. Every entry below goes to disk as
    // <Input id="NUMBER"> and recall resolves it through getSlotForChannelNumber,
    // so the moment a single snapshot file exists those numbers are durable and
    // renumbering them would silently repoint every stored channel.
    valueTreeState.markChannelNumbersUserOwned ("input snapshot store");

    folder.createDirectory();

    juce::ValueTree snapshot ("InputSnapshot");
    snapshot.setProperty (version, "2.0", nullptr);  // Version 2.0 for extended scope; 2.1 once it carries <Effects>
    snapshot.setProperty (name, snapshotName, nullptr);

    // The previous file, read once: both families carry its ghost entries over.
    juce::ValueTree existing;
    if (file.existsAsFile())
        existing = readFromXmlFile (file);

    // The Go.dot cues this snapshot has written - its per-parameter cue and its
    // load cue - are named by identifiers kept on the root. A Store over the
    // name and an Update keep them, so the next export updates those cues in
    // Go.dot instead of making new ones (Go.dot's authoring protocol, decision C).
    for (const auto& attribute : { goDotCueIdAttribute (false), goDotCueIdAttribute (true) })
        if (existing.isValid() && existing.hasProperty (attribute))
            snapshot.setProperty (attribute, existing.getProperty (attribute), nullptr);

    // This function builds a BRAND-NEW tree and overwrites the file, so both
    // "Store Snapshot" and "Update Snapshot" would otherwise destroy an
    // existing MIDI binding. The caller is responsible for having carried the
    // previous binding into `scope` when storing over an existing name.
    writeMidiBindingToRoot (snapshot, scope);

    int numInputs = valueTreeState.getNumInputChannels();

    // A ghost effect's scope travels with its data. The <Effect> entries of
    // numbers that are not live are carried over from the previous file below, so their
    // columns of its effects grid are carried too - wherever the scope being
    // stored is silent about them, which a scope built with fewer effects
    // always is. Without this, a Store over an existing name turned a ghost
    // the operator had excluded into one the next recall applies.
    auto scopeToWrite = scope;
    if (existing.isValid())
    {
        if (auto oldScopeTree = existing.getChildWithName ("ExtendedScope"); oldScopeTree.isValid())
        {
            const auto oldScope = deserializeExtendedScope (oldScopeTree);
            for (const auto& [key, included] : oldScope.effects.itemChannelStates)
                if (key.fromLastOccurrenceOf ("_", false, false).getIntValue() >= firstGhostEffectColumn)
                    scopeToWrite.effects.itemChannelStates.emplace (key, included);   // never over the new scope's own cell
        }
    }

    // Serialize extended scope
    snapshot.appendChild (serializeExtendedScope (scopeToWrite, numInputs), nullptr);

    // Store input data (filtered by scope if ApplyMode is OnSave)
    juce::ValueTree inputsData (Inputs);

    for (int i = 0; i < numInputs; ++i)
    {
        if (scope.applyMode == ExtendedSnapshotScope::ApplyMode::OnSave)
            inputsData.appendChild (extractInputWithExtendedScope (i, scope), nullptr);
        else
            inputsData.appendChild (extractInputWithExtendedScope (i, ExtendedSnapshotScope()), nullptr);  // All included
    }

    // Ghost entries: keep data saved for channel numbers that are currently
    // deleted. Recall skips them, but nothing is silently destroyed — they
    // apply again if the number is ever re-created. Carried over from the
    // existing file before it is overwritten.
    if (existing.isValid())
    {
        auto oldInputs = existing.getChildWithName (Inputs);
        for (int i = 0; i < oldInputs.getNumChildren(); ++i)
        {
            auto entry = oldInputs.getChild (i);
            const int number = static_cast<int> (entry.getProperty (id, 0));
            if (number > 0 && valueTreeState.getSlotForChannelNumber (number) < 0)
                inputsData.appendChild (entry.createCopy(), nullptr);
        }
    }

    snapshot.appendChild (inputsData, nullptr);

    // THE EFFECTS HALF (plan revision 8): one <Effect id="n"> per live channel,
    // n its permanent number - filtered by the effects grid when OnSave, whole otherwise,
    // exactly the input rule. Then the ghosts: entries for numbers no live
    // channel has are carried over from the previous file, as deleted input numbers
    // are, so shrinking the effect count and growing it back loses nothing. A
    // snapshot of a show with no effects and no ghosts writes no <Effects> at
    // all, and stays the file every earlier build wrote.
    {
        const int numEffects = valueTreeState.getNumEffectChannels();
        const ExtendedSnapshotScope everything;
        const auto& effectsMatrix = scope.applyMode == ExtendedSnapshotScope::ApplyMode::OnSave
                                        ? scope.effects : everything.effects;

        juce::ValueTree effectsData (Effects);
        for (int fx = 0; fx < numEffects; ++fx)
            effectsData.appendChild (EffectsSnapshotScope::extractEffect (valueTreeState, fx, effectsMatrix), nullptr);

        if (existing.isValid())
        {
            auto oldEffects = existing.getChildWithName (Effects);
            for (int i = 0; i < oldEffects.getNumChildren(); ++i)
            {
                auto entry = oldEffects.getChild (i);
                const int effectId = static_cast<int> (entry.getProperty (id, 0));
                if (entry.hasType (Effect) && valueTreeState.getSlotForEffectNumber (effectId) < 0)
                    effectsData.appendChild (entry.createCopy(), nullptr);
            }
        }

        if (effectsData.getNumChildren() > 0)
        {
            snapshot.appendChild (effectsData, nullptr);
            snapshot.setProperty (version, "2.1", nullptr);   // read nowhere; a marker for a human reading the file
        }
    }

    stripTransientToggles (snapshot);

    return writeToXmlFile (snapshot, file);
}

bool WFSFileManager::loadInputSnapshotWithExtendedScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope)
{
    OriginTagScope originScope { OriginTag::Snapshot };

    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    if (file == juce::File())
    {
        setError (describeUnusableName (snapshotName));
        return false;
    }

    // A recall normally implies an earlier store or load that already latched,
    // but a snapshots folder can also arrive with the project folder (copied
    // show, shared template) without either having run this session.
    valueTreeState.markChannelNumbersUserOwned ("input snapshot recall");

    auto snapshot = readFromXmlFile (file);

    if (!snapshot.isValid())
        return false;

    stripTransientToggles (snapshot);

    auto inputsData = snapshot.getChildWithName (Inputs);
    if (!inputsData.isValid())
    {
        setError (LOC ("fileManager.errors.noInputDataInSnapshot"));
        return false;
    }

    lastRecallSkippedNumbers.clear();
    lastRecallSkippedEffectIds.clear();

    // Each half writes into ITS OWN tab's undo history (the app's per-tab undo
    // convention): Ctrl+Z on the Inputs tab takes back the input half of a
    // Reload, on the Effects tab the effects half. getUndoManager() is the
    // ACTIVE manager, so it still answers nullptr under ScopedUndoSuppression
    // (the MIDI / OSC recalls); getUndoManagerForDomain would not.
    WFSValueTreeState::ScopedUndoDomain inputDomain (valueTreeState, UndoDomain::Input);
    valueTreeState.beginUndoTransaction ("Load Input Snapshot: " + snapshotName);

    {
    const WFSValueTreeState::ScopedDeferredClusterRules clusterRules (valueTreeState);
    for (int i = 0; i < inputsData.getNumChildren(); ++i)
    {
        auto inputData = inputsData.getChild (i);
        // Snapshot entries are keyed by permanent channel number. Entries for
        // numbers with no live channel ("ghosts" of deleted channels) are
        // skipped — and deliberately kept in the file: they apply again if
        // the number is ever re-created. Skips are recorded so the recall can
        // say so; it used to be silent about them.
        const int number = static_cast<int> (inputData.getProperty (id));
        int channelIndex = valueTreeState.getSlotForChannelNumber (number);

        if (channelIndex < 0)
            lastRecallSkippedNumbers.push_back (number);

        if (channelIndex >= 0)
        {
            if (scope.applyMode == ExtendedSnapshotScope::ApplyMode::OnRecall)
                applyInputWithExtendedScope (channelIndex, inputData, scope);
            else
                applyInputWithExtendedScope (channelIndex, inputData, ExtendedSnapshotScope());  // All included
        }
    }
    }   // the members of each cluster are what the snapshot says from here on

    // THE EFFECTS HALF (plan revision 8). A snapshot written before the effects
    // existed has no <Effects> and leaves every effect exactly as it is; an
    // <Effect> whose id no live channel carries is skipped and reported, and
    // stays in the file. The engine needs no resync call: every write below
    // marks its channel in EffectsHost's listener, which re-cooks and
    // republishes each channel once on the next 50 Hz tick.
    auto effectsData = snapshot.getChildWithName (Effects);
    if (effectsData.isValid())
    {
        WFSValueTreeState::ScopedUndoDomain effectsDomain (valueTreeState, UndoDomain::Effects);
        valueTreeState.beginUndoTransaction ("Load Snapshot (effects): " + snapshotName);
        auto* effectsUndo = valueTreeState.getUndoManager();

        const ExtendedSnapshotScope everything;
        const auto& effectsMatrix = scope.applyMode == ExtendedSnapshotScope::ApplyMode::OnRecall
                                        ? scope.effects : everything.effects;
        const auto storedChannels = EffectsSnapshotScope::StoredChannels::of (inputsData, effectsData);

        for (int i = 0; i < effectsData.getNumChildren(); ++i)
        {
            auto entry = effectsData.getChild (i);
            if (! entry.hasType (Effect))
                continue;

            const int effectId = static_cast<int> (entry.getProperty (id, 0));
            const int slot = valueTreeState.getSlotForEffectNumber (effectId);
            if (slot < 0)
            {
                lastRecallSkippedEffectIds.push_back (effectId);
                continue;
            }

            EffectsSnapshotScope::applyEffect (valueTreeState, slot, entry, effectsMatrix, storedChannels, effectsUndo);
        }
    }

    return true;
}

WFSFileManager::ExtendedSnapshotScope WFSFileManager::getExtendedSnapshotScope (const juce::String& snapshotName) const
{
    ExtendedSnapshotScope scope;
    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    auto snapshot = const_cast<WFSFileManager*>(this)->readFromXmlFile (file);

    if (snapshot.isValid())
    {
        auto scopeTree = snapshot.getChildWithName ("ExtendedScope");
        if (scopeTree.isValid())
            scope = const_cast<WFSFileManager*>(this)->deserializeExtendedScope (scopeTree);

        // Read AFTER the scope tree: deserializeExtendedScope returns a fresh
        // scope object, which would otherwise overwrite the binding.
        readMidiBindingFromRoot (snapshot, scope);
    }

    return scope;
}

juce::Identifier WFSFileManager::goDotCueIdAttribute (bool loadCue)
{
    return loadCue ? juce::Identifier ("godotLoadCueId") : juce::Identifier ("godotCueId");
}

juce::String WFSFileManager::getSnapshotGoDotCueId (const juce::String& snapshotName, bool loadCue)
{
    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    if (file == juce::File() || ! file.existsAsFile())
        return {};

    const auto snapshot = readFromXmlFile (file);
    return snapshot.isValid() ? snapshot.getProperty (goDotCueIdAttribute (loadCue)).toString() : juce::String();
}

bool WFSFileManager::setSnapshotGoDotCueId (const juce::String& snapshotName, bool loadCue, const juce::String& cueId)
{
    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    auto snapshot = readFromXmlFile (file);

    if (! snapshot.isValid())
    {
        setError (LOC ("fileManager.errors.snapshotNotFoundNamed").replace ("{name}", snapshotName));
        return false;
    }

    // Read-modify-write of the root, as setExtendedSnapshotScope does; no backup:
    // an identifier is not a change to what the snapshot recalls.
    snapshot.setProperty (goDotCueIdAttribute (loadCue), cueId, nullptr);
    return writeToXmlFile (snapshot, file);
}

bool WFSFileManager::setExtendedSnapshotScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope)
{
    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    auto snapshot = readFromXmlFile (file);

    if (!snapshot.isValid())
    {
        setError (LOC ("fileManager.errors.snapshotNotFoundNamed").replace ("{name}", snapshotName));
        return false;
    }

    // Remove existing scope and add new one
    auto existingScope = snapshot.getChildWithName ("ExtendedScope");
    if (existingScope.isValid())
        snapshot.removeChild (existingScope, nullptr);

    int numInputs = valueTreeState.getNumInputChannels();
    snapshot.appendChild (serializeExtendedScope (scope, numInputs), nullptr);

    // Read-modify-write of the existing root, so this overwrites the attributes
    // (or removes them when the binding was cleared).
    writeMidiBindingToRoot (snapshot, scope);

    if (! createBackupIn (file, getSnapshotBackupFolder()))
        return false;

    return writeToXmlFile (snapshot, file);
}

bool WFSFileManager::updateInputSnapshotScope (const juce::String& snapshotName, const ExtendedSnapshotScope& scope)
{
    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    auto snapshot = readFromXmlFile (file);

    if (!snapshot.isValid())
    {
        setError (LOC ("fileManager.errors.snapshotNotFoundNamed").replace ("{name}", snapshotName));
        return false;
    }

    if (!createBackupIn (file, getSnapshotBackupFolder()))
        return false;

    // Replace the embedded scope
    auto existingScope = snapshot.getChildWithName ("ExtendedScope");
    if (existingScope.isValid())
        snapshot.removeChild (existingScope, nullptr);

    int numInputs = valueTreeState.getNumInputChannels();
    snapshot.appendChild (serializeExtendedScope (scope, numInputs), nullptr);

    // The normal write path for a binding edit made in the scope window.
    writeMidiBindingToRoot (snapshot, scope);

    // OnSave: the stored data is what recall applies, so trim it to the new
    // scope (removal only). OnRecall files keep their full data so the scope
    // can be broadened again later.
    if (scope.applyMode == ExtendedSnapshotScope::ApplyMode::OnSave)
    {
        trimSnapshotInputsToScope (snapshot.getChildWithName (Inputs), scope,
                                   [this] (int number) { return valueTreeState.getSlotForChannelNumber (number); });

        // The effects half the same way: an entry whose id a live channel
        // carries is trimmed with that channel's column; a ghost is left whole.
        auto effectsData = snapshot.getChildWithName (Effects);
        for (int i = 0; i < effectsData.getNumChildren(); ++i)
        {
            auto entry = effectsData.getChild (i);
            const int slot = valueTreeState.getSlotForEffectNumber (static_cast<int> (entry.getProperty (id, 0)));
            if (entry.hasType (Effect) && slot >= 0)
                EffectsSnapshotScope::trimEffectToScope (entry, scope.effects, slot);
        }
    }

    stripTransientToggles (snapshot);
    return writeToXmlFile (snapshot, file);
}

//==============================================================================
// Scope Templates
//==============================================================================

bool WFSFileManager::saveScopeTemplate (const juce::String& templateName, const ExtendedSnapshotScope& scope)
{
    auto folder = getScopeTemplatesFolder();
    if (folder == juce::File())
    {
        setError (LOC ("fileManager.errors.noProjectFolder"));
        return false;
    }

    auto file = getNamedXmlFile (folder, templateName);
    if (file == juce::File())
    {
        setError (describeUnusableName (templateName));
        return false;
    }

    // Save As over an existing template replaced it with no copy; only
    // Update made one (re-audit 2026-09-29, S2).
    if (! createBackupIn (file, getTemplateBackupFolder()))
        return false;

    folder.createDirectory();

    juce::ValueTree tpl ("ScopeTemplate");
    tpl.setProperty (version, "1.0", nullptr);
    tpl.setProperty (name, templateName, nullptr);

    // Same embedded format as snapshot scopes; the applyMode property it
    // carries is ignored on template load (templates are grid-only).
    tpl.appendChild (serializeExtendedScope (scope, valueTreeState.getNumInputChannels()), nullptr);

    return writeToXmlFile (tpl, file);
}

bool WFSFileManager::loadScopeTemplateGrid (const juce::String& templateName, ExtendedSnapshotScope& target)
{
    auto file = getNamedXmlFile (getScopeTemplatesFolder(), templateName);
    auto tpl = readFromXmlFile (file);

    if (! tpl.isValid())
        return false;

    auto scopeTree = tpl.getChildWithName ("ExtendedScope");
    if (! scopeTree.isValid())
    {
        setError (LOC ("fileManager.errors.noScopeDataInTemplate"));
        return false;
    }

    auto loaded = deserializeExtendedScope (scopeTree);
    target.inputs.itemChannelStates = std::move (loaded.inputs.itemChannelStates);

    // A template saved before the effects existed, or in a show without any,
    // has no <EffectsScope> and so no opinion about the effects grid: loading
    // it leaves that grid as it is. (On a SNAPSHOT an absent <EffectsScope>
    // means "every effect item included"; a template is a partial preset.)
    if (scopeTree.getChildWithName ("EffectsScope").isValid())
        target.effects.itemChannelStates = std::move (loaded.effects.itemChannelStates);
    return true;
}

juce::StringArray WFSFileManager::getScopeTemplateNames() const
{
    juce::StringArray names;
    auto folder = getScopeTemplatesFolder();

    if (folder.isDirectory())
    {
        for (auto& file : folder.findChildFiles (juce::File::findFiles, false, "*" + juce::String (snapshotExtension)))
            if (! isLeftoverSaveTemp (file))
                names.add (file.getFileNameWithoutExtension());
    }

    return names;
}

bool WFSFileManager::deleteScopeTemplate (const juce::String& templateName)
{
    auto file = getNamedXmlFile (getScopeTemplatesFolder(), templateName);
    if (file.existsAsFile())
        return file.deleteFile();

    setError (LOC ("fileManager.errors.snapshotNotFound"));
    return false;
}

namespace
{
    /** The <Channel> node's snapshot contract, in one place.

        <Channel> is the only one of the nine input sections that cannot use the
        generic copySection/applySection/trim loops: those iterate ScopeItems and
        match on the node's own properties, but three items whose parameters live
        on <Channel> are filed under other display sections (`sampler`), and one
        property must always be written whatever the scope says (`inputName`).

        It used to be three hand-written allowlists — extract, apply and trim —
        with no coupling whatsoever, so a property added to one and forgotten in
        another failed silently and differently in each direction: missing from
        extract meant never stored, missing from apply meant stored but never
        recalled, missing from trim meant an excluded item's value survived on
        disk and got applied anyway. This table is the single source all three
        now read.

        `inputName` is deliberately absent: it is always captured and always
        applied, and is handled explicitly at each site. `inputSolo` is
        deliberately absent too — it is transient monitoring state, not show
        state, and must never be carried by a snapshot. Anything else added to
        the <Channel> node should be added HERE, not at a call site. */
    struct ChannelSnapshotProperty
    {
        const char* itemId;                 // ScopeItem that gates it
        const juce::Identifier& propertyId; // property on the <Channel> node
    };

    const std::vector<ChannelSnapshotProperty>& channelSnapshotProperties()
    {
        using namespace WFSParameterIDs;
        static const std::vector<ChannelSnapshotProperty> props = {
            { "inputAttenuation", inputAttenuation },
            { "inputDelay",       inputDelayLatency },
            { "inputDelay",       inputMinimalLatency },
            { "stereo",           inputStereoWidth },
            { "stereo",           inputStereoAxisOffset },
            { "stereo",           inputStereoAxisLock },
            { "sampler",          inputSamplerActive },
            // Map display state: an operator who has hidden or locked channels
            // on the Map should not have to redo it after every recall.
            { "mapDisplay",       inputMapLocked },
            { "mapDisplay",       inputMapVisible },
            // Pad-zone assignment is real setup work. See resolveLightpadZoneCollisions
            // for what happens when a partial recall makes two channels claim one zone.
            { "sampler",          lightpadZoneId },
        };
        return props;
    }
}

bool WFSFileManager::isPropertyCoveredBySnapshotScope (const juce::Identifier& propertyId)
{
    for (const auto& item : ExtendedSnapshotScope::getScopeItems())
        for (const auto& paramId : item.parameterIds)
            if (paramId == propertyId)
                return true;

    for (const auto& prop : channelSnapshotProperties())
        if (prop.propertyId == propertyId)
            return true;

    return false;
}

void WFSFileManager::trimSnapshotInputsToScope (juce::ValueTree inputs, const ExtendedSnapshotScope& scope,
                                                const std::function<int (int)>& numberToSlot)
{
    // The entry's scope is the one of the live channel carrying its number. Taking
    // number - 1 as the slot, as this used to, trimmed each entry with another
    // channel's choices once numbers had gaps (a deleted channel) or had stopped
    // following display order (a reorder): data meant to be dropped survived and
    // was recalled, and data meant to be kept was deleted from the file.
    for (int i = 0; i < inputs.getNumChildren(); ++i)
    {
        auto inputData = inputs.getChild (i);
        const int channelIndex = numberToSlot (static_cast<int> (inputData.getProperty (id)));
        if (channelIndex >= 0)
            trimSnapshotInputToScope (inputData, scope, channelIndex);
    }
}

void WFSFileManager::trimSnapshotInputToScope (juce::ValueTree& inputData, const ExtendedSnapshotScope& scope, int channelIndex)
{
    // Removal only, in place: anything the scope excludes is deleted; everything
    // else (including unknown/legacy properties) is left untouched. The global
    // sampler master is deliberately NOT folded in here (withGlobals) — it must
    // not silently delete stored sampler data while the master happens to be off.

    // Channel section — inputName is always kept
    auto channelTree = inputData.getChildWithName (Channel);
    if (channelTree.isValid())
    {
        for (const auto& prop : channelSnapshotProperties())
            if (! scope.isIncluded (prop.itemId, channelIndex))
                channelTree.removeProperty (prop.propertyId, nullptr);
    }

    // Property-based sections: drop excluded items' parameters
    static const juce::Identifier propertySections[] = {
        Position, Attenuation, Directivity, LiveSourceTamer,
        Hackoustics, LFO, AutomOtion, Mutes
    };

    for (const auto& sectionId : propertySections)
    {
        auto sectionTree = inputData.getChildWithName (sectionId);
        if (!sectionTree.isValid())
            continue;

        for (const auto& item : ExtendedSnapshotScope::getScopeItems())
        {
            // NOT filtered on item.sectionId. A ScopeItem's sectionId is a
            // DISPLAY grouping — the scope grid is built from it and it mirrors
            // the GUI tab layout, not the ValueTree. Three items are filed under
            // the tab the operator finds them on rather than the node they live
            // on (jitter: Position/shown under LFO; reverbSends: Mutes/shown
            // under Hackoustics; admMapping: Position/shown under its own
            // pseudo-section), and matching on it silently skipped them on BOTH
            // save and recall — symmetrically, so no round-trip test could see
            // it. hasProperty is the exact discriminator anyway: no paramId
            // exists on two different <Input> child nodes, so a param can match
            // at most one section. (The gmLayer* ids repeat across gmLayer1/2/3
            // but live in the GradientMaps subtree, which is copied whole and
            // never reaches these eight property sections.)
            if (! scope.isIncluded (item.itemId, channelIndex))
                for (const auto& paramId : item.parameterIds)
                    sectionTree.removeProperty (paramId, nullptr);
        }

        if (sectionTree.getNumProperties() == 0 && sectionTree.getNumChildren() == 0)
            inputData.removeChild (sectionTree, nullptr);
    }

    // Gradient Maps — layers matched by their 0-based `id` (positional fallback
    // for pre-id-era files; kept layers get tagged so the result is unambiguous)
    auto gmTree = inputData.getChildWithName (GradientMaps);
    if (gmTree.isValid())
    {
        const juce::String layerItemIds[] = { "gmLayer1", "gmLayer2", "gmLayer3" };

        for (int li = gmTree.getNumChildren() - 1; li >= 0; --li)
        {
            auto layerChild = gmTree.getChild (li);
            int layerIdx = static_cast<int> (layerChild.getProperty (id, li));

            if (layerIdx < 0 || layerIdx >= 3)
                continue;  // unrecognisable layer — leave untouched

            if (!scope.isIncluded (layerItemIds[layerIdx], channelIndex))
                gmTree.removeChild (li, nullptr);
            else if (!layerChild.hasProperty (id))
                layerChild.setProperty (id, layerIdx, nullptr);
        }

        if (gmTree.getNumChildren() == 0)
            inputData.removeChild (gmTree, nullptr);
    }

    // Sampler — whole-subtree removal (cells + dynamic set children)
    if (!scope.isIncluded ("sampler", channelIndex))
    {
        auto samplerTree = inputData.getChildWithName (Sampler);
        if (samplerTree.isValid())
            inputData.removeChild (samplerTree, nullptr);
    }

    // admMapping is trimmed by the <Position> pass above (inputAdmMapping lives
    // on <Position>; ADMMapping is a display-only pseudo-section with no node
    // of its own). Before the sectionId filter was dropped it was never
    // captured at all, which is what "nothing to trim" used to mean here.
}

void WFSFileManager::writeMidiBindingToRoot (juce::ValueTree& snapshot, const ExtendedSnapshotScope& scope)
{
    if (scope.hasMidiBinding())
    {
        snapshot.setProperty (midiChannel, scope.midiChannel, nullptr);
        snapshot.setProperty (midiNote,    scope.midiNote,    nullptr);
    }
    else
    {
        // Absence IS the unbound representation. A leftover midiChannel="0"
        // would read back identically but would make every snapshot look bound
        // to a grep, and would lose the "no attribute until bound" property
        // that makes the backward-compatibility story checkable by eye.
        snapshot.removeProperty (midiChannel, nullptr);
        snapshot.removeProperty (midiNote,    nullptr);
    }
}

void WFSFileManager::readMidiBindingFromRoot (const juce::ValueTree& snapshot, ExtendedSnapshotScope& scope)
{
    // juce::ValueTree::fromXml returns EVERY property as a STRING var, so parse
    // the text rather than an isInt()-guarded cast -- that is this codebase's
    // documented "works new, broken saved" trap. Same rule as the index scan,
    // so the Scope window never shows a binding that the trigger does not fire
    // (or the other way round).
    if (! parseMidiBinding (snapshot.getProperty (midiChannel).toString(),
                            snapshot.getProperty (midiNote).toString(),
                            scope.midiChannel, scope.midiNote))
        scope.clearMidiBinding();  // absent / partial / garbage = unbound
}

namespace
{
    /** One grid's channel partition, written onto `scopeTree`: fullChannels,
        excludedChannels and one <PartialChannel index excludedItems> per partial
        channel. `channels` are the columns of the grid to write, each with the
        number it is written as. The input grid writes it
        onto <ExtendedScope> itself - byte for byte what every earlier build
        wrote - and the effects grid onto its <EffectsScope> child. */
    void writeScopeMatrix (juce::ValueTree& scopeTree, const WFSFileManager::ScopeMatrix& matrix,
                           const std::vector<std::pair<int, int>>& channels)
    {
        using InclusionState = WFSFileManager::ScopeMatrix::InclusionState;

        // Find channels that are fully included, fully excluded, or partial
        std::vector<int> fullChannels, excludedChannels, partialChannels;
        std::map<int, int> numbers;
        const auto keyOf = [&numbers] (int column) { return numbers[column]; };

        for (const auto& [ch, number] : channels)
        {
            numbers[ch] = number;
            auto state = matrix.getChannelState (ch);
            if (state == InclusionState::AllIncluded)
                fullChannels.push_back (ch);
            else if (state == InclusionState::AllExcluded)
                excludedChannels.push_back (ch);
            else
                partialChannels.push_back (ch);
        }

        // Serialize full channels
        if (!fullChannels.empty())
        {
            juce::StringArray indices;
            for (int ch : fullChannels)
                indices.add (juce::String (keyOf (ch)));
            scopeTree.setProperty ("fullChannels", indices.joinIntoString (","), nullptr);
        }

        // Serialize excluded channels
        if (!excludedChannels.empty())
        {
            juce::StringArray indices;
            for (int ch : excludedChannels)
                indices.add (juce::String (keyOf (ch)));
            scopeTree.setProperty ("excludedChannels", indices.joinIntoString (","), nullptr);
        }

        // Serialize partial channels
        for (int ch : partialChannels)
        {
            juce::ValueTree partialTree ("PartialChannel");
            partialTree.setProperty ("index", keyOf (ch), nullptr);

            juce::StringArray excludedItems;
            for (const auto& item : matrix.getTable().items)
            {
                if (!matrix.isIncluded (item.itemId, ch))
                    excludedItems.add (item.itemId);
            }

            if (!excludedItems.isEmpty())
                partialTree.setProperty ("excludedItems", excludedItems.joinIntoString (","), nullptr);

            scopeTree.appendChild (partialTree, nullptr);
        }
    }

    /** The reader of writeScopeMatrix. `slotOf` maps an on-disk key to a live
        slot, negative when nothing live carries it: such entries are dropped.
        fullChannels is never read - absent is already included. */
    void readScopeMatrix (const juce::ValueTree& scopeTree, WFSFileManager::ScopeMatrix& matrix,
                          int numChannels, const std::function<int (int)>& slotOf)
    {
        auto excludedStr = scopeTree.getProperty ("excludedChannels").toString();
        if (excludedStr.isNotEmpty())
        {
            juce::StringArray indices;
            indices.addTokens (excludedStr, ",", "");
            for (const auto& idx : indices)
            {
                int ch = slotOf (idx.getIntValue());
                if (ch >= 0 && ch < numChannels)
                    matrix.setAllItemsForChannel (ch, false);
            }
        }

        for (int i = 0; i < scopeTree.getNumChildren(); ++i)
        {
            auto partialTree = scopeTree.getChild (i);
            if (partialTree.getType().toString() == "PartialChannel")
            {
                int ch = slotOf (static_cast<int> (partialTree.getProperty ("index")));
                if (ch >= 0 && ch < numChannels)
                {
                    auto excludedItems = partialTree.getProperty ("excludedItems").toString();
                    if (excludedItems.isNotEmpty())
                    {
                        juce::StringArray items;
                        items.addTokens (excludedItems, ",", "");
                        for (const auto& itemId : items)
                            matrix.setIncluded (itemId, ch, false);
                    }
                }
            }
        }
    }

}

int WFSFileManager::effectScopeColumn (const WFSValueTreeState& state, int effectNumber)
{
    if (effectNumber < 1 || effectNumber > WFSParameterDefaults::maxEffectChannels)
        return -1;
    const int slot = state.getSlotForEffectNumber (effectNumber);
    return slot >= 0 ? slot : firstGhostEffectColumn + effectNumber - 1;
}

juce::ValueTree WFSFileManager::serializeExtendedScope (const ExtendedSnapshotScope& scope, int numChannels) const
{
    juce::ValueTree scopeTree ("ExtendedScope");
    scopeTree.setProperty ("applyMode", scope.applyMode == ExtendedSnapshotScope::ApplyMode::OnSave ? "OnSave" : "OnRecall", nullptr);

    // On disk, input channels are identified by their PERMANENT number
    // (identical to slot + 1 for legacy dense files, so old snapshots parse
    // unchanged); in memory the scope stays slot-keyed.
    std::vector<std::pair<int, int>> inputColumns;
    for (int slot = 0; slot < numChannels; ++slot)
        inputColumns.emplace_back (slot, valueTreeState.getInputChannelNumber (slot));
    writeScopeMatrix (scopeTree, scope.inputs, inputColumns);

    // The effects grid, as a child, on the same rule. Written only while the grid
    // has a column to write, so a snapshot of an effect-less show is the file it
    // always was - and an absent <EffectsScope> reads back as "every effect item
    // included".
    //
    // The columns of the numbers that are not live go too (effectScopeColumn).
    // Those are a GHOST's scope: the file carries the ghost's <Effect> data over
    // (saveInputSnapshotWithExtendedScope), so its exclusions have to travel with
    // it, or shrinking the effect count, touching the scope and growing the count
    // back would recall what the operator had excluded. (The input grid has the
    // same gap for a deleted input number, whose data is carried over too; it is
    // keyed by slot in memory, and a number with no live slot has nowhere to be
    // kept. Not handled here.)
    std::vector<std::pair<int, int>> columns;   // where it is in the grid, its number
    for (int slot = 0; slot < valueTreeState.getNumEffectChannels(); ++slot)
        columns.emplace_back (slot, valueTreeState.getEffectChannelNumber (slot));
    for (int number = 1; number <= WFSParameterDefaults::maxEffectChannels; ++number)
        if (const int column = effectScopeColumn (valueTreeState, number); column >= firstGhostEffectColumn
            && scope.effects.getChannelState (column) != ScopeMatrix::InclusionState::AllIncluded)
            columns.emplace_back (column, number);
    if (! columns.empty())
    {
        juce::ValueTree effectsTree ("EffectsScope");
        writeScopeMatrix (effectsTree, scope.effects, columns);
        scopeTree.appendChild (effectsTree, nullptr);
    }

    return scopeTree;
}

WFSFileManager::ExtendedSnapshotScope WFSFileManager::deserializeExtendedScope (const juce::ValueTree& scopeTree) const
{
    ExtendedSnapshotScope scope;

    // Parse apply mode
    auto modeStr = scopeTree.getProperty ("applyMode").toString();
    scope.applyMode = (modeStr == "OnSave")
        ? ExtendedSnapshotScope::ApplyMode::OnSave
        : ExtendedSnapshotScope::ApplyMode::OnRecall;

    // Input channels are stored as permanent numbers; entries whose number has
    // no live channel are dropped.
    readScopeMatrix (scopeTree, scope.inputs, valueTreeState.getNumInputChannels(),
                     [this] (int number) { return valueTreeState.getSlotForChannelNumber (number); });

    // So are effect channels, but a number with no live channel is kept, as the
    // scope of a ghost, and the next write carries it back out (see
    // serializeExtendedScope). The grid shows the live columns only.
    auto effectsTree = scopeTree.getChildWithName ("EffectsScope");
    if (effectsTree.isValid())
        readScopeMatrix (effectsTree, scope.effects, firstGhostEffectColumn + WFSParameterDefaults::maxEffectChannels,
                         [this] (int number) { return effectScopeColumn (valueTreeState, number); });

    return scope;
}

bool WFSFileManager::isSamplerMasterOn() const
{
    auto config = valueTreeState.getConfigState();
    auto ui = config.getChildWithName (WFSParameterIDs::UI);
    return ui.isValid() && (bool) ui.getProperty (samplerEnabled, false);
}

juce::ValueTree WFSFileManager::extractInputWithExtendedScope (int channelIndex, const ExtendedSnapshotScope& scopeIn) const
{
    auto input = const_cast<WFSValueTreeState&>(valueTreeState).getInputState (channelIndex);
    if (!input.isValid())
        return {};

    // Fold the global sampler master into an effective scope so the sampler
    // inclusion decision is the same everywhere in this file.
    const bool samplerMasterOn = isSamplerMasterOn();
    const auto scope = scopeIn.withGlobals (samplerMasterOn, valueTreeState.getNumInputChannels());

    juce::ValueTree filtered (Input);
    // Snapshots are keyed by the PERMANENT channel number, not the slot —
    // after deletions the list has gaps and slot + 1 would mis-key entries.
    filtered.setProperty (id, valueTreeState.getInputChannelNumber (channelIndex), nullptr);
    // Hardware-input fingerprint, so a recall can tell a snapshot stored under a
    // different configuration from one stored under this. Never applied.
    filtered.setProperty (hwInputsFingerprint,
                          InputChannelIdentityDetail::hwInputsToString (valueTreeState.getInputPatchHardwareInputs (channelIndex)),
                          nullptr);

    // Always include input name
    auto channelTree = input.getChildWithName (Channel);
    if (channelTree.isValid())
    {
        juce::ValueTree filteredChannel (Channel);
        filteredChannel.setProperty (inputName, channelTree.getProperty (inputName), nullptr);

        // Everything else on <Channel> comes from the one table. hasProperty is
        // checked on every property, not just some: the old hand-written version
        // guarded stereo and sampler but not attenuation or delay, so a channel
        // node missing one of those wrote a void var into the snapshot.
        for (const auto& prop : channelSnapshotProperties())
            if (scope.isIncluded (prop.itemId, channelIndex) && channelTree.hasProperty (prop.propertyId))
                filteredChannel.setProperty (prop.propertyId, channelTree.getProperty (prop.propertyId), nullptr);

        filtered.appendChild (filteredChannel, nullptr);
    }

    // Helper lambda to copy section properties based on scope items
    auto copySection = [&](const juce::Identifier& sectionId, const juce::ValueTree& sourceSection)
    {
        if (!sourceSection.isValid())
            return;

        juce::ValueTree filteredSection (sectionId);
        bool hasContent = false;

        for (const auto& item : ExtendedSnapshotScope::getScopeItems())
        {
            // NOT filtered on item.sectionId. A ScopeItem's sectionId is a
            // DISPLAY grouping — the scope grid is built from it and it mirrors
            // the GUI tab layout, not the ValueTree. Three items are filed under
            // the tab the operator finds them on rather than the node they live
            // on (jitter: Position/shown under LFO; reverbSends: Mutes/shown
            // under Hackoustics; admMapping: Position/shown under its own
            // pseudo-section), and matching on it silently skipped them on BOTH
            // save and recall — symmetrically, so no round-trip test could see
            // it. hasProperty is the exact discriminator anyway: no paramId
            // exists on two different <Input> child nodes, so a param can match
            // at most one section. (The gmLayer* ids repeat across gmLayer1/2/3
            // but live in the GradientMaps subtree, which is copied whole and
            // never reaches these eight property sections.)
            if (scope.isIncluded (item.itemId, channelIndex))
            {
                for (const auto& paramId : item.parameterIds)
                {
                    if (sourceSection.hasProperty (paramId))
                    {
                        filteredSection.setProperty (paramId, sourceSection.getProperty (paramId), nullptr);
                        hasContent = true;
                    }
                }
            }
        }

        if (hasContent)
            filtered.appendChild (filteredSection, nullptr);
    };

    copySection (Position, input.getChildWithName (Position));
    copySection (Attenuation, input.getChildWithName (Attenuation));
    copySection (Directivity, input.getChildWithName (Directivity));
    copySection (LiveSourceTamer, input.getChildWithName (LiveSourceTamer));
    copySection (Hackoustics, input.getChildWithName (Hackoustics));
    copySection (LFO, input.getChildWithName (LFO));
    copySection (AutomOtion, input.getChildWithName (AutomOtion));
    copySection (Mutes, input.getChildWithName (Mutes));

    // Gradient Maps — subtree copy (layers include variable-length shape children)
    {
        auto gmSource = input.getChildWithName (GradientMaps);
        if (gmSource.isValid())
        {
            juce::ValueTree gmFiltered (GradientMaps);
            bool hasContent = false;
            const juce::String layerItemIds[] = { "gmLayer1", "gmLayer2", "gmLayer3" };

            for (int li = 0; li < 3; ++li)
            {
                if (scope.isIncluded (layerItemIds[li], channelIndex))
                {
                    auto layerChild = gmSource.getChild (li);
                    if (layerChild.isValid())
                    {
                        // Layers are matched by their 0-based `id` at recall; tag
                        // pre-id-era trees so partially-scoped files stay unambiguous.
                        auto layerCopy = layerChild.createCopy();
                        if (!layerCopy.hasProperty (id))
                            layerCopy.setProperty (id, li, nullptr);
                        gmFiltered.appendChild (layerCopy, nullptr);
                        hasContent = true;
                    }
                }
            }

            if (hasContent)
                filtered.appendChild (gmFiltered, nullptr);
        }
    }

    // Sampler — subtree copy (cells + dynamic set children)
    // Effective scope already folds in the global master, so this single check
    // enforces both "master on" and "sampler in scope".
    if (scope.isIncluded ("sampler", channelIndex))
    {
        auto samplerSource = input.getChildWithName (Sampler);
        if (samplerSource.isValid())
            filtered.appendChild (samplerSource.createCopy(), nullptr);
    }

    return filtered;
}

bool WFSFileManager::applyInputWithExtendedScope (int channelIndex, const juce::ValueTree& inputData, const ExtendedSnapshotScope& scopeIn)
{
    auto input = valueTreeState.getInputState (channelIndex);
    if (!input.isValid())
        return false;

    // Fold the global sampler master into an effective scope — same rule as extract.
    const bool samplerMasterOn = isSamplerMasterOn();
    const auto scope = scopeIn.withGlobals (samplerMasterOn, valueTreeState.getNumInputChannels());

    if (onBeforePositionRecall && inputData.getChildWithName (Position).hasProperty (inputPositionX)
        && scope.isParameterIncluded (inputPositionX, channelIndex))
        onBeforePositionRecall (channelIndex);

    auto* undoManager = valueTreeState.getUndoManager();

    // Through the store's write gate: a snapshot is a file, and a value in it can
    // be out of range or no number at all; and a mute row stored when there were
    // fewer outputs says nothing about the others.
    const auto write = [&](juce::ValueTree target, const juce::Identifier& property, const juce::var& value)
    {
        valueTreeState.writeSubTreeProperty (target, property, value, undoManager);
    };

    // Helper lambda to apply section properties based on scope
    auto applySection = [&](const juce::Identifier& sectionId, const juce::ValueTree& sourceSection)
    {
        if (!sourceSection.isValid())
            return;

        auto targetSection = input.getChildWithName (sectionId);
        if (!targetSection.isValid())
            return;

        for (const auto& item : ExtendedSnapshotScope::getScopeItems())
        {
            // NOT filtered on item.sectionId. A ScopeItem's sectionId is a
            // DISPLAY grouping — the scope grid is built from it and it mirrors
            // the GUI tab layout, not the ValueTree. Three items are filed under
            // the tab the operator finds them on rather than the node they live
            // on (jitter: Position/shown under LFO; reverbSends: Mutes/shown
            // under Hackoustics; admMapping: Position/shown under its own
            // pseudo-section), and matching on it silently skipped them on BOTH
            // save and recall — symmetrically, so no round-trip test could see
            // it. hasProperty is the exact discriminator anyway: no paramId
            // exists on two different <Input> child nodes, so a param can match
            // at most one section. (The gmLayer* ids repeat across gmLayer1/2/3
            // but live in the GradientMaps subtree, which is copied whole and
            // never reaches these eight property sections.)
            if (scope.isIncluded (item.itemId, channelIndex))
            {
                for (const auto& paramId : item.parameterIds)
                {
                    if (sourceSection.hasProperty (paramId))
                        write (targetSection, paramId, sourceSection.getProperty (paramId));
                }
            }
        }
    };

    // Apply Channel section
    auto loadedChannel = inputData.getChildWithName (Channel);
    if (loadedChannel.isValid())
    {
        auto existingChannel = input.getChildWithName (Channel);
        if (existingChannel.isValid())
        {
            // Always apply name
            if (loadedChannel.hasProperty (inputName))
                write (existingChannel, inputName, loadedChannel.getProperty (inputName));

            // Same table as extract and trim, so the three can no longer disagree.
            for (const auto& prop : channelSnapshotProperties())
                if (scope.isIncluded (prop.itemId, channelIndex) && loadedChannel.hasProperty (prop.propertyId))
                    write (existingChannel, prop.propertyId, loadedChannel.getProperty (prop.propertyId));

        }
    }

    applySection (Position, inputData.getChildWithName (Position));
    applySection (Attenuation, inputData.getChildWithName (Attenuation));
    applySection (Directivity, inputData.getChildWithName (Directivity));
    applySection (LiveSourceTamer, inputData.getChildWithName (LiveSourceTamer));
    applySection (Hackoustics, inputData.getChildWithName (Hackoustics));
    applySection (LFO, inputData.getChildWithName (LFO));
    applySection (AutomOtion, inputData.getChildWithName (AutomOtion));
    applySection (Mutes, inputData.getChildWithName (Mutes));

    // Gradient Maps — subtree replacement (layers include variable-length shape children)
    {
        auto gmSource = inputData.getChildWithName (GradientMaps);
        if (gmSource.isValid())
        {
            auto gmTarget = input.getChildWithName (GradientMaps);
            if (!gmTarget.isValid())
            {
                gmTarget = valueTreeState.ensureInputGradientMapsSection (channelIndex);
            }

            const juce::String layerItemIds[] = { "gmLayer1", "gmLayer2", "gmLayer3" };

            // Match stored layers to live slots by their 0-based `id` (positional
            // fallback for pre-id-era files): scoped OnSave files omit excluded
            // layers, so position alone would assign the remainder to wrong slots.
            for (int si = 0; si < gmSource.getNumChildren(); ++si)
            {
                auto sourceLayer = gmSource.getChild (si);
                int layerIdx = static_cast<int> (sourceLayer.getProperty (id, si));

                if (layerIdx < 0 || layerIdx >= 3 || layerIdx >= gmTarget.getNumChildren())
                    continue;

                if (scope.isIncluded (layerItemIds[layerIdx], channelIndex))
                {
                    // Replace entire layer subtree (properties + shape children).
                    // Copy with `id` normalised to the target slot rather than
                    // stripped — copyPropertiesAndChildrenFrom removes absent
                    // properties, which would delete the live layer's id and
                    // break gradient-map dirty tracking.
                    auto layerData = sourceLayer.createCopy();
                    layerData.setProperty (id, layerIdx, nullptr);
                    auto targetLayer = gmTarget.getChild (layerIdx);
                    targetLayer.copyPropertiesAndChildrenFrom (layerData, undoManager);
                }
            }
        }
    }

    // Sampler — subtree replacement (cells + dynamic set children)
    // Effective scope already folds in the global master.
    if (scope.isIncluded ("sampler", channelIndex))
    {
        auto samplerSource = inputData.getChildWithName (Sampler);
        if (samplerSource.isValid())
        {
            auto samplerTarget = input.getChildWithName (Sampler);
            if (!samplerTarget.isValid())
                samplerTarget = valueTreeState.ensureInputSamplerSection (channelIndex);
            samplerTarget.copyPropertiesAndChildrenFrom (samplerSource, undoManager);
        }
    }

    return true;
}

//==============================================================================
// Backup Management
//==============================================================================

bool WFSFileManager::createBackup (const juce::File& file)
{
    // Inside saveCompleteConfig, which backed up all six files before any write.
    if (sectionBackupsTaken)
        return true;

    return createBackupIn (file, getBackupFolder());
}

bool WFSFileManager::createBackupIn (const juce::File& file, const juce::File& backupFolder)
{
    if (spatcore::control::state::XmlPersistence::createBackup (file, backupFolder))
    {
        if (backupFolder == getBackupFolder())
            tidySectionBackups();
        else
            tidyBackupsOf (file, backupFolder);
        return true;
    }

    // Every save backs the file up before replacing it, and stops here when
    // it cannot: going on would lose the version the backup was for.
    setError (LOC ("fileManager.errors.backupFailed")
                  .replace ("{file}", file.getFileName())
                  .replace ("{folder}", backupFolder.getFullPathName()));
    WFSLogger::getInstance().logWarning ("Backup of " + file.getFullPathName() + " failed; the file was not saved over");
    return false;
}

juce::File WFSFileManager::getSnapshotBackupFolder() const
{
    const auto backups = getBackupFolder();
    return backups == juce::File() ? juce::File() : backups.getChildFile ("snapshots");
}

juce::File WFSFileManager::getTemplateBackupFolder() const
{
    const auto backups = getBackupFolder();
    return backups == juce::File() ? juce::File() : backups.getChildFile ("templates");
}

juce::Array<juce::File> WFSFileManager::getBackups (const juce::String& fileType) const
{
    return spatcore::control::state::XmlPersistence::listBackups (getBackupFolder(), fileType);
}

std::vector<bool> WFSFileManager::chooseBackupsToKeep (const std::vector<juce::int64>& times, juce::int64 now)
{
    constexpr juce::int64 dayMs = 24 * 60 * 60 * 1000;
    std::vector<bool> keep (times.size(), false);
    juce::int64 dayBefore = -1;
    int days = 0;

    for (size_t i = 0; i < times.size(); ++i)
    {
        const auto day = times[i] / dayMs;
        const bool lastOfItsDay = day != dayBefore;
        days += lastOfItsDay ? 1 : 0;
        dayBefore = day;
        // The first rule also covers a computer whose clock went back: what it
        // saves now sorts behind everything it saved before
        keep[i] = std::abs (now - times[i]) < dayMs || i < (size_t) backupsKept || (lastOfItsDay && days <= backupsKept);
    }
    return keep;
}

namespace
{
    /** The present, as the time in a backup's name reads (backupTimeFromName). */
    juce::int64 nowAsInBackupNames()
    {
        const auto t = juce::Time::getCurrentTime();
        return juce::Time (t.getYear(), t.getMonth(), t.getDayOfMonth(), t.getHours(), t.getMinutes(), t.getSeconds(), t.getMilliseconds(), false).toMilliseconds();
    }

    /** The backups of `prefix`, newest first, by names a save has given and no
        others: "inputs_old.xml" or "Act 1_20260101_120000_final.xml" are not
        ours to delete, nor are those of a snapshot whose name starts the same. */
    std::vector<std::pair<juce::int64, juce::File>> datedBackups (const juce::File& folder, const juce::String& prefix)
    {
        std::vector<std::pair<juce::int64, juce::File>> out;
        for (const auto& file : spatcore::control::state::XmlPersistence::listBackups (folder, prefix))
        {
            const auto name = file.getFileNameWithoutExtension();
            if (! name.startsWith (prefix + "_"))
                continue;

            auto rest = name.substring (prefix.length() + 1 + 15);      // after yyyymmdd_hhmmss
            if (rest.startsWithChar ('_') && rest.substring (1, 4).length() == 3 && rest.substring (1, 4).containsOnly ("0123456789"))
                rest = rest.substring (4);
            rest = rest.trim();
            const bool numbered = rest.startsWithChar ('(') && rest.endsWithChar (')')
                                    && rest.length() > 2 && rest.substring (1, rest.length() - 1).containsOnly ("0123456789");
            if (rest.isNotEmpty() && ! numbered)
                continue;

            if (const auto time = backupTimeFromName (file, prefix); time >= 0)
                out.emplace_back (time, file);
        }
        std::sort (out.begin(), out.end(), [] (const auto& a, const auto& b) { return a.first > b.first; });
        return out;
    }

    /** Delete the ones not kept, unless they are in `needed`. */
    int deleteSurplus (const std::vector<std::pair<juce::int64, juce::File>>& backups, const juce::StringArray& needed)
    {
        std::vector<juce::int64> times;
        for (const auto& b : backups)
            times.push_back (b.first);
        const auto keep = WFSFileManager::chooseBackupsToKeep (times, nowAsInBackupNames());

        int deleted = 0;
        for (size_t i = 0; i < backups.size(); ++i)
            if (! keep[i] && ! needed.contains (backups[i].second.getFileName()) && backups[i].second.deleteFile())
                ++deleted;
        return deleted;
    }

    void logTidied (int deleted, const juce::String& what)
    {
        if (deleted > 0)
            WFSLogger::getInstance().logInfo ("Backups: deleted " + juce::String (deleted) + " old ones of " + what);
    }
}

void WFSFileManager::tidySectionBackups()
{
    const auto folder = getBackupFolder();
    if (! folder.isDirectory())
        return;

    // The sets that stay, whole: their files may be older than the newest fifty
    // of their own kind, when one file has been saved often on its own.
    juce::StringArray needed;
    const auto sets = getCompleteBackups();
    std::vector<juce::int64> times;
    for (const auto& set : sets)
        times.push_back (set.timeMs);
    const auto keep = chooseBackupsToKeep (times, nowAsInBackupNames());
    for (int i = 0; i < sets.size(); ++i)
        if (keep[(size_t) i])
            for (const auto& file : { sets[i].system, sets[i].network, sets[i].inputs, sets[i].outputs, sets[i].reverbs, sets[i].effects })
                if (file != juce::File())
                    needed.add (file.getFileName());

    int deleted = 0;
    for (const char* section : { "system", "network", "inputs", "outputs", "reverbs", "effects" })
        deleted += deleteSurplus (datedBackups (folder, section), needed);
    logTidied (deleted, "the project's files");
}

void WFSFileManager::tidyBackupsOf (const juce::File& file, const juce::File& backupFolder)
{
    const auto name = file.getFileNameWithoutExtension();
    logTidied (deleteSurplus (datedBackups (backupFolder, name), {}), name.quoted());
}

juce::String WFSFileManager::getBackupTimestamp()
{
    return spatcore::control::state::XmlPersistence::backupTimestamp();
}

//==============================================================================
// Internal Methods
//==============================================================================

bool WFSFileManager::writeToXmlFile (const juce::ValueTree& tree, const juce::File& file)
{
    using WriteResult = spatcore::control::state::XmlPersistence::WriteResult;

    switch (persistence.writeTreeToFile (tree, file))
    {
        case WriteResult::ok:
            if (onShowFileChanged)
                onShowFileChanged (file, false);
            return true;

        // setError reaches the debugger only, so a failed write left no trace
        // in a Release build (re-audit 2026-09-29, S2): logged here as well.
        case WriteResult::xmlConversionFailed:
            setError (LOC ("fileManager.errors.failedCreateXML"));
            WFSLogger::getInstance().logWarning ("Save of " + file.getFullPathName()
                                                 + " failed: the state could not be turned into XML");
            return false;

        case WriteResult::fileWriteFailed:
        default:
            setError (LOC ("fileManager.errors.failedWriteFile").replace ("{path}", file.getFullPathName()));
            WFSLogger::getInstance().logWarning ("Save of " + file.getFullPathName()
                                                 + " failed: the file could not be written (it is unchanged)");
            return false;
    }
}

juce::ValueTree WFSFileManager::readFromXmlFile (const juce::File& file)
{
    using ReadError = spatcore::control::state::XmlPersistence::ReadError;

    auto result = persistence.readTreeFromFile (file);

    switch (result.error)
    {
        case ReadError::none:
            break;

        case ReadError::fileNotFound:
            setError (LOC ("fileManager.errors.fileNotFound").replace ("{path}", file.getFullPathName()));
            return {};

        case ReadError::parseFailed:
            setError (LOC ("fileManager.errors.failedParseXML").replace ("{path}", file.getFullPathName()));
            return {};

        case ReadError::treeConversionFailed:
        default:
            setError (LOC ("fileManager.errors.failedCreateValueTree").replace ("{path}", file.getFullPathName()));
            return {};
    }

    ADMOSCMapping::keepAudienceFront (result.tree);
    return result.tree;
}

juce::ValueTree WFSFileManager::extractConfigSection() const
{
    // Extract Config section but exclude Network, ADMOSC, and Tracking
    // (those are saved separately in network.xml)
    auto config = valueTreeState.getState().getChildWithName (Config);
    if (!config.isValid())
        return {};

    juce::ValueTree filtered (Config);

    // Copy properties
    for (int i = 0; i < config.getNumProperties(); ++i)
    {
        auto propName = config.getPropertyName (i);
        filtered.setProperty (propName, config.getProperty (propName), nullptr);
    }

    // Copy children except Network, ADMOSC, and Tracking
    for (int i = 0; i < config.getNumChildren(); ++i)
    {
        auto child = config.getChild (i);
        auto childType = child.getType();

        if (childType != Network && childType != ADMOSC && childType != Tracking)
            filtered.appendChild (child.createCopy(), nullptr);
    }

    // <IO> carries only a channel TOTAL, and the mono/stereo split plus the
    // display order live on the <Input> nodes, which go to inputs.xml. Without
    // the inventory a system config reloaded on its own rebuilds every channel
    // as mono, and the positional patch rows in this very file then land on the
    // wrong channels — a stereo row's two hardware columns on a mono channel.
    // Stamped into the COPY: the runtime tree keeps the <Input> nodes as its
    // single source of truth, so this cannot go stale behind them.
    auto io = filtered.getChildWithName (IO);
    if (io.isValid())
    {
        io.removeChild (io.getChildWithName (InputChannelList), nullptr);   // never two
        io.appendChild (valueTreeState.buildInputChannelInventory(), nullptr);

        // The outputs' numbers and order, for the same reason: they are in
        // outputs.xml, and the output patch in this file goes by place.
        io.removeChild (io.getChildWithName (OutputChannelList), nullptr);
        io.appendChild (valueTreeState.buildOutputChannelInventory(), nullptr);

        // The effects' too: the load builds them from this file, before it reads
        // effects.xml. A show without any stays the file it always was.
        io.removeChild (io.getChildWithName (EffectChannelList), nullptr);
        if (valueTreeState.getNumEffectChannels() > 0)
            io.appendChild (valueTreeState.buildEffectChannelInventory(), nullptr);
    }

    // clusterInputOrder is slot-keyed in memory and must not be written that way:
    // slots are defined by inputs.xml, this file is system.xml, and a load that
    // reconciles the channel list moves the slot space out from under the CSV.
    // Convert the COPY to permanent channel numbers and say so on the node — the
    // runtime tree stays slot-keyed, which is what every live consumer wants.
    auto clusters = filtered.getChildWithName (Clusters);
    if (clusters.isValid())
    {
        for (int c = 0; c < clusters.getNumChildren(); ++c)
        {
            auto cluster = clusters.getChild (c);
            const juce::String order = cluster.getProperty (clusterInputOrder, "").toString();
            if (order.isEmpty())
                continue;

            juce::StringArray tokens;
            tokens.addTokens (order, ",", "");
            juce::StringArray numbers;
            for (const auto& tok : tokens)
            {
                // 0 is never a valid channel number, so an unresolvable slot is
                // dropped rather than written out as one.
                const int number = valueTreeState.getInputChannelNumber (tok.trim().getIntValue());
                if (number > 0)
                    numbers.add (juce::String (number));
            }
            cluster.setProperty (clusterInputOrder, numbers.joinIntoString (","), nullptr);
        }

        clusters.setProperty (inputOrderKey, inputOrderKeyNumber, nullptr);
    }

    return filtered;
}

juce::ValueTree WFSFileManager::extractInputsSection() const
{
    return valueTreeState.getState().getChildWithName (Inputs);
}

juce::ValueTree WFSFileManager::extractOutputsSection() const
{
    return valueTreeState.getState().getChildWithName (Outputs);
}

juce::ValueTree WFSFileManager::extractReverbsSection() const
{
    return valueTreeState.getState().getChildWithName (Reverbs);
}

juce::ValueTree WFSFileManager::extractEffectsSection() const
{
    return valueTreeState.getState().getChildWithName (Effects);
}

juce::ValueTree WFSFileManager::extractAudioPatchSection() const
{
    return valueTreeState.getState().getChildWithName (AudioPatch);
}

juce::ValueTree WFSFileManager::extractNetworkSection() const
{
    // Extract Network, ADMOSC, and Tracking sections from Config
    auto config = valueTreeState.getState().getChildWithName (Config);
    if (!config.isValid())
        return {};

    // Create a container for all network-related sections
    juce::ValueTree networkContainer ("NetworkSettings");

    auto network = config.getChildWithName (Network);
    if (network.isValid())
        networkContainer.appendChild (network.createCopy(), nullptr);

    auto admOsc = config.getChildWithName (ADMOSC);
    if (admOsc.isValid())
        networkContainer.appendChild (admOsc.createCopy(), nullptr);

    auto tracking = config.getChildWithName (Tracking);
    if (tracking.isValid())
        networkContainer.appendChild (tracking.createCopy(), nullptr);

    return networkContainer;
}

//==============================================================================
// Channel identity gate
//==============================================================================

juce::String WFSFileManager::summariseChannelIdentityDiff (const InputChannelIdentityDiff& diff)
{
    using R = InputChannelIdentityDiff::Relation;
    juce::String rel;
    switch (diff.relation)
    {
        case R::identical:            rel = "identical"; break;
        case R::orderOnly:            rel = "same channels, different order"; break;
        case R::positionalTypesMatch: rel = "arrangement matches by position, numbers differ"; break;
        case R::conflicting:          rel = "conflicting"; break;
        case R::fileHasNoIdentity:    rel = "file carries no channel list (count " + juce::String (diff.fileLegacyCount) + ")"; break;
    }
    return rel + "; retyped " + juce::String ((int) diff.retyped.size())
               + ", removed " + juce::String ((int) diff.removed.size())
               + ", added "   + juce::String ((int) diff.added.size())
               + ", patch differs on " + juce::String ((int) diff.patchDiffers.size());
}

InputChannelIdentity WFSFileManager::readFileChannelIdentity (const juce::ValueTree& root, LoadKind kind,
                                                               const juce::File& file) const
{
    InputChannelIdentity none;
    if (! root.isValid())
        return none;

    if (kind == LoadKind::inputConfig)
    {
        // Same legacy-tail source migrateInputChannelModel reads.
        auto io = const_cast<WFSValueTreeState&> (valueTreeState).getIOState();
        const int tail = io.isValid() ? static_cast<int> (io.getProperty (stereoInputChannels, 0)) : 0;
        return InputChannelIdentity::fromInputNodes (root.getChildWithName (Inputs), tail);
    }

    if (kind == LoadKind::systemConfig)
    {
        auto io = root.getChildWithName (Config).getChildWithName (IO);
        if (! io.isValid())
            return none;

        auto inv = InputChannelIdentity::fromInventory (io.getChildWithName (InputChannelList));
        if (inv.hasIdentity())
            return inv;

        // Pre-inventory file. The project's own inputs.xml is the next best
        // witness - and only the project's own: a backup or an imported file
        // has no sibling that is known to belong with it.
        if (file == getSystemConfigFile())
        {
            auto ins = persistence.readTreeFromFile (getInputConfigFile()).tree.getChildWithName (Inputs);
            auto fromNodes = InputChannelIdentity::fromInputNodes (
                ins, static_cast<int> (io.getProperty (stereoInputChannels, 0)));
            if (fromNodes.hasIdentity())
                return fromNodes;
        }
        none.legacyCount = static_cast<int> (io.getProperty (inputChannels, 0));
    }
    return none;
}

InputChannelIdentityDiff WFSFileManager::preflightChannelIdentity (const juce::File& file, LoadKind kind) const
{
    // persistence.readTreeFromFile, NOT readFromXmlFile: the latter is the
    // real load's reader and writes lastError on failure, so a failed peek
    // would poison the message the operator sees for the load that follows.
    auto root = persistence.readTreeFromFile (file).tree;
    return compareInputChannelIdentity (valueTreeState.getInputChannelIdentity(),
                                        readFileChannelIdentity (root, kind, file));
}

InputChannelIdentityDiff WFSFileManager::preflightProjectChannelIdentity (const juce::File& systemFile,
                                                                          const juce::File& inputsFile) const
{
    auto sysRoot = persistence.readTreeFromFile (systemFile).tree;
    auto insRoot = persistence.readTreeFromFile (inputsFile).tree;

    auto io  = sysRoot.getChildWithName (Config).getChildWithName (IO);
    auto inv = io.isValid() ? InputChannelIdentity::fromInventory (io.getChildWithName (InputChannelList))
                            : InputChannelIdentity();
    auto ins = InputChannelIdentity::fromInputNodes (
        insRoot.getChildWithName (Inputs),
        io.isValid() ? static_cast<int> (io.getProperty (stereoInputChannels, 0)) : 0);

    if (inv.hasIdentity() && ins.hasIdentity())
        return compareInputChannelIdentity (inv, ins);   // file against file

    if (! ins.hasIdentity())
        return compareInputChannelIdentity (valueTreeState.getInputChannelIdentity(),
                                            readFileChannelIdentity (sysRoot, LoadKind::systemConfig, systemFile));

    // Legacy system.xml with a readable inputs.xml: nothing to cross-check.
    InputChannelIdentityDiff same;
    return same;
}

InputChannelIdentityDiff WFSFileManager::preflightSnapshotChannelIdentity (const juce::String& snapshotName) const
{
    auto file = getNamedXmlFile (getInputSnapshotsFolder(), snapshotName);
    auto root = persistence.readTreeFromFile (file).tree;
    return compareInputChannelIdentity (valueTreeState.getInputChannelIdentity(),
                                        InputChannelIdentity::fromSnapshot (root.getChildWithName (Inputs)));
}

bool WFSFileManager::isChannelIdentitySafe (const InputChannelIdentityDiff& diff, LoadKind kind) const
{
    using R = InputChannelIdentityDiff::Relation;

    if (kind == LoadKind::completeConfig)
        return true;   // wholesale replace: channels and their data arrive together

    if (kind == LoadKind::projectPair)
        return diff.relation == R::identical || diff.relation == R::orderOnly;

    // A fingerprint disagreement means "this file came from a differently
    // patched configuration"; even with identical numbers that is the
    // operator's call, not ours.
    if (! diff.patchDiffers.empty())
        return false;

    switch (diff.relation)
    {
        case R::identical:
            return true;

        case R::orderOnly:
            // A system config's own patch lands in file order after the nodes
            // are re-ordered, so order never crosses anything there. An inputs
            // config loads no patch: rows follow their nodes only when the rows
            // are known to be aligned with them (a prior inventory load); the
            // legacy path raw-moves nodes and would leave the rows behind.
            return kind == LoadKind::systemConfig || inputRowsFollowChannels;

        case R::fileHasNoIdentity:
        {
            // The load will rebuild dense 1..N mono from the sum and apply the
            // patch by row. That reproduces the session exactly when the
            // session already IS dense, ascending and of that size.
            if (kind != LoadKind::systemConfig)
                return false;
            const auto live = valueTreeState.getInputChannelIdentity();
            if ((int) live.slots.size() != diff.fileLegacyCount)
                return false;
            for (const auto& r : live.slots)
                if (r.number != r.slot + 1)
                    return false;
            return true;
        }

        case R::positionalTypesMatch:
        case R::conflicting:
        default:
            return false;
    }
}

void WFSFileManager::grantChannelIdentityClearance (const juce::File& file)
{
    channelIdentityClearance = file;
}

bool WFSFileManager::passChannelIdentityGate (const juce::File& file, LoadKind kind, const juce::ValueTree& parsedRoot)
{
    if (channelIdentityBypassDepth > 0)
        return true;

    if (file != juce::File() && channelIdentityClearance == file)
    {
        channelIdentityClearance = juce::File();   // one shot
        return true;
    }

    const auto diff = compareInputChannelIdentity (valueTreeState.getInputChannelIdentity(),
                                                   readFileChannelIdentity (parsedRoot, kind, file));
    if (isChannelIdentitySafe (diff, kind))
        return true;

    // Refused, and loudly: the status bar gets lastError, the log gets the
    // shape of the disagreement. Silently applying it is the bug this exists
    // to prevent; silently refusing it would be a new one.
    setError (LOC ("fileManager.errors.channelListMismatchNotConfirmed").replace ("{path}", file.getFullPathName()));
    WFSLogger::getInstance().logWarning ("Load refused: the channel list in " + file.getFileName()
                                         + " differs from this session (" + summariseChannelIdentityDiff (diff)
                                         + ") and the load was not confirmed");
    return false;
}

void WFSFileManager::stampHardwareFingerprints (juce::ValueTree& inputsCopy) const
{
    if (! inputsCopy.isValid())
        return;
    for (int i = 0; i < inputsCopy.getNumChildren(); ++i)
    {
        auto child = inputsCopy.getChild (i);
        if (child.hasType (Input))
            child.setProperty (hwInputsFingerprint,
                               InputChannelIdentityDetail::hwInputsToString (valueTreeState.getInputPatchHardwareInputs (i)),
                               nullptr);
    }
}

void WFSFileManager::flushPendingClusterOrders()
{
    if (! pendingClusterOrders.valid)
        return;

    auto clusters = valueTreeState.getClustersState();
    if (! clusters.isValid())
        return;

    // Restore the file's own values, discarding whatever the merge and the
    // load-time remaps left behind. For a number-keyed file the conversion to
    // slots happens below; for a pre-marker file the CSVs are already slots and
    // are correct as written, because by now the live slot space is the one the
    // file was saved against.
    for (int c = 0; c < clusters.getNumChildren(); ++c)
    {
        auto cluster = clusters.getChild (c);
        const int clusterId = static_cast<int> (cluster.getProperty (WFSParameterIDs::id, 0));

        auto stored = pendingClusterOrders.byClusterId.find (clusterId);
        if (stored == pendingClusterOrders.byClusterId.end())
            continue;

        if (cluster.getProperty (clusterInputOrder, "").toString() != stored->second)
            cluster.setProperty (clusterInputOrder, stored->second, nullptr);
    }

    if (pendingClusterOrders.numberKeyed)
        valueTreeState.convertClusterOrdersNumbersToSlots();
}

bool WFSFileManager::applyConfigSection (const juce::ValueTree& configTree)
{
    auto existingConfig = valueTreeState.getConfigState();
    if (!existingConfig.isValid())
        return false;

    // A system config is a load like any other, even when it carries no <Inputs>:
    // it restores an inputChannels count from a show whose snapshots and external
    // cues already name channels by number.
    valueTreeState.markChannelNumbersUserOwned ("system config load");

    auto* undoManager = valueTreeState.getUndoManager();

    // Lift the channel inventory off the LOADED tree before the merge. It is a
    // file artifact: the <Input> nodes are the runtime source of truth, and a
    // live second description of them could only drift. Copied because
    // `configTree` is const and the merge below is free to outlive it; the
    // node the merge drags into the live tree is evicted after it.
    juce::ValueTree inventory, outputInventory, effectInventory;
    {
        auto loadedIO = configTree.getChildWithName (IO);
        if (loadedIO.isValid())
        {
            auto stored = loadedIO.getChildWithName (InputChannelList);
            if (stored.isValid())
                inventory = stored.createCopy();

            // Not one that contradicts the count: a version from before this list
            // carries it along without knowing it, and changes only the count.
            const auto listMatching = [&loadedIO] (const juce::Identifier& list, const juce::Identifier& countId)
            {
                const auto stored = loadedIO.getChildWithName (list);
                return stored.getNumChildren() == static_cast<int> (loadedIO.getProperty (countId, -1)) ? stored.createCopy() : juce::ValueTree();
            };
            outputInventory = listMatching (OutputChannelList, outputChannels);
            effectInventory = listMatching (EffectChannelList, effectChannels);
        }
    }

    // Same reason, same timing: lift the cluster orders off the FILE before the
    // merge. They are positional and the channel list is about to be rebuilt
    // underneath them, so whatever the merge and the reconciliation's remaps
    // leave in the live tree is not trustworthy — the file's own values are.
    // Pre-merge is mandatory: the live tree always has clusterInputOrder="" on
    // all ten clusters, so afterwards an absent value and an empty one look
    // identical.
    pendingClusterOrders = {};
    {
        auto loadedClusters = configTree.getChildWithName (Clusters);
        if (loadedClusters.isValid())
        {
            pendingClusterOrders.valid = true;
            pendingClusterOrders.numberKeyed =
                loadedClusters.getProperty (inputOrderKey).toString() == inputOrderKeyNumber;

            for (int c = 0; c < loadedClusters.getNumChildren(); ++c)
            {
                auto cluster = loadedClusters.getChild (c);
                const int clusterId = static_cast<int> (cluster.getProperty (WFSParameterIDs::id, 0));
                if (clusterId > 0)
                    pendingClusterOrders.byClusterId[clusterId] =
                        cluster.getProperty (clusterInputOrder, "").toString();
            }
        }
    }

    // The Map's drawn shapes are a LIST: the merge below matches id-less
    // children by ordinal and keeps any extra live ones, so loading a show with
    // two shapes over a session holding five would keep three strangers. Lift
    // the file's list now and replace the live one wholesale after the merge -
    // an absent list (an older project) empties it.
    const juce::ValueTree fileMapShapes = configTree.getChildWithName (MapShapes).createCopy();

    // Merge properties and children from loaded config (preserves missing properties/children)
    // Network, ADMOSC, and Tracking are automatically preserved if not in configTree
    mergeTreeRecursive (existingConfig, configTree, undoManager);

    {
        auto liveMapShapes = existingConfig.getChildWithName (MapShapes);
        if (! liveMapShapes.isValid())
        {
            liveMapShapes = juce::ValueTree (MapShapes);
            existingConfig.appendChild (liveMapShapes, nullptr);
        }
        // nullptr: every load ends by clearing all undo histories anyway.
        MapDrawing::replaceShapes (liveMapShapes, fileMapShapes, nullptr);
    }

    // Ensure channel children exist with proper structure (including EQ sections)
    // Loaded XML may have old-format Reverb children without EQ sections.
    auto ioSection = existingConfig.getChildWithName (IO);
    if (ioSection.isValid())
    {
        int inputCount = ioSection.getProperty (inputChannels, 0);
        int outputCount = ioSection.getProperty (outputChannels, 0);
        int reverbCount = ioSection.getProperty (reverbChannels, 0);
        // From the FILE: the merge keeps what a file does not mention, and a show
        // saved before effects existed mentions none. The live count came back
        // here, and the previous show's effects played on in it.
        const auto fileIO = configTree.getChildWithName (IO);
        int effectCount = fileIO.isValid() ? static_cast<int> (fileIO.getProperty (effectChannels, 0))
                                           : static_cast<int> (ioSection.getProperty (effectChannels, 0));

        // The merge copies children too, so the inventory rode in with it —
        // evict it again. Runtime state is the <Input> nodes; keeping a second
        // description of them around invites the two to disagree.
        ioSection.removeChild (ioSection.getChildWithName (InputChannelList), nullptr);
        ioSection.removeChild (ioSection.getChildWithName (OutputChannelList), nullptr);
        ioSection.removeChild (ioSection.getChildWithName (EffectChannelList), nullptr);

        // The marker rode in with the merge too. It describes a file, not a
        // runtime tree — leaving it would claim the in-memory CSVs are numbers,
        // which they are not.
        if (auto liveClusters = existingConfig.getChildWithName (Clusters); liveClusters.isValid())
            liveClusters.removeProperty (inputOrderKey, nullptr);

        channelListFromInventory = (inventory.isValid() && inventory.getNumChildren() > 0);
        inputRowsFollowChannels = channelListFromInventory || leavingAudioPatchOut;

        if (channelListFromInventory)
        {
            // Numbers, types, display order and permanent-number gaps all in
            // one go. markChannelNumbersUserOwned() above is what makes this
            // safe: unlatched, the structural ops' tail would renumber the very
            // list being restored.
            valueTreeState.applyInputChannelInventory (inventory, leavingAudioPatchOut);
        }
        else
        {
            // Written before the inventory existed: the sum is all there is, so
            // every channel comes back mono. The patch repair on the load tail
            // is what keeps that from leaving two hardware inputs on a mono row.
            valueTreeState.setNumInputChannels (inputCount);
        }

        // A file that says nothing of its outputs leaves them as they are
        if (fileIO.hasProperty (outputChannels))
            valueTreeState.applyOutputChannelInventory (outputInventory, outputCount);
        valueTreeState.setNumReverbChannels (reverbCount);

        // Effects, on the SAME rule as the three above and for the same reason:
        // <IO>/effectChannels is the config section's description of how many
        // channels this show has, and until the family is built from it the
        // number describes nothing. Two consequences, both of them real:
        //
        //  - the count could disagree with the child list and nothing re-synced
        //    it. A system.xml naming four effect channels beside a project with
        //    no effects.xml (a "Load System Config" on its own does exactly
        //    that, and so does the exit auto-save, which writes system.xml
        //    alone) left <IO>/effectChannels saying four while <Effects> stayed
        //    empty, and the pair persisted across every later save.
        //  - the per-family merge had no template to land on. Every other
        //    family reaches its apply*Section with its channels already built,
        //    so mergeTreeRecursive merges the file ONTO a schema-complete node
        //    and a property the file lacks keeps its default. Effects alone
        //    started at zero, so every <Effect> in the file was appended
        //    VERBATIM - an older or hand-edited file became a live channel
        //    missing whatever it did not carry, and setEffectParameter only
        //    writes where some child already hasProperty(), so the missing
        //    parameter was a silent no-op for the life of the show.
        //
        // Zero on an old system.xml that has no effectChannels attribute at all,
        // which is a no-op: the family is already empty. applyEffectsSection
        // still re-syncs afterwards, because a file holding MORE <Effect> nodes
        // than this count grows the list past it.
        valueTreeState.applyEffectChannelInventory (effectInventory, effectCount);
    }

    // The channel list has settled, so slots mean what the file meant. This
    // covers a system config loaded on its own; a complete load reaches
    // applyInputsSection afterwards, whose prune can shift slots again, and
    // which therefore flushes a second time. The flush is idempotent by design.
    flushPendingClusterOrders();

    return true;
}

/** The gradient shapes and sampler sets of a channel are LISTS: the merge
    matches children one by one and keeps any the file does not have, so a show
    opened over another kept the other's surplus shapes, which went on
    attenuating, and its sampler sets. For each channel in the file, a list the
    file has empties the live one, and the merge then appends the file's.

    Returns the file's tree with the sampler sets renumbered, because the merge
    matches those by id and files exist in which two sets share one. */
static juce::ValueTree takeOverInputLists (juce::ValueTree& liveInputs, const juce::ValueTree& inputsTree)
{
    const auto removeAll = [] (juce::ValueTree parent, const juce::Identifier& type)
    {
        for (int i = parent.getNumChildren(); --i >= 0;)
            if (parent.getChild (i).hasType (type))
                parent.removeChild (i, nullptr);   // every load ends by clearing the undo histories
    };

    auto file = inputsTree.createCopy();
    for (int c = 0; c < file.getNumChildren(); ++c)
    {
        auto fileChannel = file.getChild (c);
        auto fileSampler = fileChannel.getChildWithName (Sampler);
        WFSValueTreeState::renumberSamplerSets (fileSampler);

        const auto number = static_cast<int> (fileChannel.getProperty (WFSParameterIDs::id, 0));
        for (int slot = 0; slot < liveInputs.getNumChildren(); ++slot)
        {
            auto live = liveInputs.getChild (slot);
            if (! live.hasType (Input) || static_cast<int> (live.getProperty (WFSParameterIDs::id, 0)) != number)
                continue;

            if (fileSampler.isValid())
                removeAll (live.getChildWithName (Sampler), SamplerSet);

            const auto fileMaps = fileChannel.getChildWithName (GradientMaps);
            auto liveMaps = live.getChildWithName (GradientMaps);
            for (int l = 0; l < fileMaps.getNumChildren(); ++l)
                if (auto layer = liveMaps.getChildWithProperty (WFSParameterIDs::id,
                                                                fileMaps.getChild (l).getProperty (WFSParameterIDs::id));
                    layer.isValid())
                    removeAll (layer, GradientShape);
            break;
        }
    }
    return file;
}

bool WFSFileManager::applyInputsSection (const juce::ValueTree& inputsTree)
{
    auto existingInputs = valueTreeState.getInputsState();
    if (existingInputs.isValid())
    {
        // An input file on its own holds no cluster orders: the live ones stay,
        // carried by channel number over the slots that may move below.
        if (completeLoadDepth == 0)
        {
            pendingClusterOrders = {};
            pendingClusterOrders.valid = pendingClusterOrders.numberKeyed = true;
            for (const auto& cluster : valueTreeState.getClustersState())
            {
                juce::StringArray numbers;
                for (const auto& slot : juce::StringArray::fromTokens (cluster.getProperty (clusterInputOrder, "").toString(), ",", ""))
                    if (const int number = valueTreeState.getInputChannelNumber (slot.trim().getIntValue()); number > 0)
                        numbers.add (juce::String (number));
                pendingClusterOrders.byClusterId[static_cast<int> (cluster.getProperty (WFSParameterIDs::id, 0))] = numbers.joinIntoString (",");
            }
        }

        // Captured before the merge: how many channels the config section left
        // in the tree. Compared against the file's own child count below to tell
        // a ghost apart from two files that are simply out of sync.
        const int liveCountBeforeMerge = existingInputs.getNumChildren();

        // Latched before the merge, not after it: the numbers about to come out
        // of the file are the ones OSC, ADM, snapshots, QLab, the plug-in and MCP
        // already point at, and any structural op running while still unlatched
        // would renumber them to display order. A file written by a build that
        // predates the latch carries no such property, which is why every load
        // path has to say so on its own.
        valueTreeState.markChannelNumbersUserOwned ("inputs config load");

        // The inputs the merge is about to add, with the hardware the file says
        // they were on
        std::vector<std::pair<int, std::vector<int>>> comingBack;
        for (const auto& ref : InputChannelIdentity::fromInputNodes (inputsTree, 0).slots)
            if (valueTreeState.getSlotForChannelNumber (ref.number) < 0)
                comingBack.emplace_back (ref.number, ref.hwInputs);

        const auto fileInputs = takeOverInputLists (existingInputs, inputsTree);
        mergeTreeRecursive (existingInputs, fileInputs, valueTreeState.getUndoManager());

        // A row each before any of them moves, on their own hardware where it is
        // free: a node that moved without a row left every input after it on its
        // neighbour's
        if (inputRowsFollowChannels)
        {
            valueTreeState.normalizeInputPatchRows();
            for (const auto& [number, hardware] : comingBack)
                valueTreeState.patchInputWhereFree (valueTreeState.getSlotForChannelNumber (number), hardware);
        }

        // The fingerprints rode in with the merge. They describe the file's
        // patching, not the live one, and would go stale on the next re-patch.
        for (int i = 0; i < existingInputs.getNumChildren(); ++i)
            existingInputs.getChild (i).removeProperty (hwInputsFingerprint, nullptr);

        // mergeTreeRecursive appends unmatched source children but NEVER removes
        // a target child the source lacks, so anything the config section
        // invented survives the merge. When that section had no inventory to go
        // on it invented a dense 1..N from the sum, and a saved list with a
        // permanent-number gap then comes back one channel too long: save
        // 1,2,3,4,5,7 (inputChannels="6"), the guess makes 1..6, the merge
        // appends 7, and 6 is a ghost — a default channel that eats a render
        // source and, because patch rows are positional, shifts every row after
        // it. Drop those here.
        //
        // Two guards, because the cost of over-pruning is losing channels the
        // operator configured:
        //
        //  - Skipped when the config section HAD an inventory: it rebuilt the
        //    exact set, so a channel missing here means the two files are out of
        //    step, not that the channel was deleted.
        //  - Skipped unless the file's channel count MATCHES what the config
        //    section left behind. That equality is the ghost's signature: the
        //    guess produced the right number of channels and the wrong set, so
        //    every channel the file omits is one the merge replaced with an
        //    appended sibling. Different counts mean the two files disagree
        //    about the size of the show — a system config saved on its own,
        //    say — and there the file with fewer channels must not silently
        //    delete the operator's others.
        if (! channelListFromInventory
            && inputsTree.getNumChildren() == liveCountBeforeMerge)
        {
            juce::SortedSet<int> inFile;
            for (int i = 0; i < inputsTree.getNumChildren(); ++i)
            {
                const int number = static_cast<int> (
                    inputsTree.getChild (i).getProperty (WFSParameterIDs::id, 0));
                if (number > 0)
                    inFile.add (number);
            }

            if (! inFile.isEmpty())
            {
                for (int slot = existingInputs.getNumChildren(); --slot >= 0;)
                {
                    const int number = valueTreeState.getInputChannelNumber (slot);
                    if (number > 0 && ! inFile.contains (number))
                    {
                        WFSLogger::getInstance().logInfo (
                            "Load: dropping input channel " + juce::String (number)
                            + " - not present in the loaded channel list");
                        valueTreeState.removeInputChannel (number);
                    }
                }
            }
        }

        // The merge matches children by type + id and never applies the FILE's
        // child ORDER, so without this a saved drag-reorder comes back in
        // whatever order the pre-existing tree had — ascending, for the default
        // session a load starts from. That is not merely cosmetic: patchData
        // rows are positional (row = slot) and DO load in file order, so a tree
        // left ascending against file-ordered rows hands every reordered
        // channel a different channel's hardware patch.
        {
            int target = 0;
            for (int i = 0; i < inputsTree.getNumChildren(); ++i)
            {
                const int number = static_cast<int> (
                    inputsTree.getChild (i).getProperty (WFSParameterIDs::id, 0));
                if (number <= 0)
                    continue;

                // Resolved against the live tree each time: earlier moves in
                // this loop have already shifted the slots underneath us.
                const int from = valueTreeState.getSlotForChannelNumber (number);
                if (from < 0)
                    continue;   // in the file but not merged in — leave it out

                if (from != target)
                {
                    // Rows follow their nodes when the rows are known to be
                    // aligned with them - true after any inventory load, and
                    // kept true by every live op. Then this is a plain
                    // rearrangement and the live patch must travel with the
                    // channels, exactly as a drag would move it; raw-moving the
                    // node alone left the rows behind whenever inputs.xml was
                    // reloaded on its own, silently mis-patching every moved
                    // channel. On the legacy path the rows arrived in the
                    // FILE's order from the system config that preceded this,
                    // and the loop's job is to bring the nodes to them - so
                    // there the node moves alone. (No undo either way:
                    // structural.)
                    if (inputRowsFollowChannels)
                        valueTreeState.moveInputChannelNodeAndRow (from, target);
                    else
                        existingInputs.moveChild (from, target, nullptr);
                }
                ++target;
            }
        }

        // Sync inputChannels count with actual number of input children.
        // The inputs file may have more entries than the system config's inputChannels property,
        // which was set earlier during loadSystemConfig.
        int actualCount = existingInputs.getNumChildren();
        valueTreeState.setNumInputChannels (actualCount);

        // Migration: ensure GradientMaps section exists for all inputs (handles old configs)
        for (int i = 0; i < actualCount; ++i)
            valueTreeState.ensureInputGradientMapsSection (i);

        // Stable-number model migration: repair ids and stamp per-channel
        // types on file children the merge brought in (tree order is kept —
        // it is the user's display order, restored above).
        valueTreeState.migrateInputChannelModel();
        valueTreeState.backfillChannelsFromTemplate (Input);   // after it: the template is mono

        // Last, because this is the point at which slots finally mean what the
        // system config meant by them: the prune above deletes channels (which
        // remaps the CSVs) and the restore reorders them (which does not), so
        // anything materialised earlier would be wrong again by here. Must also
        // precede importInputConfig's enforceAllSharedClusterInvariants(), which
        // reads the order to pick each shared cluster's reference member.
        flushPendingClusterOrders();

        // From here on a row belongs to its node, also in a show whose
        // system.xml says nothing of its channels
        inputRowsFollowChannels = true;

        return true;
    }
    return false;
}

bool WFSFileManager::applyOutputsSection (const juce::ValueTree& outputsTree)
{
    auto existingOutputs = valueTreeState.getOutputsState();
    if (existingOutputs.isValid())
    {
        // The numbers in the file are in use, as an input file's are
        valueTreeState.markChannelNumbersUserOwned ("outputs config load");

        noteListsThatDiffer (ShowFileLists::outputs(), outputsTree);

        // The merge appends any output the file has beyond the session's, so
        // look before it: the resize decides from this which mute-list
        // entries belong to outputs that are new.
        const int highestBeforeMerge = valueTreeState.getHighestOutputNumber();
        valueTreeState.forgetEqShapes (existingOutputs);
        mergeTreeRecursive (existingOutputs, outputsTree, valueTreeState.getUndoManager());

        // The merge keeps what a file does not say. Not this one: a show saved
        // before outputs could be switched off has them all on, whatever the
        // session it is loaded into had switched off. (Before the numbers are
        // looked over: here they are still the file's.)
        for (const auto& fileOutput : outputsTree)
            if (fileOutput.hasType (Output)
                && ! fileOutput.getChildWithName (WFSParameterIDs::Channel).hasProperty (WFSParameterIDs::outputEnabled))
            {
                auto channel = existingOutputs.getChildWithProperty (WFSParameterIDs::id, fileOutput.getProperty (WFSParameterIDs::id))
                                              .getChildWithName (WFSParameterIDs::Channel);
                if (channel.isValid())
                    channel.setProperty (WFSParameterIDs::outputEnabled, 1, valueTreeState.getUndoManager());
            }

        const bool renumbered = valueTreeState.migrateOutputChannelModel();
        valueTreeState.backfillChannelsFromTemplate (Output);
        valueTreeState.normalizeOutputPatchRows();   // the added ones too, before any of them moves

        // The merge matches by number and leaves the session's order. A patch row
        // moves with its output: a complete load has already put the rows and the
        // outputs in the order of system.xml, and on its own this file has no patch.
        // (Not by numbers that were just replaced.)
        std::vector<int> fileOrder;
        for (const auto& output : outputsTree)
            if (output.hasType (Output))
                fileOrder.push_back (static_cast<int> (output.getProperty (WFSParameterIDs::id, 0)));
        if (! renumbered)
            valueTreeState.arrangeOutputsByNumber (fileOrder);

        // Sync outputChannels count with actual number of output children
        valueTreeState.setNumOutputChannels (existingOutputs.getNumChildren(), highestBeforeMerge);

        return true;
    }
    return false;
}

bool WFSFileManager::applyReverbsSection (const juce::ValueTree& reverbsTree)
{
    auto existingReverbs = valueTreeState.getReverbsState();
    if (existingReverbs.isValid())
    {
        noteListsThatDiffer (ShowFileLists::reverbs(), reverbsTree);
        valueTreeState.forgetEqShapes (existingReverbs);
        mergeTreeRecursive (existingReverbs, reverbsTree, valueTreeState.getUndoManager());
        valueTreeState.backfillChannelsFromTemplate (Reverb);
        // The merge carries every attribute the file has, including ones the
        // schema no longer knows; drop those rather than re-save them.
        valueTreeState.stripObsoleteReverbProperties();

        // The merge appends every <Reverb> the session lacks, however many the
        // file lists, and the engine's per-node arrays hold maxReverbChannels.
        // Also writes the true count back to Config/IO, as the other families do.
        const int merged = valueTreeState.getNumReverbChannels();
        valueTreeState.setNumReverbChannels (merged);
        if (const int kept = valueTreeState.getNumReverbChannels(); kept < merged)
            WFSLogger::getInstance().logWarning ("File load: " + juce::String (merged) + " reverb nodes, the first "
                                                 + juce::String (kept) + " kept");
        return true;
    }
    return false;
}

bool WFSFileManager::applyEffectsSection (const juce::ValueTree& effectsTree)
{
    auto existingEffects = valueTreeState.getEffectsState();
    if (! existingEffects.isValid())
        return false;

    // The numbers in the file are in use, as an input file's are
    valueTreeState.markChannelNumbersUserOwned ("effects config load");
    noteListsThatDiffer (ShowFileLists::effects(), effectsTree);

    mergeTreeRecursive (existingEffects, effectsTree, valueTreeState.getUndoManager());
    const bool renumbered = valueTreeState.migrateEffectChannelModel();     // before the rows are read: their diagonal is at the number

    // The merge matches by number and leaves the session's order
    std::vector<int> fileOrder;
    for (const auto& effect : effectsTree)
        if (effect.hasType (Effect))
            fileOrder.push_back (static_cast<int> (effect.getProperty (WFSParameterIDs::id, 0)));
    if (! renumbered)
        valueTreeState.arrangeEffectsByNumber (fileOrder);

    // THE OTHER DIRECTION, and it has to run here rather than only in
    // ensureCompleteSchema, which this path never reaches (it runs from
    // replaceState alone). applyConfigSection now builds the family from
    // <IO>/effectChannels, so the common case merges onto a schema-complete
    // channel - but mergeTreeRecursive APPENDS any <Effect> the file holds
    // beyond that count verbatim, and a file written by an older schema is
    // short of whatever that schema lacked. Either way the channel would go
    // live half-built, and setEffectParameter writes only where some child
    // already hasProperty(), so every later write of the absent parameter would
    // be a silent no-op for the life of the show. Stamp the template's missing
    // names on before the count is published.
    valueTreeState.backfillEffectChannelsFromTemplate();

    // The merge carries every attribute the file has, including ones this schema
    // no longer declares. mergeTreeRecursive and backfillFromTemplate both only
    // ever ADD - neither removes a property - so without this a retired effect
    // attribute would ride along in every saved show for ever.
    valueTreeState.stripObsoleteEffectProperties();

    // OUTPUTS here, not reverbs. mergeTreeRecursive appends unmatched source
    // children and never removes one, so a file with more <Effect> nodes than
    // the session has just grew the list; setNumEffectChannels writes the true
    // child count back to BOTH <Effects count> and Config/IO/effectChannels so
    // nothing downstream reads a number the tree does not have. When the counts
    // already agree - the normal case - it writes the same two values and
    // changes nothing else: the re-layout and the undo clear are both gated on
    // the count actually having moved.
    valueTreeState.setNumEffectChannels (valueTreeState.getNumEffectChannels());
    return true;
}

bool WFSFileManager::applyAudioPatchSection (const juce::ValueTree& audioPatchTree)
{
    auto existingPatch = valueTreeState.getAudioPatchState();
    if (existingPatch.isValid())
    {
        mergeTreeRecursive (existingPatch, audioPatchTree, valueTreeState.getUndoManager());
        valueTreeState.normalizeOutputPatchRows();   // rows and outputs move together from here on
        return true;
    }
    return false;
}

bool WFSFileManager::applyNetworkSection (const juce::ValueTree& networkContainer)
{
    auto config = valueTreeState.getConfigState();
    if (!config.isValid())
    {
        setError (LOC ("fileManager.errors.configStateInvalid"));
        return false;
    }

    auto* undoManager = valueTreeState.getUndoManager();
    bool success = false;
    juce::StringArray failedSections;

    // Apply Network section
    auto loadedNetwork = networkContainer.getChildWithName (Network);
    if (loadedNetwork.isValid())
    {
        auto existingNetwork = config.getChildWithName (Network);
        if (existingNetwork.isValid())
        {
            // The targets are a list: one the file does not have belongs to the
            // show before, and the merge would keep it, connected.
            for (int i = existingNetwork.getNumChildren(); --i >= 0;)
            {
                const auto live = existingNetwork.getChild (i);
                bool inFile = ! live.hasType (NetworkTarget);
                for (int j = 0; j < loadedNetwork.getNumChildren() && ! inFile; ++j)
                {
                    const auto stored = loadedNetwork.getChild (j);
                    // As ints: a loaded id is a string, a live one may not be.
                    inFile = stored.hasType (NetworkTarget)
                          && static_cast<int> (stored.getProperty (WFSParameterIDs::id)) == static_cast<int> (live.getProperty (WFSParameterIDs::id));
                }
                if (! inFile)
                    existingNetwork.removeChild (i, nullptr);
            }

            mergeTreeRecursive (existingNetwork, loadedNetwork, undoManager);
            success = true;
        }
        else
        {
            failedSections.add ("Network (no existing section)");
        }
    }

    // Apply ADMOSC section
    auto loadedAdmOsc = networkContainer.getChildWithName (ADMOSC);
    if (loadedAdmOsc.isValid())
    {
        auto existingAdmOsc = config.getChildWithName (ADMOSC);
        if (existingAdmOsc.isValid())
        {
            mergeTreeRecursive (existingAdmOsc, loadedAdmOsc, undoManager);
            success = true;
        }
        else
        {
            failedSections.add ("ADMOSC (no existing section)");
        }
    }

    // Apply Tracking section
    auto loadedTracking = networkContainer.getChildWithName (Tracking);
    if (loadedTracking.isValid())
    {
        auto existingTracking = config.getChildWithName (Tracking);
        if (existingTracking.isValid())
        {
            // It says how to read this file's tag table, not the last one's
            existingTracking.removeProperty (trackingMqttTagsByNumber, undoManager);
            mergeTreeRecursive (existingTracking, loadedTracking, undoManager);
            success = true;
        }
        else
        {
            failedSections.add ("Tracking (no existing section)");
        }
    }

    if (!success && failedSections.size() > 0)
        setError (LOC ("fileManager.errors.failedApply").replace ("{sections}", failedSections.joinIntoString (", ")));
    else if (!success)
        setError (LOC ("fileManager.errors.noNetworkSections"));

    return success;
}

//==============================================================================
// Merge Helpers (preserves missing properties)
//==============================================================================

void WFSFileManager::mergeTreeRecursive (juce::ValueTree& target, const juce::ValueTree& source,
                                          juce::UndoManager* undoManager)
{
    // Core merge/backfill engine: "missing = keep" property merge, children
    // matched by type+id (channels, ADM mappings) or by type+ordinal among
    // id-less siblings (e.g. the 16 ClusterLFOPreset nodes). Every property
    // passes through the injected WFS bounds validator (validateFileLoadProperty).
    persistence.mergeTreeRecursive (target, source, undoManager);
}

void WFSFileManager::setError (const juce::String& error)
{
    lastError = error;
    DBG ("WFSFileManager Error: " + error);
}
