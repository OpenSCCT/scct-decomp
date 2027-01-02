// texture_coordinate_material.cpp -- UTexCoordMaterial, a material that draws another with other coordinates
#include "material.h"

// VIEW: UTexCoordMaterial, to be joined with material.h
class UTexCoordMaterial : public UMaterial {
public:
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();

    UMaterial *Material;            // 0x48
};

// UTexCoordMaterial::MaterialUSize: the width of its material. Vtable slot 25, the native of that name.
INT UTexCoordMaterial::MaterialUSize()
{
    if (Material)
        return Material->MaterialUSize();
    return 0;
}

// UTexCoordMaterial::MaterialVSize: the height of its material. Vtable slot 26, the native of that name.
INT UTexCoordMaterial::MaterialVSize()
{
    if (Material)
        return Material->MaterialVSize();
    return 0;
}
