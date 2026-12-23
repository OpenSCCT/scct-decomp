// versus_mgm_font_destructor.cpp -- destructor of a Magma font

#include "versus_mgm_heap.h"
#include "versus_mgm_fonts.h"

// MgmFont::~MgmFont
MgmFont::~MgmFont()
{
    ReleasePageData();
    MagmaFree(PageWidths);
    MagmaFree(PageHeights);
}
