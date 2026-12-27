// font_character_map.cpp -- which glyph of a font stands for a character
#include "fonts.h"
#include <memory.h>

namespace magma {

// CharacterMap::CharacterMap
CharacterMap::CharacterMap()
    : defaultGlyph(0)
{
    memset(pages, 0, sizeof(pages));
}

// CharacterMap::~CharacterMap
CharacterMap::~CharacterMap()
{
    for (int i = 0; i < PageCount; ++i) {
        if (pages[i])
            Free(pages[i]);
    }
}

// CharacterMap::GetGlyph
unsigned short CharacterMap::GetGlyph(wchar_t character) const
{
    unsigned char page = character >> 8;
    if (!pages[page])
        return 0;
    return pages[page][character % PageSize];
}

// CharacterMap::AddPage
void CharacterMap::AddPage(unsigned char page)
{
    if (!pages[page]) {
        pages[page] = (unsigned short *)Malloc(PageSize * sizeof(unsigned short), 0);
        for (int i = 0; i < PageSize; ++i)
            pages[page][i] = defaultGlyph;
    }
}

// CharacterMap::operator=
void CharacterMap::operator=(const CharacterMap &other)
{
    if (this != &other) {
        for (int page = 0; page < PageCount; ++page) {
            if (other.pages[page]) {
                pages[page] = (unsigned short *)Malloc(PageSize * sizeof(unsigned short), 0);
                for (int i = 0; i < PageSize; ++i)
                    pages[page][i] = other.pages[page][i];
            } else {
                pages[page] = 0;
            }
        }
    }
}

// CharacterMap::SetGlyph
void CharacterMap::SetGlyph(unsigned short character, unsigned short glyph, bool isDefault)
{
    if (isDefault)
        defaultGlyph = glyph;
    unsigned char page = character >> 8;
    if (!pages[page])
        AddPage(page);
    pages[page][character % PageSize] = glyph;
}

} // namespace magma
