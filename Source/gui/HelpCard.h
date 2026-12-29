#pragma once

#include <juce_gui_basics/juce_gui_basics.h>
#include "ColorScheme.h"
#include "WfsLookAndFeel.h"
#include "../Localization/LocalizationManager.h"

//==============================================================================
/**
 * Keeps a floating help card between the top and bottom of the area its
 * ancestors can actually show (in practice the window). Call sites size and
 * place cards from their ideal height without clamping, so a long text (or a
 * small window) used to push the card past an edge, where it was clipped.
 * The card remembers where and how tall it was asked to be, moves down if
 * its top is above the visible area, and shrinks to the visible height; its
 * body then scrolls.
 */
struct HelpCardFit
{
    /** Vertical span every ancestor shows, in the card's parent coordinates,
        inset by a margin so the border and shadow stay on screen. */
    static juce::Range<int> visibleSpan (const juce::Component& card)
    {
        constexpr int margin = 8;
        auto* parent = card.getParentComponent();
        if (parent == nullptr)
            return {};
        auto area = parent->getLocalBounds();
        for (auto* a = parent->getParentComponent(); a != nullptr; a = a->getParentComponent())
            area = area.getIntersection (parent->getLocalArea (a, a->getLocalBounds()));
        return { area.getY() + margin, juce::jmax (area.getY() + margin, area.getBottom() - margin) };
    }

    /** Call first thing in resized() and in moved(). Returns true when it
        changed the card's size (the nested resized() has then done the
        layout already). */
    bool onBoundsChanged (juce::Component& card)
    {
        // A bounds change we made, or a direct resized() call at the bounds
        // we fitted to, is not a new request: keep the one we remember.
        if (fitting)
            return false;
        if (card.getY() != fitted.getY() || card.getHeight() != fitted.getHeight())
            requested = { card.getY(), card.getY() + card.getHeight() };
        return refit (card);
    }

    /** Re-applies the limits, e.g. before showing. */
    bool refit (juce::Component& card)
    {
        if (fitting || requested.isEmpty())
            return false;
        const auto span = visibleSpan (card);
        if (span.getLength() < minimumHeight)
            return false; // parent not laid out yet: leave the card alone
        const int h = juce::jmin (requested.getLength(), span.getLength());
        const int y = juce::jlimit (span.getStart(), span.getEnd() - h, requested.getStart());
        if (y == card.getY() && h == card.getHeight())
            return false;
        const bool sizeChanged = h != card.getHeight();
        fitted = { card.getX(), y, card.getWidth(), h };
        const juce::ScopedValueSetter<bool> guard (fitting, true);
        card.setBounds (fitted);
        return sizeChanged;
    }

    static constexpr int minimumHeight = 80;
    juce::Range<int> requested;
    juce::Rectangle<int> fitted { 0, -1, 0, -1 };
    bool fitting = false;
};

//==============================================================================
/**
 * Reusable help card that displays a title, body text, and optional illustration.
 * Appears as a floating card with drop shadow, toggled by a HelpCardButton.
 */
