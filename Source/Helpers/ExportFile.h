#pragma once

#include <JuceHeader.h>
#include <functional>

#include "../Localization/LocalizationManager.h"
#include "../gui/MessageBoxes.h"

/** What a chooser for an export is opened with. */
inline constexpr int exportChooserFlags = juce::FileBrowserComponent::saveMode
                                        | juce::FileBrowserComponent::canSelectFiles
                                        | juce::FileBrowserComponent::warnAboutOverwriting;

/** The chosen file, ".xml" added to a name without it. Added, not put in the place
    of what stands after the last dot: "Rig v1.2" and "Rig v1.3" were both written to
    "Rig v1.xml". ("./": JUCE reads a name that starts with ~ as a path of its own.) */
inline juce::File withXmlAdded (const juce::File& chosen)
{
    return chosen.hasFileExtension (".xml") ? chosen
                                            : chosen.getParentDirectory().getChildFile ("./" + chosen.getFileName() + ".xml");
}

/** Calls `write` with the file to write. The chooser has asked about the name that was
    typed, so a file that is there under the completed name is asked about here. */
inline void exportAsXml (const juce::File& chosen, juce::Component* parent, std::function<void (const juce::File&)> write)
{
    const auto file = withXmlAdded (chosen);
    if (file == chosen || ! file.exists())
    {
        write (file);
        return;
    }

    const auto options = juce::MessageBoxOptions()
                             .withIconType (juce::MessageBoxIconType::WarningIcon)
                             .withTitle (LOC ("common.export"))
                             .withMessage (LOC ("common.replaceFile").replace ("{file}", file.getFileName()))
                             .withAssociatedComponent (parent)
                             .withButton (juce::MessageBoxButtonOptions (LOC ("systemConfig.dialogs.storeOverUnopened.replace"), 1))
                             .withButton (juce::MessageBoxButtonOptions (LOC ("common.cancel"), 0).withRole (juce::MessageBoxButtonRole::cancel));

    MessageBoxes::showAsync (options, [safe = juce::Component::SafePointer<juce::Component> (parent), file, write = std::move (write)] (int button)
    {
        if (safe != nullptr && button == 1)
            write (file);
    });
}
