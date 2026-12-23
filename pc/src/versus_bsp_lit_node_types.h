// versus_bsp_lit_node_types.h -- the types that adding one BSP node to a draw list reads: the model,
// the lights and the projectors that reach the node (Versus 0x14e9f0)
//
// Script class members carry their script names. The other names are invented from the role.
#ifndef VERSUS_BSP_LIT_NODE_TYPES_H
#define VERSUS_BSP_LIT_NODE_TYPES_H

#include "versus_mem_stack.h"
#include "versus_scene_list.h"
#include "versus_integer_types.h"

enum { INDEX_NONE = -1 };

template <class T> inline T Square(const T A) { return A * A; }

template <class T> inline T *New(FMemStack &Mem, INT Count = 1, INT Align = 8)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), Align);
}

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
    FPlane operator*(FLOAT Scale) const
    {
        return FPlane(X * Scale, Y * Scale, Z * Scale, W * Scale);
    }
};

struct FSphere : public FPlane {
};

struct FMatrix {
    FLOAT M[4][4];
};

#include "versus_projector_batch.h"
#include "versus_projector_render_info.h"

// Two more bits of FProjectorRenderInfo::ProjectorFlags. The first is named after the script member
// bProjectOnUnlit: it lets a projector reach unlit surfaces. The other skips the first plane of the
// frustum.
enum {
    PRF_ProjectOnUnlit = 0x02,
    PRF_unk_40 = 0x40
};

#include "versus_poly.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

void operator delete(void *Memory);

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
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
};

class UClass;

class UObject {
public:
    BYTE unk_0[0x24];
    UClass *Class;

    UBOOL IsA(const UClass *Base) const;
};

class UClass : public UObject {
public:
    UClass *SuperField;
};

inline UBOOL UObject::IsA(const UClass *Base) const
{
    for (UClass *TempClass = Class; TempClass; TempClass = TempClass->SuperField) {
        if (TempClass == Base)
            return 1;
    }
    return 0;
}

template <class T> inline T *Cast(UObject *Object)
{
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : 0;
}

class UMaterial : public UObject {
};

class UShader : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x50 - 0x28];
    UMaterial *Opacity;
    BYTE unk_54[0x70 - 0x54];
    BITFIELD TwoSided : 1;
};

class UTexture : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0xb4 - 0x28];
    BITFIELD bMasked : 1;
    BITFIELD bAlphaTexture : 1;
};

enum EFrameBufferBlending {
    FB_AlphaBlend = 2
};

class UFinalBlend : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x50 - 0x28];
    BYTE FrameBufferBlending;
    BITFIELD ZWrite : 1;
    BITFIELD ZTest : 1;
    BITFIELD AlphaTest : 1;
    BITFIELD TwoSided : 1;
};

enum ELightEffect {
    LE_Sunlight = 19
};

class ALevelInfo;

struct FPointRegion {
    class AZoneInfo *Zone;
    INT iLeaf;
    BYTE ZoneNumber;
};

class AActor {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21(); virtual void VirtualSlot22(); virtual void VirtualSlot23();
    virtual void VirtualSlot24(); virtual void VirtualSlot25(); virtual void VirtualSlot26();
    virtual void VirtualSlot27(); virtual void VirtualSlot28(); virtual void VirtualSlot29();
    virtual void VirtualSlot30(); virtual void VirtualSlot31(); virtual void VirtualSlot32();
    virtual void VirtualSlot33(); virtual void VirtualSlot34(); virtual void VirtualSlot35();
    virtual void VirtualSlot36(); virtual void VirtualSlot37(); virtual void VirtualSlot38();
    virtual void VirtualSlot39(); virtual void VirtualSlot40(); virtual void VirtualSlot41();
    virtual void VirtualSlot42(); virtual void VirtualSlot43(); virtual void VirtualSlot44();
    virtual void VirtualSlot45(); virtual void VirtualSlot46(); virtual void VirtualSlot47();
    virtual void VirtualSlot48(); virtual void VirtualSlot49(); virtual void VirtualSlot50();
    virtual void VirtualSlot51(); virtual void VirtualSlot52(); virtual void VirtualSlot53();
    virtual void VirtualSlot54(); virtual void VirtualSlot55(); virtual void VirtualSlot56();
    virtual void VirtualSlot57(); virtual void VirtualSlot58(); virtual void VirtualSlot59();
    virtual void VirtualSlot60(); virtual void VirtualSlot61(); virtual void VirtualSlot62();
    virtual void VirtualSlot63(); virtual void VirtualSlot64(); virtual void VirtualSlot65();
    virtual void VirtualSlot66(); virtual void VirtualSlot67(); virtual void VirtualSlot68();
    virtual void VirtualSlot69(); virtual void VirtualSlot70(); virtual void VirtualSlot71();
    virtual void VirtualSlot72(); virtual void VirtualSlot73(); virtual void VirtualSlot74();
    virtual void VirtualSlot75(); virtual void VirtualSlot76(); virtual void VirtualSlot77();
    virtual void VirtualSlot78();
    virtual AActor *GetViewTarget();

    BYTE unk_4[0x1a0 - 0x4];
    ALevelInfo *Level;
    BYTE unk_1a4[0x1ac - 0x1a4];
    FPointRegion Region;
    BYTE unk_1b8[0x2d2 - 0x1b8];
    BYTE LightEffect;
    BYTE unk_2d3[0x2e8 - 0x2d3];
    BITFIELD unk_2e8_b0 : 9;
    BITFIELD bAffectOwnZoneOnly : 1;
};

