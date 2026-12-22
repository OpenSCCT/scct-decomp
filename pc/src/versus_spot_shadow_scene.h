// versus_spot_shadow_scene.h -- what the shadow map of a spot light reads and keeps (Versus)
//
// Member names of actors, pawns and controllers come from the script classes of the retail
// packages. Names of the native structures are invented unless another source file proves them.
#ifndef VERSUS_SPOT_SHADOW_SCENE_H
#define VERSUS_SPOT_SHADOW_SCENE_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef short SWORD;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;

enum { INDEX_NONE = -1 };

#include "versus_app_memzero.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};

extern FMalloc *GMalloc;

// The frame memory stack.
class FMemStack {
public:
    struct FTaggedMemory {
        FTaggedMemory *Next;
        INT DataSize;
        BYTE Data[1];
    };

    BYTE *Top;
    BYTE *End;
    INT DefaultChunkSize;
    FTaggedMemory *TopChunk;

    static FTaggedMemory *UnusedChunks;

    BYTE *AllocateNewChunk(INT MinSize);

    BYTE *PushBytes(INT AllocSize, INT Align)
    {
        BYTE *Result = (BYTE *)(((INT)Top + (Align - 1)) & ~(Align - 1));
        Top = Result + AllocSize;
        if (Top > End) {
            AllocateNewChunk(AllocSize + Align);
            Result = (BYTE *)(((INT)Top + (Align - 1)) & ~(Align - 1));
            Top = Result + AllocSize;
        }
        return Result;
    }
};

extern FMemStack GSceneMem;

// Retail expands this at every use in 0x137f70, also at the rarely reached ones.
__forceinline void *operator new(unsigned int Size, FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    return Mem.PushBytes(Size * Count, Align);
}

template <class T> inline T *New(FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), Align);
}

template <class T> inline T *NewZeroed(FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    BYTE *Result = Mem.PushBytes(Count * sizeof(T), Align);
    appMemzero(Result, Count * sizeof(T));
    return (T *)Result;
}

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize)
    {
        INT Index = ArrayNum;
        if ((ArrayNum += Count) > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (Data == 0)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    void Empty(INT ElementSize, INT Slack);
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
    // Retail expands this at every use in 0x137f70.
    __forceinline INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

template <class T> struct TList {
    T Element;
    TList *Next;

    TList(T InElement, TList *InNext) : Element(InElement), Next(InNext) {}
};

class FVector {
public:
    FLOAT X, Y, Z;
};

struct FPlane : public FVector {
    FLOAT W;

    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

struct FSphere : public FPlane {
};

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;
};

struct FMatrix {
    FLOAT M[4][4];

    FLOAT Determinant() const throw();
    FMatrix Inverse() const throw();
    FMatrix operator*(const FMatrix &Other) const throw();
};

extern FMatrix GIdentityMatrix;

// The same structure as in versus_view_frustum.h.
struct FViewFrustum {
    FVector Vertices[8];
    FPlane Planes[6];

    UBOOL SphereCheck(const FSphere &Sphere) const;
};

class AActor;
class FRenderInterface;
class FSceneNode;
class FLevelSceneNode;
class UModel;
class UViewport;
struct FLevelRenderState;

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
    virtual void SetRenderPass(INT Pass);
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();

    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }

    BYTE unk_04[0x14 - 0x04];
    FRenderTransformTarget *TransformTarget; // 0x14
    BYTE unk_18[0x24 - 0x18];
    UBOOL bInverseDepthTest;                 // 0x24
};

// The render data of a light, kept at AActor::LightRenderData.
class FDynamicLight {
public:
    AActor *Actor;
    BYTE unk_04[0x34 - 0x04];
    BITFIELD unk_34_b0 : 6;
    BITFIELD bStaticShadowCached : 1; // 0x34
    BITFIELD unk_34_b7 : 25;
    BYTE unk_38[0x50 - 0x38];
};

class FSpotShadowLight : public FDynamicLight {
public:
    FViewFrustum Frustum;             // 0x50
    BYTE unk_110[0x120 - 0x110];
    FMatrix WorldToCamera;            // 0x120
    FMatrix CameraToScreen;           // 0x160
    BYTE unk_1a0[0x280 - 0x1a0];
    TArray<INT> StaticLeaves;         // 0x280
    TArray<INT> StaticNodes;          // 0x28c
    TArray<INT> StaticZones;          // 0x298
};

