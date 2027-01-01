#pragma once

#include <JuceHeader.h>
#include <functional>
#include <map>
#include <memory>
#include <vector>

#include "../Localization/LocalizationManager.h"
#include "../Parameters/WFSFileManager.h"
#include "../WFSLogger.h"
#include "MessageBoxes.h"

/**
    The files a show has beside its section files: impulse responses, samples,
    SOFA files, snapshots with their scope templates. They are looked for in the
    project folder, so a show saved into another folder needs them there: chosen
    without them, the convolution reverb went silent at once and the stored show
    opened elsewhere without its media, with nothing said.

    Offered when an empty folder is chosen while a show is open, and copied
    BEFORE the folder changes. The copying is done on a thread: a folder of
    samples can be gigabytes, and the show plays on.
*/
namespace ShowFilesCopy
{
    struct List
    {
        juce::Array<juce::File> files;
        juce::int64 bytes = 0;
    };

    /** What there is to copy out of `folder`. Lists the disk. */
    inline List of (const juce::File& folder)
    {
        List list;
        for (const char* sub : { "ir", "samples", "sofa", "snapshots" })
            for (const auto& file : folder.getChildFile (sub).findChildFiles (juce::File::findFiles, true))
            {
                const auto name = file.getFileName();
                if (name.startsWithChar ('.') || name.equalsIgnoreCase ("Thumbs.db") || name.equalsIgnoreCase ("desktop.ini"))
                    continue;       // what a file browser leaves behind
                list.files.add (file);
                list.bytes += file.getSize();
            }
        return list;
    }

    /** The files copied so far, by their path in the folder: when each had last
        been written, for telling one that was written again since. */
    using Copied = std::map<juce::String, juce::int64>;

    /** Those of them that `to` has not got as they are now. The show plays on
        while a folder of samples is copied, and a snapshot is stored meanwhile;
        or a copy that failed is tried again days later.
        @param since  only what was written since is looked at */
    inline List missing (const juce::File& from, const juce::File& to, const Copied& copied, juce::Time since = {})
    {
        List list;
        for (const auto& file : of (from).files)
        {
            const auto written = file.getLastModificationTime();
            if (written < since)
                continue;

            const auto relative = file.getRelativePathFrom (from);
            const auto target = to.getChildFile (relative);
            bool same = target.existsAsFile() && target.getSize() == file.getSize();
            if (same && file.hasFileExtension ("xml"))
                same = target.hasIdenticalContentTo (file);
            else if (same)
            {
                const auto done = copied.find (relative);
                same = done != copied.end() ? done->second == written.toMilliseconds()
                                            : (written - target.getLastModificationTime()).inSeconds() < 3.0;    // a FAT disk counts by two
            }
            if (same)
                continue;
            list.files.add (file);
            list.bytes += file.getSize();
        }
        return list;
    }

    /** Copies them to the same places under `to`, over what is there. Returns the
        names of those that could not be copied. */
    inline juce::StringArray copy (const List& list, const juce::File& from, const juce::File& to, Copied& copied)
    {
        juce::StringArray failed;
        for (const auto& file : list.files)
        {
            const auto relative = file.getRelativePathFrom (from);
            const auto target = to.getChildFile (relative);
            const auto written = file.getLastModificationTime();
            const auto size = file.getSize();

            // Under another name first: half a file is not taken for the file.
            // ("./": a name that starts with ~ is a home folder on a Mac)
            const auto part = target.getParentDirectory().getChildFile ("./" + target.getFileName() + ".part");
            if (target.getParentDirectory().createDirectory() && file.copyFileTo (part)
                && part.getSize() == size && part.moveFileTo (target))
            {
                copied[relative] = written.toMilliseconds();
                continue;
            }

            part.deleteFile();
            if (file.existsAsFile() && file.getLastModificationTime() == written)
                failed.add (relative.replaceCharacter ('\\', '/'));     // and not one written or removed just now
        }
        return failed;
    }

    /** Takes out of `to` what was copied there and has been removed from the show since. */
    inline void removeWhatWent (const juce::File& from, const juce::File& to, const Copied& copied)
    {
        for (const auto& [relative, written] : copied)
            if (! from.getChildFile (relative).existsAsFile())
                to.getChildFile (relative).deleteFile();
    }