class HelpCard : public juce::Component,
                 private ColorScheme::Manager::Listener
{
public:
    HelpCard()
    {
        setOpaque(false);
        setAlwaysOnTop(true);

        addAndMakeVisible(titleLabel);
        titleLabel.setJustificationType(juce::Justification::centredLeft);

        bodyLabel.setJustificationType(juce::Justification::topLeft);
        // The body scrolls when it does not fit (long text, small window);
        // the scrollbar only appears when needed.
        bodyViewport.setViewedComponent(&bodyLabel, false);
        bodyViewport.setScrollBarsShown(true, false);
        bodyViewport.setScrollOnDragMode(juce::Viewport::ScrollOnDragMode::nonHover);
        addAndMakeVisible(bodyViewport);

        updateColors();
        ColorScheme::Manager::getInstance().addListener(this);
    }

    ~HelpCard() override
    {
        ColorScheme::Manager::getInstance().removeListener(this);
        if (auto* p = getParentComponent())
            p->removeMouseListener(this);
    }

    void setContent(const juce::String& newTitle, const juce::String& newBody)
    {
        titleLabel.setText(newTitle, juce::dontSendNotification);
        bodyLabel.setText(newBody, juce::dontSendNotification);
        bodyViewport.setViewPosition(0, 0);
        if (! bodyViewport.getBounds().isEmpty())
            layoutBody(bodyViewport.getBounds());
    }

    /** Set a custom font scale multiplier (default 1.0) */
    void setFontScale(float scale) { fontScale = scale; updateColors(); }

    void setIllustration(const juce::Image& img)
    {
        illustration = img;
        repaint();
    }

    /** Calculate the ideal height for a given width, based on text content.
        Marked virtual so subclasses (e.g. MCPHelpCard) can extend the
        calculation for additional content like code blocks. */
    virtual int getIdealHeight(int width) const
    {
        float scale = WfsLookAndFeel::uiScale;
        int padding = 28; // 14px each side
        int titleH = (int)(34 * scale * fontScale);
        int textWidth = width - padding;

        // Illustration height
        int illustrationH = 0;
        if (illustration.isValid())
        {
            float aspect = (float)illustration.getWidth() / (float)illustration.getHeight();
            illustrationH = (int)((float)textWidth / aspect) + 10;
        }

        // Estimate body height from text wrapping
        auto bodyText = bodyLabel.getText();
        auto bodyFont = juce::Font(juce::FontOptions().withHeight(juce::jmax(15.0f, 19.0f * scale * fontScale)));
        float lineH = bodyFont.getHeight() * 1.4f;

        juce::GlyphArrangement glyphs;
        glyphs.addJustifiedText(bodyFont, bodyText, 0.0f, 0.0f, (float)textWidth, juce::Justification::left);
        int numLines = glyphs.getNumGlyphs() > 0
            ? (int)((glyphs.getBoundingBox(glyphs.getNumGlyphs() - 1, 1, true).getBottom()) / lineH) + 1
            : 1;
        int bodyHeight = juce::jmax((int)(30 * scale), (int)(numLines * lineH + lineH));

        return padding + titleH + 8 + illustrationH + bodyHeight + padding / 2;
    }

    /** Show the card and register click-outside listener on parent. */
    void show()
    {
        fit.refit(*this);
        bodyViewport.setViewPosition(0, 0);
        setVisible(true);
        toFront(false);
        if (auto* p = getParentComponent())
            p->addMouseListener(this, true);
    }

    /** Hide the card and unregister click-outside listener. */
    void hide()
    {
        if (!isVisible()) return;
        setVisible(false);
        if (auto* p = getParentComponent())
            p->removeMouseListener(this);
        if (onDismissed) onDismissed();
    }

    /** The button that toggles this card, set so we can ignore clicks on it. */
    void setToggleButton(juce::Component* btn) { toggleButton = btn; }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();

        // Shadow
        juce::DropShadow shadow(juce::Colours::black.withAlpha(0.35f), 10, {0, 3});
        shadow.drawForRectangle(g, getLocalBounds());

        // Background
        g.setColour(ColorScheme::get().surfaceCard);
        g.fillRoundedRectangle(bounds, 8.0f);

        // Border
        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 8.0f, 1.0f);

        // Illustration (if any)
        if (illustration.isValid())
        {
            auto area = getLocalBounds().reduced(14);
            area.removeFromTop((int)(28 * WfsLookAndFeel::uiScale) + 8); // skip title
            float aspect = (float)illustration.getWidth() / (float)illustration.getHeight();
            int imgH = (int)((float)area.getWidth() / aspect);
            g.drawImage(illustration, area.removeFromTop(imgH).toFloat(),
                        juce::RectanglePlacement::centred);
        }
    }

    void resized() override
    {
        if (fit.onBoundsChanged(*this)) return;
        layoutHeader (getLocalBounds().reduced(14));
    }

    void moved() override { fit.onBoundsChanged(*this); }

