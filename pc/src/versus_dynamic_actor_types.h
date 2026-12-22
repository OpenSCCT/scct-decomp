// versus_dynamic_actor_types.h -- the classes that FDynamicActor reads (Versus)
//
// Member names of script classes come from the retail script packages. The method names of
// UPrimitive, UMeshInstance and the render interface are ours where no symbol names them.
#ifndef VERSUS_DYNAMIC_ACTOR_TYPES_H
#define VERSUS_DYNAMIC_ACTOR_TYPES_H

#include "versus_build.h"
#include "unreal_math.h"

#include "versus_matrix_types.h"

extern const FVector &GMath_UnitX;
extern const FVector &GMath_Zero;

inline FLOAT appMin(FLOAT A, FLOAT B) { return (A <= B) ? A : B; }
inline FLOAT appMax(FLOAT A, FLOAT B) { return (A >= B) ? A : B; }

// A box between two corners. An empty box has the unit vector X for its lower corner and zero for
// its upper one, which no real box can have.
struct FBox {
    FVector Min, Max;

    FBox() : Min(GMath_UnitX), Max(GMath_Zero) {}
    FBox(const FVector &A, const FVector &B);
    FBox(const FVector *Points, INT Count);

    void Init();                                        // 0x81b40, out of line
    void Reset()
    {
        Min = GMath_UnitX;
        Max = GMath_Zero;
    }
    UBOOL IsValid() const { return Min.X - Max.X != 1.f; }
    UBOOL CheckValid() const;
    const FVector &GetExtrema(INT i) const { return (&Min)[i]; }
    FVector GetCenter() const { return FVector((Min + Max) * 0.5f); }
    FBox &operator+=(const FVector &Other);
    FBox &operator+=(const FBox &Other);
    FBox TransformBy(const FMatrix &M) const;
};

struct FSphere : public FPlane {
    FSphere() {}
    FSphere(const FVector &V, FLOAT InW) : FPlane(V, InW) {}
    FSphere(const FVector *Points, INT Count);
    FSphere TransformBy(const FMatrix &M) const;
};

template <class T> class TArray {
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;

    T &operator()(INT i) { return Data[i]; }
    INT Num() const { return ArrayNum; }
};

class AActor;
class UClass;
class FRenderInterface;
class FLevelSceneNode;
class FProjectorRenderInfo;
struct FDynamicActor;
struct FDynamicLightList;
template <class T> struct TList;

class UObject {
public:
    BYTE unk_04[0x24 - 4];
    UClass *Class;                                      // 0x24

    virtual void unk_v00();
    virtual void unk_v04();
    virtual void unk_v08();
    virtual void unk_v0c();
    virtual void unk_v10();
    virtual void unk_v14();
    virtual void unk_v18();
    virtual void unk_v1c();
    virtual void unk_v20();
    virtual void unk_v24();
    virtual void unk_v28();
    virtual void unk_v2c();
    virtual void unk_v30();
    virtual void unk_v34();
    virtual void unk_v38();
    virtual void unk_v3c();
    virtual void unk_v40();
    virtual void unk_v44();
    virtual void unk_v48();
    virtual void unk_v4c();
    virtual void unk_v50();
    virtual void unk_v54();
};

class UClass : public UObject {
public:
    UClass *SuperField;                                 // 0x28
};

class UMaterial : public UObject {
public:
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual UBOOL RequiresSorting();                    // 0x70
};

class UPrimitive : public UObject {
public:
    virtual void unk_v58();
    virtual void unk_v5c();
    virtual FBox GetRenderBoundingBox(const AActor *Owner);        // 0x60
    virtual FSphere GetRenderBoundingSphere(const AActor *Owner);  // 0x64
};

class UMeshInstance : public UPrimitive {
public:
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void unk_v78();
    virtual void unk_v7c();
    virtual void unk_v80();
    virtual void unk_v84();
    virtual void unk_v88();
    virtual void unk_v8c();
    virtual void unk_v90();
    virtual void unk_v94();
    virtual void unk_v98();
    virtual void unk_v9c();
    virtual void unk_va0();
    virtual void unk_va4();
    virtual void unk_va8();
    virtual void unk_vac();
    virtual void unk_vb0();
    virtual void unk_vb4();
    virtual void unk_vb8();
    virtual void unk_vbc();
    virtual void unk_vc0();
    virtual void unk_vc4();
    virtual void unk_vc8();
    virtual void unk_vcc();
    virtual void unk_vd0();
    virtual void unk_vd4();
    virtual void unk_vd8();
    virtual void unk_vdc();
    virtual void unk_ve0();
    virtual void unk_ve4();
    virtual void unk_ve8();
    virtual void unk_vec();
    virtual void unk_vf0();
    virtual void unk_vf4();
    virtual void unk_vf8();
    virtual void unk_vfc();
    virtual void unk_v100();
    virtual void unk_v104();
    virtual void unk_v108();
    virtual FMatrix MeshToWorld();                      // 0x10c
};

