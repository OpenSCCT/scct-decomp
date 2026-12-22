#ifndef VERSUS_D3D_VISION_MODIFIERS_H
#define VERSUS_D3D_VISION_MODIFIERS_H

// versus_d3d_vision_modifiers.h -- the modifiers that give a material another look in the special
// visions. The class and member names are the script classes'.

#include "versus_d3d_setup_classes.h"

class TMaterialArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    UMaterial *operator()(INT Index) const { return ((UMaterial **)Data)[Index]; }
};

enum EHeatTextureType {
    HEATTEX_Cool,
    HEATTEX_Heat
};

enum EHeatTextureBehavior {
    HEATBEH_Cool,
    HEATBEH_Heat
};

class UHeatTextureModifier : public UModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UMaterial *HeatTexture;             // 0x50
    DWORD bUseTextureAsHeat : 1;        // 0x54
    BYTE HeatTextureType;               // 0x58
};

class UEMFTextureModifier : public UModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DWORD EMFIsOn : 1;                  // 0x50
    UMaterial *EMFTexture;              // 0x54
};

class USpecialVisionTextureModifier : public UModifier {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    DWORD bUseTextureAsHeat : 1;        // 0x50
    DWORD EMFIsOn : 1;
    DWORD bInvertEMFTexture : 1;
    BYTE HeatTextureType;               // 0x54
    UMaterial *HeatTexture;             // 0x58
    UMaterial *EMFTexture;              // 0x5c
};

// The textures of a material in the EMF vision, one for each channel.
class UEMFChannelTextures : public UMaterial {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TMaterialArray EMFTextures;         // 0x4c
};

#endif
