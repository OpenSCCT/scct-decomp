// versus_render_level_scene.h -- types for drawing a level through one scene node (Versus)
//
// Member names come from the script classes of the retail packages where they list the offset.
// Members this function does not touch are named by offset.
#ifndef VERSUS_RENDER_LEVEL_SCENE_H
#define VERSUS_RENDER_LEVEL_SCENE_H

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef short SWORD;
typedef int INT;
typedef unsigned int size_t;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef DWORD BITFIELD;
typedef float FLOAT;
typedef double DOUBLE;
typedef unsigned __int64 QWORD;

enum { INDEX_NONE = -1 };

__declspec(noreturn) void FailAssert(const char *Expression, const char *File, INT Line);
// FAKEMATCH: the original is an assertion macro that leaves no code in this build. The shipped
// editor's copy of the function has these assertions, with this text, at these places. How this
// build compiled them out is not established; the dead call stands for it, and the bytes need it.
#define check(Expression) { if (0) FailAssert(#Expression, __FILE__, 0); }


#include "versus_app_memzero.h"

void appMemcpy(void *Dest, const void *Src, INT Count);
extern "C" void __cdecl _mm_prefetch(const char *Address, int Hint);

template <class T> inline T Square(const T A) { return A * A; }

// Timers of the shipped editor's copy, which reads the time stamp counter at these places. Their
// names are invented.
extern INT GTimerSetup, GTimerWalk, GTimerStencil;
extern DWORD *GTimers;
extern UBOOL GSlowTimer;
DWORD ReadTimer();
DWORD ReadTimeStamp();
inline DWORD GetCycles()
{
    return GSlowTimer ? ReadTimer() : ReadTimeStamp();
}
// FAKEMATCH: the original is a pair of timer macros that leave no code in this build. How it
// compiled them out is not established; the dead statements stand for it, and the bytes need them.
#define StartTimer(Timer) { if (0) GTimers[Timer] -= GetCycles(); }
#define StopTimer(Timer) { if (0) GTimers[Timer] += GetCycles() - 12; }

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};

extern FMalloc *GMalloc;

