// versus_mgm_character_map.cpp -- character to glyph index map of a Magma font

#include "versus_mgm_heap.h"
#include "versus_build.h"
#include "unreal_types.h"
#include <memory.h>

// Pages of 256 glyph indices, allocated when a character of theirs is first set.
// The class and member names are invented.
class MgmCharacterMap {
public:
    _WORD *Pages[256];
    _WORD DefaultGlyph;

    MgmCharacterMap();
    ~MgmCharacterMap();
    void AllocatePage(BYTE Page);
    void SetGlyph(_WORD Character, _WORD Glyph, BYTE bDefault);
};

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
