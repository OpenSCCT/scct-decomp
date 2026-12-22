// versus_actor_render_leaves.h -- the parts of the actor, its render data, the level and the BSP model
// that finding the leaves of an actor needs
//
// Member names and offsets of the script classes come from the script class index.
#ifndef VERSUS_ACTOR_RENDER_LEAVES_H
#define VERSUS_ACTOR_RENDER_LEAVES_H

#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl sin(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sin, sqrt)
inline FLOAT appSin(FLOAT Value) { return (FLOAT)sin(Value); }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*=(FLOAT Scale)
    {
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    FLOAT Size() const { return appSqrt(X * X + Y * Y + Z * Z); }
};

struct FColor {
    BYTE B, G, R, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : B(InB), G(InG), R(InR), A(InA) {}
    FColor operator+(FColor C) const;
};

struct FBox {
    FVector Min;
    FVector Max;

    FBox() {}
    FBox(const FVector &InMin, const FVector &InMax);
    // A box that holds nothing yet has Min.X one above Max.X.
    UBOOL IsValid() const { return Min.X - Max.X != 1.f; }
    FBox ExpandBy(FLOAT W) const;
    void GetCenterAndExtents(FVector &Center, FVector &Extents) const;
};

// How far the box an actor's leaves are looked up for reaches past its own. Invented name.
extern const FLOAT LeavesBoxMargin;

// 0x92920. Retail keeps one copy out of line.
__declspec(noinline) inline UBOOL FPointBoxIntersection(const FVector &Point, const FBox &Box)
{
    if (Point.X >= Box.Min.X && Point.X <= Box.Max.X && Point.Y >= Box.Min.Y && Point.Y <= Box.Max.Y
        && Point.Z >= Box.Min.Z && Point.Z <= Box.Max.Z)
        return 1;
    else
        return 0;
}

class FArray {
public:
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);
    void Remove(INT Index, INT Count, INT ElementSize);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((const T *)Data)[Index]; }
    void Empty(INT Slack) { FArray::Empty(sizeof(T), Slack); }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    INT AddUniqueItem(const T &Item);
};

class AActor;

// What the renderer keeps for an actor.
struct FDynamicActor {
    void Update();

    AActor *Actor;
    BYTE unk_04[0x90 - 4];
    FBox BoundingBox;
    BYTE unk_a8[0xb8 - 0xa8];
    FColor AmbientColor;            // invented name: the glow of the actor plus the light of its zones
    BYTE unk_bc[0xcc - 0xbc];
    FBox LeavesBox;                 // invented name: what the leaves were last looked up for
    FColor ZoneAmbientColor;        // invented name
};

class AZoneInfo;

struct FLeaf {
    unsigned short iZone;
    unsigned short unk_02;
};

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_04[0x10 - 4];
};

class UModel {
public:
    void GetBoxLeaves(TArray<INT> &OutLeaves, const FBox &Box);

    BYTE unk_00[0xbc];
    TArray<FLeaf> Leaves;
    BYTE unk_c8[0x114 - 0xc8];
    TArray<FZoneProperties> Zones;
};

class ULevel {
public:
    // The zone's own actor, or the level's when it has none.
    AZoneInfo *GetZoneActor(INT iZone) const
    {
        return iZone < Model->Zones.Num() && Model->Zones(iZone).ZoneActor
            ? Model->Zones(iZone).ZoneActor : (AZoneInfo *)Actors(0);
    }

    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;
    BYTE unk_140[0x4a8c - 0x140];
    TArray<TArray<AActor *> > ZoneAntiPortals;  // invented name
};

class ALevelInfo;

enum EPhysics {
    PHYS_None,
    PHYS_Rotating = 3
};

enum EDrawType {
    DT_AntiPortal = 11
};

class AActor {
public:
    AActor *GetLightingActor();
    void UpdateAmbientColor();
    void UpdateAntiPortalZones();
    void UpdateRenderLeaves();

    BYTE unk_000[0x108];
    AActor *Base;
    BYTE unk_10c[0x12c - 0x10c];
    FDynamicActor *ActorRenderData;
    BYTE unk_130[0x1a0 - 0x130];
    ALevelInfo *Level;
    ULevel *XLevel;
    BYTE unk_1a8[0x1c4 - 0x1a8];
    TArray<INT> Leaves;
    BYTE unk_1d0[0x250 - 0x1d0];
    class UConvexVolume *AntiPortal;
    BYTE unk_254[0x2b0 - 0x254];
    INT ForcedVisibilityZoneTag;    // a name
    BYTE unk_2b4[0x2bc - 0x2b4];
    INT Tag;                        // a name
    BYTE unk_2c0[0x2d8 - 0x2c0];
    BYTE Physics;
    BYTE DrawType;
    BYTE unk_2da[0x2e0 - 0x2da];
    BYTE AmbientGlow;
    BYTE unk_2e1[0x2e8 - 0x2e1];
    BITFIELD unk_2e8 : 15;
    BITFIELD bDeleteMe : 1;
    BITFIELD : 0;
    BITFIELD unk_2ec : 28;
    BITFIELD bUseLightingFromBase : 1;
    BITFIELD : 0;
    BYTE unk_2f0[0x2f8 - 0x2f0];
};

class AZoneInfo : public AActor {
public:
    BYTE unk_2f8[0x314 - 0x2f8];
    FColor m_RefAmbientColor;
};

class ALevelInfo : public AZoneInfo {
public:
    BYTE unk_318[0x3b0 - 0x318];
    FLOAT TimeSeconds;
};

inline AActor *AActor::GetLightingActor()
{
    return bUseLightingFromBase && Base ? Base->GetLightingActor() : this;
}

#endif
