// text_cursor.h -- the part of an edited text that its box shows, and where the caret stands in it
//
// The names are invented.
#ifndef CAMPAIGN_MAGMA_TEXT_CURSOR_H
#define CAMPAIGN_MAGMA_TEXT_CURSOR_H

#include "allocator.h"
#include "fonts.h"

namespace magma {

// Vtable at VA 0x1113b8a0.
class TextCursor {
public:
    TextCursor();
    virtual ~TextCursor() {}

    // The caret's place after the first shown character.
    void SetOffset(unsigned short offset);
    unsigned short GetOffset() const;
    unsigned short GetPosition() const;
    void SetText(WideString *inText);
    void SetFont(Font *inFont);
    void SetScale(float inScale);
    void SetSpacing(float inSpacing);
    void SetWidth(int inWidth);
    void SetAlignment(int inAlignment);
    void Reset();
    void TextChanged();

    // The first character that is shown when the text ends at last, and the end when it starts at first.
    unsigned short FindFirst(unsigned short end, bool &filled) const;
    unsigned short FindLast(unsigned short start, bool &filled) const;
    void Update();
    void CharacterInserted();
    void CharacterDeleted();
    void CharacterErased();
    void MoveRight();
    void MoveLeft();
    void MoveHome();
    void MoveEnd();
    void GetShownText(WideString &out);

    unsigned short first;
    unsigned short last;
    unsigned short position;
    int width;
    WideString *text;
    float scale;
    float spacing;
    Font *font;
    bool changed;
    int alignment;
};

} // namespace magma

#endif // CAMPAIGN_MAGMA_TEXT_CURSOR_H
