// glyph_font.cpp -- constructor and destructor of a font with a table of glyphs
#include "fonts.h"

namespace magma {

// GlyphFont::GlyphFont
GlyphFont::GlyphFont()
    : glyphCount(0), glyphs(0), underlineOffset(0.0f), underlineThickness(0.0f)
{
}

// GlyphFont::~GlyphFont
GlyphFont::~GlyphFont()
{
    Free(glyphs);
}

} // namespace magma
