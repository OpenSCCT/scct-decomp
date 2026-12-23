// triangle_array.cpp -- the triangles of a static mesh

#include "../build.h"
#include "static_mesh_arrays.h"
#include "triangle.h"
#include "../core/lazy_archive.h"

FArchive& operator<<(FArchive& Ar, FStaticMeshTriangle& Triangle);

// operator new
template<class T> inline void* operator new(unsigned int, TArray<T>& Array) {
    return &Array(Array.FArray::Add(1, sizeof(T)));
}

// operator<< for TArray<FStaticMeshTriangle>
FArchive& operator<<(FArchive& Ar, TArray<FStaticMeshTriangle>& Triangles) {
    Ar.CountBytes(Triangles.ArrayNum * sizeof(FStaticMeshTriangle), Triangles.ArrayMax * sizeof(FStaticMeshTriangle));
    if (Ar.IsLoading()) {
        INT Count;
        Ar << AR_INDEX(Count);
        Triangles.FArray::Empty(sizeof(FStaticMeshTriangle), Count);
        for (INT i = 0; i < Count; i++)
            Ar << *new(Triangles) FStaticMeshTriangle;
    } else {
        Ar << AR_INDEX(Triangles.ArrayNum);
        for (INT i = 0; i < Triangles.ArrayNum; i++)
            Ar << Triangles(i);
    }
    return Ar;
}

// SerializeStaticMeshTriangles
FArchive& SerializeStaticMeshTriangles(FArchive& Ar, TLazyArray<FStaticMeshTriangle>& Triangles) {
    return Ar << Triangles;
}
