// material.h -- UMaterial and URenderedMaterial, the bases of the materials
//
// Members, offsets, sizes and base classes are those of the script index of the retail packages.
// A virtual function is declared where the class's retail table differs from that of its base.
// The name HasFallback is invented. Slot 31 has no known name.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// IsTransparent.
#ifndef VERSUS_MATERIALS_MATERIAL_H
#define VERSUS_MATERIALS_MATERIAL_H

#include "../object/object.h"
#include "../core/containers.h"

class FArchive;

#pragma pack(push, 4)

// Engine.Material: 0x4c bytes, virtual table 0x30b990
class UMaterial : public UObject {
public:
    UMaterial *LinkedMaterial;              // +0x28
    FLOAT SpecificScaleCoeff;               // +0x2c
    INT bClimbable;                         // +0x30
    INT bNoSplitJump;                       // +0x34
    INT bNoStickyCam;                       // +0x38
    UMaterial *FallbackMaterial;            // +0x3c
    UMaterial *DefaultMaterial;             // +0x40
    DWORD UseFallback : 1;                  // +0x44, bit 0
    DWORD Validated : 1;                    // +0x44, bit 1
    DWORD IsSpecificVersion : 1;            // +0x44, bit 2
    DWORD IsLinkInitialized : 1;            // +0x44, bit 3
    DWORD bEchelonLightThrough : 1;         // +0x44, bit 4
    DWORD bHideInEMFVision : 1;             // +0x44, bit 5
    DWORD bHideInThermalVision : 1;         // +0x44, bit 6
    BYTE SurfaceType;                       // +0x48, ESurfaceType
    BYTE OcclusionType;                     // +0x49, EOcclusionType

    UMaterial()
    {
        IsSpecificVersion = 0;
        IsLinkInitialized = 0;
        LinkedMaterial = 0;
        SpecificScaleCoeff = 1.0f;
    }
    virtual ~UMaterial();
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL CheckCircularReferences(TArray<UMaterial *> &History);
    virtual UBOOL GetValidated();
    virtual void SetValidated(UBOOL InValidated);
    virtual void PreSetMaterial(FLOAT TimeSeconds);
    virtual INT MaterialUSize();
    virtual INT MaterialVSize();
    virtual UBOOL RequiresSorting();
    virtual UBOOL IsTransparent();
    virtual BYTE RequiredUVStreams();
    virtual UBOOL VirtualSlot31();
    virtual UBOOL IsEchelonLightFriendly();
    virtual UMaterial *CheckFallback();
    virtual UBOOL HasFallback();

    static void ClearFallbacks();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

// Engine.RenderedMaterial: 0x4c bytes
class URenderedMaterial : public UMaterial {
public:
    virtual ~URenderedMaterial();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

#pragma pack(pop)

#endif
