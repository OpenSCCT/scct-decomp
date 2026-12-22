// versus_leaf_actors.h -- types for collecting the visible actors of one BSP leaf (Versus)
//
// Member names come from the script classes of the retail packages where they list the offset.
// Members this function does not touch are named by offset.
#ifndef VERSUS_LEAF_ACTORS_H
#define VERSUS_LEAF_ACTORS_H

typedef unsigned char BYTE;
typedef unsigned short _WORD;
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned int size_t;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;

template <class T> inline T Square(const T A) { return A * A; }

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

inline void *operator new(size_t Size, FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    return Mem.PushBytes(Size * Count, Align);
}

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
};

template <class T> struct TList {
    T Element;
    TList *Next;

    TList(const T &InElement, TList *InNext) : Element(InElement), Next(InNext) {}
};

class FVector {
public:
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

inline FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    return Square(V2.X - V1.X) + Square(V2.Y - V1.Y) + Square(V2.Z - V1.Z);
}

class FPlane : public FVector {
public:
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V) : FVector(V), W(0.f) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
    FPlane operator-(const FPlane &V) const { return FPlane(X - V.X, Y - V.Y, Z - V.Z, W - V.W); }
};

class FSphere : public FPlane {
public:
    FSphere() {}
};

class FBox {
public:
    FVector Min;
    FVector Max;

    FBox() {}
    FBox(const FVector &InMin, const FVector &InMax);
    FBox &operator+=(const FVector &Other);
    void GetCenterAndExtents(FVector &Center, FVector &Extents) const;
};

class FConvexVolume {
public:
    FPlane BoundingPlanes[32];
    INT NumPlanes;

    BYTE BoxCheck(const FVector &Origin, const FVector &Extent) const;
};

class AActor;
class ULevel;
class UModel;
class UViewport;
class FRenderInterface;
class FLevelSceneNode;
struct FDynamicLight;
struct FProjectorRenderInfo;

// The drawing record of one actor.
class FDynamicActor {
public:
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

struct FBatchReference {
    INT BatchIndex;
    INT ElementIndex;
};

enum { DT_StaticMesh = 8, DT_AntiPortal = 11 };
enum { FS_Maybe, FS_Yes, FS_No };

class AActor {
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
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual FLOAT WorldLightRadius();     // slot 28

    BYTE unk_04[0x80 - 0x04];
    FVector Location;                     // 0x80
    BYTE unk_8c[0xfc - 0x8c];
    FLOAT LightRadius;                    // 0xfc
    UStaticMesh *StaticMesh;              // 0x100
    BYTE unk_104[0x12c - 0x104];
    FDynamicActor *ActorRenderData;       // 0x12c
    BYTE unk_130[4];
    INT RenderRevision;                   // 0x134
    TArray<FBatchReference> StaticSectionBatches; // 0x138
    BYTE unk_144[0x170 - 0x144];
    FLOAT HeatOpacity;                    // 0x170
    BYTE unk_174[0x180 - 0x174];
    FLOAT EMFOpacity;                     // 0x180
    BYTE unk_184[0x210 - 0x184];
    TArray<FProjectorRenderInfo *> Projectors; // 0x210
    BYTE unk_21c[0x254 - 0x21c];
    FLOAT CullDistance;                   // 0x254
    BYTE unk_258[4];
    TArray<AActor *> ManualExcludes;      // 0x25c
    BYTE unk_268[0x2d9 - 0x268];
    BYTE DrawType;                        // 0x2d9
    BYTE unk_2da[0x2df - 0x2da];
    BYTE StaticFilterState;               // 0x2df
    BYTE unk_2e0[0x2e7 - 0x2e0];
    BYTE GlassEffect;                     // 0x2e7
    BITFIELD unk_2e8_b0 : 4;              // 0x2e8
    BITFIELD bCorona : 1;
    BITFIELD unk_2e8_b5 : 2;
    BITFIELD bUseDynamicLights : 1;
    BITFIELD unk_2e8_b8 : 3;
    BITFIELD bStatic : 1;
    BITFIELD unk_2e8_b12 : 1;
    BITFIELD bHideInNormalVision : 1;
    BITFIELD unk_2e8_b14 : 3;
    BITFIELD bDynamicLight : 1;
    BITFIELD unk_2e8_b18 : 14;
    BITFIELD unk_2ec_b0 : 17;             // 0x2ec
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 11;
    BITFIELD bIgnoreEchelonLighting : 1;
    BITFIELD bIgnoreDynamicEchelonLighting : 1;
    BITFIELD unk_2ec_b31 : 1;
    BYTE unk_2f0[0x2f8 - 0x2f0];

    FDynamicActor *GetActorRenderData();
    void RebuildRenderData();
    bool IsBatchedStaticMesh() const  // 0xf8840
    {
        return DrawType == DT_StaticMesh && bStatic && Projectors.Num() == 0;
    }
};

// The vision modes: heat and electromagnetic fields.
enum { REN_DynLight = 5, REN_Heat = 0x24, REN_EMF = 0x26 };

class APlayerController : public AActor {
public:
    BYTE unk_2f8[0x308 - 0x2f8];
    FLOAT FovAngle;                       // 0x308
    BYTE unk_30c[0x4fc - 0x30c];
    INT RendMap;                          // 0x4fc
};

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
extern INT GVisibilityTag;
extern const FLOAT GOpaqueLimit;

UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor);
void AddStaticMeshBatches(FStaticMeshBatchList *Batches, FDynamicActor *DynamicActor,
                          FLevelSceneNode *SceneNode, FRenderInterface *RI);
void AddStaticMeshAndProjectorBatches(FStaticMeshBatchList *Batches, FDynamicActor *DynamicActor,
                                      FLevelSceneNode *SceneNode, FRenderInterface *RI);
void AddLeafActors(FLevelRenderState *State, INT iLeaf, AActor *LightActor);

#endif