class FDynamicActor {
public:
    AActor *Actor;
    INT Revision;            // 0x04
    FLOAT Determinant;       // 0x08
    INT VisibilityTag;       // 0x0c
    BYTE unk_10[0xa8 - 0x10];
    FSphere BoundingSphere;  // 0xa8
    BYTE unk_b8[0xe8 - 0xb8];
    void *Lights;            // 0xe8
    BYTE unk_ec[0xf4 - 0xec];
    void *Projectors;        // 0xf4

    FDynamicActor(AActor *InActor);
    void UpdateLightFade(FLevelSceneNode *SceneNode);
    void Render(FSceneNode *SceneNode, void *InLights, void *InProjectors, FRenderInterface *RI,
                INT Pass, TList<FDynamicActor *> **PostActors);
};

struct FStaticMeshSection {
    BYTE unk_00[0x20];
};

class UStaticMesh {
public:
    BYTE unk_00[0x50];
    TArray<FStaticMeshSection> Sections; // 0x50
    BYTE unk_5c[0x148 - 0x5c];
    INT unk_148;
};

struct FStaticMeshBatchIndex {
    INT BatchIndex;
    INT ElementIndex;
};

class AActor {
public:
    BYTE unk_00[0x80];
    FVector Location;                    // 0x80
    BYTE unk_8c[0x100 - 0x8c];
    UStaticMesh *StaticMesh;             // 0x100
    BYTE unk_104[0x12c - 0x104];
    FDynamicActor *ActorRenderData;      // 0x12c
    FDynamicLight *LightRenderData;
    INT RenderRevision;                  // 0x134
    TArray<FStaticMeshBatchIndex> StaticSectionBatches; // 0x138
    BYTE unk_144[0x194 - 0x144];
    class APawn *Instigator;             // 0x194
    BYTE unk_198[0x1a0 - 0x198];
    AZoneInfo *Level;                    // 0x1a0
    class ULevel *XLevel;                // 0x1a4
    BYTE unk_1a8[0x1ac - 0x1a8];
    FPointRegion Region;                 // 0x1ac
    BYTE unk_1b8[0x210 - 0x1b8];
    TArray<void *> Projectors;           // 0x210
    BYTE unk_21c[0x25c - 0x21c];
    TArray<AActor *> IgnoredEchelonLights; // 0x25c
    BYTE unk_268[0x2d9 - 0x268];
    BYTE DrawType;                       // 0x2d9
    BYTE unk_2da[0x2df - 0x2da];
    BYTE StaticFilterState;              // 0x2df
    BYTE unk_2e0[0x2e7 - 0x2e0];
    BYTE GlassEffect;                    // 0x2e7
    BITFIELD unk_2e8_b0 : 6;             // 0x2e8
    BITFIELD bTorchLightHack : 1;
    BITFIELD unk_2e8_b7 : 2;
    BITFIELD bAffectOwnZoneOnly : 1;
    BITFIELD unk_2e8_b10 : 1;
    BITFIELD bStatic : 1;
    BITFIELD unk_2e8_b12 : 1;
    BITFIELD bHideInNormalVision : 1;
    BITFIELD unk_2e8_b14 : 3;
    BITFIELD bDynamicLight : 1;
    BITFIELD unk_2e8_b18 : 14;
    BITFIELD unk_2ec_b0 : 29;            // 0x2ec
    BITFIELD bIgnoreEchelonLighting : 1;
    BITFIELD bIgnoreDynamicEchelonLighting : 1;
    BITFIELD unk_2ec_b31 : 1;
    BYTE unk_2f0[0x2f8 - 0x2f0];

    FDynamicActor *GetActorRenderData();
    void RebuildActorRenderData();
};

class APawn : public AActor {
public:
    BYTE unk_2f8[0x4ac - 0x2f8];
    BITFIELD unk_4ac_b0 : 22;            // 0x4ac
    BITFIELD bIgnoreOwnEchelonLights : 1;
    BITFIELD unk_4ac_b23 : 9;
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x2fc - 0x2f8];
    APawn *Pawn;                         // 0x2fc
    BYTE unk_300[0x4fc - 0x300];
    INT RendMap;                         // 0x4fc
    BYTE unk_500[0x5f0 - 0x500];
    BITFIELD bBehindView : 1;            // 0x5f0
    BITFIELD unk_5f0_b1 : 31;
};