class ALevelInfo : public AActor {
public:
    BYTE unk_2ec[0x3b0 - 0x2ec];
    FLOAT TimeSeconds;
};

class APlayerController : public AActor {
};

class UViewport {
public:
    BYTE unk_0[0x30];
    APlayerController *Actor;
};

class FLevelSceneNode {
public:
    void *VTable;
    UViewport *Viewport;
};

// A part of a static mesh or of a BSP node, cut to a projector's frustum.
struct FStaticProjectorPoint {
    FVector Position;
    FLOAT Alpha;
};

struct FProjectorUV {
    FLOAT U, V;
};

struct FStaticProjectorInfo {
    FProjectorRenderInfo *RenderInfo;
    UMaterial *BaseMaterial;
    TArray<FStaticProjectorPoint> Vertices;
    TArray<FProjectorUV> BaseUVs;
    TArray<_WORD> Indices;
    UBOOL bTwoSided;

    ~FStaticProjectorInfo();
};

class FStaticProjectorPrimitive : public FProjectorPrimitive {
public:
    FStaticProjectorInfo *ProjectorInfo;

    FStaticProjectorPrimitive(FStaticProjectorInfo *Info) : ProjectorInfo(Info)
    {
        NumVertices = Info->Vertices.Num();
        NumIndices = Info->Indices.Num();
    }

    virtual void GetIndices(_WORD *Dest, _WORD BaseVertex);
    virtual void GetVertices(void *Dest);
};

// The cut part of a BSP node, a triangle fan.
class FBspStaticProjectorPrimitive : public FStaticProjectorPrimitive {
public:
    FBspStaticProjectorPrimitive(FStaticProjectorInfo *Info) : FStaticProjectorPrimitive(Info)
    {
        NumIndices = (Info->Vertices.Num() - 2) * 3;
    }

    virtual void GetIndices(_WORD *Dest, _WORD BaseVertex);
};

// A BSP node's polygon clipped to a projector's frustum in this frame.
class FProjectorPolygonStream : public FProjectorPrimitive {
public:
    UMaterial *BaseMaterial;
    FProjectorRenderInfo *RenderInfo;
    FVector *Vertices;
    FVector Normal;

    FProjectorPolygonStream(UMaterial *InBaseMaterial, FProjectorRenderInfo *InRenderInfo,
                            FVector *InVertices, INT InNumVertices, FVector InNormal)
        : BaseMaterial(InBaseMaterial)
    {
        Normal = InNormal;
        RenderInfo = InRenderInfo;
        Vertices = InVertices;
        NumVertices = InNumVertices;
        NumIndices = (NumVertices - 2) * 3;
    }

    virtual void GetIndices(_WORD *Dest, _WORD BaseVertex);
    virtual void GetVertices(void *Dest);
};

enum EPolyFlags {
    PF_TwoSided = 0x00000100,
    PF_Unlit = 0x00400000
};

struct FBspSurf {
    BYTE unk_0[0x14];
    DWORD PolyFlags;
    BYTE unk_18[0x2c - 0x18];
};

struct FBspNode {
    FPlane Plane;
    FSphere Sphere;
    BYTE unk_20[0x28 - 0x20];
    INT iVertPool;
    INT iSurf;
    BYTE unk_30[0x40 - 0x30];
    TArray<FStaticProjectorInfo *> Projectors;
    BYTE unk_4c[0x52 - 0x4c];
    SWORD iSectionVertex;
    BYTE unk_54[4];
    BYTE iZone[2];
    BYTE NumVertices;
    BYTE NodeFlags;
};

struct FBspSection {
    BYTE unk_0[0x1c];
    INT NumNodes;
    UMaterial *Material;
    DWORD PolyFlags;
    INT iLightMap;
    BYTE unk_2c[0x38 - 0x2c];
};

struct FVert {
    SWORD pVertex;
};

class UModel {
public:
    BYTE unk_0[0x54];
    TArray<FBspNode> Nodes;
    BYTE unk_60[4];
    TArray<FVert> Verts;
    BYTE unk_70[0x84 - 0x70];
    TArray<FVector> Points;
    BYTE unk_90[4];
    TArray<FBspSurf> Surfs;
    BYTE unk_a0[0xd4 - 0xa0];
    TArray<FBspSection> Sections;
};

class FDynamicLight {
public:
    AActor *Actor;
    INT Revision;
    FPlane Color;
    FVector Position;
    FVector Direction;
    FLOAT Radius;
    BITFIELD Dynamic : 1;
};

// The nodes of one section that are drawn together.
class FBspNodeList {
public:
    UModel *Model;
    INT iSection;
    INT NumNodes;
    INT NumTriangles;
    INT *Nodes;

    FBspNodeList(UModel *InModel, INT InSection);
    void AddNode(INT iNode)
    {
        FBspNode &Node = Model->Nodes(iNode);
        if (Node.iSectionVertex != INDEX_NONE) {
            Nodes[NumNodes++] = iNode;
            NumTriangles += Node.NumVertices - 2;
        }
    }
};

// Those that one dynamic light reaches.
class FBspLightDrawList : public FBspNodeList {
public:
    FDynamicLight *Light;

    FBspLightDrawList(const FBspNodeList &DrawList, FDynamicLight *InLight);
};

// The nodes of a section with the lists of the lights that reach them.
class FBspDrawList : public FBspNodeList {
public:
    TList<FBspLightDrawList *> *LightDrawLists;

    void AddLitNode(INT iNode, FDynamicLight **Lights, INT NumLights,
                    FProjectorRenderInfo **Projectors, INT NumProjectors,
                    FLevelSceneNode *SceneNode);
};

#endif
