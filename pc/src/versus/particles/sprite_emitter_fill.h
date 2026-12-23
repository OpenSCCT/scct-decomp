// sprite_emitter_fill.h -- what the sprite emitter's vertex fill reads
//
// Members of the emitter and of the particle have the names, types and offsets of the script
// classes in the retail packages. The scene node's are those of render/scene_base_node.h.
#ifndef VERSUS_PARTICLES_SPRITE_EMITTER_FILL_H
#define VERSUS_PARTICLES_SPRITE_EMITTER_FILL_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

#pragma pack(push, 4)

// 0x40a30 and 0x40ab0, hand-written x87 blocks
void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

template <class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

INT appFloor(FLOAT F);                                          // 0xf4b0
inline INT appTrunc(double F) { return (INT)F; }
inline INT appFloorInline(FLOAT F) { return appTrunc(floor(F)); }
inline INT appRound(FLOAT F) { return appFloorInline(F + 0.5f); }
inline FLOAT appFractional(FLOAT Value) { return Value - appFloorInline(Value); }

class FSceneNode {
public:
    virtual void VirtualSlot0();
    FVector Deproject(const FPlane &Screen);                    // 0x112dd0

    BYTE unk_4[0x14 - 0x4];
    FMatrix unk_14[5];
    FMatrix ScreenToWorld;
    FVector ViewOrigin;
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
};

// An array without its capacity.
template <class T> class TCompactArray {
public:
    T *Data;
    INT ArrayNum;

    T &operator()(INT Index) { return Data[Index]; }
};

struct FParticle {
    FVector Location;
    FVector OldLocation;
    BYTE unk_18[0x30 - 0x18];
    FVector SpinsPerSecond;
    FVector StartSpin;
    BYTE unk_48[0x6c - 0x48];
    FVector Size;
    BYTE unk_78[0xa8 - 0x78];
    FColor Color;
    FLOAT Time;
    FLOAT MaxLifetime;
    BYTE unk_b4[0xbc - 0xb4];
    INT Flags;
    INT Subdivision;
    INT unk_c4;
};

class AActor {
public:
    BYTE unk_0[0x80];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
};

enum EParticleCoordinateSystem { PTCS_Independent, PTCS_Relative };
enum EParticleRotationSource { PTRS_None, PTRS_Actor };

class UParticleEmitter {
public:
    virtual void VirtualSlot0();

    BYTE unk_4[0xd8 - 0x4];
    BYTE CoordinateSystem;
    BYTE unk_d9[0xdb - 0xd9];
    BYTE UseRotationFrom;
    BYTE unk_dc[0x1e0 - 0xdc];
    DWORD unk_1e0_0 : 23;
    DWORD SpinParticles : 1;
    DWORD unk_1e0_24 : 5;
    DWORD BlendBetweenSubdivisions : 1;
    DWORD UseSubdivisionScale : 1;
    DWORD UseRandomSubdivision : 1;
    BYTE unk_1e4[0x2e4 - 0x1e4];
    INT TextureUSubdivisions;
    INT TextureVSubdivisions;
    TArray<FLOAT> SubdivisionScale;
    INT SubdivisionStart;
    INT SubdivisionEnd;
    BYTE unk_300[0x39c - 0x300];
    AActor *Owner;
    INT unk_3a0;
    TCompactArray<FParticle> Particles;
    INT unk_3ac;
    INT ActiveParticles;
    BYTE unk_3b4[0x3e8 - 0x3b4];
};

enum EParticleDirectionUsage {
    PTDU_None,
    PTDU_Up,
    PTDU_Right,
    PTDU_Forward,
    PTDU_Normal,
    PTDU_UpAndNormal,
    PTDU_RightAndNormal,
    PTDU_Scale
};

struct FSpriteParticleVertex {
    FVector Position;
    FColor Color;
    FLOAT U, V;
    FLOAT U2, V2;
};

class USpriteEmitter : public UParticleEmitter {
public:
    INT FillVertexBuffer(FSpriteParticleVertex *Vertices, FSceneNode *SceneNode);

    FVector ProjectionNormal;
    FVector RealProjectionNormal;
    BYTE UseDirectionAs;
};

#pragma pack(pop)

#endif
