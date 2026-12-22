// versus_mgm_font_line_width.cpp -- measures a line of text in a Magma bitmap font

#include "versus_magma_font_draw.h"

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
