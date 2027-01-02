// nav_mesh_tables.cpp -- the tables that a navigation mesh keeps about its triangles
// The names of the methods are invented.
#include "../core/allocator_global.h"
#include "../core/app_memory.h"
#include "../core/compiled_out_check.h"
#include "nav_mesh_views.h"

// UENavMesh::UpdateSubNavMeshMasks: notes in each triangle the switched parts that it belongs to.
void UENavMesh::UpdateSubNavMeshMasks()
{
    for (INT i = 0; i < SubNavMeshes.Num(); i++) {
        Triangles(i).SubNavMeshMask = 0;
        Triangles74(i).SubNavMeshMask = 0;
    }
    for (INT Part = 0; Part < SubNavMeshes.Num(); Part++) {
        for (INT i = 0; i < SubNavMeshes(Part).Triangles.Num(); i++) {
            if (SubNavMeshes(Part).Triangles(i)) {
                Triangles(i).SubNavMeshMask |= 1 << Part;
                Triangles74(i).SubNavMeshMask |= 1 << Part;
            }
        }
    }
}

// UENavMesh::CreateCoverTable: two bits for each pair of triangles, all of them set.
void UENavMesh::CreateCoverTable()
{
    INT Pairs = Triangles.Num() * Triangles.Num();
    CoverTableSize = 0;
    INT Size = Pairs / 4;
    if (Pairs % 4 > 0)
        CoverTableSize = Size + 1;
    else
        CoverTableSize = Size;
    CoverTable = (BYTE *)GMalloc->Malloc(CoverTableSize, L"UECoverTable");
    memset(CoverTable, 0xff, CoverTableSize);
}

// UENavMesh::GetCover: reads the two bits of a pair of triangles.
void UENavMesh::GetCover(_WORD TriangleA, _WORD TriangleB, _WORD &Value)
{
    INT Bit = (TriangleA * Triangles.Num() + TriangleB) * 2;
    Value = (BYTE)(CoverTable[Bit / 8] >> (Bit % 8)) & 3;
}

// UENavMesh::MergeCover: the best cover of each triangle against the triangles in From.
void UENavMesh::MergeCover(const TArray<INT> &From, TArray<INT> &Cover)
{
    Cover.Reset();
    if (From.Num() > 0) {
        for (INT i = 0; i < Triangles.Num(); i++)
            Cover.AddItem(0);
        for (INT j = 0; j < From.Num(); j++) {
            for (INT i = 0; i < Triangles.Num(); i++) {
                _WORD Value;
                GetCover(From(j), i, Value);
                Cover(i) = Max<_WORD>(Value, Cover(i));
            }
        }
    }
}

// UENavMesh::ComputeCenters: the center of each triangle is the mean of its vertices.
void UENavMesh::ComputeCenters()
{
    for (INT i = 0; i < Triangles.Num(); i++) {
        Triangles(i).Center = GDefaultVector;
        for (INT j = 0; j < 3; j++) {
            const FVector &Vertex = Vertices(Triangles(i).Vertices[j]);
            Triangles(i).Center += Vertex;
        }
        Triangles(i).Center *= 1.f / 3.f;
    }
}

// UENavMesh::FindSharedEdge: the two vertices of TriangleA that lie at the same places as vertices of TriangleB.
UBOOL UENavMesh::FindSharedEdge(INT TriangleA, INT TriangleB, INT *Edge)
{
    INT Count = 0;
    Edge[0] = Edge[1] = -1;
    for (INT i = 0; i < 3; i++) {
        for (INT j = 0; j < 3; j++) {
            if (Vertices(Triangles(TriangleA).Vertices[i]) == Vertices(Triangles(TriangleB).Vertices[j])) {
                Edge[Count++] = Triangles(TriangleA).Vertices[i];
                if (Count >= 2)
                    return 1;
            }
        }
    }
    return 0;
}

// UENavMesh::FindTriangleOfEdge: the first triangle that has both vertices, or -1.
INT UENavMesh::FindTriangleOfEdge(INT VertexA, INT VertexB)
{
    for (INT i = 0; i < Triangles.Num(); i++) {
        INT Count = 0;
        for (INT j = 0; j < 3; j++) {
            if (Triangles(i).Vertices[j] == VertexA || Triangles(i).Vertices[j] == VertexB)
                Count++;
        }
        if (Count == 2)
            return i;
    }
    return -1;
}

// UENavMesh::OrientTriangles: turns the triangles around that run clockwise, seen from above.
void UENavMesh::OrientTriangles()
{
    for (INT i = 0; i < Triangles.Num(); i++) {
        FVector A = Vertices(Triangles(i).Vertices[1]) - Vertices(Triangles(i).Vertices[0]);
        FVector B = Vertices(Triangles(i).Vertices[2]) - Vertices(Triangles(i).Vertices[0]);
        FVector Normal(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - B.X * A.Y);
        if (Normal.Z < 0.f) {
            INT Vertex = Triangles(i).Vertices[0];
            Triangles(i).Vertices[0] = Triangles(i).Vertices[1];
            Triangles(i).Vertices[1] = Vertex;
        }
    }
}

// UENavMesh::EnableTriangles: opens every triangle to the search for ways.
void UENavMesh::EnableTriangles()
{
    for (INT i = 0; i < Triangles.Num(); i++)
        Triangles(i).bEnabled = 1;
}

// UENavMesh::AddVertex: the number of the vertex at a place. There is a new one only when none lies there.
INT UENavMesh::AddVertex(const FVector &Vertex)
{
    check(Vertices.Num() >= 0);
    for (INT i = 0; i < Vertices.Num(); i++)
        if (Vertex == Vertices(i))
            return i;
    return Vertices.AddItem(Vertex);
}
