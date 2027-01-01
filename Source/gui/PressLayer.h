#pragma once

#include <JuceHeader.h>
#include "ColorScheme.h"
#include "PressLinks.h"

/** Shows what is being pressed.

    One layer over the whole main window. It hears every mouse press, every
    touch and every turn of the wheel in the application, finds the control it
    landed on, dims it a little and draws a box around it until the press ends.
    Nothing in the tabs takes part: the layer looks at the component a press
    landed on, so a control added later is covered without a line of its own.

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

    The wheel boxes the control under the pointer for half a second after its
    last turn, but only a control whose value the wheel changes: one that has
    the property wheelChangesValue (the app's sliders and dials set it), or a
    JUCE slider.

    A control that is round says so with the property roundControl (the dials,
    the joystick, the round buttons): its box and its dimming are the largest
    circle in its bounds, about their centre, as those controls draw themselves.

    A component that changes values shown elsewhere has those boxed with it
    (not dimmed: they are read while they move): the joystick of an input and
    the fields of the position it moves, a band dragged on an EQ graph and its
    frequency slider and gain dial. The layer asks every parent of what is
    pressed that is a PressLinks (PressLinks.h), 30 times a second while the
    press lasts, and for a turn of the wheel. What is pressed in another
    window is asked of linkedControls: a drag on the Map in its own window
    shows in the Inputs tab that way.

    THE OTHER SEAT. With a main and a backup processor, each computer's screen
    is a place to work from. What is pressed at the other one is given here
    (setHeldElsewhere) and boxed in its own colour, and a press on it is taken
    by the layer and goes nowhere: two people do not pull one control two
    ways. Which control it is travels as its place in the window, never as a
    parameter (MainComponent::pressPlaceOf).

    Apart from that it never takes a press itself (setInterceptsMouseClicks
    false, and hitTest true only over what the other seat holds), and it is
    hidden whenever there is nothing to show, so it costs nothing at rest.

    The main window only: the Map in its own window, dialogs and menus take
    no box of their own. */