protected:
    /** Lays out title + illustration into `area` and writes the remainder
        to `bodyLabel`. Subclasses can override `resized()` to reserve a
        bottom strip first, then call this with the reduced area. */
    void layoutHeader (juce::Rectangle<int> area)
    {
        float scale = WfsLookAndFeel::uiScale;

        int titleH = (int)(34 * scale);
        titleLabel.setBounds(area.removeFromTop(titleH));
        area.removeFromTop(8);

        // Skip illustration space
        if (illustration.isValid())
        {
            float aspect = (float)illustration.getWidth() / (float)illustration.getHeight();
            int imgH = (int)((float)area.getWidth() / aspect);
            area.removeFromTop(imgH + 10);
        }

        layoutBody(area);
    }

    /** Puts the body viewport in `area` and sizes the label to its whole
        text, so the viewport scrolls instead of the label squashing it. */
    void layoutBody (juce::Rectangle<int> area)
    {
        bodyViewport.setBounds(area);

        const auto font = bodyLabel.getFont();
        const auto border = bodyLabel.getBorderSize();
        const auto text = bodyLabel.getText();
        auto neededHeight = [&](int w)
        {
            juce::GlyphArrangement glyphs;
            glyphs.addJustifiedText(font, text, 0.0f, 0.0f,
                                    (float)juce::jmax(1, w - border.getLeftAndRight()),
                                    juce::Justification::left);
            const float bottom = glyphs.getNumGlyphs() > 0
                ? glyphs.getBoundingBox(0, -1, true).getBottom() : 0.0f;
            // One spare line so Label's fitted text never squashes the body
            return (int)std::ceil(bottom + font.getHeight()) + border.getTopAndBottom();
        };

        int w = area.getWidth();
        int h = neededHeight(w);
        if (h > area.getHeight())
        {
            w -= bodyViewport.getScrollBarThickness();
            h = neededHeight(w);
        }
        bodyLabel.setSize(juce::jmax(0, w), juce::jmax(area.getHeight(), h));
    }

public:

    // The card floats over a tab (the Map zooms on the wheel). Whatever wheel
    // or pinch reaches the card itself - the viewport at either end of its
    // text, a body that fits, the title - stops here: the default would pass
    // it on to the parent underneath. The listener copies from the parent
    // (eventComponent != this) are ignored the same way, which is a no-op.
    void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override {}
    void mouseMagnify(const juce::MouseEvent&, float) override {}

    void mouseUp(const juce::MouseEvent& e) override
    {
        // Dismiss when clicking outside the card (but not on the toggle button)
        if (!isVisible()) return;

        auto clickPos = e.getEventRelativeTo(this).getPosition();
        if (!getLocalBounds().contains(clickPos))
        {
            // Check if the click is on the toggle button — if so, let the button handle it
            if (toggleButton != nullptr)
            {
                auto btnClick = e.getEventRelativeTo(toggleButton).getPosition();
                if (toggleButton->getLocalBounds().contains(btnClick))
                    return;
            }
            hide();
        }
    }

    std::function<void()> onDismissed;

protected:
    float fontScale = 1.0f;
    juce::Label titleLabel;
    juce::Label bodyLabel;
    juce::Viewport bodyViewport;
    HelpCardFit fit;
    juce::Image illustration;
    juce::Component* toggleButton = nullptr;

    void colorSchemeChanged() override
    {
        updateColors();
        repaint();
    }

    virtual void updateColors()
    {
        auto& palette = ColorScheme::get();
        float scale = WfsLookAndFeel::uiScale;

        titleLabel.setColour(juce::Label::textColourId, palette.textPrimary);
        titleLabel.setFont(juce::FontOptions().withHeight(juce::jmax(16.0f, 22.0f * scale * fontScale)).withStyle("Bold"));

        bodyLabel.setColour(juce::Label::textColourId, palette.textSecondary);
        bodyLabel.setFont(juce::FontOptions().withHeight(juce::jmax(15.0f, 19.0f * scale * fontScale)));
        if (! bodyViewport.getBounds().isEmpty())
            layoutBody(bodyViewport.getBounds());
    }

private:
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HelpCard)
};

