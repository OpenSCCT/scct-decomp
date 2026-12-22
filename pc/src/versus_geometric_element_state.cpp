// versus_geometric_element_state.cpp -- the kind of a zip line and whether an element can be used
#include "versus_geometric_element.h"

// The bit of FGeometricElement::Flags that turns an element off. The name is ours.
#define GEF_Disabled 2

// What GetKind answers for a zip line; each kind of element has a bit. The name is ours.
#define GEO_ZipLine 0x40

// 0x17d5a0: FZipLineElement::GetKind
INT FZipLineElement::GetKind()
{
    return GEO_ZipLine;
}

// 0x17e100: FGeometricElement::Enable
void FGeometricElement::Enable()
{
    Flags &= ~GEF_Disabled;
}

// 0x17e110: FGeometricElement::IsDisabled
UBOOL FGeometricElement::IsDisabled()
{
    return Flags & GEF_Disabled;
}
