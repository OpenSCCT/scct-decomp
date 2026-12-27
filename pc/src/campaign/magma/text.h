// text.h -- the text content of an area
//
// The content types and the alignments have the names of the library's own name tables. Other names
// are invented.
#ifndef CAMPAIGN_MAGMA_TEXT_H
#define CAMPAIGN_MAGMA_TEXT_H

#include "children.h"
#include "contents.h"
#include "fonts.h"

namespace magma {

// The library's name table for the alignment of a text, in its order.
enum Alignment {
    ALIGN_Left,
    ALIGN_Center,
    ALIGN_Right,
    ALIGN_Justify
};

// A content that a slider scrolls. Vtable at VA 0x1113a7a8.
class Scrollable {
public:
    virtual Id GetSliderId() const = 0;
    virtual void SetSliderId(Id id) = 0;
    virtual Child *GetSlider() const = 0;
    virtual void SetSlider(Child *child) = 0;
    virtual void SetScrollPosition(short position) = 0;
    virtual void ResetScrollRange() = 0;
};

// Hears where the lines of a text are drawn.
class TextObserver {
public:
    virtual void BeginText(const TextStyle &style, bool restart) = 0;
    virtual void BeginLink(const TextStyle &style, bool restart) = 0;
    virtual void EndLink(const TextStyle &style, bool restart) = 0;
};

// Vtables at VA 0x1113b5b8 and 0x1113b59c.
class Text : public Content, public Scrollable {
public:
    DECLARE_MAGMA_POOL(Text)

    Text();
    virtual ~Text() {}
    virtual void Accept(Visitor &visitor);
    virtual void Draw();
    virtual int GetType() const { return CONTENT_Text; }
    virtual Region &GetBounds(Region &bounds);

    virtual Id GetSliderId() const { return sliderId; }
    virtual void SetSliderId(Id id) { sliderId = id; }
    virtual Child *GetSlider() const { return slider; }
    virtual void SetSlider(Child *child);
    virtual void SetScrollPosition(short position);
    virtual void ResetScrollRange();

    int GetAlignment() const { return alignment; }
    Font *GetFont() const { return font; }
    void SetFont(Font *value) { font = value; }
    void SetAlignment(int value) { alignment = value; }
    void SetBold(bool value) { bold = value; }
    void SetUnderlined(bool value) { underlined = value; }
    void SetItalics(bool value) { italics = value; }
    void SetWrapping(bool value) { wrapping = value; }
    void SetClipping(bool value) { clipping = value; }
    void SetEllipsis(bool value) { ellipsis = value; }
    void SetAutoSized(bool value) { autoSized = value; }
    void SetText(const WideString &value)
    {
        text = value;
        if (slider)
            ResetScrollRange();
    }
    void SetText(const wchar_t *value)
    {
        text = value;
        if (slider)
            ResetScrollRange();
    }
    void SetObserver(TextObserver *value);
    void ClearObserver();
    TextKeyframe *GetKeyframe() const { return static_cast<TextKeyframe *>(keyframe); }

    // Stops following a slider.
    void LeaveSlider(Child *child);

    // How much larger than its own size the font is drawn, and the space between two characters.
    float GetScale() const;
    float GetSpacing() const;
    // How far one line starts from the left of the text.
    int GetIndent(const wchar_t *line) const;
    int GetLineHeight() const;
    void Measure(Region &bounds) const;
    int CountLines(const WideString &string) const;
    // What each space of a justified line is widened by.
    float GetSpaceWidth(const WideString &string, int index);
    // Breaks the lines that are wider than the text and gives their number.
    int Wrap(WideString &string) const;
    // Ends a text that does not fit on one line with an ellipsis.
    int Shorten(WideString &string) const;

    TextKeyframe key;
    Font *font;
    TextObserver *observer;
    Id sliderId;
    Child *slider;
    WideString text;
    int alignment : 3;
    bool bold : 1;
    bool underlined : 1;
    bool italics : 1;
    bool wrapping : 1;
    bool clipping : 1;
    bool ellipsis : 1;
    bool autoSized : 1;
    bool drewLastLine : 1;
    bool overflowed : 1;
    bool hasLinks : 1;
};

// The number of characters in one line of a text. Every control character ends a line.
int GetLineLength(const wchar_t *text, int line);

} // namespace magma

#endif // CAMPAIGN_MAGMA_TEXT_H
