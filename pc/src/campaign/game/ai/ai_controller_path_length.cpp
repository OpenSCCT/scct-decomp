// ai_controller_path_length.cpp -- AEAIController keeps a straightened line of points for its path and measures it
#include "../../core/array_clear.h"
#include "../../math/app_math.h"
#include "ai_controller_action_views.h"
#include "nav_mesh_views.h"

// VIEW: part of UENavMesh, to be joined with navigation/nav_mesh_paths.h. The name of the second one is invented.
class UENavMeshWays : public UENavMesh {
public:
    FLOAT StraightenWay(const FVector &Start, const FVector &End, TArray<INT> &Way, TArrayNoInit<FVector> &Points); // 0x160ab0
    FLOAT StraightenWayAlongWall(const FVector &Start, const FVector &End, TArray<INT> &Way,        // 0x1618c0
        TArrayNoInit<FVector> &Points, TArrayNoInit<INT> &WallPresent, INT &FollowingRightWall);
};

__forceinline void Shorten2(FLOAT &Length, const FVector &A, const FVector &B) { Length -= (A - B).Size(); }
__forceinline FLOAT Without(FLOAT Length, FLOAT By) { return Length - By; }
__forceinline FLOAT Without2(FLOAT By, const FLOAT &Length) { return Length - By; }
// Whether the pawn has passed the first corner of its line. Retail has it only inside its caller.
__forceinline UBOOL HasPassedCorner(AEAIController *AI, const TArrayNoInit<FVector> &Points)
{
    FVector Way = Points(1) - AI->EPawn->Location;
    Way.Z = 0.0f;
    if (Way.X * Way.X + Way.Y * Way.Y < 2500.0f && (Way | AI->EPawn->Rotation.Vector()) < 0.0f) {
        FVector Next = Points(2) - AI->EPawn->Location;
        return Way.X * Next.X + Way.Y * Next.Y < 0.0f;
    }
    return 0;
}

// Whether the line no longer fits the path. Retail has it only inside its caller.
__forceinline UBOOL NeedsNewLine(AEAIController *AI, TArray<INT> &Path, const TArrayNoInit<FVector> &Points)
{
    if (AI->m_bFollowWall) {
        if (!AI->m_vFollowWallPath.Num())
            return 1;
        return 0;
    }
    if (AI->m_iCachedPathStart != Path(0) || AI->m_iCachedPathEnd != Path(Path.Num() - 1) || Points.Num() < 2)
        return 1;
    if (Points.Num() > 2 && HasPassedCorner(AI, Points))
        return 1;
    return 0;
}

// AEAIController::GetPathLength (0x2a9f50) -- the points of the straightened way between two places over the triangles of
// a path, and how long it is. The line is kept until the path changes. The name is invented.
FLOAT AEAIControllerView::GetPathLength(const FVector &From, const FVector &To, TArray<INT> &Path,
    TArray<FVector> &Points, UBOOL bAlongWall)
{
    TArrayNoInit<FVector> &Line = m_bFollowWall ? m_vFollowWallPath : m_vCachedPath;
    if (Path.Num() <= 1 && !m_bFollowWall)
        return (From - To).Size2D();

    if (NeedsNewLine(this, Path, Line)) {
        if (Path.Num() >= 2) {
            ClearArray(Line);
            if (bAlongWall)
                m_fCachedPathDist = ((UENavMeshWays *)CurrentNavMesh)->StraightenWayAlongWall(From, To, ForcedPath, Line,
                    m_iWallPresent, m_iFollowingRightWall);
            else
                m_fCachedPathDist = ((UENavMeshWays *)CurrentNavMesh)->StraightenWay(From, To, ForcedPath, Line);
            DOUBLE First = appSqrt((Line(1) - Line(0)).SizeSquared());
            m_fCachedPathDist = (FLOAT)m_fCachedPathDist - (FLOAT)First;
            m_iCachedPathStart = Path(0);
            m_iCachedPathEnd = Path(Path.Num() - 1);
        } else {
            ClearArray(Line);
            Line.Add(2);
            Line(0) = From;
            Line(1) = To;
            m_fCachedPathDist = 0.0f;
            m_iCachedPathEnd = m_iCachedPathStart = -1;
        }
    }

    ClearArray(Points);
    Points.Add(Line.Num());
    for (INT i = 0; i < Line.Num(); i++)
        Points(i) = Line(i);
    Points(0) = From;
    FLOAT Distance = m_fCachedPathDist;
    return (Points(1) - Points(0)).Size() + Distance;
}