class PressLayer : public juce::Component,
                   private juce::Timer,
                   private juce::FocusChangeListener,
                   private juce::TextEditor::Listener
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
        listenToField (nullptr);
        juce::Desktop::getInstance().removeFocusChangeListener (this);
        juce::Desktop::getInstance().removeGlobalMouseListener (&presses);
    }

    /** The property a control sets on itself (to true) when the wheel changes
        its value: getProperties().set (PressLayer::wheelChangesValue, true).
        The name alone is enough, for a control that does not know this file. */
    static inline const juce::Identifier wheelChangesValue { "wheelChangesValue" };

    /** The property of a control that is drawn as a circle about the centre of
        its bounds: boxed with a circle. */
    static inline const juce::Identifier roundControl { "roundControl" };

    /** The controls that show what the presses now held are changing, for what
        no parent of the pressed component can answer as a PressLinks (another
        window). pressedOn: the component each press landed on, in any window
        of the application. Asked 30 times a second while there is one. */
    std::function<void (const std::vector<juce::Component*>& pressedOn,
                        std::vector<juce::Component*>& alsoShown)> linkedControls;

    /** The colour of what the other computer of a pair holds. This one's own
        presses are in the theme's text colour. */
    static inline const juce::Colour otherSeatColour { 0xFFFFB300 };

    /** What is pressed at the other computer of a pair, as controls of this
        window: boxed in the other seat's colour, and not to be pressed here
        while it lasts. Given whole each time; empty lets everything go. */
    void setHeldElsewhere (const std::vector<juce::Component*>& controls)
    {
        bool changed = false;

        for (auto& entry : shown)
            if (entry.held == Held::byOther
                && std::find (controls.begin(), controls.end(), entry.control.getComponent()) == controls.end())
            {
                release (entry);
                changed = true;
            }

        for (auto* control : controls)
        {
            if (! canBeBoxed (control))
                continue;

            const auto known = std::any_of (shown.begin(), shown.end(), [control] (const Entry& entry)
                                            { return entry.held == Held::byOther && entry.control == control; });

            if (! known)
            {
                Entry entry { control, juce::Desktop::getInstance().getMainMouseSource() };
                entry.held = Held::byOther;
                entry.otherSeat = true;
                entry.inUse = true;

                //  A value is still to be read while somebody else moves it.
                entry.dims = dynamic_cast<juce::TextEditor*> (control) == nullptr
                               && dynamic_cast<juce::Label*> (control) == nullptr;
                shown.push_back (entry);
                changed = true;
            }
        }

        if (changed)
        {
            refresh();

            if (! shown.empty())
                startTimerHz (30);
        }
    }

    /** The controls the other computer holds, as boxed here now. */
    std::vector<juce::Component*> heldElsewhereNow() const
    {
        std::vector<juce::Component*> held;

        for (auto& entry : shown)
            if (entry.held == Held::byOther && entry.control != nullptr)
                held.push_back (entry.control.getComponent());

        return held;
    }

    /** A press landed on a control the other computer holds, and went nowhere. */
    std::function<void()> onRefused;

    /** Over what the other seat holds, and nowhere else: a press there is this
        layer's. Not where something else lies over the held control (a help
        card opened across it): what is on top is asked of the window itself,
        with this layer standing aside for the asking. */
    bool hitTest (int x, int y) override
    {
        if (probing)
            return false;

        auto* window = getParentComponent();

        for (auto& entry : shown)
        {
            auto* control = entry.control.getComponent();

            if (entry.held != Held::byOther || control == nullptr || window == nullptr || ! entry.drawn.contains (x, y))
                continue;

            probing = true;
            auto* under = window->getComponentAt (window->getLocalPoint (this, juce::Point<int> (x, y)));
            probing = false;

            if (under == control || (under != nullptr && control->isParentOf (under)))
                return true;
        }

        return false;
    }

    void mouseDown (const juce::MouseEvent&) override
    {
        if (onRefused)
            onRefused();
    }

    //  The wheel over it changes nothing either, here or in what is under it.
    void mouseWheelMove (const juce::MouseEvent&, const juce::MouseWheelDetails&) override {}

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
        ended (juce::Desktop::getInstance().getMainMouseSource(), finger);
    }

    /** For the test: as if the wheel had turned over this component. Returns
        the control boxed for it, or nullptr. */
    juce::Component* wheelForTest (juce::Component* over)   { return wheelTurned (over); }

    /** What this computer says it holds to the other one of a pair: what is
        pressed, turned or moved, and a field while it is typed in - for eight
        seconds after its last change, not for as long as the caret is left in
        it: somebody who typed a name and walked away is not holding it. */
    std::vector<juce::Component*> heldForTheOtherSeat() const
    {
        const auto now = juce::Time::getMillisecondCounter();
        std::vector<juce::Component*> held;

        for (auto& entry : shown)
            if (entry.control != nullptr && ! entry.otherSeat
                && (entry.isHeld() || (entry.inUse && now - entry.activeMs < (juce::uint32) typingHeldMs))
                && std::find (held.begin(), held.end(), entry.control.getComponent()) == held.end())
                held.push_back (entry.control.getComponent());

        return held;
    }

    /** The controls boxed now, for the test. */
    std::vector<juce::Component*> boxedNow() const
    {
        std::vector<juce::Component*> boxed;

        //  This computer's own: what the other one holds is not said back to it.
        for (auto& entry : shown)
            if (entry.control != nullptr && entry.inUse && ! entry.otherSeat
                && std::find (boxed.begin(), boxed.end(), entry.control.getComponent()) == boxed.end())
                boxed.push_back (entry.control.getComponent());

        return boxed;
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
        const auto ownColour = ColorScheme::get().textPrimary;

        for (size_t i = 0; i < shown.size(); ++i)
        {
            const auto& entry = shown[i];
            const auto boxColour = entry.otherSeat ? otherSeatColour : ownColour;

            if (entry.drawn.isEmpty() || drawnEarlier (i))
                continue;

            // Dimmed while it is held, the box for as long as the control is in use
            const auto boxStrength = entry.inUse ? 1.0f : fading (entry.idleMs, now);
            const auto dimStrength = ! entry.dims ? 0.0f : (entry.isHeld() ? 1.0f : fading (entry.releasedMs, now));
            const auto area = entry.drawn.toFloat();
            auto* control = entry.control.getComponent();

            // The box goes round the control, outside its bounds, so that it
            // never covers a value; a label is often no taller than its text,
            // and gets a little air as well.
            const bool isText = dynamic_cast<juce::Label*> (control) != nullptr;
            const auto boxArea = area.expanded (line * 0.5f + (isText ? std::round (2.0f * scale) : 0.0f));

            if (control != nullptr && static_cast<bool> (control->getProperties().getWithDefault (roundControl, false)))
            {
                // The circle of the whole control, cut to what shows of it
                const auto whole = getLocalArea (control, control->getLocalBounds()).toFloat();
                const auto side = juce::jmin (whole.getWidth(), whole.getHeight());
                const auto circle = juce::Rectangle<float> (side, side).withCentre (whole.getCentre());

                juce::Graphics::ScopedSaveState saved (g);
                g.reduceClipRegion (entry.drawn.expanded (boxMargin));

                if (dimStrength > 0.0f)
                {
                    g.setColour (juce::Colours::black.withAlpha (dimAlpha * dimStrength));
                    g.fillEllipse (circle);
                }

                if (boxStrength > 0.0f)
                {
                    g.setColour (boxColour.withAlpha (boxAlpha * boxStrength));
                    g.drawEllipse (circle.expanded (line * 0.5f), line);
                }

                continue;
            }

            if (dimStrength > 0.0f)
            {
                g.setColour (juce::Colours::black.withAlpha (dimAlpha * dimStrength));
                g.fillRoundedRectangle (area, corner);
            }

            if (boxStrength > 0.0f)
            {
                g.setColour (boxColour.withAlpha (boxAlpha * boxStrength));
                g.drawRoundedRectangle (boxArea, corner, line);
            }
        }
    }

