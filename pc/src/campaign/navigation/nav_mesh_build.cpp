// nav_mesh_build.cpp -- helpers of the navigation mesh for adding triangles, merging cover and walking back a way
// The names of the types and the methods are invented.
#include "../actor/actor.h"
#include "../core/compiled_out_check.h"
#include "../level/level.h"
#include "nav_mesh_views.h"

// UENavMesh::GetPointNearSharedEnd: a point on Edge, a quarter of its length from the end that OtherEdge shares.
FVector UENavMesh::GetPointNearSharedEnd(const FVector *OtherEdge, const FVector *Edge)
{
    INT Shared, Free;
    if (OtherEdge[0] == Edge[0] || OtherEdge[1] == Edge[0]) {
        Shared = 0;
        Free = 1;
    } else {
        Shared = 1;
        Free = 0;
    }
    return Edge[Shared] * 0.75f + Edge[Free] * 0.25f;
}

// UENavMesh::GetBorderLength: the sum of the lengths of the sides behind which no triangle lies.
FLOAT UENavMesh::GetBorderLength(TArray<FNavEdge *> &Edges)
{
    FLOAT Length = 0.f;
    for (INT i = 0; i < Edges.Num(); i++)
        if (Edges(i)->bBorder)
            Length += (Vertices(Edges(i)->VertexA) - Vertices(Edges(i)->VertexB)).Size();
    return Length;
}

// UENavMesh::IsWayBlocked: whether something stands on the line from Start to End that no step gets over.
UBOOL UENavMesh::IsWayBlocked(const FVector &Start, const FVector &End, const FVector &Extent, FCheckResult *Hit)
{
    INT Height = (INT)(Extent.Z + 40.f);
    FVector Delta = End - Start;
    INT Steps = (INT)(Delta.Size() * (1.f / 35.f));
    if (Steps < 2)
        Steps = 2;
    for (INT i = 0; i < Steps; i++) {
        FVector Location;
        if (i == Steps - 1)
            Location = End;
        else
            Location = Start + (FLOAT)i * Delta.SafeNormal() * 35.f;
        UBOOL bFree = 0;
        for (INT j = 0; j < Height; j++) {
            if (Owner->GetLevel()->SinglePointCheck(Location, Extent, 0x201f, Owner, Hit)) {
                bFree = 1;
                break;
            }
            Location.Z += 1.f;
        }
        if (!bFree)
            return 1;
    }
    return 0;
}

// UENavMesh::GetWay: the triangles of a way from its start to Last.
void UENavMesh::GetWay(TArray<INT> &Way, const FNavSearchNode *Last)
{
    TArray<const FNavSearchNode *> Nodes;
    for (const FNavSearchNode *Node = Last; Node; Node = Node->Parent)
        Nodes.AddItem(Node);
    Way.Reset();
    for (INT i = Nodes.Num() - 1; i >= 0; i--) {
        INT Triangle = Nodes(i)->Triangle;
        Way.AddItem(Triangle);
    }
}

// UENavMesh::AddTriangle: adds a triangle without neighbours to the mesh.
void UENavMesh::AddTriangle(INT VertexA, INT VertexB, INT VertexC)
{
    FNavTriangle Triangle;
    Triangle.Vertices[0] = VertexA;
    Triangle.Vertices[1] = VertexB;
    Triangle.Vertices[2] = VertexC;
    Triangles.AddItem(Triangle);
}

// UENavMesh::AddTriangles: makes the triangles of the mesh from the list of their vertices.
void UENavMesh::AddTriangles(INT Unused)
{
    Triangles.Reset();
    for (INT i = 0; i < TriangleWords.Num(); i += 3)
        AddTriangle(TriangleWords(i), TriangleWords(i + 1), TriangleWords(i + 2));
}

// TArray<FNavTriangle>::TArray: a copy of another list of triangles.
template TArray<FNavTriangle>::TArray(const TArray<FNavTriangle> &Other);

// VIEW: part of TArray<INT>, to be joined with core/containers.h: a copy that gets all its room at once.
struct FTriangleList : public TArray<INT> {
    FTriangleList(const FTriangleList &Other);
};

// TArray<INT>::TArray: a copy of another list of triangles. The name of the view is invented.
FTriangleList::FTriangleList(const FTriangleList &Other) : TArray<INT>(Other.ArrayNum)
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i) = Other(i);
}

// VIEW: part of TArray, to be joined with core/containers.h: Reset with an assertion, which keeps the destructor a call.
struct FNavZoneList : public TArray<FNavZone> {
    void Reset();
};

// TArray<FNavZone>::Reset: ends all zones and keeps the memory of the list.
void FNavZoneList::Reset()
{
    check(ArrayNum >= 0);
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FNavZone();
    ArrayNum = 0;
}
