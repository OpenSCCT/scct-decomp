// font_line_width.cpp -- measures a line of text in a Magma bitmap font

#include "fonts.h"

// MgmFont::GetLineWidth
INT MgmFont::GetLineWidth(const TCHAR *Text)
{
    INT Width = 0;
    while (*Text >= ' ') {
        Width += Glyphs[Characters.GetGlyph(*Text)].Advance;
        Text++;
    }
    return Width;
}
