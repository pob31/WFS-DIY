#pragma once

#include <JuceHeader.h>
#include <functional>

#include "../Localization/LocalizationManager.h"
#include "../Parameters/WFSFileManager.h"
#include "MessageBoxes.h"

/**
    Asked before a Store, when the folder holds a show that this session has not
    opened: right after launch the last show's folder is selected and its show is
    not loaded, and a store would replace it with the default session. Everywhere
    else the store goes straight through.
*/
namespace StoreGuard
{
    /** Runs `store` now, or once the operator has said yes. */
    inline void storeOrAsk (juce::Component& parent, WFSFileManager& files, std::function<void()> store)
    {
        if (! files.isUnopenedShowInFolder())
        {
            store();
            return;
        }

        const auto text = [&files] (const char* key)
        {
            return LOC (juce::String ("systemConfig.dialogs.storeOverUnopened.") + key)
                       .replace ("{folder}", files.getProjectFolder().getFullPathName());
        };
        const auto options = juce::MessageBoxOptions()
                                 .withIconType (juce::MessageBoxIconType::WarningIcon)
                                 .withTitle (text ("title"))
                                 .withMessage (text ("message"))
                                 .withAssociatedComponent (&parent)
                                 .withButton (juce::MessageBoxButtonOptions (text ("replace"), 1))
                                 .withButton (juce::MessageBoxButtonOptions (LOC ("common.cancel"), 0).withRole (juce::MessageBoxButtonRole::cancel));

        MessageBoxes::showAsync (options, [safe = juce::Component::SafePointer<juce::Component> (&parent), store, folder = files.getProjectFolder(), &files] (int button)
        {
            if (safe != nullptr && button == 1 && files.getProjectFolder() == folder)
                store();
        });
    }
}
