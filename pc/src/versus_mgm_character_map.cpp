// versus_mgm_character_map.cpp -- character to glyph index map of a Magma font

#include "versus_mgm_heap.h"
#include "versus_mgm_fonts.h"

#include <memory.h>

// MgmCharacterMap::MgmCharacterMap
MgmCharacterMap::MgmCharacterMap()
    : DefaultGlyph(0)
{
    memset(Pages, 0, sizeof(Pages));
}

// MgmCharacterMap::~MgmCharacterMap
MgmCharacterMap::~MgmCharacterMap()
{
    for (INT i = 0; i < 256; i++) {
        if (Pages[i])
            MagmaFree(Pages[i]);
    }
}

// MgmCharacterMap::GetGlyph
_WORD MgmCharacterMap::GetGlyph(TCHAR Character)
{
    BYTE Page = Character >> 8;
    if (!Pages[Page])
        return 0;
    return Pages[Page][Character % 256];
}

// MgmCharacterMap::AllocatePage
void MgmCharacterMap::AllocatePage(BYTE Page)
{
    if (Pages[Page] == 0) {
        Pages[Page] = (_WORD *)MagmaMalloc(256 * sizeof(_WORD), 0);
        for (INT i = 0; i < 256; i++)
            Pages[Page][i] = DefaultGlyph;
    }
}

// MgmCharacterMap::SetGlyph
void MgmCharacterMap::SetGlyph(_WORD Character, _WORD Glyph, BYTE bDefault)
{
    if (bDefault)
        DefaultGlyph = Glyph;
    BYTE Page = Character >> 8;
    if (Pages[Page] == 0)
        AllocatePage(Page);
    Pages[Page][Character % 256] = Glyph;
}