//==============================================================================
/**
 * MCP-specific help card: regular HelpCard plus a read-only monospaced
 * code block and a Copy button anchored to the bottom. Used for the
 * "Open AI History" / MCP server help card on the Network tab where we
 * want to show the JSON snippet operators paste into their AI client's
 * config file. Other help cards stay as plain HelpCard.
 */
class MCPHelpCard : public HelpCard
{
public:
    MCPHelpCard()
    {
        codeEditor.setMultiLine(true, true);
        codeEditor.setReadOnly(true);
        codeEditor.setScrollbarsShown(true);
        codeEditor.setCaretVisible(false);
        addChildComponent(codeEditor);  // hidden until setCodeBlock is called

        copyButton.onClick = [this] { if (onCopyClicked) onCopyClicked(); };
        addChildComponent(copyButton);

        updateColors();
    }

    /** Read-only code block + Copy button shown below the body. Pass an
        empty string to hide. The Copy button calls `onCopyClicked` — the
        host wires that callback to whatever clipboard write makes sense
        (the JSON snippet may differ from the displayed code if runtime
        substitution is needed). */
    void setCodeBlock(const juce::String& codeText,
                      const juce::String& copyButtonLabel = "Copy")
    {
        const bool hasCode = codeText.isNotEmpty();
        codeEditor.setText(codeText, juce::dontSendNotification);
        codeEditor.setVisible(hasCode);
        copyButton.setVisible(hasCode);
        copyButton.setButtonText(copyButtonLabel);
        updateColors();
        resized();
    }

    /** Fired when the Copy button is clicked. Wired by the host. */
    std::function<void()> onCopyClicked;

    int getIdealHeight(int width) const override
    {
        if (! codeEditor.isVisible())
            return HelpCard::getIdealHeight(width);

        // Tighter packing than the base class: the base adds a `+lineH`
        // buffer inside bodyHeight and a `+padding/2` tail for breathing,
        // which become wasted vertical space when a code block follows.
        // We compute body height from glyphs directly (no buffer line) and
        // place the code block right below with a small explicit gap.
        float scale = WfsLookAndFeel::uiScale;
        const int padding = 28;
        int titleH = (int)(34 * scale * fontScale);
        int textWidth = width - padding;

        auto bodyFont = juce::Font(juce::FontOptions().withHeight(juce::jmax(15.0f, 19.0f * scale * fontScale)));
        float lineH = bodyFont.getHeight() * 1.4f;

        juce::GlyphArrangement glyphs;
        glyphs.addJustifiedText(bodyFont, bodyLabel.getText(), 0.0f, 0.0f,
                                (float)textWidth, juce::Justification::left);
        int numLines = glyphs.getNumGlyphs() > 0
            ? (int)((glyphs.getBoundingBox(glyphs.getNumGlyphs() - 1, 1, true).getBottom()) / lineH) + 1
            : 1;
        int bodyTextH = juce::jmax((int)(30 * scale), (int)(numLines * lineH));

        auto codeFont = juce::Font(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(),
                                                     juce::jmax(12.0f, 13.0f * scale), juce::Font::plain));
        // 1.1 multiplier matches JUCE TextEditor's line spacing closely
        // (it renders at ~font height per line, not 1.25× as we used to
        // allocate). The +6 buffer covers JUCE's internal top indent /
        // bottom border without leaving a visible empty line.
        float codeLineH = codeFont.getHeight() * 1.1f;
        int codeLines = juce::jmin(14, juce::jmax(3, juce::StringArray::fromLines(codeEditor.getText()).size()));
        int codeAreaH = (int)(codeLines * codeLineH) + 6;