// The frame memory stack.
inline BYTE *AlignPointer(BYTE *Pointer, INT Alignment)
{
    return (BYTE *)(((INT)Pointer + (Alignment - 1)) & ~(Alignment - 1));
}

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
        BYTE *Result = AlignPointer(Top, Align);
        Top = Result + AllocSize;
        if (Top > End) {
            AllocateNewChunk(AllocSize + Align);
            Result = AlignPointer(Top, Align);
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
        const INT Index = ArrayNum;
        INT NewNum = ArrayNum + Count;
        ArrayNum = NewNum;
        if (NewNum > ArrayMax) {
            ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
            if (Data == 0)
                Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
            else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
        return Index;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
    void Realloc(INT ElementSize)
    {
        if (Data == 0)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Empty");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    void Empty(INT ElementSize, INT Slack)
    {
        ArrayNum = 0;
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            Realloc(ElementSize);
        }
    }
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    __forceinline T &operator()(INT i) { return ((T *)Data)[i]; }
    const T &operator()(INT i) const { return ((const T *)Data)[i]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~T();
        FArray::Remove(Index, Count, sizeof(T));
    }
    INT AddItem(const T &Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

template <class T> struct TList {
    T Element;
    TList *Next;

    __forceinline TList(T InElement, TList *InNext) : Element(InElement), Next(InNext) {}
};

template <class T> inline TList<T> *RemoveNext(TList<T> *Previous)
{
    TList<T> *Entry = Previous->Next;
    Previous->Next = Entry->Next;
    return Entry;
}

class FVector {
public:
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
    FPlane(const FVector &V, FLOAT InW) : FVector(V), W(InW) {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

// The reach of a box from its centre along a plane's normal.
inline FLOAT FBoxPushOut(const FVector &Normal, const FVector &Size)
{
    FLOAT X = Normal.X * Size.X;
    FLOAT Y = Normal.Y * Size.Y;
    FLOAT Z = Normal.Z * Size.Z;
    *(DWORD *)&X &= 0x7fffffff;
    *(DWORD *)&Y &= 0x7fffffff;
    *(DWORD *)&Z &= 0x7fffffff;
    return X + Y + Z;
}

struct FSphere : public FPlane {
    FSphere() {}
};

class FBox {
public:
    FVector Min;
    FVector Max;
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
};

extern FMatrix GIdentityMatrix;

struct FColor {
    BYTE R, G, B, A;

    FColor() {}
    FColor(BYTE InR, BYTE InG, BYTE InB, BYTE InA = 255) : R(InR), G(InG), B(InB), A(InA) {}
};

struct FConvexVolume {
    FPlane BoundingPlanes[32];
    INT NumPlanes;

    FConvexVolume() : NumPlanes(0) {}
};

// The same structure as in versus_view_frustum.h.
struct FViewFrustum {
    FVector Vertices[8]; // 0x00
    FPlane Planes[6];    // 0x60
    FPlane Bounds;       // 0xc0

    void Set(const FMatrix &Matrix);
    UBOOL Intersects(const FViewFrustum &Other) const;
};

class FRenderInterface;
class FSceneNode;
class FLevelSceneNode;
class UMaterial;
class AActor;
class ULevel;
class UModel;
class UViewport;
struct FLevelRenderState;
class FDynamicActor;

class FRenderTransformTarget {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void SetLight(FRenderInterface *RI, INT Index, INT Arg2, INT Arg3, INT Arg4,
                          FPlane Color);
    virtual void SetTransform(FRenderInterface *RI, INT Type, const FMatrix &Matrix);
    virtual void Slot1c();
    virtual INT SetDynamicStream(FRenderInterface *RI, INT Index, class FVertexStream *Stream);
    virtual void SetMaterial(FRenderInterface *RI, UMaterial *Material, INT Flags);
};

class FRenderInterface {
public:
    virtual void PushState();
    virtual void PopState();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Clear(UBOOL UseColor, FColor Color, UBOOL UseDepth, FLOAT Depth, UBOOL UseStencil,
                       DWORD Stencil);
    virtual void Slot14();
    virtual void Slot18();
    virtual void SetCullMode(INT Mode);
    virtual void Slot20();
    virtual void Slot24(INT Arg0, INT Arg1, INT Arg2, FColor Color);
    virtual void Slot28(INT Arg0);
    virtual void Slot2c();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3c(INT Arg0);
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48(INT Arg0, INT Arg1, INT Arg2);
    virtual void Slot4c();
    virtual void SetStencilOp(INT Test, DWORD Reference, DWORD Mask, INT FailOp, INT ZFailOp,
                              INT PassOp, DWORD WriteMask);
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5c(INT Arg0, INT Arg1);
    virtual void Slot60();
    virtual void DrawPrimitive(INT Type, INT FirstIndex, INT NumPrimitives, INT MinIndex,
                               INT MaxIndex);
    virtual void Slot68();
    virtual void SetRenderPass(INT Pass);
    virtual void Slot70();
    virtual void Slot74();
    virtual void Slot78();
    virtual void Slot7c();
    virtual void Slot80();
    virtual void Slot84();
    virtual void Slot88();
    virtual void Slot8c();
    virtual void Slot90();
    virtual void Slot94();
    virtual void Slot98();
    virtual void Slot9c(INT Arg0);

    void SetTransform(INT Type, const FMatrix &Matrix)
    {
        TransformTarget->SetTransform(this, Type, Matrix);
    }

    BYTE unk_04[0x10 - 0x04];
    INT CurrentPass;
    FRenderTransformTarget *TransformTarget;

    void SetLight(INT Index, INT Arg2, INT Arg3, INT Arg4, FPlane Color)
    {
        TransformTarget->SetLight(this, Index, Arg2, Arg3, Arg4, Color);
    }
    INT SetDynamicStream(INT Index, class FVertexStream *Stream)
    {
        return TransformTarget->SetDynamicStream(this, Index, Stream);
    }
    void SetMaterial(UMaterial *Material, INT Flags)
    {
        TransformTarget->SetMaterial(this, Material, Flags);
    }
    class FDynamicLight *CurrentLight; // 0x18
    INT unk_1c;
    bool bPerspectiveShadow;           // 0x20
    UBOOL bInverseDepthTest;           // 0x24
};

#pragma pack(push, 4)
class FProjectorRenderInfo {
public:
    AActor *Projector;
    INT ReferenceCount;
    DOUBLE LastRenderTime;
    DOUBLE Expires;
    BYTE unk_18[0xa4 - 0x18];
    FVector Center;  // 0xa4
    FVector Extents; // 0xb0

    UBOOL Render(DOUBLE CurrentTime);
    void Detach(ULevel *Level, UBOOL Force, UBOOL bDynamicAttach);
};
#pragma pack(pop)


class FProjectorRenderBatch {
public:
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);
};

extern TList<FProjectorRenderBatch *> *GProjectorList;

class FDynamicLight {
public:
    AActor *Actor;
    INT Revision;
    FPlane Color;
    FVector Position;        // 0x18
    FVector Direction;
    FLOAT Radius;            // 0x30
    BITFIELD Dynamic : 1;    // 0x34
    BITFIELD Changed : 1;
    BITFIELD unk_34_b2 : 5;
    BITFIELD bFrustumTested : 1;
    BITFIELD bInFrustum : 1;
    BITFIELD unk_34_b9 : 23;
    INT unk_38;
    FLOAT Alpha;
    INT ShadowSlot;          // 0x40
    FVector ShadowOrigin;
    FViewFrustum Frustum;    // 0x50

    void Update();
    UBOOL IsInViewFrustum(FLevelRenderState *State, const FViewFrustum &ViewFrustum);
};

class FSpotShadowLight : public FDynamicLight {
public:
    void SetupMatrices(FSceneNode *SceneNode);
};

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
    BYTE unk_c0[4];
    UBOOL unk_c4;
    UBOOL bLightFriendly;    // 0xc8
    BYTE unk_cc[0xe8 - 0xcc];
    void *Lights;            // 0xe8
    void *unk_ec;
    void *SectionLights;
    void *Projectors;        // 0xf4

    static UBOOL CheckCullDistance(const FDynamicActor *DynamicActor, UViewport *Viewport,
                                   const FVector &ViewOrigin);
    void Render(FSceneNode *SceneNode, void *InLights, void *InProjectors,
                FRenderInterface *RI, INT Pass, TList<FDynamicActor *> **PostActors);
};

class AActor {
public:
    BYTE unk_00[0xf8];
    FLOAT LightBrightness;       // 0xf8
    BYTE unk_fc[0x12c - 0xfc];
    FDynamicActor *ActorRenderData;
    FDynamicLight *LightRenderData;
    INT RenderRevision;           // 0x134
    BYTE unk_138[0x170 - 0x138];
    FLOAT HeatOpacity;           // 0x170
    FLOAT HeatRadius;
    FLOAT HeatIntensity;
    FLOAT EMFIntensity;
    FLOAT EMFOpacity;            // 0x180
    BYTE unk_184[0x1a4 - 0x184];
    ULevel *XLevel;              // 0x1a4
    BYTE unk_1a8[0x1c4 - 0x1a8];
    TArray<INT> Leaves;          // 0x1c4
    BYTE unk_1d0[0x250 - 0x1d0];
    class UConvexVolume *AntiPortal; // 0x250
    BYTE unk_254[0x25c - 0x254];
    TArray<AActor *> ExcludedLights; // 0x25c
    BYTE unk_268[0x2d1 - 0x268];
    BYTE LightType;              // 0x2d1
    BYTE LightEffect;
    BYTE unk_2d3[0x2d9 - 0x2d3];
    BYTE DrawType;               // 0x2d9
    BYTE unk_2da[0x2e7 - 0x2da];
    BYTE GlassEffect;            // 0x2e7
    BITFIELD unk_2e8_b0 : 8;     // 0x2e8
    BITFIELD bLightChanged : 1;
    BITFIELD unk_2e8_b9 : 2;
    BITFIELD bStatic : 1;
    BITFIELD unk_2e8_b12 : 1;
    BITFIELD bHideInNormalVision : 1;
    BITFIELD unk_2e8_b14 : 1;
    BITFIELD bDeleteMe : 1;
    BITFIELD unk_2e8_b16 : 1;
    BITFIELD bDynamicLight : 1;
    BITFIELD unk_2e8_b18 : 14;
    BITFIELD unk_2ec_b0 : 14;    // 0x2ec
    BITFIELD bIsPerspective : 1;
    BITFIELD bInversZTest : 1;
    BITFIELD unk_2ec_b16 : 1;
    BITFIELD UsesLightBeam : 1;
    BITFIELD unk_2ec_b18 : 11;
    BITFIELD bSkipStaticLights : 1;
    BITFIELD bSkipDynamicLights : 1;
    BITFIELD unk_2ec_b31 : 1;
    BYTE unk_2f0[4];
    BITFIELD unk_2f4_b0 : 19;    // 0x2f4
    BITFIELD bPlanarDepthSortingWithGlass : 1;
    BITFIELD unk_2f4_b20 : 12;

    FDynamicActor *GetActorRenderData();
    FDynamicLight *GetLightRenderData();
    void Invalidate();
};

class APlayerController : public AActor {
public:
    BYTE unk_2f8[4];
    AActor *Pawn;                 // 0x2fc
    BYTE unk_300[0x3c4 - 0x300];
    FMatrix RenderWorldToCamera;  // 0x3c4
    BYTE unk_404[0x4fc - 0x404];
    INT RendMap;                  // 0x4fc
    BYTE unk_500[0x5f0 - 0x500];
    BITFIELD bBehindView : 1;     // 0x5f0
    BITFIELD unk_5f0_b1 : 8;
    BITFIELD UseFixedVisibility : 1;
    BITFIELD unk_5f0_b10 : 22;
};

class AZoneInfo : public AActor {
public:
    BYTE unk_2f8[0x310 - 0x2f8];
    BITFIELD bDistanceFog : 1;    // 0x310
    BITFIELD bClearToFogColor : 1;
    BITFIELD unk_310_b2 : 30;
    BYTE unk_314[0x31c - 0x314];
    FColor DistanceFogColor;      // 0x31c
};

class ALevelInfo : public AZoneInfo {
public:
    BYTE unk_320[0x3b0 - 0x320];
    FLOAT TimeSeconds;            // 0x3b0
};

enum { LE_Sunlight = 19, LE_ESpotShadow = 22 };
enum { DT_AntiPortal = 11 };
// The vision modes: heat and electromagnetic fields. What mode 0x23 shows is not established.
enum { REN_DynLight = 5, REN_23 = 0x23, REN_Heat = 0x24, REN_EMF = 0x26 };

#pragma pack(push, 4)
struct FBspNode {
    FPlane Plane;                 // 0x00
    BYTE unk_10[0x20 - 0x10];
    QWORD ZoneMask;               // 0x20
    BYTE unk_28[0x30 - 0x28];
    INT iChild[2];                // 0x30
    BYTE unk_38[0x4c - 0x38];
    SWORD iLeaf[2];               // 0x4c
    BYTE unk_50[0x56 - 0x50];
    SWORD iRenderBound;           // 0x56
    BYTE unk_58[2];
    BYTE NumVertices;             // 0x5a
    BYTE NodeFlags;

    UBOOL IsCsg() const { return NumVertices > 0 && !(NodeFlags & 0x21); }
    UBOOL ChildOutside(INT Child, UBOOL Outside) const
    {
        return Child ? (Outside || IsCsg()) : (Outside && !IsCsg());
    }
};

#pragma pack(pop)

struct FZoneProperties {
    AZoneInfo *ZoneActor;
    BYTE unk_04[0x10 - 0x04];
};

struct FLightMap {
    BYTE unk_00[0x08];
    INT iTexture;                 // 0x08
    BYTE unk_0c[0x24 - 0x0c];
    INT Revision;                 // 0x24
    BYTE unk_28[0x98 - 0x28];
    TArray<BYTE> DynamicData;     // 0x98
};

struct FLightMapTexture {
    BYTE unk_00[0x6c];
    INT Revision;
};

class UModel {
public:
    BYTE unk_00[0x54];
    TArray<FBspNode> Nodes;       // 0x54
    BYTE unk_60[0x94 - 0x60];
    TArray<DWORD> Surfs;          // 0x94
    BYTE unk_a0[4];
    TArray<FBox> Bounds;          // 0xa4
    BYTE unk_b0[0xbc - 0xb0];
    TArray<DWORD> Leaves;         // 0xbc
    BYTE unk_c8[0xd4 - 0xc8];
    TArray<DWORD> Sections;       // 0xd4
    TArray<FLightMapTexture> LightMapTextures; // 0xe0
    TArray<FLightMap> LightMaps;  // 0xec
    TArray<INT> DynamicLightMaps; // 0xf8
    UBOOL RootOutside;            // 0x104
    BYTE unk_108[0x114 - 0x108];
    TArray<FZoneProperties> Zones; // 0x114
};

class ULevel {
public:
    BYTE unk_00[0x2c];
    TArray<AActor *> Actors;      // 0x2c
    BYTE unk_38[0x13c - 0x38];
    UModel *Model;                // 0x13c
    BYTE unk_140[0x3a5c - 0x140];
    INT iFirstDynamicActor;       // 0x3a5c
    BYTE unk_3a60[0x4a78 - 0x3a60];
    INT NumStaticMeshBatches;     // 0x4a78
    BYTE unk_4a7c[4];
    TArray<TArray<AActor *> > LeafActors;      // 0x4a80
    TArray<TArray<AActor *> > ZoneAntiPortals; // 0x4a8c
    TArray<FProjectorRenderInfo *> StaticProjectors;  // 0x4a98
    TArray<FProjectorRenderInfo *> FadingProjectors;  // 0x4aa4
    TArray<FProjectorRenderInfo *> DynamicProjectors; // 0x4ab0

    ALevelInfo *GetLevelInfo() { return (ALevelInfo *)Actors(0); }
    AZoneInfo *GetZoneActor(INT iZone)
    {
        return iZone < Model->Zones.Num() && Model->Zones(iZone).ZoneActor
            ? Model->Zones(iZone).ZoneActor
            : GetLevelInfo();
    }
};

class URenderDevice {
public:
    BYTE unk_00[0x5c];
    UBOOL unk_5c;
};

class FRenderTarget {
public:
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual INT GetWidth();
    virtual INT GetHeight();
};

class UViewport {
public:
    BYTE unk_00[0x18];
    INT unk_18;
    BYTE unk_1c[0x30 - 0x1c];
    APlayerController *Actor;     // 0x30
    BYTE unk_34[0x70 - 0x34];
    URenderDevice *RenDev;        // 0x70
    BYTE unk_74[0xa0 - 0x74];
    INT SizeX, SizeY;             // 0xa0
    BYTE unk_a8[0xe4 - 0xa8];
    FRenderTarget RenderTarget;   // 0xe4
    BYTE unk_e8[0x14c - 0xe8];
    UBOOL Precaching;             // 0x14c
    BYTE unk_150[4];
    UBOOL bHitTesting;            // 0x154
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
    FRenderTarget *RenderTarget;
    FSceneNode *Parent;
    INT Recursion;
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
};

class FLevelSceneNode : public FSceneNode {
public:
    virtual FConvexVolume GetViewVolume();
    virtual UBOOL ShouldDrawActor(AActor *Actor);
    virtual UBOOL VirtualSlot11(AActor *Actor);
    virtual UBOOL ShouldDrawProjector(AActor *Projector);

    ULevel *Level;                // 0x1bc
    UModel *Model;                // 0x1c0
    AActor *ViewActor;            // 0x1c4
    INT ViewZone;                 // 0x1c8
    INT InvisibleZone;
    DWORD StencilRef;
    FLevelRenderState *RenderState; // 0x1d4
};

struct FZoneVisibility {
    TList<FConvexVolume *> *Portals;
    TList<FConvexVolume *> *AntiPortals;

    FZoneVisibility();
    ~FZoneVisibility();
    UBOOL FilterBox(const FBox &Box) const;
};

// One entry of the back-to-front list: a BSP node or an actor.
#pragma pack(push, 4)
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

    FTranslucentElement() {}
    FTranslucentElement(FDynamicActor *InActor) : bIsBsp(0), DynamicActor(InActor) {}
};
#pragma pack(pop)

// The static mesh batches that one scene draws.
struct FStaticMeshBatchList {
    ULevel *Level;
    DWORD *unk_04;
    DWORD *unk_08;
    DWORD *unk_0c;
    INT unk_10;

    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);
    __forceinline void Init(ULevel *InLevel)
    {
        Level = InLevel;
        unk_04 = New<DWORD>(GSceneMem, InLevel->NumStaticMeshBatches);
        unk_08 = NewZeroed<DWORD>(GSceneMem, InLevel->NumStaticMeshBatches);
        unk_0c = New<DWORD>(GSceneMem, InLevel->NumStaticMeshBatches);
        unk_10 = 0;
    }
};

void AddStaticMeshAndProjectorBatches(FStaticMeshBatchList *Batches, FDynamicActor *Actor,
                        FLevelSceneNode *SceneNode, FRenderInterface *RI);

// A draw list that the scene owns, released through its virtual destructor.
class FSceneDrawList {
public:
    virtual ~FSceneDrawList();
    virtual void VirtualSlot1();
    virtual void Render(FRenderInterface *RI, INT Pass);
};

class FBspStencilDrawList {
public:
    void Render(FLevelSceneNode *SceneNode, FRenderInterface *RI);
};

struct FLevelRenderState {
    FLevelSceneNode *SceneNode;
    FRenderInterface *RI;
    ULevel *Level;
    UModel *Model;
    INT unk_10;
    TList<FDynamicActor *> **LeafActors;             // 0x14
    TList<FDynamicActor *> *VisibleActors;           // 0x18
    TList<AActor *> *LightActors;                    // 0x1c
    TList<FDynamicLight *> *SpotShadowLights;        // 0x20
    FZoneVisibility Zones[64];                       // 0x24
    TList<INT> *VisibleZones;                        // 0x224
    QWORD ZoneMask;                                  // 0x228
    BYTE *SurfBits;                                  // 0x230
    TList<FSceneDrawList *> *SceneDrawLists;         // 0x234
    FDynamicLight ***LeafLights;                     // 0x238
    FProjectorRenderInfo ***LeafProjectors;          // 0x23c
    DWORD *LeafFlags;                                // 0x240
    TList<FDynamicActor *> *Actors;                  // 0x244
    TList<FDynamicActor *> *RegularActors;
    TList<FDynamicActor *> *LightFriendlyActors;
    TList<FDynamicActor *> *StaticActors;            // 0x250
    TList<FTranslucentElement> *Translucent;
    TList<FDynamicActor *> *PostActors;              // 0x258
    TList<FDynamicActor *> *GlassActors;             // 0x25c
    TList<FDynamicActor *> *AdditionalActors;        // 0x260
    TList<FDynamicActor *> *FadedActors;             // 0x264
    TList<FDynamicActor *> *LightBeamActors;         // 0x268
    FStaticMeshBatchList Batches;                    // 0x26c
    DWORD *SectionDrawLists;                         // 0x280
    TList<INT> *SectionList;                         // 0x284
    TList<FDynamicLight *> **SectionLightLists;      // 0x288
    DWORD *SurfLights;                               // 0x28c
    TList<FBspStencilDrawList *> *StencilDrawLists;  // 0x290
    DWORD StencilMask;                               // 0x294

    void DrawActor(FDynamicActor *Actor, INT Pass);
    void RenderStencils(FLevelSceneNode *InSceneNode, FRenderInterface *InRI);
    void RenderDrawLists(FRenderInterface *InRI);
    void RenderSpecialActors(FRenderInterface *InRI);
};

inline void FLevelRenderState::DrawActor(FDynamicActor *Actor, INT Pass)
{
    RI->PushState();
    RI->SetCullMode(SceneNode->Determinant * Actor->Determinant < 0.f);
    Actor->Render(SceneNode, Actor->Lights, Actor->Projectors, RI, Pass, &PostActors);
    RI->PopState();
}

inline void FLevelRenderState::RenderDrawLists(FRenderInterface *InRI)
{
    for (TList<FSceneDrawList *> *List = SceneDrawLists; List; List = List->Next) {
        List->Element->Render(InRI, 1);
        delete List->Element;
    }
}

inline void FLevelRenderState::RenderStencils(FLevelSceneNode *InSceneNode,
                                              FRenderInterface *InRI)
{
    for (TList<FBspStencilDrawList *> *List = StencilDrawLists; List; List = List->Next)
        List->Element->Render(InSceneNode, InRI);
}

inline UBOOL FDynamicLight::IsInViewFrustum(FLevelRenderState *State,
                                            const FViewFrustum &ViewFrustum)
{
    if (State->SceneNode->Viewport->Precaching)
        return 1;
    if (bFrustumTested)
        return bInFrustum;
    UBOOL bResult = Frustum.Intersects(ViewFrustum);
    bInFrustum = bResult;
    bFrustumTested = 1;
    return bInFrustum;
}

void AddAntiPortals(FLevelRenderState *State, INT ZoneIndex);
FConvexVolume *BuildAntiPortalVolume(const FVector &ViewOrigin, FDynamicActor *DynamicActor);
UBOOL CanActorReceiveLight(AActor *Actor, AActor *LightActor);
UBOOL CompareBounds(const FDynamicActor *A, const FDynamicActor *B, const FVector *ViewOrigin);
void AddLeafActors(FLevelRenderState *State, INT iLeaf, AActor *LightActor);
void FilterBspNodes(FLevelRenderState *State, INT iNode, FDynamicLight **Lights, INT NumLights,
                 FProjectorRenderInfo **Projectors, INT NumProjectors);
UBOOL CollectActorLights(FLevelRenderState *State, FDynamicActor *Actor,
                         const FViewFrustum &ViewFrustum);
void CollectSpotShadowLights(FLevelRenderState *State, const FViewFrustum &ViewFrustum,
                             INT &NumLights, INT &NumBeamLights);
FLevelSceneNode *DrawShadowBuffer(FLevelRenderState *State, AActor *LightActor, INT ShadowSlot);
void DrawLevelPass(FLevelRenderState &State, INT Pass, UBOOL LightFriendly,
                   FLevelSceneNode *VisibilityScene);
void DrawLevelProjectors(FLevelRenderState &State, UBOOL AllSections, UBOOL Pass);
void DrawTranslucent(FLevelRenderState &State, TList<FProjectorRenderBatch *> *SavedProjectors,
                     const FViewFrustum &ViewFrustum);

// What the first scene of a frame leaves for the scenes it draws inside itself.
extern FLevelRenderState *GRenderState;         // 0x10c9229c
extern FDynamicLight **GSceneLights;            // 0x10c922a0
extern FProjectorRenderInfo **GSceneProjectors; // 0x10c922a4
extern INT GNumSceneLights;                     // 0x10c8bc00
extern INT GNumSceneProjectors;                 // 0x10c8bbfc
extern INT GVisibilityTag;                      // 0x10c92298
extern UBOOL GIsSSE;                            // 0x10c9713c
extern BYTE unk_10ca766c[0x100];
extern INT unk_10ca777c;
extern const FLOAT GUnnamedLimit_114b90;

class FOutputDevice;
class UObject;
struct FName {
    INT Index;

    FName(INT InIndex) : Index(InIndex) {}
};

class UClass {
public:
    BYTE unk_00[0x104];
    void (*ClassConstructor)(void *);
    UBOOL IsChildOf(const UClass *Base) const;
};

extern FOutputDevice *GError;
extern UObject *GObjTransientPkg;

class UObject {
public:
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *Outer, FName Name,
                                         DWORD Flags, UObject *Template, FOutputDevice *Error,
                                         UObject *Ptr, UObject *SubobjectRoot);
    static UObject *GetTransientPackage() { return GObjTransientPkg; }
    BYTE unk_00[0x28];
};

