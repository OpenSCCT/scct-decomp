// edit_box.h -- the content the player types a text into
//
// The content type has the name of the library's own name table. Other names are invented.
#ifndef CAMPAIGN_MAGMA_EDIT_BOX_H
#define CAMPAIGN_MAGMA_EDIT_BOX_H

#include "children.h"
#include "contents.h"
#include "text.h"
#include "text_cursor.h"

namespace magma {

// Vtable at VA 0x1113a8c0.
class EditBox : public Content {
public:
    DECLARE_MAGMA_POOL(EditBox)

    // Decides whether a typed character is taken.
    typedef bool (*Filter)(const KeyEvent &event);

    EditBox();
    virtual void Accept(Visitor &visitor) { visitor.VisitEditBox(*this); }
    virtual void Draw();
    virtual int GetType() const { return CONTENT_EditBox; }
    virtual Region &GetBounds(Region &bounds);
    virtual void Tick(int milliseconds, int elapsed);
    virtual bool OnKeyDown(Widget &widget, const KeyEvent &event);
    virtual bool OnKeyUp(Widget &widget, const KeyEvent &event);
    virtual bool OnMouseDown(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseUp(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseMove(Widget &widget, const MouseEvent &event);
    virtual bool OnMouseEnter(Widget &widget);
    virtual bool OnMouseLeave(Widget &widget);
    virtual void OnStateChanged(Widget &widget);

    bool IsMasked() const { return maskCharacter != 0; }

    AreaLink &GetBackground() { return background; }
    AreaLink &GetCaret() { return caret; }
    void SetLimit(unsigned short value) { limit = value; }

    // The first text of the background area shows what is typed.
    Child *FindLabel() const;
    // Gives the cursor the size and the font of the label.
    void UpdateCursor();
    void PlaceCaret(Widget &widget, const Point &point);
    void UpdateMask();
    // Shows one character in the place of every typed one. Zero shows the text itself.
    void SetMask(wchar_t character);
    void SetText(const WideString &value);
    void BeginEdit();
    void EndEdit(bool restore);

    PositionKeyframe key;
    TextCursor cursor;
    int time;
    bool playing;
    AreaLink background;
    AreaLink caret;
    WideString text;
    WideString savedText;
    WideString maskedText;
    WideString *shownText;
    unsigned short limit;
    wchar_t maskCharacter;
    bool editing;
    bool uppercase;
    bool endsWhenFull;
    Filter filter;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_EDIT_BOX_H
