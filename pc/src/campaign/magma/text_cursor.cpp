// text_cursor.cpp -- keeps the caret of an edited text inside the part that is shown
#include "text_cursor.h"
#include "text.h"
#include <math.h>

namespace magma {

// TextCursor::TextCursor
TextCursor::TextCursor()
{
    scale = 1.0f;
    spacing = 0.0f;
    font = 0;
    text = 0;
    first = 0;
    last = 0;
    position = 0;
    changed = false;
}

// TextCursor::~TextCursor
TextCursor::~TextCursor()
{
}

// TextCursor::SetOffset
void TextCursor::SetOffset(unsigned short offset)
{
    position = first + offset;
}

// TextCursor::GetOffset
unsigned short TextCursor::GetOffset() const
{
    return position - first;
}

// TextCursor::GetPosition
unsigned short TextCursor::GetPosition() const
{
    return position;
}

// TextCursor::SetText
void TextCursor::SetText(WideString *inText)
{
    text = inText;
}

// TextCursor::SetFont
void TextCursor::SetFont(Font *inFont)
{
    font = inFont;
}

// TextCursor::SetScale
void TextCursor::SetScale(float inScale)
{
    scale = inScale;
}

// TextCursor::SetSpacing
void TextCursor::SetSpacing(float inSpacing)
{
    spacing = inSpacing;
}

// TextCursor::SetWidth
void TextCursor::SetWidth(int inWidth)
{
    width = inWidth;
}

// TextCursor::SetAlignment
void TextCursor::SetAlignment(int inAlignment)
{
    alignment = inAlignment;
}

// TextCursor::Reset
void TextCursor::Reset()
{
    last = position = text->length();
    first = 0;
}

// TextCursor::TextChanged
void TextCursor::TextChanged()
{
    changed = true;
    last = position = text->length();
    first = 0;
}

// TextCursor::FindFirst
unsigned short TextCursor::FindFirst(unsigned short end, bool &hasRoom) const
{
    float used = 0.0f;
    float limit = width;
    unsigned short result = 0;
    int total = 0;
    unsigned short count = 0;
    int index = end;
    if (index > 0) {
        --index;
        while (used <= limit && index >= 0) {
            ++count;
            total += font->GetCharacterWidth((*text)[index]);
            used = ceil(total * scale + (count - 1) * spacing);
            --index;
        }
        ++index;
        if (used > limit)
            ++index;
        hasRoom = used < limit;
        result = index;
    }
    return result;
}

// TextCursor::FindLast
unsigned short TextCursor::FindLast(unsigned short start, bool &hasRoom) const
{
    float used = 0.0f;
    float limit = width;
    int total = 0;
    unsigned short count = 0;
    unsigned short length = text->length();
    while (used <= limit && start < length) {
        ++count;
        total += font->GetCharacterWidth((*text)[start]);
        used = ceil(total * scale);
        used = ceil(total * scale + (count - 1) * spacing);
        ++start;
    }
    hasRoom = used < limit;
    if (used > limit)
        return start - 1;
    return start;
}

// TextCursor::Update
void TextCursor::Update()
{
    last = position = text->length();
    if (text->length()) {
        bool hasRoom;
        first = FindFirst(last, hasRoom);
    } else {
        first = 0;
    }
}

// TextCursor::CharacterInserted
void TextCursor::CharacterInserted()
{
    bool hasRoom;
    ++position;
    if (text->length() == 1) {
        first = 0;
        last = 1;
    } else if ((position > 0 && position - 1 >= last) || position == text->length()) {
        last = position;
        first = FindFirst(last, hasRoom);
    } else {
        last = FindLast(first, hasRoom);
    }
}

// TextCursor::CharacterDeleted
void TextCursor::CharacterDeleted()
{
    bool hasRoom;
    if (text->length() == 0) {
        first = position = last = 0;
    } else {
        last = FindLast(first, hasRoom);
        if (last == text->length())
            first = FindFirst(last, hasRoom);
    }
}

// TextCursor::CharacterErased
void TextCursor::CharacterErased()
{
    bool hasRoom;
    if (position > 0) {
        if (text->length() == 0) {
            first = 0;
            last = 0;
            position = 0;
        } else {
            --position;
            if (position < first) {
                if (position > 0)
                    first = position - 1;
                else
                    first = 0;
                last = FindLast(first, hasRoom);
            } else if (alignment == ALIGN_Left) {
                last = FindLast(first, hasRoom);
                if (hasRoom) {
                    last = text->length();
                    first = FindFirst(last, hasRoom);
                }
            } else {
                --last;
                first = FindFirst(last, hasRoom);
                if (hasRoom)
                    last = FindLast(first, hasRoom);
            }
        }
    }
}

// TextCursor::MoveRight
void TextCursor::MoveRight()
{
    if (position < text->length()) {
        ++position;
        if (position > last) {
            bool hasRoom;
            last = position;
            first = FindFirst(last, hasRoom);
        }
    }
}

// TextCursor::MoveLeft
void TextCursor::MoveLeft()
{
    if (position > 0) {
        --position;
        if (position < first) {
            bool hasRoom;
            first = position;
            last = FindLast(first, hasRoom);
        }
    }
}

// TextCursor::MoveHome
void TextCursor::MoveHome()
{
    if (text->length()) {
        bool hasRoom;
        first = position = 0;
        last = FindLast(first, hasRoom);
    }
}

// TextCursor::MoveEnd
void TextCursor::MoveEnd()
{
    if (text->length()) {
        bool hasRoom;
        last = position = text->length();
        first = FindFirst(last, hasRoom);
    }
}

// TextCursor::GetShownText
void TextCursor::GetShownText(WideString &out)
{
    if (changed) {
        Update();
        changed = false;
    }
    if (text->length() && last > first)
        out = text->substr(first, last - first);
    else
        out.erase();
}

} // namespace magma
