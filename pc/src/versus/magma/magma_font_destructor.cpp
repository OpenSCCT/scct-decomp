// magma_font_destructor.cpp -- destructor of a Magma font

#include "heap.h"
#include "fonts.h"

// MgmFont::~MgmFont
MgmFont::~MgmFont()
{
    ReleasePageData();
    MagmaFree(PageWidths);
    MagmaFree(PageHeights);
}