        const int bodyToCodeGap = (int)(10 * scale);
        return padding + titleH + 8 + bodyTextH + bodyToCodeGap + codeAreaH;
    }

    void resized() override
    {
        if (fit.onBoundsChanged(*this)) return;
        auto area = getLocalBounds().reduced(14);
        if (codeEditor.isVisible())
        {
            float scale = WfsLookAndFeel::uiScale;
            int copyButtonH = (int)(28 * scale);
            int copyButtonW = (int)(110 * scale);

            auto codeFont = juce::Font(juce::FontOptions(juce::Font::getDefaultMonospacedFontName(),
                                                         juce::jmax(12.0f, 13.0f * scale), juce::Font::plain));
            float codeLineH = codeFont.getHeight() * 1.1f;
            int codeLines = juce::jmin(14, juce::jmax(3, juce::StringArray::fromLines(codeEditor.getText()).size()));
            int codeAreaH = (int)(codeLines * codeLineH) + 6;
            codeAreaH = juce::jmin(codeAreaH, area.getHeight() - 30);

            auto codeArea = area.removeFromBottom(codeAreaH);
            codeEditor.setBounds(codeArea);

            const int topInset   = (int)(6 * scale);
            const int rightInset = (int)(8 * scale);
            copyButton.setBounds(codeArea.getRight() - rightInset - copyButtonW,
                                 codeArea.getY() + topInset,
                                 copyButtonW,
                                 copyButtonH);
        }
        layoutHeader(area);
    }

protected:
    void updateColors() override
    {
        HelpCard::updateColors();

        auto& palette = ColorScheme::get();
        float scale = WfsLookAndFeel::uiScale;

        codeEditor.setColour(juce::TextEditor::backgroundColourId, palette.background.darker(0.3f));
        codeEditor.setColour(juce::TextEditor::textColourId,       palette.textPrimary);
        codeEditor.setColour(juce::TextEditor::outlineColourId,    palette.buttonBorder);
        codeEditor.setColour(juce::TextEditor::focusedOutlineColourId, palette.buttonBorder);
        codeEditor.applyFontToAllText(juce::Font(juce::FontOptions(
            juce::Font::getDefaultMonospacedFontName(),
            juce::jmax(12.0f, 13.0f * scale), juce::Font::plain)));

        copyButton.setColour(juce::TextButton::buttonColourId, palette.buttonNormal);
        copyButton.setColour(juce::TextButton::textColourOffId, palette.textPrimary);
    }

private:
    juce::TextEditor codeEditor;
    juce::TextButton copyButton { "Copy" };

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MCPHelpCard)
};

//==============================================================================
/**
 * Scrollable help card for long content. Title stays fixed at top,
 * body text scrolls in a viewport. Same toggle/dismiss pattern as HelpCard.
 */
