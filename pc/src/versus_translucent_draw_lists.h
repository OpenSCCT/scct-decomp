// versus_translucent_draw_lists.h -- types for drawing what a level sorts from back to front (Versus)
//
// Member names come from the script classes of the retail packages where they list the offset and
// from the other render sources of this program. The rest is named by offset.
//
// The same types as versus_translucent_render.h, except that a list frees its memory through a
// function that throws nothing. Retail shows this: the draw list's own destructor (0x135ac0) needs
// no exception frame for its base.
#ifndef VERSUS_TRANSLUCENT_DRAW_LISTS_H
#define VERSUS_TRANSLUCENT_DRAW_LISTS_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_arrays.h"
#include "versus_malloc.h"
#include "versus_scene_list.h"

struct FVector {
    FLOAT X, Y, Z;
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FSphere : public FPlane {
};

struct FMatrix {
    FLOAT M[4][4];
};

class AActor;
class UViewport;
class FRenderTarget;
class FDynamicLight;
class FLevelSceneNode;
class FProjectorRenderInfo;
struct FDynamicLightList;
struct FDynamicActor;
struct FLevelRenderState;
struct FViewFrustum;

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void SetCullMode(INT Mode);
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28(INT Arg0);
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c();
    virtual void Slot40();
    virtual void Slot44(BYTE Effect, const FSphere &Bounds, const FVector &ViewOrigin);
    virtual void Slot48();
    virtual void Slot4c();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void SetRenderPass(INT Pass);
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();

    BYTE unk_04[0x10 - 0x04];
    INT CurrentPass;
};

struct FDynamicActor {
    AActor *Actor;
    INT Revision;
    FLOAT Determinant;
    BYTE unk_0c[0xa8 - 0x0c];
    FSphere BoundingSphere; // 0xa8
    BYTE unk_b8[0xc4 - 0xb8];
    UBOOL unk_c4;
    BYTE unk_c8[0xe8 - 0xc8];
    FDynamicLightList *Lights;                // 0xe8
    BYTE unk_ec[8];
    TList<FProjectorRenderInfo *> *Projectors; // 0xf4

    void UpdateLightFade(FLevelSceneNode *SceneNode);
    void Render(FLevelSceneNode *SceneNode, FDynamicLightList *InLights, void *InProjectors,
                FRenderInterface *RI, INT Pass, void *PostActors);
};

class AActor {
public:
    BYTE unk_00[0x2e7];
    BYTE GlassEffect;       // 0x2e7
    BYTE unk_2e8[0x2f8 - 0x2e8];
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x4fc - 0x2f8];
    INT RendMap;            // 0x4fc
};

// The vision mode that draws dynamic lights.
enum { REN_DynLight = 5 };

struct FBspNode {
    BYTE unk_00[0x50];
    short iSection;         // 0x50
    BYTE unk_52[0x5c - 0x52];
};

class UModel {
public:
    BYTE unk_00[0x54];
    TArray<FBspNode> Nodes; // 0x54
};

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor; // 0x30
    BYTE unk_34[0x154 - 0x34];
    UBOOL bHitTesting;      // 0x154
};

class FSceneNode {
public:
    virtual ~FSceneNode();

    UViewport *Viewport;
    FRenderTarget *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
    FMatrix WorldToCamera;  // 0x14
    FMatrix CameraToWorld;
    FMatrix CameraToScreen;
    FMatrix ScreenToCamera;
    FMatrix WorldToScreen;
    FMatrix ScreenToWorld;
    FVector ViewOrigin;     // 0x194
    FVector CameraX;
    FVector CameraY;
    FLOAT Determinant;      // 0x1b8
};

class FLevelSceneNode : public FSceneNode {
};

class FProjectorRenderBatch {
public:
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);
};

extern TList<FProjectorRenderBatch *> *GProjectorList;

// Frees a block of the engine's memory. The name is invented.
inline void FreeBlock(void *Block) throw()
{
    GMalloc->Free(Block);
}

// The nodes of one BSP section. It frees its node list, also when that is not its own.
class FBspNodeList {
public:
    UModel *Model;
    INT SectionIndex;
    INT NumNodes;
    INT NumTriangles;
    INT *Nodes;             // 0x10

    FBspNodeList(UModel *InModel)
        : Model(InModel), SectionIndex(-1), NumNodes(0), NumTriangles(0), Nodes(0) {}
    ~FBspNodeList()
    {
        if (Nodes)
            FreeBlock(Nodes);
    }
};

class FBspDrawList : public FBspNodeList {
public:
    void *LightDrawLists;   // 0x14

    FBspDrawList(UModel *InModel) : FBspNodeList(InModel), LightDrawLists(0) {}
    ~FBspDrawList()
    {
        if (LightDrawLists)
            FreeBlock(LightDrawLists);
    }

    void AddLitNode(INT iNode, FDynamicLight **Lights, INT NumLights,
                    FProjectorRenderInfo **Projectors, INT NumProjectors,
                    FLevelSceneNode *SceneNode);
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI, DWORD Flags);
};

// One entry of the back-to-front list: a BSP node with its lights and projectors, or an actor.
struct FTranslucentElement {
    UBOOL bIsBsp;
    union {
        INT iNode;
        FDynamicActor *DynamicActor;
    };
    FDynamicLight **Lights;
    INT NumLights;
    FProjectorRenderInfo **Projectors;
    INT NumProjectors;
};

// The static mesh batches that one scene draws.
struct FStaticMeshBatchList {
    BYTE unk_00[0x10];
    INT unk_10;

    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);
};

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;
    FRenderInterface *RI;
    BYTE unk_08[4];
    UModel *Model;                           // 0x0c
    BYTE unk_10[0x254 - 0x10];
    TList<FTranslucentElement> *Translucent; // 0x254
    TList<FDynamicActor *> *PostActors;      // 0x258
    BYTE unk_25c[0x26c - 0x25c];
    FStaticMeshBatchList Batches;            // 0x26c
    BYTE unk_280[0x298 - 0x280];
};

// The coronas on screen (versus_corona_render.h).
class FCoronaRenderer {
public:
    void Render(FSceneNode *SceneNode, FRenderInterface *RI);
};

extern FCoronaRenderer GCoronaRenderer; // 0x10ca7068
extern INT GFirstStaticMeshPass;        // 0x10c92290
extern INT GNumStaticMeshPasses;        // 0x10c4757c

// DrawActor, 0x1371d0 (its recorded source is versus_level_projectors.cpp)
void DrawActor(FLevelRenderState *State, FDynamicActor *Actor, UBOOL UpdateLights, INT Pass);

// CollectActorLights, 0x137610 (versus_actor_light_collection.cpp)
UBOOL CollectActorLights(FLevelRenderState *State, FDynamicActor *Actor,
                         const FViewFrustum &ViewFrustum);

// AddStaticMeshAndProjectorBatches, 0x14e040 (versus_static_mesh_projector_batches.cpp)
void AddStaticMeshAndProjectorBatches(FStaticMeshBatchList *Batches, FDynamicActor *Actor,
                                      FLevelSceneNode *SceneNode, FRenderInterface *RI);

#endif
