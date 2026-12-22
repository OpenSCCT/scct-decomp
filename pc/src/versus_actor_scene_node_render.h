// versus_actor_scene_node_render.h -- the classes that the scene node for one actor draws with
//
// Members of script classes carry the names of the retail script packages. The other names follow
// their role or the recorded sources of the same class; bytes nothing here touches are named by
// offset.
#ifndef VERSUS_ACTOR_SCENE_NODE_RENDER_H
#define VERSUS_ACTOR_SCENE_NODE_RENDER_H

#include "versus_mem_stack.h"
#include "versus_scene_list.h"

enum { INDEX_NONE = -1 };

template <class T> inline T Square(const T A) { return A * A; }
inline FLOAT appAbs(DOUBLE Value)
{
    FLOAT Result = Value;
    *(DWORD *)&Result &= 0x7fffffff;
    return Result;
}

// Remembers where a memory stack stood and takes it back there.
class FMemMark {
public:
    FMemMark(FMemStack &InMem) : Mem(&InMem), Top(InMem.Top), SavedChunk(InMem.TopChunk) {}
    void Pop()
    {
        if (SavedChunk != Mem->TopChunk)
            Mem->FreeChunks(SavedChunk);
        Mem->Top = Top;
    }

private:
    FMemStack *Mem;
    BYTE *Top;
    FMemStack::FTaggedMemory *SavedChunk;
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

struct FSphere : public FPlane {
    FSphere() {}
};

struct FBox {
    FVector Min, Max;

    // 0x81b80, an inline function that the original compiler kept out of line
    __declspec(noinline) FVector GetCenter() const { return FVector((Min + Max) * 0.5f); }
    FVector GetExtent() const { return (Max - Min) * 0.5f; }
};

struct FMatrix {
    FLOAT M[4][4];
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
};

// Eight corners and six bounding planes: the volume that a view, a spot light or a projector
// covers.
struct FViewFrustum {
    FVector Vertices[8];
    FPlane Planes[6];
    FSphere Bounds;

    UBOOL SphereCheck(const FSphere &Sphere) const; // 0x117ca0
};

class AActor;

// The render data of a light, kept at AActor::LightRenderData.
class FDynamicLight {
public:
    AActor *Actor;
    INT Revision;
    FPlane Color;
    FVector Position;             // 0x18
    FVector Direction;
    FLOAT Radius;                 // 0x30
    BITFIELD Dynamic : 1;         // 0x34
    BITFIELD Changed : 1;
    BITFIELD unk_34_b2 : 5;
    BITFIELD bFrustumTested : 1;
    BITFIELD bInFrustum : 1;
    INT SortKey;
    FLOAT Alpha;

    void Update();                // 0x11de70
};

class FSpotShadowLight : public FDynamicLight {
public:
    INT ShadowSlot;               // 0x40
    FVector ShadowOrigin;
    FViewFrustum Frustum;         // 0x50
};

struct FDynamicLightList {
    FDynamicLight *Light;
    FDynamicLightList *Next;
};

class AProjector;

class FProjectorRenderInfo {
public:
    AProjector *Projector;
    INT ReferenceCount;
    DOUBLE LastRenderTime;
    DOUBLE Expires;
    BYTE unk_18[0xa4 - 0x18];
    FVector BoxCenter;            // 0xa4
    FVector BoxExtent;
    FPlane FrustumPlanes[6];      // 0xbc

    UBOOL Render(DOUBLE CurrentTime); // 0x9e510

    // Inside or across the planes: the box is outside when it lies wholly behind one of them.
    __forceinline UBOOL BoxCheck(const FVector &Center, const FVector &Extent) const
    {
        for (INT i = 0; i < 6; i++) {
            const FPlane &Plane = FrustumPlanes[i];
            FLOAT PushOut = appAbs(Extent.X * Plane.X) + appAbs(Extent.Y * Plane.Y) +
                appAbs(Extent.Z * Plane.Z);
            FLOAT Distance = Plane.PlaneDot(Center);
            if (Distance < -PushOut)
                return 0;
        }
        return 1;
    }
};

class FSceneNode;
class FLevelSceneNode;
class FRenderInterface;

// The render data of an actor, kept at AActor::ActorRenderData.
struct FDynamicActor {
    AActor *Actor;
    INT Revision;
    BYTE unk_8[0x90 - 0x8];
    FBox BoundingBox;             // 0x90
    FSphere BoundingSphere;       // 0xa8

    void Render(FSceneNode *SceneNode, FDynamicLightList *Lights,
                TList<FProjectorRenderInfo *> *Projectors, FRenderInterface *RI, INT Pass,
                TList<FDynamicActor *> **PostActors); // 0x114fe0
};

enum { DT_StaticMesh = 8 };
enum { LE_Sunlight = 19, LE_ESpotShadow = 22 };

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;
};

