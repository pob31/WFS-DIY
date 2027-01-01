#pragma once

#include <JuceHeader.h>
#include "../Localization/LocalizationManager.h"
#include "../WFSLogger.h"
#include "../gui/MessageBoxes.h"

/** A file chosen for the project that could not be copied into it: a full disk,
    a read-only folder. The value that names it is left as it was. */
inline void showImportFailed (const juce::File& source, const juce::File& folder, juce::Component* parent)
{
    WFSLogger::getInstance().logWarning ("Import: copying " + source.getFullPathName() + " into "
                                         + folder.getFullPathName() + " failed");
    MessageBoxes::showAsync (juce::MessageBoxOptions()
                                      .withIconType (juce::MessageBoxIconType::WarningIcon)
                                      .withTitle (LOC ("common.import"))
                                      .withMessage (LOC ("common.importFailed").replace ("{file}", source.getFileName()))
                                      .withButton (LOC ("common.ok"), 0)
                                      .withAssociatedComponent (parent),
                                  nullptr);
}
