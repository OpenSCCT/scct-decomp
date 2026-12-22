// versus_static_mesh_edge_types.h -- what cutting one edge of a static mesh needs (Versus 0xc7e80)
//
// The clipper and its vertices are those of versus_static_mesh_projector.h, with ClipEdge as the
// member function that it is. The names of the clipper and of its members are invented.
#ifndef VERSUS_STATIC_MESH_EDGE_TYPES_H
#define VERSUS_STATIC_MESH_EDGE_TYPES_H

#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
    FVector SafeNormal() const;                             // 0x50d30
};
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitZ;
__declspec(dllimport) extern const FVector GDownVector;

struct FPlane : public FVector {
    FLOAT W;

    FPlane() {}
    FPlane(const FVector &InNormal, FLOAT InW) : FVector(InNormal), W(InW) {}
    FLOAT PlaneDot(const FVector &P) const { return X * P.X + Y * P.Y + Z * P.Z - W; }
};

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);                    // 0x44e0
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
    INT AddUniqueItem(const T &Item);
};

template <class T> __declspec(noinline) INT TArray<T>::AddUniqueItem(const T &Item)
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return AddItem(Item);
}

struct FProjectorUV {
    FLOAT U, V;
};

struct FStaticMeshUVStream {
    BYTE unk_00[4];
    TArray<FProjectorUV> UVs;
    BYTE unk_10[0x20 - 0x10];
};

class UStaticMesh {
public:
    BYTE unk_00[0xb0];
    TArray<FStaticMeshUVStream> UVStreams;
};

class AActor {
public:
    BYTE unk_00[0x100];
    UStaticMesh *StaticMesh;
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

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}
template <class T> inline void operator delete(void *, TArray<T> &) {}

class FProjectorRenderInfo;

// Cuts every section of an actor's static mesh to a projector's frustum.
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

    // An index below zero names a vertex of the mesh, -1 - Index; the others name clipped vertices.
    FClipVertex &GetVertex(INT Index)
    {
        FClipVertex *Vertex;
        if (Index < 0)
            Vertex = &Vertices(-1 - Index);
        else
            Vertex = &ClippedVertices(Index);
        return *Vertex;
    }
    void CalcOutcode(FClipVertex &Vertex);                  // 0xc7e00
    INT ClipEdge(INT IndexA, INT IndexB, BYTE Plane);
    void ClipTriangle(TArray<_WORD> &OutIndices, INT IndexA, INT IndexB, INT IndexC);
};

#endif
