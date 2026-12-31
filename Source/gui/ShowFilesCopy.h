#pragma once

#include <JuceHeader.h>
#include <functional>
#include <memory>
#include <vector>

#include "../Localization/LocalizationManager.h"
#include "../Parameters/WFSFileManager.h"
#include "../WFSLogger.h"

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

    /** Copies them to the same places under `to`. One that is there already is left
        as it is. Returns the names of those that could not be copied. */
    inline juce::StringArray copy (const List& list, const juce::File& from, const juce::File& to)
    {
        juce::StringArray failed;
        for (const auto& file : list.files)
        {
            const auto relative = file.getRelativePathFrom (from);
            const auto target = to.getChildFile (relative);
            if (target.existsAsFile())
                continue;

            // Under another name first: half a file is not taken for the file
            const auto part = target.getSiblingFile (target.getFileName() + ".part");
            if (! target.getParentDirectory().createDirectory() || ! file.copyFileTo (part)
                || part.getSize() != file.getSize() || ! part.moveFileTo (target))
            {
                part.deleteFile();
                failed.add (relative.replaceCharacter ('\\', '/'));
            }
        }
        return failed;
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

            /** The tab is there, and the show is still the one that was asked about. */
            bool stillWanted() const { return parent != nullptr && files.getProjectFolder() == from; }
        };
        const auto job = std::make_shared<Job> (Job { &parent, files, from, to, std::move (changeFolder), std::move (say), {} });

        const auto copyAll = [job]
        {
            job->say (LOC ("systemConfig.messages.copyingShowFiles").replace ("{count}", juce::String (job->list.files.size())));
            juce::Thread::launch ([job]
            {
                const bool fits = job->to.getBytesFreeOnVolume() > job->list.bytes;
                const auto failed = fits ? copy (job->list, job->from, job->to) : juce::StringArray();
                if (juce::MessageManager::getInstanceWithoutCreating() == nullptr)
                    return;     // the app has quit meanwhile
                juce::MessageManager::callAsync ([job, fits, failed]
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
                juce::AlertWindow::showAsync (juce::MessageBoxOptions()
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
                            copyAll();
                        else if (button == 2)
                            job->changeFolder();
                    });
            });
        });
    }
}
