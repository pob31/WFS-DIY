#pragma once

#include <JuceHeader.h>
#include "ColorScheme.h"

/** Shows what is being pressed.

    One layer over the whole main window. It hears every mouse press and every
    touch in the application, finds the control that was pressed, dims it a
    little and draws a box around it until the press ends. Nothing in the tabs
    takes part: the layer looks at the component a press landed on, so a control
    added later is covered without a line of its own.

    What counts as a control:
      - a JUCE widget (button, slider, combo box, text field, a label that can
        be typed in). A press on a part of one (the text box of a slider, the
        label of a combo box) boxes the whole widget;
      - any other component with nothing inside it, unless it is large. The
        Map, the EQ curves and the patch matrix are surfaces, not controls,
        and take no box.
    A control that is switched off takes no box: the press did nothing.

    The box stays while a combo box has its list open and while a text field
    is being typed in, moving with Tab from one field to the next.

    It never takes a press itself (setInterceptsMouseClicks false), and it is
    hidden whenever there is nothing to show, so it costs nothing at rest.

    The main window only: the Map in its own window, dialogs and menus are not
    covered. */
class PressLayer : public juce::Component,
                   private juce::Timer,
                   private juce::FocusChangeListener
{
public:
    PressLayer()
    {
        setInterceptsMouseClicks (false, false);
        setAlwaysOnTop (true);
        setVisible (false);

        juce::Desktop::getInstance().addGlobalMouseListener (&presses);
        juce::Desktop::getInstance().addFocusChangeListener (this);
    }

    ~PressLayer() override
    {
        juce::Desktop::getInstance().removeFocusChangeListener (this);
        juce::Desktop::getInstance().removeGlobalMouseListener (&presses);
    }

    /** Test tap: every press heard in the main window, with the component it
        landed on and the control that was boxed (nullptr for none). */
    std::function<void (juce::Component* landedOn, juce::Component* boxed)> onPressSeen;

    /** For the test, where no press can be injected (behind a locked screen
        JUCE gives a press to no window): as if a finger had landed on this
        component and stayed there until releaseForTest. */
    void pressForTest (juce::Component* landedOn, int finger)
    {
        began (landedOn, juce::Desktop::getInstance().getMainMouseSource(), finger);
    }

    void releaseForTest (int finger)
    {
        for (auto& entry : shown)
            if (entry.pressed && entry.testFinger == finger)
                release (entry);

        refresh();
    }

    /** The control a press on this component belongs to, or nullptr when the
        press shows nothing. */
    juce::Component* controlFor (juce::Component* landedOn) const
    {
        auto* window = getParentComponent();

        if (landedOn == nullptr || window == nullptr || landedOn == this
            || ! window->isParentOf (landedOn) || ! landedOn->isEnabled())
            return nullptr;

        for (auto* c = landedOn; c != nullptr && c != window; c = c->getParentComponent())
            if (dynamic_cast<juce::ScrollBar*> (c) != nullptr)
                return nullptr;

        // Inside a JUCE widget? A text field holds its text three levels down.
        juce::Component* widget = nullptr;
        int level = 0;

        for (auto* c = landedOn; c != nullptr && c != window && level <= 4; c = c->getParentComponent(), ++level)
        {
            if (isWidget (*c))
            {
                widget = c;
                break;
            }
        }

        if (widget != nullptr)
        {
            // The text field of a label, the label of a slider: the outermost one
            for (auto* p = widget->getParentComponent(); p != nullptr && p != window && isWidget (*p); p = p->getParentComponent())
                widget = p;

            return takesPresses (*widget) ? widget : nullptr;
        }

        // The app's own controls: one component, nothing inside
        for (auto* child : landedOn->getChildren())
            if (child->isVisible())
                return nullptr;

        const auto size  = (double) landedOn->getWidth() * (double) landedOn->getHeight();
        const auto whole = (double) window->getWidth()   * (double) window->getHeight();

        if (landedOn->getWidth() < smallestSide || landedOn->getHeight() < smallestSide || size > whole * largestShare)
            return nullptr;

        return landedOn;
    }

    void paint (juce::Graphics& g) override
    {
        const auto now = juce::Time::getMillisecondCounter();
        const auto scale = juce::jmax (0.5f, (float) getHeight() / 1080.0f);
        const auto line = juce::jmax (2.0f, std::round (2.0f * scale));
        const auto corner = 3.0f * scale;
        const auto boxColour = ColorScheme::get().textPrimary;

        for (size_t i = 0; i < shown.size(); ++i)
        {
            const auto& entry = shown[i];

            if (entry.drawn.isEmpty() || drawnEarlier (i))
                continue;

            // Dimmed while the press lasts, the box for as long as the control is in use
            const auto boxStrength = entry.inUse ? 1.0f : fading (entry.idleMs, now);
            const auto dimStrength = entry.pressed ? 1.0f : fading (entry.releasedMs, now);
            const auto area = entry.drawn.toFloat();

            if (dimStrength > 0.0f)
            {
                g.setColour (juce::Colours::black.withAlpha (dimAlpha * dimStrength));
                g.fillRoundedRectangle (area, corner);
            }

            if (boxStrength > 0.0f)
            {
                g.setColour (boxColour.withAlpha (boxAlpha * boxStrength));
                g.drawRoundedRectangle (area.reduced (line * 0.5f), corner, line);
            }
        }
    }

private:
    struct Entry
    {
        juce::Component::SafePointer<juce::Component> control;
        juce::MouseInputSource source;
        bool pressed = false;       // the press that made it still lasts
        int testFinger = -1;        // held by the test, not by a mouse source
        bool inUse = false;         // pressed, or its list is open, or it is being typed in
        juce::uint32 releasedMs = 0;    // when the press ended
        juce::uint32 idleMs = 0;        // when it stopped being in use
        juce::Rectangle<int> drawn; // in this layer, cut to what shows of the control
    };

    struct Presses : juce::MouseListener
    {
        explicit Presses (PressLayer& l) : layer (l) {}
        void mouseDown (const juce::MouseEvent& e) override  { layer.pressBegan (e); }
        void mouseUp (const juce::MouseEvent& e) override    { layer.pressEnded (e); }
        PressLayer& layer;
    };

    static bool isWidget (juce::Component& c)
    {
        return dynamic_cast<juce::Button*> (&c) != nullptr
            || dynamic_cast<juce::Slider*> (&c) != nullptr
            || dynamic_cast<juce::ComboBox*> (&c) != nullptr
            || dynamic_cast<juce::Label*> (&c) != nullptr
            || dynamic_cast<juce::TextEditor*> (&c) != nullptr;
    }

    static bool takesPresses (juce::Component& widget)
    {
        if (auto* label = dynamic_cast<juce::Label*> (&widget))
            return label->isEditable() || label->isBeingEdited();

        if (auto* field = dynamic_cast<juce::TextEditor*> (&widget))
            return ! field->isReadOnly();

        return true;
    }

    /** The field being typed in, when it is this control or inside it. */
    static bool isBeingTypedIn (juce::Component& control)
    {
        auto* focused = juce::Component::getCurrentlyFocusedComponent();

        if (auto* field = dynamic_cast<juce::TextEditor*> (focused))
            return ! field->isReadOnly() && (focused == &control || control.isParentOf (focused));

        return false;
    }

    static bool isInUseAfterThePress (juce::Component& control)
    {
        if (auto* combo = dynamic_cast<juce::ComboBox*> (&control))
            if (combo->isPopupActive())
                return true;

        // Its field is open, even while the window is not the active one
        if (auto* label = dynamic_cast<juce::Label*> (&control))
            if (label->isBeingEdited())
                return true;

        return isBeingTypedIn (control);
    }

    void pressBegan (const juce::MouseEvent& e)     { began (e.eventComponent, e.source, -1); }

    void began (juce::Component* landedOn, juce::MouseInputSource source, int testFinger)
    {
        auto* window = getParentComponent();

        if (window == nullptr || landedOn == nullptr || ! window->isParentOf (landedOn))
            return;

        auto* control = controlFor (landedOn);

        if (onPressSeen)
            onPressSeen (landedOn, control);

        // One box per finger: a new press by the same one replaces its last
        for (auto& entry : shown)
            if (entry.pressed && entry.testFinger == testFinger && (testFinger >= 0 || entry.source == source))
                release (entry);

        if (control != nullptr)
            show (*control, source, true, testFinger);
    }

    void pressEnded (const juce::MouseEvent& e)
    {
        for (auto& entry : shown)
            if (entry.pressed && entry.testFinger < 0 && entry.source == e.source)
                release (entry);

        refresh();
    }

    /** Tab moves the typing from a boxed field to the next: the box follows.
        A field that takes the focus by itself, with nothing boxed, takes no box. */
    void globalFocusChanged (juce::Component* focused) override
    {
        auto* window = getParentComponent();
        auto* field = dynamic_cast<juce::TextEditor*> (focused);

        if (window == nullptr || field == nullptr || ! window->isParentOf (field))
            return;

        if (juce::Time::getMillisecondCounter() - typingSeenMs > (juce::uint32) typingFollowsWithinMs)
            return;

        if (auto* control = controlFor (field))
            show (*control, juce::Desktop::getInstance().getMainMouseSource(), false, -1);
    }

    void show (juce::Component& control, juce::MouseInputSource source, bool pressed, int testFinger)
    {
        if (! pressed)
            for (auto& entry : shown)
                if (entry.control == &control)
                    return;     // boxed already

        Entry entry { &control, source };
        entry.pressed = pressed;
        entry.testFinger = testFinger;
        entry.inUse = true;
        entry.releasedMs = pressed ? 0 : juce::Time::getMillisecondCounter() - (juce::uint32) lingerMs;
        shown.push_back (entry);

        setVisible (true);
        refresh();

        if (! isTimerRunning())
            startTimerHz (30);
    }

    static void release (Entry& entry)
    {
        if (entry.pressed)
        {
            entry.pressed = false;
            entry.releasedMs = juce::Time::getMillisecondCounter();
        }
    }

    static float fading (juce::uint32 sinceMs, juce::uint32 now)
    {
        return juce::jlimit (0.0f, 1.0f, 1.0f - (float) (now - sinceMs) / (float) lingerMs);
    }

    bool drawnEarlier (size_t index) const
    {
        for (size_t i = 0; i < index; ++i)
            if (shown[i].control == shown[index].control && shown[i].pressed >= shown[index].pressed)
                return true;

        return false;
    }

    /** What shows of the control, in this layer: a control half scrolled out
        of a list is boxed only where it is seen. */
    juce::Rectangle<int> placeOf (juce::Component& control) const
    {
        auto* window = getParentComponent();

        if (window == nullptr || ! control.isShowing())
            return {};

        auto area = control.getLocalBounds();
        auto* c = &control;

        for (auto* parent = c->getParentComponent(); parent != nullptr && c != window; parent = c->getParentComponent())
        {
            area = parent->getLocalArea (c, area).getIntersection (parent->getLocalBounds());
            c = parent;

            if (area.isEmpty())
                return {};
        }

        return c == window ? getLocalArea (window, area) : juce::Rectangle<int>();
    }

    void refresh()
    {
        const auto now = juce::Time::getMillisecondCounter();

        for (auto& entry : shown)
        {
            auto* control = entry.control.getComponent();

            // A press whose release was never told (its component went away, the window lost it)
            if (entry.pressed && (control == nullptr || (entry.testFinger < 0 && ! entry.source.isDragging())))
                release (entry);

            const bool typing = control != nullptr && isBeingTypedIn (*control);

            if (typing)
                typingSeenMs = now;

            const bool inUse = control != nullptr && (entry.pressed || isInUseAfterThePress (*control));

            if (entry.inUse && ! inUse)
                entry.idleMs = now;

            entry.inUse = inUse;

            const auto place = control != nullptr ? placeOf (*control) : juce::Rectangle<int>();

            // Drawn again when it moved, and while the dimming or the box fades out
            const bool fadingOut = ! entry.inUse
                                || (! entry.pressed && now - entry.releasedMs <= (juce::uint32) lingerMs + 50u);

            if (place != entry.drawn || fadingOut)
            {
                repaint (entry.drawn.expanded (2));
                repaint (place.expanded (2));
                entry.drawn = place;
            }
        }

        shown.erase (std::remove_if (shown.begin(), shown.end(), [now] (const Entry& entry)
                     {
                         return entry.control == nullptr
                             || (! entry.inUse && now - entry.idleMs >= (juce::uint32) lingerMs);
                     }),
                     shown.end());

        if (shown.empty())
        {
            stopTimer();
            setVisible (false);
        }
    }

    void timerCallback() override { refresh(); }

    static constexpr int lingerMs = 180;                // a click stays long enough to be seen
    static constexpr int typingFollowsWithinMs = 300;
    static constexpr int smallestSide = 8;
    static constexpr double largestShare = 0.08;        // of the window: larger is a surface
    static constexpr float dimAlpha = 0.28f;
    static constexpr float boxAlpha = 0.9f;

    Presses presses { *this };
    std::vector<Entry> shown;
    juce::uint32 typingSeenMs = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PressLayer)
};
