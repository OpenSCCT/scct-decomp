// font.cpp -- name and size of a font
#include "fonts.h"
#include <string.h>

namespace magma {

// Font::Font
Font::Font()
    : lineHeight(0)
{
    name[0] = 0;
}

// Font::SetName
void Font::SetName(const char *inName)
{
    strcpy(name, inName);
}

// Font::Accept
void Font::Accept(Visitor &visitor)
{
}

// Font::SetSize
void Font::SetSize(unsigned char inSize, const GlyphMargins &inMargins)
{
    lineHeight = inSize + inMargins.top + inMargins.bottom;
    margins = inMargins;
}

} // namespace magma