private:
    /** What keeps a box in its held look (dimmed). */
    enum class Held
    {
        no,         // let go: the box stays only while the control is in use (a list open, a field typed in)
        byPress,    // until its mouse or finger lets go
        byTest,     // until releaseForTest
        byWheel,    // until a little after the wheel's last turn
        byLink,     // while linkedControls names it
        byOther     // while the other computer of a pair holds it (setHeldElsewhere)
    };

    struct Entry
    {
        juce::Component::SafePointer<juce::Component> control;
        juce::MouseInputSource source;
        Held held = Held::no;
        int testFinger = -1;
        juce::uint32 untilMs = 0;       // byWheel
        bool named = false;             // byLink: named at the last asking
        bool dims = true;               // not a field whose value is to be read while it moves
        bool otherSeat = false;         // the other computer's: its colour, kept while it fades
        juce::uint32 activeMs = juce::Time::getMillisecondCounter();    // last held, or last typed in

        bool inUse = false;             // held, or its list is open, or it is being typed in
        juce::uint32 releasedMs = 0;    // when it stopped being held
        juce::uint32 idleMs = 0;        // when it stopped being in use
        juce::Rectangle<int> drawn;     // in this layer, cut to what shows of the control

        bool isHeld() const noexcept    { return held != Held::no; }
    };

    /** A press that lasts, wherever in the application it landed. */
    struct Down
    {
        juce::Component::SafePointer<juce::Component> on;
        juce::MouseInputSource source;
        int testFinger = -1;
    };

    struct Presses : juce::MouseListener
    {
        explicit Presses (PressLayer& l) : layer (l) {}
        void mouseDown (const juce::MouseEvent& e) override  { layer.began (e.eventComponent, e.source, -1); }
        void mouseUp (const juce::MouseEvent& e) override    { layer.ended (e.source, -1); }

        void mouseWheelMove (const juce::MouseEvent& e, const juce::MouseWheelDetails& wheel) override
        {
            if (! juce::exactlyEqual (wheel.deltaX, 0.0f) || ! juce::exactlyEqual (wheel.deltaY, 0.0f))
                layer.wheelTurned (e.eventComponent);
        }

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

    static bool isChangedByTheWheel (juce::Component& control)
    {
        if (static_cast<bool> (control.getProperties().getWithDefault (wheelChangesValue, false)))
            return true;

        if (auto* slider = dynamic_cast<juce::Slider*> (&control))
            return slider->isScrollWheelEnabled();

        return false;
    }

    /** The field being typed in, when it is this control or inside it. */
    static bool isBeingTypedIn (juce::Component& control)
    {
        auto* focused = juce::Component::getCurrentlyFocusedComponent();

        if (auto* field = dynamic_cast<juce::TextEditor*> (focused))
            return ! field->isReadOnly() && (focused == &control || control.isParentOf (focused));

        return false;
    }

    static bool isInUseOnceLetGo (juce::Component& control)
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

    bool isSameFinger (const juce::MouseInputSource& a, int testA, const juce::MouseInputSource& b, int testB) const
    {
        return testA == testB && (testA >= 0 || a == b);
    }

    void began (juce::Component* landedOn, juce::MouseInputSource source, int testFinger)
    {
        if (landedOn == nullptr)
            return;

        // One press per finger: a new one by the same finger replaces its last
        letGo (source, testFinger);
        downs.push_back ({ landedOn, source, testFinger });

        auto* window = getParentComponent();

        if (window != nullptr && window->isParentOf (landedOn))
        {
            auto* control = controlFor (landedOn);

            if (onPressSeen)
                onPressSeen (landedOn, control);

            if (control != nullptr)
            {
                Entry entry { control, source };
                entry.held = testFinger >= 0 ? Held::byTest : Held::byPress;
                entry.testFinger = testFinger;
                entry.inUse = true;
                shown.push_back (entry);
            }
        }

        // Even with nothing boxed: the press may move what other controls show
        refresh();
        startTimerHz (30);
    }

    void ended (juce::MouseInputSource source, int testFinger)
    {
        letGo (source, testFinger);
        refresh();
    }

    void letGo (const juce::MouseInputSource& source, int testFinger)
    {
        downs.erase (std::remove_if (downs.begin(), downs.end(), [&] (const Down& down)
                     {
                         return isSameFinger (down.source, down.testFinger, source, testFinger);
                     }),
                     downs.end());

        for (auto& entry : shown)
            if ((entry.held == Held::byPress || entry.held == Held::byTest)
                && isSameFinger (entry.source, entry.testFinger, source, testFinger))
                release (entry);
    }

    /** What the parents of this component say it changes. */
    static void askItsParents (juce::Component& pressed, int fingers, std::vector<juce::Component*>& controls)
    {
        for (auto* c = &pressed; c != nullptr; c = c->getParentComponent())
            if (auto* links = dynamic_cast<PressLinks*> (c))
                links->addControlsChangedBy (pressed, fingers, controls);
    }

    bool canBeBoxed (juce::Component* control) const
    {
        auto* window = getParentComponent();
        return control != nullptr && window != nullptr && window->isParentOf (control) && control->isEnabled();
    }

    juce::Component* wheelTurned (juce::Component* over)
    {
        if (over == nullptr)
            return nullptr;

        // The control under the pointer if the wheel changes it, and what its parents say the wheel changes
        auto* control = controlFor (over);

        if (control != nullptr && ! isChangedByTheWheel (*control))
            control = nullptr;

        std::vector<juce::Component*> linked;
        askItsParents (*over, 0, linked);

        const auto until = juce::Time::getMillisecondCounter() + (juce::uint32) wheelHoldMs;

        const auto hold = [this, until] (juce::Component* turned, bool dims)
        {
            for (auto& entry : shown)
            {
                if (entry.held == Held::byWheel && entry.control == turned)
                {
                    entry.untilMs = until;
                    return;
                }
            }

            Entry entry { turned, juce::Desktop::getInstance().getMainMouseSource() };
            entry.held = Held::byWheel;
            entry.untilMs = until;
            entry.dims = dims;
            entry.inUse = true;
            shown.push_back (entry);
        };

        if (control != nullptr)
            hold (control, true);

        for (auto* other : linked)
            if (canBeBoxed (other) && other != control)
                hold (other, false);

        if (control == nullptr && linked.empty())
            return nullptr;

        refresh();
        startTimerHz (30);
        return control != nullptr ? control : linked.front();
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

        auto* control = controlFor (field);

        if (control == nullptr)
            return;

        for (auto& entry : shown)
            if (entry.control == control)
                return;     // boxed already

        Entry entry { control, juce::Desktop::getInstance().getMainMouseSource() };
        entry.inUse = true;
        entry.releasedMs = juce::Time::getMillisecondCounter() - (juce::uint32) lingerMs;   // never dimmed
        shown.push_back (entry);

        refresh();
        startTimerHz (30);
    }

    static void release (Entry& entry)
    {
        if (entry.isHeld())
        {
            entry.held = Held::no;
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
            if (shown[i].control == shown[index].control && shown[i].otherSeat == shown[index].otherSeat
                && shown[i].isHeld() >= shown[index].isHeld())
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

    /** The controls that show what the presses now held are changing. */
    void askForLinkedControls()
    {
        for (auto& entry : shown)
            entry.named = false;

        if (! downs.empty())
        {
            std::vector<juce::Component*> pressedOn, alsoShown;

            for (auto& down : downs)
                if (down.on != nullptr)
                    pressedOn.push_back (down.on.getComponent());

            // Each pressed component once, with the number of fingers on it
            for (size_t i = 0; i < pressedOn.size(); ++i)
            {
                if (std::find (pressedOn.begin(), pressedOn.begin() + (std::ptrdiff_t) i, pressedOn[i]) == pressedOn.begin() + (std::ptrdiff_t) i)
                    askItsParents (*pressedOn[i], (int) std::count (pressedOn.begin(), pressedOn.end(), pressedOn[i]), alsoShown);
            }

            if (linkedControls)
                linkedControls (pressedOn, alsoShown);

            for (auto* control : alsoShown)
            {
                if (! canBeBoxed (control))
                    continue;

                bool known = false;

                for (auto& entry : shown)
                {
                    if (entry.held == Held::byLink && entry.control == control)
                    {
                        entry.named = true;
                        known = true;
                    }
                }

                if (! known)
                {
                    Entry entry { control, juce::Desktop::getInstance().getMainMouseSource() };
                    entry.held = Held::byLink;
                    entry.named = true;
                    entry.dims = false;
                    entry.inUse = true;
                    shown.push_back (entry);
                }
            }
        }

        for (auto& entry : shown)
            if (entry.held == Held::byLink && ! entry.named)
                release (entry);
    }

    void refresh()
    {
        const auto now = juce::Time::getMillisecondCounter();

        // A press whose release was never told (its component went away, the window lost it)
        downs.erase (std::remove_if (downs.begin(), downs.end(), [] (const Down& down)
                     {
                         return down.on == nullptr || (down.testFinger < 0 && ! down.source.isDragging());
                     }),
                     downs.end());

        askForLinkedControls();

        for (auto& entry : shown)
        {
            auto* control = entry.control.getComponent();

            if (control == nullptr
                || (entry.held == Held::byPress && ! entry.source.isDragging())
                || (entry.held == Held::byWheel && now >= entry.untilMs))
                release (entry);

            const bool typing = control != nullptr && isBeingTypedIn (*control);

            if (typing)
            {
                typingSeenMs = now;

                //  Typed in, as far as the other seat is told, while somebody types:
                //  its text also moves with a fade or a tracker, the caret in it
                if (auto* field = dynamic_cast<juce::TextEditor*> (juce::Component::getCurrentlyFocusedComponent()))
                    if (listenToField (field) || std::exchange (typedInField, false))
                        entry.activeMs = now;
            }

            if (entry.isHeld())
                entry.activeMs = now;

            const bool inUse = control != nullptr && (entry.isHeld() || isInUseOnceLetGo (*control));

            if (entry.inUse && ! inUse)
                entry.idleMs = now;

            entry.inUse = inUse;

            const auto place = control != nullptr ? placeOf (*control) : juce::Rectangle<int>();

            // Drawn again when it moved, and while the dimming or the box fades out
            const bool fadingOut = ! entry.inUse
                                || (! entry.isHeld() && now - entry.releasedMs <= (juce::uint32) lingerMs + 50u);

            if (place != entry.drawn || fadingOut)
            {
                repaint (entry.drawn.expanded (boxMargin));
                repaint (place.expanded (boxMargin));
                entry.drawn = place;
            }
        }

        shown.erase (std::remove_if (shown.begin(), shown.end(), [now] (const Entry& entry)
                     {
                         return entry.control == nullptr
                             || (! entry.inUse && now - entry.idleMs >= (juce::uint32) lingerMs);
                     }),
                     shown.end());

        setVisible (! shown.empty());

        if (shown.empty() && downs.empty())
            stopTimer();
    }

    void timerCallback() override { refresh(); }

    /** Hear what is typed in this field, and in no other. True for a new one. */
    bool listenToField (juce::TextEditor* field)
    {
        if (listenedField == field)
            return false;
        if (listenedField != nullptr)
            listenedField->removeListener (this);
        listenedField = field;
        typedInField = false;
        if (field != nullptr)
            field->addListener (this);
        return field != nullptr;
    }

    // Typed: a value shown from outside is set without telling
    void textEditorTextChanged (juce::TextEditor&) override { typedInField = true; }

    juce::Component::SafePointer<juce::TextEditor> listenedField;
    bool typedInField = false;

    static constexpr int lingerMs = 180;                // a click stays long enough to be seen
    static constexpr int wheelHoldMs = 500;             // after the wheel's last turn
    static constexpr int typingHeldMs = 8000;           // a field is the typist's that long after its last change
    static constexpr int typingFollowsWithinMs = 300;
    static constexpr int smallestSide = 8;
    static constexpr double largestShare = 0.08;        // of the window: larger is a surface
    static constexpr int boxMargin = 12;                // the box is drawn outside the control: repainted this far out
    static constexpr float dimAlpha = 0.28f;
    static constexpr float boxAlpha = 0.9f;

    Presses presses { *this };
    bool probing = false;       // hitTest is asking the window what lies under the pointer
    std::vector<Entry> shown;
    std::vector<Down> downs;
    juce::uint32 typingSeenMs = 0;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (PressLayer)
};
