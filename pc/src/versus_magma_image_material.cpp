// versus_magma_image_material.cpp -- the engine material of an image of a Magma page
#include "versus_magma_image_load.h"

// FMagmaImage::SetMaterial
// Takes a material and shows all of it.
void FMagmaImage::SetMaterial(UMaterial *InMaterial)
{
    Material = InMaterial;
    if (InMaterial)
        Region = MgmImageRegion(0, Material->MaterialUSize(), 0, Material->MaterialVSize());
    else
        Region = MgmImageRegion(0, 0, 0, 0);
}

// FMagmaImage::GetSize
MgmPoint FMagmaImage::GetSize()
{
    if (Material)
        return MgmPoint(Material->MaterialUSize(), Material->MaterialVSize());
    return MgmPoint(0, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_151160(FMagmaImage *Image, UMaterial *InMaterial)
{
    Image->SetMaterial(InMaterial);
}