class ScrollableHelpCard : public juce::Component,
                            private ColorScheme::Manager::Listener
{
public:
    ScrollableHelpCard()
    {
        setOpaque(false);
        setAlwaysOnTop(true);

        addAndMakeVisible(titleLabel);
        titleLabel.setJustificationType(juce::Justification::centredLeft);

        viewport.setViewedComponent(&bodyContent, false);
        viewport.setScrollBarsShown(true, false);
        viewport.setScrollOnDragMode(juce::Viewport::ScrollOnDragMode::nonHover);
        addAndMakeVisible(viewport);

        updateColors();
        ColorScheme::Manager::getInstance().addListener(this);
    }

    ~ScrollableHelpCard() override
    {
        ColorScheme::Manager::getInstance().removeListener(this);
        if (auto* p = getParentComponent())
            p->removeMouseListener(this);
    }

    void setContent(const juce::String& newTitle, const juce::String& newBody)
    {
        title = newTitle;
        body = newBody;
        titleLabel.setText(newTitle, juce::dontSendNotification);
        bodyContent.bodyText = newBody;
        // Simple mode: single text section
        bodyContent.sections.clear();
        bodyContent.sections.push_back({ newBody, nullptr, 0 });
    }

    /** Add a text section */
    void addTextSection(const juce::String& text)
    {
        bodyContent.sections.push_back({ text, nullptr, 0 });
    }

    /** Add an illustration section with a custom draw callback and fixed height */
    void addIllustration(int height, std::function<void(juce::Graphics&, juce::Rectangle<int>)> drawFunc)
    {
        bodyContent.sections.push_back({ {}, std::move(drawFunc), height });
    }

    /** Hide the scrollbar (for cards that fit without scrolling) */
    void setScrollBarVisible(bool visible)
    {
        viewport.setScrollBarsShown(visible, false);
    }

    /** Height this card needs to show every section without scrolling at the
        given card width — text metrics vary with font engine and uiScale, so
        size cards from this rather than a fixed ratio, clamped to the space
        available at the call site. Mirrors the layout maths in resized(). */
    int getPreferredHeight(int cardWidth) const
    {
        float scale = WfsLookAndFeel::uiScale;
        int titleH = (int)(34 * scale);
        int contentW = cardWidth - 28 - 14; // reduced(14) each side + scrollbar gutter
        return 28 + titleH + 8 + bodyContent.calculateHeight(contentW);
    }

    /** Clear all sections (for building content incrementally) */
    void clearSections()
    {
        bodyContent.sections.clear();
    }

    void setToggleButton(juce::Component* btn) { toggleButton = btn; }

    void show()
    {
        fit.refit(*this);
        viewport.setViewPosition(0, 0);
        setVisible(true);
        toFront(false);
        if (auto* p = getParentComponent())
            p->addMouseListener(this, true);
    }

    void hide()
    {
        if (!isVisible()) return;
        setVisible(false);
        if (auto* p = getParentComponent())
            p->removeMouseListener(this);
        if (onDismissed) onDismissed();
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat();

        juce::DropShadow shadow(juce::Colours::black.withAlpha(0.35f), 10, {0, 3});
        shadow.drawForRectangle(g, getLocalBounds());

        g.setColour(ColorScheme::get().surfaceCard);
        g.fillRoundedRectangle(bounds, 8.0f);

        g.setColour(ColorScheme::get().buttonBorder);
        g.drawRoundedRectangle(bounds, 8.0f, 1.0f);
    }

    void resized() override
    {
        if (fit.onBoundsChanged(*this)) return;
        auto area = getLocalBounds().reduced(14);
        float scale = WfsLookAndFeel::uiScale;

        int titleH = (int)(34 * scale);
        titleLabel.setBounds(area.removeFromTop(titleH));
        area.removeFromTop(8);

        viewport.setBounds(area);

        // Size body content to fit all sections
        int contentW = area.getWidth() - 14; // scrollbar width
        int bodyHeight = bodyContent.sections.empty()
            ? bodyContent.calculateHeight(contentW) // fallback if no sections set
            : bodyContent.calculateHeight(contentW);
        bodyContent.setSize(contentW, bodyHeight);
    }

    // Same as HelpCard: no wheel or pinch leaks through to the tab underneath.
    void mouseWheelMove(const juce::MouseEvent&, const juce::MouseWheelDetails&) override {}
    void mouseMagnify(const juce::MouseEvent&, float) override {}

    void mouseUp(const juce::MouseEvent& e) override
    {
        if (!isVisible()) return;
        auto clickPos = e.getEventRelativeTo(this).getPosition();
        if (!getLocalBounds().contains(clickPos))
        {
            if (toggleButton != nullptr)
            {
                auto btnClick = e.getEventRelativeTo(toggleButton).getPosition();
                if (toggleButton->getLocalBounds().contains(btnClick))
                    return;
            }
            hide();
        }
    }

    void moved() override { fit.onBoundsChanged(*this); }

    std::function<void()> onDismissed;

private:
    HelpCardFit fit;
    juce::String title, body;
    juce::Label titleLabel;
    juce::Component* toggleButton = nullptr;

    /** A section is either text or an illustration callback */
    struct Section
    {
        juce::String text;                                           // non-empty for text sections
        std::function<void(juce::Graphics&, juce::Rectangle<int>)> drawIllustration; // for illustrations
        int illustrationHeight = 0;                                  // pixel height for illustration sections
    };

    class BodyComponent : public juce::Component
    {
    public:
        /** Parse lightweight *emphasis* markup: text between single asterisks
            is rendered bold in the primary text colour (used to highlight key
            names in the Keyboard Shortcuts card). Text without asterisks
            renders exactly as before. */
        static juce::AttributedString buildAttributedText(const juce::String& text,
                                                          const juce::Font& normalFont)
        {
            auto& palette = ColorScheme::get();
            const auto boldFont = normalFont.boldened();

            juce::AttributedString as;
            as.setJustification(juce::Justification::topLeft);
            as.setLineSpacing(normalFont.getHeight() * 0.4f);

            juce::String rest = text;
            bool isBold = false;
            for (int idx = rest.indexOfChar('*'); idx >= 0; idx = rest.indexOfChar('*'))
            {
                auto segment = rest.substring(0, idx);
                if (segment.isNotEmpty())
                    as.append(segment, isBold ? boldFont : normalFont,
                              isBold ? palette.textPrimary : palette.textSecondary);
                rest = rest.substring(idx + 1);
                isBold = ! isBold;
            }
            if (rest.isNotEmpty())
                as.append(rest, isBold ? boldFont : normalFont,
                          isBold ? palette.textPrimary : palette.textSecondary);
            return as;
        }

        void paint(juce::Graphics& g) override
        {
            float scale = WfsLookAndFeel::uiScale;
            auto font = juce::Font(juce::FontOptions().withHeight(juce::jmax(15.0f, 19.0f * scale)));
            float lineH = font.getHeight() * 1.4f;
            int w = getWidth();
            int y = 0;

            for (auto& section : sections)
            {
                if (section.drawIllustration)
                {
                    // Draw illustration
                    section.drawIllustration(g, { 0, y, w, section.illustrationHeight });
                    y += section.illustrationHeight;
                }
                else
                {
                    auto as = buildAttributedText(section.text, font);
                    juce::TextLayout layout;
                    layout.createLayout(as, (float)w);
                    layout.draw(g, juce::Rectangle<float>(0.0f, (float)y, (float)w, layout.getHeight()));
                    y += (int)std::ceil(layout.getHeight() + lineH * 0.5f);
                }
            }
        }

        int calculateHeight(int width) const
        {
            float scale = WfsLookAndFeel::uiScale;
            auto font = juce::Font(juce::FontOptions().withHeight(juce::jmax(15.0f, 19.0f * scale)));
            float lineH = font.getHeight() * 1.4f;
            int totalH = 0;

            for (auto& section : sections)
            {
                if (section.drawIllustration)
                {
                    totalH += section.illustrationHeight;
                }
                else
                {
                    auto as = buildAttributedText(section.text, font);
                    juce::TextLayout layout;
                    layout.createLayout(as, (float)width);
                    totalH += (int)std::ceil(layout.getHeight() + lineH * 0.5f);
                }
            }
            return totalH + (int)lineH;
        }

        std::vector<Section> sections;
        juce::String bodyText; // kept for simple text-only mode
    };

    BodyComponent bodyContent;
    juce::Viewport viewport;

    void colorSchemeChanged() override
    {
        auto& palette = ColorScheme::get();
        float scale = WfsLookAndFeel::uiScale;
        titleLabel.setColour(juce::Label::textColourId, palette.textPrimary);
        titleLabel.setFont(juce::FontOptions().withHeight(juce::jmax(16.0f, 24.0f * scale)).withStyle("Bold"));
        repaint();
        bodyContent.repaint();
    }

    void updateColors() { colorSchemeChanged(); }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(ScrollableHelpCard)
};

