// static_mesh_destroy.cpp -- UStaticMesh neighbours.
#include "../build.h"
#include "triangle.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/array_remove.h"

struct FUnnamedRevision_caff0 { INT Unknown0; INT Revision; INT LastRevision; };

struct FUnnamedElement_cb060 { INT Unknown[3]; };

struct FUnnamedRenderData_cb060 {
    INT Unknown0;
    TArray<FUnnamedElement_cb060> Elements; // +4
    void operator delete(void *P) { GMalloc->Free(P); }
};

// UStaticMesh fragment (offsets only; the vtable pointer lives in Pad).
class UStaticMesh : public UObject {
public:
    BYTE unk_28[0xbc - 0x28];
    FUnnamedRenderData_cb060 *RenderData;       // 0xbc
    BYTE unk_c0[0xdc - 0xc0];
    TArray<FUnnamedRevision_caff0> Revisions;   // 0xdc
    INT UpdateRevisions();
    void Destroy();
};

// UStaticMesh vtable slot 16.
INT UStaticMesh::UpdateRevisions()
{
    INT i;
    for (i = 0; i < Revisions.Num(); i++)
    {
        FUnnamedRevision_caff0 &R = Revisions(i);
        if (R.Revision != R.LastRevision)
            return R.LastRevision = R.Revision;
    }
    return i;
}

// UStaticMesh vtable slot 9.
void UStaticMesh::Destroy()
{
    if (RenderData)
    {
        delete RenderData;
        RenderData = 0;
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

struct FStaticMeshVertexLegacy_86b40 {
    FVector Position;
    FVector Normal;
    FStaticMeshUV UV;
};
// operator<< for FStaticMeshVertexLegacy_86b40
FArchive &operator<<(FArchive &Ar, FStaticMeshVertexLegacy_86b40 &V)
{
    return Ar << V.Position << V.Normal << V.UV;
}

// operator<< for FStaticMeshTriangle
FArchive &operator<<(FArchive &Ar, FStaticMeshTriangle &T)
{
    if (Ar.Ver() < 111)
    {
        FStaticMeshVertexLegacy_86b40 OldVertices[3];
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
// Scaffolding for the link, not part of the unit.
void Driver_caff0() { INT (UStaticMesh::*P)() = &UStaticMesh::UpdateRevisions; Escape(&P); }
void Driver_cb020() { Escape(&GMalloc); UStaticMesh Mesh; Escape(&Mesh); }
void Driver_cb070(FArchive &Ar, FStaticMeshTriangle &T) { Ar << T; }
