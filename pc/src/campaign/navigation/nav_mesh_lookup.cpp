// nav_mesh_lookup.cpp -- how a navigation mesh finds its zones, its ways and the normals of its triangles
// The names of the methods are invented.
#include "../actor/actor.h"
#include "../core/compiled_out_check.h"
#include "../level/level.h"
#include "../level/model.h"
#include "nav_mesh_views.h"

// Collects the leaves of a model that a box touches. The name is invented.                         0x81ba0
void CollectBoxLeaves(UModel *Model, INT iNode, FVector Location, FVector Extent, TArray<INT> &Leaves);

// UENavMesh::GetTriangleNormal: the direction that a triangle faces, always upwards.
void UENavMesh::GetTriangleNormal(INT TriangleIdx, FVector &Normal)
{
    FNavTriangle Triangle = Triangles(TriangleIdx);
    if (TriangleIdx != -1) {
        FVector A, B;
        A = Vertices(Triangle.Vertices[1]) - Vertices(Triangle.Vertices[0]);
        B = Vertices(Triangle.Vertices[2]) - Vertices(Triangle.Vertices[0]);
        Normal = A ^ B;
        Normal.Normalize();
        if (Normal.Z < 0.f) {
            Normal.X = -Normal.X;
            Normal.Y = -Normal.Y;
            Normal.Z = -Normal.Z;
        }
    }
}

// UENavMesh::FindSpecialEdge: the actor that makes a way from TriangleA to another triangle, or 0.
AActor *UENavMesh::FindSpecialEdge(INT TriangleA, INT &TriangleB)
{
    for (INT i = 0; i < SpecialEdges.Num(); i++) {
        if (SpecialEdges(i).Triangles[0] == TriangleA) {
            TriangleB = SpecialEdges(i).Triangles[1];
            return SpecialEdges(i).Actor;
        }
        if (SpecialEdges(i).Triangles[1] == TriangleA) {
            TriangleB = SpecialEdges(i).Triangles[0];
            return SpecialEdges(i).Actor;
        }
    }
    return 0;
}

// UENavMesh::CollectLeaves: the leaves of the level's model in which the mesh lies.
void UENavMesh::CollectLeaves(UModel *Model, TArray<INT> &Leaves)
{
    if (Model) {
        FVector Extent(1.f, 1.f, 1.f);
        for (INT i = 0; i < Vertices.Num(); i++)
            CollectBoxLeaves(Model, 0, Vertices(i), Extent, Leaves);
    }
}

// UENavMesh::FreeSearchNodes: gives back what the last search for a way needed.
void UENavMesh::FreeSearchNodes()
{
    for (INT i = 0; i < SearchNodes.Num(); i++)
        GMalloc->Free(SearchNodes(i));
    SearchNodes.Reset();
}

// UENavMesh::FindZoneNumbers: notes in each triangle the zone of the level that its center lies in.
void UENavMesh::FindZoneNumbers()
{
    FPointRegion Region;
    for (INT i = 0; i < Triangles.Num(); i++) {
        ULevel *Level = Owner->GetLevel();
        AZoneInfo *Info = (AZoneInfo *)Level->GetLevelInfo();
        Region = Level->Model->PointRegion(Info, Triangles(i).Center);
        Triangles(i).ZoneNumber = Region.ZoneNumber;
    }
}

// UENavMesh::FindZoneOfTriangle: the zone of the mesh that a triangle lies in, or -1. ZoneIdx is looked at first.
INT UENavMesh::FindZoneOfTriangle(const INT &TriangleIdx, INT ZoneIdx)
{
    INT Index;
    if (ZoneIdx != -1 && Zones.Num() > ZoneIdx) {
        if (Zones(ZoneIdx).Triangles.FindItem(TriangleIdx, Index) || Zones(ZoneIdx).Borders.FindItem(TriangleIdx, Index))
            return ZoneIdx;
    }
    for (INT i = 0; i < Zones.Num(); i++) {
        FNavZone &Zone = Zones(i);
        for (INT j = 0; j < Zone.Triangles.Num(); j++)
            if (TriangleIdx == Zone.Triangles(j))
                return i;
    }
    return -1;
}

// UENavMesh::AreNeighbors: whether two triangles lie in one zone or at its border.
UBOOL UENavMesh::AreNeighbors(const INT &TriangleA, const INT &TriangleB)
{
    INT Index;
    for (INT i = 0; i < Zones.Num(); i++) {
        check(i >= 0);
        if (Zones(i).Triangles.FindItem(TriangleA, Index) || Zones(i).Borders.FindItem(TriangleA, Index))
            if (Zones(i).Triangles.FindItem(TriangleB, Index) || Zones(i).Borders.FindItem(TriangleB, Index))
                return 1;
    }
    return Zones.Num() == 0;
}

// UENavMesh::CloseOthers: closes the triangles that do not belong to a part of the mesh and lists them in Closed.
void UENavMesh::CloseOthers(TArray<FNavTriangle> &List, FName SubNavMesh, TArray<INT> *Closed)
{
    INT Part = 0;
    if (SubNavMeshes.Num()) {
        for (Part = 0; Part < SubNavMeshes.Num(); Part++) {
            if (SubNavMeshes(Part).Name == SubNavMesh) {
                for (INT i = 0; i < SubNavMeshes(Part).Triangles.Num(); i++) {
                    if (!SubNavMeshes(Part).Triangles(i) && List(i).bEnabled) {
                        List(i).bEnabled = 0;
                        if (Closed)
                            Closed->AddItem(i);
                    }
                }
                break;
            }
        }
    }
}

// UENavMesh::Destroy: frees the tables of the mesh.
void UENavMesh::Destroy()
{
    if (NavTable) {
        GMalloc->Free(NavTable);
        NavTable = 0;
    }
    if (CoverTable) {
        GMalloc->Free(CoverTable);
        CoverTable = 0;
    }
    for (INT i = 0; i < NavTables.Num(); i++)
        if (NavTables(i))
            GMalloc->Free(NavTables(i));
    NavTables.Empty();
    UObject::Destroy();
}
