// convex_volume.cpp -- the planes and polygons of a convex volume

#include "../build.h"
#include "../render/polygon_splitting.inl"
#include "convex_volume.h"
#include "../render/frustum_query.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"

template<class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

// 28-byte element; its destructor is called, not inlined.
struct FConvexPlane
{
    INT Fields[7];
    ~FConvexPlane();
};

template class TArray<FConvexPlane>;

FPoly FConvexVolume::ClipPolygon(FPoly Polygon) const
{
    for (INT PlaneIndex = 0; PlaneIndex < NumPlanes; PlaneIndex++) {
        const FPlane &Plane = BoundingPlanes[PlaneIndex];
        if (!Polygon.Split(-FVector(Plane), Plane * Plane.W, 1)) {
            Polygon.NumVertices = 0;
            return Polygon;
        }
    }
    FVector *Dest = &Polygon.Vertex[1];
    FVector *End = &Polygon.Vertex[Polygon.NumVertices];
    for (FVector *Src = &Polygon.Vertex[1]; Src != End; Src++) {
        if ((*Src - Dest[-1]).SizeSquared() > 0.001f) {
            if (Src != Dest)
                *Dest = *Src;
            Dest++;
        }
    }
    Polygon.NumVertices = (_WORD)(Dest - Polygon.Vertex);
    return Polygon;
}

INT GFrustumFaceVertices[6][4] = {
    {0, 1, 3, 2},
    {6, 0, 2, 4},
    {6, 7, 1, 0},
    {5, 7, 6, 4},
    {5, 4, 2, 3},
    {5, 3, 1, 7}
};

UBOOL IntersectsFrustumFaces(const FLightFrustum &Frustum, const FConvexVolume &Volume)
{
    FPoly Face;
    Face.NumVertices = 4;
    for (INT Side = 0; Side < 6; ++Side) {
        Face.Vertex[0] = Frustum.Vertices[GFrustumFaceVertices[Side][0]];
        Face.Vertex[1] = Frustum.Vertices[GFrustumFaceVertices[Side][1]];
        Face.Vertex[2] = Frustum.Vertices[GFrustumFaceVertices[Side][2]];
        Face.Vertex[3] = Frustum.Vertices[GFrustumFaceVertices[Side][3]];
        Face.Normal = Frustum.Planes[Side];
        Face.Base = Face.Vertex[0];
        FPoly Clipped;
        Clipped = Volume.ClipPolygon(Face);
        if (Clipped.NumVertices)
            return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_10c100(TArray<FConvexPlane> *A, INT Slack) { A->Empty(Slack); }
void Driver_10c160(TArray<FConvexPlane> *A) { Escape(&GMalloc); A->~TArray(); }
void Driver_10c1d0(TArray<FConvexPlane> *A, INT Index, INT Count) { A->Remove(Index, Count); }
