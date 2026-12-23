// versus_d3d_material_casts.cpp -- the out-of-line copies of the checked cast for the material
// classes that the Direct3D render interface tests. The class names are the script classes'.

#include "versus_d3d_material_types.h"

class UEMFTextureModifier : public UTexModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UHeatTextureModifier : public UTexModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class USpecialVisionTextureModifier : public UTexModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UEMFChannelTextures : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// Scaffolding for the link, not part of the unit. The casts stand in nested blocks, as in the
// functions that look at a material, because the link calls the copy from there.
UObject *Driver_Casts(UObject *Object, UBOOL bFirst, UBOOL bSecond)
{
    UObject *Result = 0;
    if (bFirst) {
        if (bSecond) {
            if (!Result) {
                Result = Cast<UFinalBlend>(Object);
            }
            if (!Result) {
                Result = Cast<UEMFTextureModifier>(Object);
            }
            if (!Result) {
                Result = Cast<UHeatTextureModifier>(Object);
            }
            if (!Result) {
                Result = Cast<USpecialVisionTextureModifier>(Object);
            }
            if (!Result) {
                Result = Cast<UEMFChannelTextures>(Object);
            }
            if (!Result) {
                Result = Cast<UMaterial>(Object);
            }
        }
    }
    return Result;
}
