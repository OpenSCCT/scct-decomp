// versus_magma_image_load_link.cpp -- FMagmaImage::SetMaterial, linked in as context
//
// The body follows the unit versus-vd-151160. Retail also calls it from elsewhere; noinline stands
// for the callers this link does not have. Never a unit of its own.
#include "versus_magma_image_load.h"

// FMagmaImage::SetMaterial
__declspec(noinline) void FMagmaImage::SetMaterial(UMaterial *InMaterial)
{
    Material = InMaterial;
    if (InMaterial)
        Region = MgmImageRegion(0, Material->MaterialUSize(), 0, Material->MaterialVSize());
    else
        Region = MgmImageRegion(0, 0, 0, 0);
}
