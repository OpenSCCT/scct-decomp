// nav_mesh_ways.cpp -- the points of a way through the navigation mesh and the sides on which something stands
// The names of the methods are invented.
#include "../actor/actor.h"
#include "../core/compiled_out_check.h"
#include "../level/check_result.h"
#include "../level/level.h"
#include "../math/core_math.h"
#include "nav_mesh_views.h"
#include <math.h>

// UENavMesh::GetWayPoints: the middles of the sides a way crosses, at most MaxPoints or all with the end for -1.
// Returns the length of the way, without regard to heights.
FLOAT UENavMesh::GetWayPoints(const FVector &Start, const FVector &End, TArray<INT> &Way, TArray<FVector> &Points,
    INT MaxPoints)
{
    FLOAT Length = 0.f;
    FVector Last = Start;
    Points.Reset();
    for (INT i = 0; i < Way.Num() - 1; i++) {
        if (MaxPoints != -1 && MaxPoints == i)
            break;
        INT Edge[2];
        FindSharedEdge(Way(i), Way(i + 1), Edge);
        FVector Side[2];
        FVector Middle;
        Side[0] = Vertices(Edge[0]);
        Side[1] = Vertices(Edge[1]);
        Middle = (Side[0] + Side[1]) * 0.5f;
        check(Points.Num() == i);
        Points.AddItem(Middle);
        Length += (Last - Middle).Size2D();
        Last = Middle;
    }
    if (MaxPoints == -1) {
        check(Points.Num() == Way.Num() - 1);
        Points.AddItem(End);
        Length += (Last - End).Size2D();
    }
    return Length;
}

// UENavMesh::FindBlockedOpenSides: collects the open sides of the mesh on which something stands.
void UENavMesh::FindBlockedOpenSides(ULevel *Level)
{
    BlockedSides.ArrayNum = 0;
    unk_18c.ArrayNum = 0;
    FVector Extent(35.f, 35.f, 67.5f);
    FCheckResult Hit(1.f);
    TArray<INT> &OpenEdges = (TArray<INT> &)unk_cc;
    for (INT i = 0; i < OpenEdges.Num(); i += 2) {
        INT VertexA = OpenEdges(i);
        INT VertexB = OpenEdges(i + 1);
        FVector A = Vertices(VertexA);
        FVector B = Vertices(VertexB);
        FLOAT Height;
        // On a slope the box is raised by what its front edge would sink into the floor.
        if ((FLOAT)fabs(B.Z - A.Z) > 5.f) {
            FVector Direction, Flat;
            Direction = (B - A).SafeNormal();
            Flat = FVector(B.X - A.X, B.Y - A.Y, 0.f).SafeNormal();
            FLOAT Rise = 35.0 / tan(PI / 2 - acos(Flat | Direction));
            Height = Rise + 87.5f;
            Extent.Z = 77.5f - Rise * 0.5f;
        } else {
            Height = 87.5f;
            Extent.Z = 77.5f;
        }
        if (Level->SinglePointCheck(A + FVector(0, 0, Height), Extent, 0x201f, Owner, 0)) {
            if (!Level->SingleLineCheck(Hit, Owner, B + FVector(0, 0, Height), A + FVector(0, 0, Height), 0x201f,
                                        Extent)) {
                check(VertexA != VertexB);
                BlockedSides.AddItem(VertexA);
                BlockedSides.AddItem(VertexB);
            }
        } else {
            BlockedSides.AddItem(VertexA);
            BlockedSides.AddItem(VertexB);
        }
    }
}