enum EFilterState { FS_Maybe, FS_Yes, FS_No };
enum { DT_StaticMesh = 8 };
// The render map of the shadow scenes. Its original name is not established.
enum { REN_23 = 0x23 };

struct FBspNode {
    FPlane Plane;
    BYTE unk_10[0x30 - 0x10];
    INT iChild[2];       // 0x30
    BYTE unk_38[0x4c - 0x38];
    SWORD iLeaf[2];      // 0x4c
    SWORD iSection;
    SWORD iFirstVertex;  // 0x52
    BYTE unk_54[0x58 - 0x54];
    BYTE iZone[2];       // 0x58
    BYTE NumVertices;    // 0x5a
    BYTE unk_5b;
};

struct FBspSection {
    BYTE unk_00[0x1c];
    INT NumNodes;        // 0x1c
    BYTE unk_20[0x38 - 0x20];
};

class UModel {
public:
    BYTE unk_00[0x54];
    TArray<FBspNode> Nodes;       // 0x54
    BYTE unk_60[0xbc - 0x60];
    TArray<DWORD> Leaves;         // 0xbc
    BYTE unk_c8[0xd4 - 0xc8];
    TArray<FBspSection> Sections; // 0xd4

    void BuildRenderData();
    FPointRegion PointRegion(AZoneInfo *Zone, const FVector &Location) const throw();
};

class UEngine {
public:
    BYTE unk_00[0xa4];
    BITFIELD unk_a4_b0 : 1;
    BITFIELD unk_a4_b1 : 1;
};

struct FStaticMeshBatch {
    BYTE unk_00[0x08];
    TArray<INT> Elements; // 0x08
    BYTE unk_14[0x48 - 0x14];
};

class ULevel {
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;                    // 0x2c
    BYTE unk_38[0xf0 - 0x38];
    UEngine *Engine;                            // 0xf0
    BYTE unk_f4[0x13c - 0xf4];
    UModel *Model;                              // 0x13c
    BYTE unk_140[0x4a74 - 0x140];
    TArray<FStaticMeshBatch> StaticMeshBatches; // 0x4a74
    TArray<TArray<AActor *> > LeafStaticActors; // 0x4a80
    BYTE unk_4a8c[0x4ae0 - 0x4a8c];
    INT unk_4ae0;

    void BuildRenderData();
};

class FRenderTarget;

class UViewport {
public:
    BYTE unk_00[0x30];
    APlayerController *Actor;     // 0x30
    BYTE unk_34[0x14c - 0x34];
    INT Precaching;               // 0x14c
};

// The target of a scene and the scene that contains it.
struct FSceneNodeLink {
    UViewport *Viewport;
    FRenderTarget *RenderTarget;
    class FSceneNode *Parent;
    INT Recursion;

    FSceneNodeLink(FRenderTarget *InRenderTarget, UViewport *InViewport)
    {
        Parent = 0;
        Viewport = InViewport;
        RenderTarget = InRenderTarget;
        Recursion = 0;
    }
    ~FSceneNodeLink();
};

class FSceneNode : public FSceneNodeLink {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void Render(FRenderInterface *RI, INT Arg);
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();

    FMatrix WorldToCamera;        // 0x14
    FMatrix CameraToWorld;
    FMatrix CameraToScreen;       // 0x94
    FMatrix ScreenToCamera;
    FMatrix WorldToScreen;        // 0x114
    FMatrix ScreenToWorld;
    FVector ViewOrigin;           // 0x194
    FVector CameraX;
    FVector CameraY;
    FLOAT Determinant;            // 0x1b8

    FSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget)
        : FSceneNodeLink(InRenderTarget, InViewport)
    {
    }
};

class FLevelSceneNode : public FSceneNode {
public:
    virtual void VirtualSlot9();
    virtual UBOOL ShouldDrawActor(AActor *Actor);

    ULevel *Level;                // 0x1bc
    UModel *Model;                // 0x1c0
    AActor *ViewActor;            // 0x1c4
    INT ViewZone;                 // 0x1c8
    INT InvisibleZone;
    DWORD StencilRef;
    FLevelRenderState *RenderState; // 0x1d4

    FLevelSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget);
};

// The scene that a spot light sees.
class FSpotShadowSceneNode : public FLevelSceneNode {
public:
    FLevelSceneNode *ViewScene;   // 0x1d8
    AActor *LightActor;           // 0x1dc

    FSpotShadowSceneNode(UViewport *InViewport, FRenderTarget *InRenderTarget,
                         AActor *InLightActor, FLevelSceneNode *InViewScene, UBOOL bFlip);
};

// The nodes of one BSP section that are visible.
class FBspDrawList {
public:
    UModel *Model;
    INT SectionIndex;
    INT NumNodes;
    INT NumTriangles;
    INT *Nodes;       // 0x10

    FBspDrawList(UModel *InModel, INT InSectionIndex);
    void AddNode(INT iNode)
    {
        const FBspNode &Node = Model->Nodes(iNode);
        if (Node.iFirstVertex != INDEX_NONE) {
            Nodes[NumNodes++] = iNode;
            NumTriangles += Node.NumVertices - 2;
        }
    }
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI, UBOOL Flags);
};

class FPassBspDrawList : public FBspDrawList {
public:
    void *Projectors; // 0x14

    FPassBspDrawList(UModel *InModel, INT InSectionIndex);
};

// The static mesh batches that one scene draws.
struct FStaticMeshBatchList {
    ULevel *Level;
    INT *Batches;
    INT **Elements;
    INT *NumElements;
    INT NumBatches;

    // Retail expands this at its one use in 0x137f70.
    __forceinline void Init(ULevel *InLevel)
    {
        INT Count = InLevel->StaticMeshBatches.Num();
        Level = InLevel;
        Batches = New<INT>(GSceneMem, Count);
        INT **NewElements = New<INT *>(GSceneMem, Count);
        appMemzero(NewElements, Count * sizeof(INT *));
        Elements = NewElements;
        NumElements = New<INT>(GSceneMem, Count);
        NumBatches = 0;
    }
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);
};

void AddStaticMeshBatch(FDynamicActor *DynamicActor, FStaticMeshBatchList *Batches,
                        FLevelSceneNode *SceneNode, FRenderInterface *RI);

struct FZoneVisibility {
    void *Portals;
    void *AntiPortals;

    FZoneVisibility();
    ~FZoneVisibility();
};

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;
    FRenderInterface *RI;
    ULevel *Level;
    UModel *Model;
    INT unk_10;
    TList<FDynamicActor *> **LeafActors;   // 0x14
    TList<FDynamicActor *> *VisibleActors; // 0x18
    BYTE unk_1c[0x24 - 0x1c];
    FZoneVisibility Zones[64];             // 0x24
    TList<INT> *VisibleZones;              // 0x224
    BYTE unk_228[0x240 - 0x228];
    DWORD *LeafFlags;                      // 0x240
    TList<FDynamicActor *> *Actors;        // 0x244
    TList<FDynamicActor *> *RegularActors;
    TList<FDynamicActor *> *LightFriendlyActors;
    TList<FDynamicActor *> *StaticActors;  // 0x250
    void *Translucent;
    TList<FDynamicActor *> *PostActors;    // 0x258
    TList<FDynamicActor *> *GlassActors;   // 0x25c
    BYTE unk_260[0x26c - 0x260];
    FStaticMeshBatchList Batches;          // 0x26c
    FPassBspDrawList **SectionDrawLists;   // 0x280
    TList<INT> *SectionList;               // 0x284
    BYTE unk_288[0x298 - 0x288];

    FLevelRenderState() {}
    void DrawActor(FDynamicActor *DynamicActor, UBOOL bUpdateLights, INT Pass)
    {
        RI->PushState();
        RI->SetCullMode(SceneNode->Determinant * DynamicActor->Determinant < 0.0f);
        if (bUpdateLights && DynamicActor->Lights)
            DynamicActor->UpdateLightFade(SceneNode);
        DynamicActor->Render(SceneNode, DynamicActor->Lights, DynamicActor->Projectors, RI, Pass,
                             &PostActors);
        RI->PopState();
    }
};

extern INT GVisibilityTag; // 0x10c92298

UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor);

#endif
