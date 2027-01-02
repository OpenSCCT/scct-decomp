// gui_material_class.cpp -- how the material of the interface is constructed
#include "material.h"

// Two rows of two, for texture coordinates.
struct FMatrix22 {
    FLOAT M[2][2];
};

extern FMatrix22 GIdentityTransform22;                  // 0x111c9b80: changes nothing; the name is invented

// VIEW: part of URenderedMaterial, to be joined with material.h
class CRenderedMaterial : public UMaterial {
public:
    CRenderedMaterial();                                // 0x6a190
};

// VIEW: part of USCX_gui_material, to be joined with shader_materials.h
class USCX_gui_material : public CRenderedMaterial {
public:
    USCX_gui_material();

    UTexture *Base;             // 0x48
    FMatrix22 TransformPos;     // 0x4c
    FLOAT PivotX, PivotY;       // 0x5c
    BYTE BlendingMode;          // 0x64
    DWORD UVAddressClamp : 1;   // 0x68
};

// USCX_gui_material::USCX_gui_material
USCX_gui_material::USCX_gui_material()
{
    TransformPos = GIdentityTransform22;
    PivotX = 0.0f;
    PivotY = 0.0f;
    UVAddressClamp = 0;
    BlendingMode = 1;
}
