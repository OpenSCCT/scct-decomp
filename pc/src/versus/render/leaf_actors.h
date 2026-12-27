// leaf_actors.h -- types for collecting the visible actors of one BSP leaf (Versus)
//
// Member names come from the script classes of the retail packages where they list the offset.
// Members this function does not touch are named by offset.
#ifndef VERSUS_RENDER_LEAF_ACTORS_H
#define VERSUS_RENDER_LEAF_ACTORS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/mem_stack.h"
#include "scene_list.h"
#include "render_globals.h"
#include "../math/core_math.h"
#include "../math/core_convex_volume.h"
#include "../core/containers.h"
#include "../actor/actor_types.h"
#include "../actor/draw_type.h"
#include "../actor/controller.h"

typedef unsigned int size_t;

template <class T> inline T Square(const T A) { return A * A; }

inline void *operator new(size_t Size, FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    return Mem.PushBytes(Size * Count, Align);
}

inline FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    return Square(V2.X - V1.X) + Square(V2.Y - V1.Y) + Square(V2.Z - V1.Z);
}

class ULevel;
class UModel;
class UViewport;
class FRenderInterface;
class FLevelSceneNode;
class FDynamicLight;
class FProjectorRenderInfo;

// The drawing record of one actor.
struct FDynamicActor {
    AActor *Actor;
    INT Revision;
    FLOAT Determinant;
    INT VisibilityTag;
    BYTE unk_10[0x90 - 0x10];
    FBox BoundingBox;        // 0x90
    FSphere BoundingSphere;  // 0xa8
    BYTE unk_b8[4];
    UBOOL bTranslucent;      // 0xbc
    UBOOL unk_c0;
    UBOOL unk_c4;
    BYTE unk_c8[0xf8 - 0xc8];

    FDynamicActor(AActor *InActor);
    FLOAT BoxDistanceSquared(const FVector &Point) const;
    static UBOOL CheckCullDistance(const FDynamicActor *DynamicActor, UViewport *Viewport,
                                   const FVector &ViewOrigin);
};

class UStaticMesh {
public:
    BYTE unk_00[0x54];
    INT NumSections;
    BYTE unk_58[0x148 - 0x58];
    UBOOL UseVertexColor;
};

enum { FS_Maybe, FS_Yes, FS_No };

inline bool AActor::IsBatchedStaticMesh() const
{
    return DrawType == DT_StaticMesh && bStatic && Projectors.Num() == 0;
}

// The vision modes: heat and electromagnetic fields.
enum { REN_DynLight = 5, REN_Heat = 0x24, REN_EMF = 0x26 };

struct FBspNode {
    FPlane Plane;
    BYTE unk_10[0x5c - 0x10];
};

struct FLeaf {
    _WORD iZone;
    _WORD unk_02;
};

class UModel {
public:
    BYTE unk_00[0x54];
    TArray<FBspNode> Nodes;               // 0x54
    BYTE unk_60[0xbc - 0x60];
    TArray<FLeaf> Leaves;                 // 0xbc
};

class UEngine {
public:
    BYTE unk_00[0xa4];
    BITFIELD UseSound : 1;                // 0xa4
    BITFIELD UseStaticMeshBatching : 1;
};

struct FStaticMeshBatch {
    BYTE unk_00[0x08];
    TArray<INT> Elements;                 // 0x08
    BYTE unk_14[0x48 - 0x14];
};

class ULevel {
public:
    BYTE unk_00[0xf0];
    UEngine *Engine;                      // 0xf0
    BYTE unk_f4[0x4a74 - 0xf4];
    TArray<FStaticMeshBatch> StaticMeshBatches; // 0x4a74
    TArray<TArray<AActor *> > LeafActors; // 0x4a80
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;             // 0x30
    BYTE unk_34[0x14c - 0x34];
    UBOOL Precaching;                     // 0x14c
};

class FSceneNode {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();

    UViewport *Viewport;
    BYTE unk_08[0x194 - 0x08];
    FVector ViewOrigin;                   // 0x194
    BYTE unk_1a0[0x1bc - 0x1a0];
};

class FLevelSceneNode : public FSceneNode {
public:
    virtual void VirtualSlot9();
    virtual UBOOL ShouldDrawActor(AActor *Actor);

    ULevel *Level;                        // 0x1bc
    UModel *Model;
    AActor *ViewActor;
    INT ViewZone;                         // 0x1c8
    INT InvisibleZone;
};

struct FZoneVisibility {
    TList<FConvexVolume *> *Portals;
    TList<FConvexVolume *> *AntiPortals;

    UBOOL FilterBox(const FBox &Box) const;
};

// One entry of the back-to-front list: a BSP node or an actor.
struct FTranslucentElement {
    UBOOL bIsBsp;
    union {
        INT iNode;
        FDynamicActor *DynamicActor;
    };
    INT unk_08[4];

    FTranslucentElement() {}
    FTranslucentElement(FDynamicActor *InActor) : bIsBsp(0), DynamicActor(InActor) {}
};

// The static mesh batches that one scene draws.
struct FStaticMeshBatchList {
    ULevel *Level;
    INT *Batches;
    INT **Elements;
    INT *NumElements;
    INT NumBatches;
};

// The client that owns the viewport.
struct FSceneClient {
    BYTE unk_00[0x50];
    UBOOL unk_50;
};

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;
    FRenderInterface *RI;
    ULevel *Level;
    UModel *Model;
    FSceneClient *Client;                            // 0x10
    TList<FDynamicActor *> **LeafActors;             // 0x14
    BYTE unk_18[0x24 - 0x18];
    FZoneVisibility Zones[64];                       // 0x24
    BYTE unk_224[0x238 - 0x224];
    FDynamicLight ***LeafLights;                     // 0x238
    FProjectorRenderInfo ***LeafProjectors;          // 0x23c
    DWORD *LeafFlags;                                // 0x240
    TList<FDynamicActor *> *Actors;                  // 0x244
    BYTE unk_248[0x250 - 0x248];
    TList<FDynamicActor *> *StaticActors;            // 0x250
    TList<FTranslucentElement> *Translucent;         // 0x254
    BYTE unk_258[4];
    TList<FDynamicActor *> *GlassActors;             // 0x25c
    TList<FDynamicActor *> *AdditionalActors;        // 0x260
    TList<FDynamicActor *> *FadedActors;             // 0x264
    TList<FDynamicActor *> *LightBeamActors;         // 0x268
    FStaticMeshBatchList Batches;                    // 0x26c
};

// The actors whose coronas the frame draws.
class FCoronaActorTable {
public:
    void AddItem(AActor *Actor);
};

extern FCoronaActorTable GCoronaActors;
extern const FLOAT GOpaqueLimit;

UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor);
void AddStaticMeshBatches(FStaticMeshBatchList *Batches, FDynamicActor *DynamicActor,
                          FLevelSceneNode *SceneNode, FRenderInterface *RI);
void AddStaticMeshAndProjectorBatches(FStaticMeshBatchList *Batches, FDynamicActor *DynamicActor,
                                      FLevelSceneNode *SceneNode, FRenderInterface *RI);
void AddLeafActors(FLevelRenderState *State, INT iLeaf, AActor *LightActor);

#endif
