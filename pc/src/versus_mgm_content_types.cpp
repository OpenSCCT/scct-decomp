// versus_mgm_content_types.cpp -- the kinds two of the Magma library's contents give
//
// A kind is an index into the library's name table of elements (table 2 at VA 0x10c40008),
// where 6 is TEXT and 9 is PLACEHOLDER. Class and method names are invented.

#include "versus_mgm_heap.h"
#include "versus_mgm_contents.h"

// MgmText::GetType
INT MgmText::GetType() const
{
    return MGMCONTENT_Text;
}

// MgmRectContent::GetType
INT MgmRectContent::GetType() const
{
    return MGMCONTENT_Placeholder;
}