    /** Calls `changeFolder` when the show may go on in `to`: at once, or after the
        operator has said what to do with its files. `say` is the status bar. */
    inline void offer (juce::Component& parent, WFSFileManager& files, const juce::File& to,
                       std::function<void()> changeFolder, std::function<void (const juce::String&)> say)
    {
        const auto from = files.getProjectFolder();

        // Nothing of this session's to take along: no folder yet, the same one, a
        // folder whose show was never opened. Or the new one holds a show.
        if (! from.isDirectory() || from == to || files.isUnopenedShowInFolder() || WFSFileManager::hasSectionFiles (to))
        {
            changeFolder();
            return;
        }

        struct Job
        {
            juce::Component::SafePointer<juce::Component> parent;
            WFSFileManager& files;
            juce::File from, to;
            std::function<void()> changeFolder;
            std::function<void (const juce::String&)> say;
            List list;
            Copied copied;
            juce::Time lookedAt;            // when the last look for missing files began

            /** The tab is there, and the show is still the one that was asked about. */
            bool stillWanted() const { return parent != nullptr && files.getProjectFolder() == from; }
        };
        const auto job = std::make_shared<Job> (Job { &parent, files, from, to, std::move (changeFolder), std::move (say), {}, {}, {} });

        // Kept by whoever runs it, never by itself
        const auto copyAll = std::make_shared<std::function<void()>>();
        *copyAll = [job, again = std::weak_ptr<std::function<void()>> (copyAll)]
        {
            job->say (LOC ("systemConfig.messages.copyingShowFiles").replace ("{count}", juce::String (job->list.files.size())));
            juce::Thread::launch ([job, copyAll = again.lock()]
            {
                bool fits = true;
                juce::StringArray failed;
                for (int pass = 0; pass < 10 && fits && failed.isEmpty(); ++pass)
                {
                    job->lookedAt = juce::Time::getCurrentTime();
                    const auto list = missing (job->from, job->to, job->copied);
                    if (list.files.isEmpty())
                        break;
                    fits = job->to.getBytesFreeOnVolume() > list.bytes;
                    if (fits)
                        failed = copy (list, job->from, job->to, job->copied);
                }
                if (juce::MessageManager::getInstanceWithoutCreating() == nullptr)
                    return;     // the app has quit meanwhile
                juce::MessageManager::callAsync ([job, fits, failed, copyAll]
                {
                    if (job->parent == nullptr)
                        return;
                    if (! fits || ! failed.isEmpty())
                    {
                        // The show stays where its files are
                        WFSLogger::getInstance().logWarning ("Show files not copied to " + job->to.getFullPathName() + ": "
                                                             + (fits ? failed.joinIntoString (", ") : juce::String ("not enough room")));
                        job->say (LOC (fits ? "systemConfig.messages.showFilesNotCopied" : "systemConfig.messages.noRoomForShowFiles")
                                      .replace ("{count}", juce::String (failed.size()))
                                      .replace ("{file}", failed.isEmpty() ? juce::String() : failed[0]));
                        return;
                    }
                    if (! job->stillWanted())
                        return;

                    // Stored between that last look and now
                    if (copyAll != nullptr
                        && ! missing (job->from, job->to, job->copied, job->lookedAt - juce::RelativeTime::seconds (3.0)).files.isEmpty())
                    {
                        (*copyAll)();
                        return;
                    }
                    removeWhatWent (job->from, job->to, job->copied);

                    WFSLogger::getInstance().logInfo (juce::String (job->list.files.size()) + " show files copied to " + job->to.getFullPathName());
                    job->changeFolder();
                    job->say (LOC ("systemConfig.messages.showFilesCopied").replace ("{count}", juce::String (job->list.files.size())));
                });
            });
        };

        juce::Thread::launch ([job, copyAll]
        {
            job->list = of (job->from);
            if (juce::MessageManager::getInstanceWithoutCreating() == nullptr)
                return;
            juce::MessageManager::callAsync ([job, copyAll]
            {
                if (! job->stillWanted())
                    return;
                if (job->list.files.isEmpty())
                {
                    job->changeFolder();
                    return;
                }

                const auto text = [&job] (const char* key)
                {
                    return LOC (juce::String ("systemConfig.dialogs.copyShowFiles.") + key)
                               .replace ("{from}", job->from.getFullPathName())
                               .replace ("{count}", juce::String (job->list.files.size()))
                               .replace ("{size}", juce::File::descriptionOfSizeInBytes (job->list.bytes));
                };
                MessageBoxes::showAsync (juce::MessageBoxOptions()
                                                  .withIconType (juce::MessageBoxIconType::QuestionIcon)
                                                  .withTitle (text ("title"))
                                                  .withMessage (text ("message"))
                                                  .withAssociatedComponent (job->parent)
                                                  .withButton (juce::MessageBoxButtonOptions (text ("copy"), 1))
                                                  .withButton (juce::MessageBoxButtonOptions (text ("leave"), 2))
                                                  .withButton (juce::MessageBoxButtonOptions (LOC ("common.cancel"), 0).withRole (juce::MessageBoxButtonRole::cancel)),
                    [job, copyAll] (int button)
                    {
                        if (! job->stillWanted())
                            return;
                        if (button == 1)
                            (*copyAll)();
                        else if (button == 2)
                            job->changeFolder();
                    });
            });
        });
    }
}
