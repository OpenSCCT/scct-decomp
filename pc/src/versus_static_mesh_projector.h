// versus_static_mesh_projector.h -- the clipper that cuts a static mesh to a projector's frustum
// and the engine classes it reads (Versus 0xc7e00-0xc97b0). Script class members are named from the
// retail packages. The names of the clipper and of its members are invented.
#ifndef VERSUS_STATIC_MESH_PROJECTOR_H
#define VERSUS_STATIC_MESH_PROJECTOR_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"

#define NULL 0
#define PI 3.1415926535897932f

extern "C" double __cdecl tan(double);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(tan, sqrt)
inline FLOAT appTan(FLOAT Value) { return (FLOAT)tan(Value); }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }
template <class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void operator delete(void *Ptr, const TCHAR *) { GMalloc->Free(Ptr); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator-() const { return FVector(-X, -Y, -Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    FVector SafeNormal() const;
};

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) : FVector(InX, InY, InZ), W(InW) {}
};

struct FMatrix {
    FLOAT M[4][4];

    FMatrix() {}
    FPlane TransformFPlane(const FPlane &P) const;
    FVector TransformFVector(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 1.0f));
    }
    FPlane TransformNormal(const FVector &V) const
    {
        return TransformFPlane(FPlane(V.X, V.Y, V.Z, 0.0f));
    }
};

struct FRotator {
    INT Pitch, Yaw, Roll;

    FVector Vector() const;
};

struct FCoords {
    FVector Origin, XAxis, YAxis, ZAxis;

    FCoords operator/(const FRotator &Rotation) const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

inline FVector FRotator::Vector() const { return (GMath.UnitCoords / *this).XAxis; }

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray {
public:
    ~TArray() { Remove(0, ArrayNum); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT AddUniqueItem(const T &Item);
    void Remove(INT Index, INT Count = 1) { FArray::Remove(Index, Count, sizeof(T)); }
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }
};

template <class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return AddItem(Item);
}

class UClass;

class UObject {
public:
    virtual void VirtualSlot0(); virtual void VirtualSlot1(); virtual void VirtualSlot2();
    virtual void VirtualSlot3(); virtual void VirtualSlot4(); virtual void VirtualSlot5();
    virtual void VirtualSlot6(); virtual void VirtualSlot7(); virtual void VirtualSlot8();
    virtual void VirtualSlot9(); virtual void VirtualSlot10(); virtual void VirtualSlot11();
    virtual void VirtualSlot12(); virtual void VirtualSlot13(); virtual void VirtualSlot14();
    virtual void VirtualSlot15(); virtual void VirtualSlot16(); virtual void VirtualSlot17();
    virtual void VirtualSlot18(); virtual void VirtualSlot19(); virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    INT Index;
    BYTE unk_8[0x24 - 0x8];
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
    return Object && Object->IsA(&T::PrivateStaticClass) ? (T *)Object : NULL;
}

class UMaterial : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual INT MaterialUSize();
};

class UShader : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x50 - 0x28];
    UMaterial *Opacity;
    BYTE unk_54[0x70 - 0x54];
    BITFIELD TwoSided : 1;
};

class ULitSpecularMaterial : public UMaterial {
public:
    static UClass PrivateStaticClass;

    BYTE unk_28[0x60 - 0x28];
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

class UEngine {
public:
    BYTE unk_00[0x40];
    UMaterial *DefaultMaterial;
};
extern UEngine *GEngine;

struct FStaticMeshSection {
    BYTE unk_00[4];
    UBOOL IsStrip;
    _WORD FirstIndex;
    BYTE unk_0a[0x10 - 0xa];
    _WORD NumPrimitives;
};

struct FStaticMeshVertex {
    FVector Position;
    FVector Normal;
};

struct FProjectorUV {
    FLOAT U, V;
};

struct FStaticMeshUVStream {
    BYTE unk_00[4];
    TArray<FProjectorUV> UVs;
    BYTE unk_10[0x20 - 0x10];
};

struct FStaticMeshMaterial {
    UMaterial *Material;
    BYTE unk_04[8];
};

class AActor;

class UStaticMesh {
public:
    BYTE unk_00[0x50];
    TArray<FStaticMeshSection> Sections;
    BYTE unk_5c[0x60 - 0x5c];
    TArray<FStaticMeshVertex> Vertices;
    BYTE unk_6c[0xb0 - 0x6c];
    TArray<FStaticMeshUVStream> UVStreams;
    BYTE unk_bc[0xc4 - 0xbc];
    TArray<_WORD> Indices;
    BYTE unk_d0[0xdc - 0xd0];
    TArray<FStaticMeshMaterial> Materials;