inline UObject *StaticConstructObject(UClass *Class, UObject *Outer, FName Name, DWORD Flags,
                                      UObject *Template, FOutputDevice *Error,
                                      UObject *SubobjectRoot)
{
    UObject *Object = UObject::StaticAllocateObject(Class, Outer, Name, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Class->ClassConstructor(Object);
    return Object;
}

template <class T>
inline T *ConstructObject(UClass *Class, UObject *Outer = (UObject *)-1, FName Name = 0,
                          DWORD Flags = 0, UObject *Template = 0)
{
    check(Class->IsChildOf(T::StaticClass()));
    if (Outer == (UObject *)-1)
        Outer = UObject::GetTransientPackage();
    return (T *)StaticConstructObject(Class, Outer, Name, Flags, Template, GError, 0);
}

class UGlobalTempObjects : public UObject {
public:
    TArray<UObject **> GlobalObjectPtrs;

    void AddReference(UObject **Reference) { GlobalObjectPtrs.AddItem(Reference); }
};

extern UGlobalTempObjects *GGlobalTempObjects;

extern const BYTE CeilLogTable[256];

inline BYTE CeilLogTwo(DWORD Value)
{
    if (--Value == (DWORD)-1)
        return 0;
    BYTE Shift = Value <= 0x10000 ? (Value > 0x100 ? 8 : 0) : (Value > 0x1000000 ? 24 : 16);
    BYTE Result = (BYTE)(CeilLogTable[Value >> Shift] + Shift);
    return Result;
}

class FTexture {
public:
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual void Slot08();
    virtual void Slot0c();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual INT GetWidth();
    virtual INT GetHeight();
    virtual void Slot24();
    virtual void Slot28();
    virtual BYTE GetFormat();
    virtual BYTE GetUClamp();
    virtual BYTE GetVClamp();
};

extern QWORD GCacheIdCounter;

inline QWORD MakeCacheID(INT Base) { return GCacheIdCounter++ * 256 + Base; }

#pragma pack(push, 4)
class FSolidColorTexture : public FTexture {
public:
    FColor Color;
    INT Revision;
    QWORD CacheId;

    FSolidColorTexture(FColor InColor)
        : Color(InColor), Revision(1), CacheId(MakeCacheID(0xe0)) {}
    virtual QWORD GetCacheId();
};
#pragma pack(pop)

class UMaterial : public UObject {
public:
    BYTE unk_28[0x4c - 0x28];
};

class UProxyBitmapMaterial : public UMaterial {
public:
    INT USize, VSize;   // 0x4c
    INT UClamp, VClamp; // 0x54
    BYTE Format, UClampMode, VClampMode;
    BYTE UBits, VBits;
    BYTE unk_61[3];
    FTexture *TextureInterface; // 0x64

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    __forceinline void SetTextureInterface(FTexture *Texture)
    {
        TextureInterface = Texture;
        Format = TextureInterface->GetFormat();
        UClampMode = TextureInterface->GetUClamp();
        VClampMode = TextureInterface->GetVClamp();
        INT Width = TextureInterface->GetWidth();
        UClamp = USize = Width;
        INT Height = TextureInterface->GetHeight();
        VClamp = VSize = Height;
        BYTE NumUBits = CeilLogTwo(UClamp);
        UBits = NumUBits;
        BYTE NumVBits = CeilLogTwo(VClamp);
        VBits = NumVBits;
    }
};

class UFinalBlend : public UMaterial {
public:
    UMaterial *Material;      // 0x4c
    BYTE FrameBufferBlending; // 0x50
    BITFIELD ZWrite : 1;      // 0x54
    BITFIELD ZTest : 1;
    BITFIELD AlphaTest : 1;
    BITFIELD TwoSided : 1;

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

struct FCanvasVertex {
    FLOAT X, Y, Z;
    FColor Color;
    FLOAT U, V;
};

class FVertexStream {
public:
    virtual QWORD GetCacheId();
};

class FCanvasUtil : public FVertexStream {
public:
    INT PrimitiveType;
    UMaterial *Material;
    INT NumPrimitives;
    FRenderInterface *RI;
    FMatrix CanvasToScreen;
    FMatrix ScreenToClip;
    TArray<FCanvasVertex> Vertices; // 0x94
    QWORD CacheId;                  // 0xa0

    FCanvasUtil(FRenderTarget *Target, FRenderInterface *InRI);
    ~FCanvasUtil() { Flush(); }
    virtual QWORD GetCacheId();
    void Init(FRenderInterface *InRI, FLOAT Width, FLOAT Height) throw();
    void Flush();
    void DrawTile(FLOAT X1, FLOAT Y1, FLOAT X2, FLOAT Y2, FLOAT U1, FLOAT V1, FLOAT U2, FLOAT V2,
                  FLOAT Z, UMaterial *InMaterial, FColor Color);
};

#endif