class UMesh : public UPrimitive {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    BYTE unk_4[8];
};

class UStaticMesh : public UPrimitive {
public:
    BYTE unk_28[0xdc - 0x28];
    TArray<FStaticMeshMaterial> Materials;              // 0xdc

    UMaterial *GetSkin(AActor *Owner, INT Index);
};

class UEngine : public UObject {
public:
    BYTE unk_28[0x40 - 0x28];
    UMaterial *DefaultMaterial;                         // 0x40
};

extern UEngine *GEngine;

enum EDrawType {
    DT_Sprite = 1,
    DT_Mesh = 2,
    DT_Brush = 3,
    DT_StaticMesh = 8,
    DT_Rain = 9,
    DT_Particle = 10,
    DT_AntiPortal = 11,
    DT_SoftBody = 13
};

class AActor : public UObject {
public:
    BYTE unk_28[0x80 - 0x28];
    FVector Location;                                   // 0x80
    BYTE unk_8c[0xb0 - 0x8c];
    FVector DrawScale3D;                                // 0xb0
    FVector PrePivot;                                   // 0xbc
    BYTE unk_c8[0xe0 - 0xc8];
    FRotator Rotation;                                  // 0xe0
    BYTE unk_ec[0x100 - 0xec];
    UStaticMesh *StaticMesh;                            // 0x100
    BYTE unk_104[0x134 - 0x104];
    INT RenderRevision;                                 // 0x134
    BYTE unk_138[0x148 - 0x138];
    FLOAT NearPlaneRatio;                               // 0x148
    FLOAT EchelonRange;                                 // 0x14c
    FLOAT SpotHeight;                                   // 0x150
    FLOAT SpotWidth;                                    // 0x154
    BYTE unk_158[0x164 - 0x158];
    UStaticMesh *LightBeamMesh;                         // 0x164
    FLOAT LightBeamFalloffScale;                        // 0x168
    BYTE unk_16c[0x1bc - 0x16c];
    UMesh *Mesh;                                        // 0x1bc
    BYTE unk_1c0[0x23c - 0x1c0];
    FLOAT DrawScale;                                    // 0x23c
    BYTE unk_240[0x2d2 - 0x240];
    BYTE LightEffect;                                   // 0x2d2
    BYTE unk_2d3[0x2d9 - 0x2d3];
    BYTE DrawType;                                      // 0x2d9
    BYTE unk_2da[0x2e7 - 0x2da];
    BYTE GlassEffect;                                   // 0x2e7
    BITFIELD unk_2e8_b0 : 11;                           // 0x2e8
    BITFIELD bStatic : 1;
    BITFIELD unk_2e8_b12 : 20;
    BITFIELD unk_2ec_b0 : 17;                           // 0x2ec
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 14;
    BYTE unk_2f0[0x2f8 - 0x2f0];

    virtual void unk_v58();
    virtual void unk_v5c();
    virtual void unk_v60();
    virtual void unk_v64();
    virtual void unk_v68();
    virtual void unk_v6c();
    virtual void unk_v70();
    virtual void unk_v74();
    virtual void unk_v78();
    virtual void unk_v7c();
    virtual void unk_v80();
    virtual void unk_v84();
    virtual void unk_v88();
    virtual void unk_v8c();
    virtual void unk_v90();
    virtual void unk_v94();
    virtual UMaterial *GetSkin(INT Index);              // 0x98
    virtual void unk_v9c();
    virtual void unk_va0();
    virtual void unk_va4();
    virtual void unk_va8();
    virtual void unk_vac();
    virtual UPrimitive *GetPrimitive();                 // 0xb0

    FMatrix &LocalToWorld(FMatrix &Result) const;
    FBox GetLightBeamBox();
    UBOOL unk_91e90();
};

class AEmitter : public AActor {
public:
    BYTE unk_2f8[0x32c - 0x2f8];
    FBox BoundingBox;                                   // 0x32c
};

inline UMaterial *UStaticMesh::GetSkin(AActor *Owner, INT Index)
{
    UMaterial *Material = Owner->GetSkin(Index);
    if (!Material)
        Material = Materials(Index).Material;
    if (!Material)
        Material = GEngine->DefaultMaterial;
    return Material;
}

// What the renderer keeps for one actor between frames.
struct FDynamicActor {
    AActor *Actor;
    INT Revision;
    FLOAT Determinant;
    DWORD unk_c;
    FMatrix LocalToWorld;                               // 0x10
    FMatrix WorldToLocal;                               // 0x50
    FBox BoundingBox;                                   // 0x90
    FSphere BoundingSphere;                             // 0xa8
    FColor SelectionColor;                              // 0xb8
    UBOOL bRequiresSorting;                             // 0xbc
    UBOOL bHasUnsortedMaterials;                        // 0xc0
    DWORD unk_c4;
    UBOOL unk_c8;

    void Update();
};

UBOOL ActorRequiresSorting(AActor *Actor);

#endif