    UMaterial *GetSkin(AActor *Owner, INT Index);
};

// The render data of an actor, kept at AActor::ActorRenderData.
struct FDynamicActor {
    AActor *Actor;
    INT Revision;
    FLOAT Determinant;
    BYTE unk_c[4];
    FMatrix LocalToWorld;
    FMatrix WorldToLocal;
};

struct FStaticProjectorInfo;

class ULevel {
public:
    BYTE unk_00[0x4abc];
    TArray<TArray<FStaticProjectorInfo *> *> StaticMeshProjectors;
};

class AActor : public UObject {
public:
    virtual void VirtualSlot22(); virtual void VirtualSlot23(); virtual void VirtualSlot24();
    virtual void VirtualSlot25(); virtual void VirtualSlot26(); virtual void VirtualSlot27();
    virtual void VirtualSlot28(); virtual void VirtualSlot29(); virtual void VirtualSlot30();
    virtual void VirtualSlot31(); virtual void VirtualSlot32(); virtual void VirtualSlot33();
    virtual void VirtualSlot34(); virtual void VirtualSlot35(); virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual UMaterial *GetSkin(INT Index);

    BYTE unk_28[0x80 - 0x28];
    FVector Location;
    BYTE unk_8c[0xe0 - 0x8c];
    FRotator Rotation;
    BYTE unk_ec[0x100 - 0xec];
    UStaticMesh *StaticMesh;
    BYTE unk_104[0x12c - 0x104];
    FDynamicActor *ActorRenderData;
    BYTE unk_130[4];
    INT RenderRevision;
    BYTE unk_138[0x1a4 - 0x138];
    ULevel *XLevel;
    BYTE unk_1a8[0x21c - 0x1a8];
    TArray<FStaticProjectorInfo *> StaticMeshProjectors;
    BYTE unk_228[0x23c - 0x228];
    FLOAT DrawScale;
    BYTE unk_240[0x2f8 - 0x240];

    FDynamicActor *GetActorRenderData();
    ULevel *GetLevel() const { return XLevel; }
    const FMatrix &LocalToWorld() { return GetActorRenderData()->LocalToWorld; }
    const FMatrix &WorldToLocal() { return GetActorRenderData()->WorldToLocal; }
};

inline UMaterial *UStaticMesh::GetSkin(AActor *Owner, INT Index)
{
    UMaterial *Skin = Owner->GetSkin(Index);
    if (!Skin)
        Skin = Materials(Index).Material;
    if (!Skin)
        Skin = GEngine->DefaultMaterial;
    return Skin;
}

class AProjector : public AActor {
public:
    BYTE unk_2f8[0x45c - 0x2f8];
    INT FOV;
    INT MaxTraceDistance;
    BYTE unk_464[0x478 - 0x464];
    BITFIELD bProjectBSP : 1;
    BITFIELD bProjectTerrain : 1;
    BITFIELD bProjectStaticMesh : 1;
    BITFIELD bProjectParticles : 1;
    BITFIELD bProjectActor : 1;
    BITFIELD bLevelStatic : 1;
    BITFIELD bClipBSP : 1;
    BITFIELD bClipStaticMesh : 1;
};

#include "versus_projector_render_info.h"

struct FStaticProjectorPoint {
    FVector Position;
    FLOAT Alpha;
};

// One section of a static mesh, cut to the projector's frustum.
struct FStaticProjectorInfo {
    FProjectorRenderInfo *RenderInfo;
    UMaterial *BaseMaterial;
    TArray<FStaticProjectorPoint> Vertices;
    TArray<FProjectorUV> BaseUVs;
    TArray<_WORD> Indices;
    UBOOL bTwoSided;

    FStaticProjectorInfo()
    {
        BaseMaterial = NULL;
        bTwoSided = 0;
    }
};

// A vertex of the mesh in world space and in the projector's texture space.
struct FClipVertex {
    FVector Position;
    FVector Screen;
    FLOAT Alpha;
    BYTE Outcode;
};

// A vertex made where an edge crosses a plane of the frustum.
struct FClippedVertex : public FClipVertex {
    FProjectorUV UV;
    INT VertexA, VertexB;
    BYTE Plane;
};

// Cuts every section of an actor's static mesh to a projector's frustum. An index below zero names
// a vertex of the mesh, -1 - Index; the others name the clipped vertices.
class FStaticMeshProjectorClipper {
public:
    UBOOL bHasUVs;
    AActor *Primitive;
    TArray<FClipVertex> Vertices;
    TArray<FClippedVertex> ClippedVertices;
    TArray<INT> Indices;
    FProjectorRenderInfo *RenderInfo;
    FLOAT NearZ;
    FLOAT FarZ;

    FStaticMeshProjectorClipper(AActor *InPrimitive, FProjectorRenderInfo *InRenderInfo);

    FClipVertex &GetVertex(INT Index)
    {
        FClipVertex *Vertex;
        if (Index < 0)
            Vertex = &Vertices(-1 - Index);
        else
            Vertex = &ClippedVertices(Index);
        return *Vertex;
    }
    void CalcOutcode(FClipVertex &Vertex);
    // FAKEMATCH: the original is a member function, 0xc7e80; the link gave it this convention.
    static INT __stdcall ClipEdge(
        FStaticMeshProjectorClipper *Clipper,
        INT IndexA,
        INT IndexB,
        BYTE Plane);
    void ClipTriangle(TArray<_WORD> &OutIndices, INT IndexA, INT IndexB, INT IndexC);
};

#endif
