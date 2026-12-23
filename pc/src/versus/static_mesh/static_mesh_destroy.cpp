// static_mesh_destroy.cpp -- the end of a static mesh, and one of its triangles in a package
#include "../build.h"
#include "triangle.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"

// What the mesh owns besides its streams. Its purpose is not known. The names are invented.
struct FStaticMeshOwnedData {
    struct FRecord { INT unk_0[3]; };

    INT unk_0;
    TArray<FRecord> Records;
    void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
};

class UStaticMesh : public UObject {
public:
    BYTE unk_28[0xbc - 0x28];
    FStaticMeshOwnedData *OwnedData;            // 0xbc

    void Destroy();
};

// UStaticMesh::Destroy, vtable slot 9
void UStaticMesh::Destroy()
{
    if (OwnedData) {
        delete OwnedData;
        OwnedData = 0;
    }
    UObject::Destroy();
}

inline FArchive &operator<<(FArchive &Ar, FVector &V) { return Ar << V.X << V.Y << V.Z; }
inline FArchive &operator<<(FArchive &Ar, FColor &C) { return Ar << C.R << C.G << C.B << C.A; }
inline FArchive &operator<<(FArchive &Ar, FStaticMeshUV &UV) { return Ar << UV.U << UV.V; }

// MeshColor
inline FColor MeshColor(BYTE R, BYTE G, BYTE B, BYTE A)
{
    return FColor(R, G, B, A);
}

struct FStreamVertex {
    FVector Position;
    FVector Normal;
    FStaticMeshUV UV;
};
// operator<< for FStreamVertex
FArchive &operator<<(FArchive &Ar, FStreamVertex &V)
{
    return Ar << V.Position << V.Normal << V.UV;
}

// operator<< for FStaticMeshTriangle
FArchive &operator<<(FArchive &Ar, FStaticMeshTriangle &T)
{
    if (Ar.Ver() < 111)
    {
        FStreamVertex OldVertices[3];
        Ar << OldVertices[0] << OldVertices[1] << OldVertices[2];
        T.Vertices[0] = OldVertices[0].Position;
        T.UVs[0][0] = OldVertices[0].UV;
        T.Colors[0] = MeshColor(255, 255, 255, 255);
        T.Vertices[1] = OldVertices[1].Position;
        T.UVs[1][0] = OldVertices[1].UV;
        T.Colors[1] = MeshColor(255, 255, 255, 255);
        T.Vertices[2] = OldVertices[2].Position;
        T.UVs[2][0] = OldVertices[2].UV;
        T.Colors[2] = MeshColor(255, 255, 255, 255);
        T.NumUVs = 1;
    }
    else
    {
        Ar << T.Vertices[0] << T.Vertices[1] << T.Vertices[2];
        Ar << T.NumUVs;
        for (INT UVIndex = 0; UVIndex < T.NumUVs; UVIndex++)
            Ar << T.UVs[0][UVIndex] << T.UVs[1][UVIndex] << T.UVs[2][UVIndex];
        Ar << T.Colors[0] << T.Colors[1] << T.Colors[2];
    }
    if (Ar.Ver() < 112)
    {
        FVector LegacyNormal;
        Ar << LegacyNormal;
        Ar << (UObject *&)T.LegacyMaterial << T.LegacyPolyFlags;
    }
    else
        Ar << T.MaterialIndex;
    Ar << T.SmoothingMask;
    return Ar;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_cb020() { Escape(&GMalloc); UStaticMesh Mesh; Escape(&Mesh); }
void Driver_cb070(FArchive &Ar, FStaticMeshTriangle &T) { Ar << T; }
