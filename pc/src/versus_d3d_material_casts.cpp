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

// Scaffolding for the link, not part of the unit.
UObject *Driver_Casts(UObject *Object)
{
    UObject *Result = CastCalled<UFinalBlend>(Object);
    if (!Result) {
        Result = CastCalled<UEMFTextureModifier>(Object);
    }
    if (!Result) {
        Result = CastCalled<UHeatTextureModifier>(Object);
    }
    if (!Result) {
        Result = CastCalled<USpecialVisionTextureModifier>(Object);
    }
    if (!Result) {
        Result = CastCalled<UEMFChannelTextures>(Object);
    }
    if (!Result) {
        Result = CastCalled<UMaterial>(Object);
    }
    return Result;
}
