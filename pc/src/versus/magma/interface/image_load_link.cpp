// image_load_link.cpp -- FMagmaImage::SetMaterial, linked in as context
#include "image_load.h"

// FMagmaImage::SetMaterial
__declspec(noinline) void FMagmaImage::SetMaterial(UMaterial *InMaterial)
{
    Material = InMaterial;
    if (InMaterial)
        Region = MgmImageRegion(0, Material->MaterialUSize(), 0, Material->MaterialVSize());
    else
        Region = MgmImageRegion(0, 0, 0, 0);
}
