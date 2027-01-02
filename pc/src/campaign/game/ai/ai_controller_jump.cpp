// ai_controller_jump.cpp -- AEAIController looks for the place where it can jump over an edge of the navigation mesh
#include "../../math/app_math.h"
#include "../../math/quat_conversions.h"
#include "../../math/segment_distance.h"
#include "ai_controller_action_views.h"
#include "nav_mesh_views.h"

// AEAIController::GetSpecialEdge (0x2a9e80) -- the point nearest to a place on the edge over which the path enters
// its first special triangle, and how far away it is.
UBOOL AEAIControllerView::GetSpecialEdge(FVector &Point, FLOAT &Distance, const FVector &Place)
{
    INT TriangleIdx;
    INT PathIndex;
    if (!FindSpecialTriangle(TriangleIdx, PathIndex))
        return 0;
    INT Edge[2];
    CurrentNavMesh->GetCommonEdge(ForcedPath(PathIndex - 1), ForcedPath(PathIndex), Edge);
    FLOAT Alpha;
    Distance = PointToSegmentDistance(CurrentNavMesh->Vertices(Edge[0]), CurrentNavMesh->Vertices(Edge[1]), Place, Alpha);
    Point = InterpolateVector(Alpha, CurrentNavMesh->Vertices(Edge[0]), CurrentNavMesh->Vertices(Edge[1]));
    return 1;
}

// AEAIController::FindJumpTarget (0x2aeb20) -- when the next step of the way is an edge to jump over, sets the height
// and the direction of the jump. 0: the way is free, 1: no jump, 2: a pawn stands there. The name is invented.
INT AEAIControllerView::FindJumpTarget()
{
    if (ForcedPath.Num() <= 1)
        return 1;
    if ((CurrentNavMesh->Triangles(ForcedPath(0)).Flags & 0x1000)
        || (CurrentNavMesh->Triangles(ForcedPath(1)).Flags & 0x1000)) {
        INT TriangleIdx;
        INT Edge[2];
        FLOAT Ratio, Distance;
        FVector Place;
        FVector Point;
        CurrentNavMesh->GetCommonEdge(ForcedPath(0), ForcedPath(1), Edge);
        CurrentNavMesh->FindTriangle(CurrentSubNavMesh, Pawn->Location, TriangleIdx, Point, -1, 1, 0, 0, 0x1001);
        PointToSegmentDistance(CurrentNavMesh->Vertices(Edge[0]), CurrentNavMesh->Vertices(Edge[1]), Point, Ratio);
        if (GetSpecialEdge(Place, Distance, Point)) {
            fJumpHeight = (EPawn->Location - FVector(0.0f, 0.0f, EPawn->CollisionHeight)).Z - Place.Z;
            FVector Way = Place - Pawn->Location;
            Way.Z = 0.0f;
            Way.Normalize();
            FVector HitLocation, HitNormal;
            AActor *Hit = EPawn->TraceCheck(HitLocation, HitNormal,
                EPawn->Location + Way * 70.0f - FVector(0.0f, 0.0f, 100.0f), EPawn->Location + Way * 70.0f,
                FVector(35.0f, 35.0f, 35.0f), 0, 2, 0, 0, 0);
            if (!Hit) {
                iJumpYawTarget = Way.Rotation().Yaw;
                return 0;
            }
            if (Hit->bIsPawn)
                return 2;
        }
    }
    return 1;
}
