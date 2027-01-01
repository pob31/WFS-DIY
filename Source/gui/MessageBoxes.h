#pragma once

#include <JuceHeader.h>
#include <functional>

#include "../WFSLogger.h"

/**
    Every message box of the app opens through here.

    JUCE's AlertWindow lays itself out on the display it opens on and reads that
    without a check, so a box ends an app that runs with no display at all (Linux
    started as a service, or before the desktop is up). There is nobody to ask
    there either: what the box would have said goes to the log, and it is answered
    with its cancel button, or its last one.
*/
namespace MessageBoxes
{
    inline bool canBeShown()
    {
        return juce::Desktop::getInstance().getDisplays().getPrimaryDisplay() != nullptr;
    }

    /** The result of the button that changes nothing: the one with the cancel role,
        or else the last one; 0 for a box without buttons. */
    inline int cancelResult (const juce::MessageBoxOptions& options)
    {
        int last = 0;
        for (const auto& button : options.getButtons())
        {
            last = button.getCode();
            if (button.getRole() == juce::MessageBoxButtonRole::cancel)
                return last;
        }
        return last;
    }

    inline void logInstead (const juce::String& title, const juce::String& message)
    {
        WFSLogger::getInstance().logWarning ("No display for this message: " + title + ": "
                                             + message.replaceCharacter ('\n', ' ').trim());
    }

    inline void showAsync (const juce::MessageBoxOptions& options, std::function<void (int)> onResult)
    {
        if (canBeShown())
        {
            juce::AlertWindow::showAsync (options, std::move (onResult));
            return;
        }

        logInstead (options.getTitle(), options.getMessage());
        if (onResult)
            juce::MessageManager::callAsync ([onResult = std::move (onResult), result = cancelResult (options)] { onResult (result); });
    }

    /** Something to say, with nothing to choose. */
    inline void showMessageBoxAsync (juce::MessageBoxIconType icon, const juce::String& title, const juce::String& message)
    {
        if (canBeShown())
            juce::AlertWindow::showMessageBoxAsync (icon, title, message);
        else
            logInstead (title, message);
    }
}
