// font_char_size.h -- the body of UFont::GetCharSize, for the sources that have it in line
#ifndef VERSUS_CANVAS_FONT_CHAR_SIZE_H
#define VERSUS_CANVAS_FONT_CHAR_SIZE_H

#include "font.h"

// UFont::GetCharSize
inline void UFont::GetCharSize(TCHAR InCh, INT &Width, INT &Height)
{
    Width = 0;
    Height = 0;
    INT Ch = RemapChar(InCh);
    if (Ch < Characters.Num()) {
        const FFontCharacter &Glyph = Characters(Ch);
        Width = Glyph.USize;
        Height = Glyph.VSize;
    }
}

#endif // VERSUS_CANVAS_FONT_CHAR_SIZE_H
