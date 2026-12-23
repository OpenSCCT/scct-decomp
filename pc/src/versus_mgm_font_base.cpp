// versus_mgm_font_base.cpp -- constructors, destructor and name of the Magma font classes

#include "versus_mgm_heap.h"
#include "versus_mgm_fonts.h"

#include <string.h>

// MgmGlyphFont::MgmGlyphFont
MgmGlyphFont::MgmGlyphFont() : GlyphCount(0), Glyphs(0), UnderlineOffset(0), UnderlineThickness(0)
{
}

// MgmGlyphFont::~MgmGlyphFont
MgmGlyphFont::~MgmGlyphFont()
{
    MagmaFree(Glyphs);
}

// MgmFontBase::MgmFontBase
MgmFontBase::MgmFontBase() : LineHeight(0)
{
    Name[0] = 0;
}

// MgmFontBase::SetName
void MgmFontBase::SetName(const char *InName)
{
    strcpy(Name, InName);
}