//==============================================================================
/**
 * Small round "?" button that toggles a HelpCard's visibility.
 * Subdued appearance that brightens on hover and when active.
 */
class HelpCardButton : public juce::Component,
                       private ColorScheme::Manager::Listener
{
public:
    HelpCardButton()
    {
        getProperties().set ("roundControl", true);   // the press layer draws its box as a circle
        setOpaque(false);
        setWantsKeyboardFocus(true);
        setMouseClickGrabsKeyboardFocus(true);
        ColorScheme::Manager::getInstance().addListener(this);
    }

    ~HelpCardButton() override
    {
        ColorScheme::Manager::getInstance().removeListener(this);
    }

    void setCard(HelpCard* card)
    {
        associatedCard = card;
        scrollableCard = nullptr;
        if (card != nullptr)
        {
            card->setToggleButton(this);
            card->onDismissed = [this]() { isActive = false; repaint(); };
        }
    }

    void setCard(ScrollableHelpCard* card)
    {
        scrollableCard = card;
        associatedCard = nullptr;
        if (card != nullptr)
        {
            card->setToggleButton(this);
            card->onDismissed = [this]() { isActive = false; repaint(); };
        }
    }

    void paint(juce::Graphics& g) override
    {
        auto bounds = getLocalBounds().toFloat().reduced(1.0f);
        auto& palette = ColorScheme::get();

        // Circle fill — solid contrasting background
        if (isActive)
            g.setColour(palette.accentBlue.withAlpha(0.3f));
        else if (isHovered)
            g.setColour(palette.surfaceCard.brighter(0.15f));
        else
            g.setColour(palette.surfaceCard);
        g.fillEllipse(bounds);

        // Circle border — visible even at idle
        auto borderColour = isActive ? palette.accentBlue : palette.textSecondary;
        g.setColour(borderColour.withAlpha(isActive ? 1.0f : (isHovered ? 0.8f : 0.6f)));
        g.drawEllipse(bounds, 1.5f);

        // "?" glyph — readable at idle
        float fontSize = bounds.getHeight() * 0.6f;
        g.setColour(borderColour.withAlpha(isActive ? 1.0f : (isHovered ? 0.9f : 0.75f)));
        g.setFont(juce::FontOptions().withHeight(fontSize).withStyle("Bold"));
        g.drawText("?", bounds.toNearestInt(), juce::Justification::centred);
    }

    void mouseEnter(const juce::MouseEvent&) override  { isHovered = true;  repaint(); }
    void mouseExit(const juce::MouseEvent&) override   { isHovered = false; repaint(); }

    void mouseDown(const juce::MouseEvent&) override
    {
        // Grab focus away from any text editor to prevent focus stealing
        grabKeyboardFocus();
    }

    void mouseUp(const juce::MouseEvent& e) override
    {
        if (!e.mouseWasClicked() || !getLocalBounds().contains(e.getPosition()))
            return;

        if (associatedCard == nullptr && scrollableCard == nullptr) return;

        isActive = !isActive;
        if (associatedCard != nullptr)
        {
            if (isActive) associatedCard->show(); else associatedCard->hide();
        }
        else if (scrollableCard != nullptr)
        {
            if (isActive) scrollableCard->show(); else scrollableCard->hide();
        }
        repaint();
    }

    /** Dismiss the card programmatically (e.g. when leaving a tab). */
    void dismiss()
    {
        if (isActive)
        {
            if (associatedCard != nullptr) associatedCard->hide();
            if (scrollableCard != nullptr) scrollableCard->hide();
            isActive = false;
            repaint();
        }
    }

    /** Activate the card programmatically (e.g. from H key cycling). */
    void activate()
    {
        if (!isActive)
        {
            isActive = true;
            if (associatedCard != nullptr) associatedCard->show();
            else if (scrollableCard != nullptr) scrollableCard->show();
            repaint();
        }
    }

    /** Check if the card is currently active/visible. */
    bool getIsActive() const { return isActive; }

    void visibilityChanged() override
    {
        // Auto-dismiss when the button becomes invisible (tab switch)
        if (!isVisible())
            dismiss();
    }

    void parentHierarchyChanged() override
    {
        // Also dismiss when parent hierarchy changes (main tab switch)
        if (!isShowing())
            dismiss();
    }

private:
    HelpCard* associatedCard = nullptr;
    ScrollableHelpCard* scrollableCard = nullptr;
    bool isActive = false;
    bool isHovered = false;

    void colorSchemeChanged() override { repaint(); }

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(HelpCardButton)
};

//==============================================================================
/**
 * Interface for components that provide help cards accessible via H key cycling.
 * Implement in tabs/windows to return the help buttons relevant to the current view.
 */
class HelpCardProvider
{
public:
    virtual ~HelpCardProvider() = default;
    virtual std::vector<HelpCardButton*> getVisibleHelpButtons() = 0;
};
