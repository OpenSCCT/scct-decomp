// nav_mesh_stream.cpp -- how a navigation mesh is stored in a package
#include "../core/allocator_global.h"
#include "../core/array_archive_checked.h"
#include "../level/primitive.h"
#include "nav_mesh_views.h"

// operator<< of FNavTriangle: version 16 added the zone number. The name of the structure is invented.
FArchive &operator<<(FArchive &Ar, FNavTriangle &Triangle)
{
    if (!Ar.IsLoading())
        Triangle.Version = NAV_PART_VERSION;
    Ar << Triangle.Version << Triangle.bCrouchOnly << Triangle.Flags;
    Ar.Serialize(Triangle.Vertices, sizeof(Triangle.Vertices));
    Ar.Serialize(Triangle.Neighbors, sizeof(Triangle.Neighbors));
    Ar << Triangle.Center << Triangle.bEnabled;
    if (Triangle.Version > 15)
        Ar << Triangle.ZoneNumber;
    return Ar;
}

// FSpecialEdge::FSpecialEdge: a way that leads nowhere yet. The name is invented.
FSpecialEdge::FSpecialEdge()
{
    for (INT i = 0; i < 2; i++)
        Triangles[i] = -1;
    Actor = 0;
}

// operator<< of FSpecialEdge: the actor and the two triangles. The name of the structure is invented.
inline FArchive &operator<<(FArchive &Ar, FSpecialEdge &Edge)
{
    if (!Ar.IsLoading())
        Edge.Version = NAV_PART_VERSION;
    Ar << *(UObject **)&Edge.Actor;
    Ar.Serialize(Edge.Triangles, sizeof(Edge.Triangles));
    return Ar;
}

// operator<< of FNavZone: its version and its two lists of triangles. The name of the structure is invented.
inline FArchive &operator<<(FArchive &Ar, FNavZone &Zone)
{
    if (!Ar.IsLoading())
        Zone.Version = NAV_PART_VERSION;
    Ar << Zone.Version;
    Ar << Zone.Triangles;
    Ar << Zone.Borders;
    return Ar;
}

// operator<< of FSubNavMesh: its name and its triangles. The name of the structure is invented.
inline FArchive &operator<<(FArchive &Ar, FSubNavMesh &Part)
{
    if (!Ar.IsLoading())
        Part.Version = NAV_PART_VERSION;
    Ar << Part.Name;
    Ar << Part.Triangles;
    return Ar;
}

// UENavMesh::Serialize: every version of the mesh added members. Before version 14 a second table was stored.
void UENavMesh::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsLoading())
        Version = NAV_PART_VERSION;
    else
        unk_170 = 35.f;
    check(Ar.IsLoading() || Ar.IsSaving());
    Ar << Version;
    Ar << Vertices;
    Ar << Triangles;
    Ar << CoverTableSize;
    Ar << TriangleWords;
    Ar << unk_9c;
    Ar << unk_c0;
    Ar << unk_cc;
    Ar << unk_14c;
    Ar << unk_148;
    Ar << unk_144;
    if (Version < 14) {
        if (!NavTable && Ar.IsLoading())
            NavTable = (BYTE *)GMalloc->Malloc(CoverTableSize, L"UENavTable");
        Ar.Serialize(NavTable, CoverTableSize);
    }
    if (!CoverTable && Ar.IsLoading())
        CoverTable = (BYTE *)GMalloc->Malloc(CoverTableSize, L"UECoverTable");
    Ar.Serialize(CoverTable, CoverTableSize);
    if (Version > 0)
        Ar << Borders;
    if (Version > 1)
        Ar << Zones;
    if (Version > 2)
        Ar << bNavTables;
    if (bNavTables) {
        NumNavTables = NavTables.Num();
        Ar << NumNavTables;
        if (Ar.IsLoading()) {
            for (INT i = 0; i < NumNavTables; i++)
                NavTables.AddItem((BYTE *)GMalloc->Malloc(CoverTableSize, L"UENavTable"));
        }
        for (INT i = 0; i < NumNavTables; i++)
            Ar.Serialize(NavTables(i), CoverTableSize);
    }
    if (Version > 3)
        Ar << *(UObject **)&Owner;
    if (Version > 5)
        Ar << OpenSides;
    if (Version > 6)
        Ar << unk_34;
    if (Version > 7)
        Ar << SpecialEdges;
    if (Version > 8)
        Ar << unk_108;
    if (Version > 9)
        Ar << unk_fc;
    if (Version > 10)
        Ar << SoldierBorders;
    if (Version > 11)
        Ar << Triangles74;
    if (Version > 12)
        Ar << unk_e4;
    if (Version > 14)
        Ar << SubNavMeshes;
}

// TArray<FNavTriangle>::operator=: copies the triangles of one mesh into an array of another.
template TArray<FNavTriangle> &TArray<FNavTriangle>::operator=(const TArray<FNavTriangle> &Other);