class AActor {
public:
    BYTE unk_00[0xf8];
    FLOAT LightBrightness;        // 0xf8
    BYTE unk_fc[0x100 - 0xfc];
    class UStaticMesh *StaticMesh; // 0x100
    BYTE unk_104[0x12c - 0x104];
    FDynamicActor *ActorRenderData;
    FDynamicLight *LightRenderData;
    INT RenderRevision;           // 0x134
    BYTE unk_138[0x1ac - 0x138];
    FPointRegion Region;          // 0x1ac
    BYTE unk_1b8[0x1bc - 0x1b8];
    class UMesh *Mesh;            // 0x1bc
    BYTE unk_1c0[0x1c4 - 0x1c0];
    TArray<INT> Leaves;           // 0x1c4
    BYTE unk_1d0[0x2d1 - 0x1d0];
    BYTE LightType;               // 0x2d1
    BYTE LightEffect;
    BYTE unk_2d3[0x2d9 - 0x2d3];
    BYTE DrawType;                // 0x2d9
    BYTE unk_2da[0x2e8 - 0x2da];
    BITFIELD unk_2e8_b0 : 2;      // 0x2e8
    BITFIELD bSpecialLit : 1;
    BITFIELD unk_2e8_b3 : 5;
    BITFIELD bLightChanged : 1;
    BITFIELD bAffectOwnZoneOnly : 1;
    BITFIELD unk_2e8_b10 : 1;
    BITFIELD bStatic : 1;
    BITFIELD unk_2e8_b12 : 5;
    BITFIELD bDynamicLight : 1;
    BITFIELD unk_2e8_b18 : 7;
    BITFIELD bAcceptsProjectors : 1;
    BITFIELD unk_2e8_b26 : 6;
    BYTE unk_2ec[0x2f8 - 0x2ec];

    FDynamicActor *GetActorRenderData(); // 0x90c90
    FDynamicLight *GetLightRenderData(); // 0x90cf0
};

class AProjector : public AActor {
public:
    BYTE unk_2f8[0x478 - 0x2f8];
    BITFIELD bProjectBSP : 1;     // 0x478
    BITFIELD bProjectTerrain : 1;
    BITFIELD bProjectStaticMesh : 1;
    BITFIELD bProjectParticles : 1;
    BITFIELD bProjectActor : 1;
};

// What a render map value shows is established for the dynamic light and heat views only.
enum { REN_DynLight = 5, REN_25 = 0x25, REN_EMF = 0x26 };

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x3c4 - 0x2f8];
    FMatrix RenderWorldToCamera;  // 0x3c4
    BYTE unk_404[0x4fc - 0x404];
    INT RendMap;                  // 0x4fc
    BYTE unk_500[0x5f0 - 0x500];
    BITFIELD bBehindView : 1;     // 0x5f0
    BITFIELD unk_5f0_b1 : 8;
    BITFIELD UseFixedVisibility : 1;
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2f8[0x3b0 - 0x2f8];
    FLOAT TimeSeconds;            // 0x3b0
};

struct FLeafLights {
    short unk_0;
    short iStaticLights;
};

class UModel {
public:
    BYTE unk_00[0xbc];
    TArray<FLeafLights> LeafLights; // 0xbc
    TArray<AActor *> StaticLights;  // 0xc8
};

class ULevel {
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;      // 0x2c
    BYTE unk_38[0x4a98 - 0x38];
    TArray<FProjectorRenderInfo *> StaticProjectors; // 0x4a98

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;     // 0x30

    // The view shows the lights of the level. The name is invented.
    UBOOL IsLit() const { return Actor && Actor->RendMap == REN_DynLight; }
};

class FRenderTransformTarget {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
};

enum { TT_WorldToCamera = 1, TT_CameraToScreen = 2 };

class FRenderInterface {
public:
    virtual void PushState();     // 0x00
    virtual void PopState();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1c();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void SetRenderPass(INT Pass); // 0x6c

    BYTE unk_04[0x14 - 0x04];
    FRenderTransformTarget *TransformTarget; // 0x14

    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }
};

class FSceneNode {
public:
    virtual ~FSceneNode();
    virtual FSceneNode *AsSceneNode();
    virtual void Render(FRenderInterface *RI, UBOOL Nested) = 0;
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();

    UViewport *Viewport;          // 0x04
    class FRenderTarget *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
    FMatrix WorldToCamera;        // 0x14
    FMatrix CameraToWorld;
    FMatrix CameraToScreen;       // 0x94
    FMatrix ScreenToCamera;
    FMatrix WorldToScreen;
    FMatrix ScreenToWorld;
    FVector ViewOrigin;           // 0x194
    FVector CameraX;
    FVector CameraY;
    FLOAT Determinant;            // 0x1b8
};

class FLevelSceneNode : public FSceneNode {
public:
    virtual void VirtualSlot9();
    virtual UBOOL VirtualSlot10(AActor *Actor);
    virtual UBOOL VirtualSlot11(AActor *Actor);
    virtual UBOOL ShouldDrawProjector(AActor *Projector); // 0x30

    ULevel *Level;                // 0x1bc
    UModel *Model;
    AActor *ViewActor;
    INT ViewZone;                 // 0x1c8
    INT InvisibleZone;
    DWORD StencilRef;
    struct FLevelRenderState *RenderState; // 0x1d4
};

struct FRotator {
    INT Pitch, Yaw, Roll;
};

class FCameraSceneNode : public FLevelSceneNode {
public:
    FRotator ViewRotation;        // 0x1d8
    FLOAT FovAngle;
};

// Draws one actor, with the lights and projectors that reach it.
class FActorSceneNode : public FCameraSceneNode {
public:
    virtual void Render(FRenderInterface *RI, UBOOL Nested);

    AActor *Actor;                // 0x1e8
};

// 0x1363d0
FDynamicLightList *SelectActorLights(FLevelSceneNode *SceneNode, FDynamicActor *DynamicActor,
                                     FSphere BoundingSphere, FDynamicLight **Lights,
                                     INT NumLights);

#endif // VERSUS_ACTOR_SCENE_NODE_RENDER_H
