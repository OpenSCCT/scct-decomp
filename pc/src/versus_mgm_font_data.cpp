// versus_mgm_font_data.cpp -- construction, page data and character widths of Magma fonts

#include "versus_mgm_heap.h"
#include "versus_mgm_fonts.h"

// MgmFont::MgmFont
MgmFont::MgmFont()
    : Format(1), PageWidths(0), PageHeights(0), PageCount(0), PageData(0)
{
}

// MgmFont::ReleasePageData
void MgmFont::ReleasePageData()
{
    if (PageData) {
        for (INT i = 0; i < PageCount; i++)
            MagmaFree(PageData[i]);
        MagmaFree(PageData);
        PageData = 0;
    }
}

// MgmFont::GetCharacterWidth
INT MgmFont::GetCharacterWidth(TCHAR Character)
{
    _WORD Glyph = Characters.GetGlyph(Character);
    if (Glyph > GlyphCount)
        return 0;
    return Glyphs[Glyph].Advance;
}
