// ai_controller_patrol_path.cpp -- AEAIController chooses the points of a patrol
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../core/array_clear.h"
#include "../../math/app_math.h"
#include "ai_controller_action_views.h"
#include "goal.h"
#include "nav_mesh_views.h"

// VIEW: part of FBSpline, to be joined with math/bspline.h. The names are invented.
struct FBSplineCurve : public FBSpline {
    void Init(INT InN, INT InT, const TArray<FVector> &InControl, INT Steps);                       // 0x400d80
    void GetPoint(INT Index, FVector &Point);                                                       // 0x400b40
};

// VIEW: part of UENavMesh, to be joined with nav_mesh_views.h. The name is invented.
class UENavMeshPath : public UENavMesh {
public:
    UBOOL FindPath(FName SubNavMesh, INT Start, INT Goal, TArray<INT> &Path, UBOOL bUnknown5,       // 0x16b500
        UBOOL bUnknown6, UBOOL bUnknown7, AEAIController *Controller);
};

// The sub-path that the controller follows now. Retail has it only inside its callers.
inline FSubPath *GetSubPath(FPatrolPoint &Point)
{
    return Point.pPathPatrolInfo ? &Point.pPathPatrolInfo->SubPaths[Point.iSubPathIndex] : 0;
}

// AEAIController::ChoosePatrolPoint (0x2a6400) -- makes a point of the patrol the current one, with the way to it, its
// speed and its movement flags. The name is invented.
void AEAIControllerView::ChoosePatrolPoint(UEGoal *Goal, INT Index, UBOOL bReverse)
{
    FsPatrol *Patrol = &Level->Patrols(Goal->Index);
    BYTE bPassed = CurrentPatrolPoint.pPatrolInfo ? CurrentPatrolPoint.pPatrolInfo->bNoStop : 0;
    Goal->bFlagC = bReverse;
    Goal->IndexB = Index;
    CurrentPatrolPoint.pPatrolInfo = Patrol->Info(Index);
    CurrentPatrolPoint.vPointLocation = CurrentPatrolPoint.pPatrolInfo->Point->Location;
    CurrentPatrolPoint.bReverse = bReverse;
    if (bReverse) {
        if (Index + 1 < Patrol->Info.Num())
            CurrentPatrolPoint.pPathPatrolInfo = Level->Patrols(Goal->Index).Info(Index + 1);
        else
            CurrentPatrolPoint.pPathPatrolInfo = 0;
    } else {
        CurrentPatrolPoint.pPathPatrolInfo = Level->Patrols(Goal->Index).Info(Index);
    }
    if (CurrentPatrolPoint.pPathPatrolInfo) {
        CurrentPatrolPoint.iSubPathIndex = ChooseSubPath(Goal);
        Goal->IndexD = CurrentPatrolPoint.iSubPathIndex;
    }
    FSubPath *SubPath = GetSubPath(CurrentPatrolPoint);
    if (SubPath)
        ((FBSplineCurve *)&PatrolSpline)->Init(SubPath->n, SubPath->t, SubPath->ControlPoints, SubPath->Resolution);

    if (CurrentPatrolPoint.pPathPatrolInfo) {
        CurrentPatrolPoint.MoveFlag = CurrentPatrolPoint.pPathPatrolInfo->MoveFlag;
        CurrentPatrolPoint.WaitFlag = CurrentPatrolPoint.pPathPatrolInfo->WaitFlag;
    } else {
        CurrentPatrolPoint.MoveFlag = 0;
        CurrentPatrolPoint.WaitFlag = 0;
    }
    if (Pattern && Pattern->IsStressed()) {
        CurrentPatrolPoint.MoveFlag = 11;
        CurrentPatrolPoint.WaitFlag = 11;
    }
    if (!CurrentPatrolPoint.MoveFlag)
        CurrentPatrolPoint.MoveFlag = 2;
    if (!CurrentPatrolPoint.WaitFlag)
        CurrentPatrolPoint.WaitFlag = Goal->MoveFlag;
    CurrentPatrolPoint.fTargetRatio = CurrentPatrolPoint.pPathPatrolInfo
        ? CurrentPatrolPoint.pPathPatrolInfo->WalkSpeedRatio : 0.0f;

    if (bPassed) {
        bNeedNewPath = 0;
        FVector EyeLocation, EyeDirection;
        EPawn->GetEyeInfo(EyeLocation, EyeDirection, 0);
        if (!CurrentNavMesh->IsWayFree(CurrentSubNavMesh,
                CurrentPatrolPoint.vPointLocation + FVector(0.0f, 0.0f, 15.0f), EPawn->Location, EyeLocation, 0, -1,
                CurrentNavIndex)) {
            INT Triangle;
            FVector Point;
            CurrentNavMesh->FindTriangle(CurrentSubNavMesh, EPawn->Location, Triangle, Point, CurrentNavIndex, 1, 0, 0,
                0x1001);
            if (Triangle < 0)
                CurrentNavMesh->FindNearestTriangle(CurrentSubNavMesh, EPawn->Location, CurrentNavIndex, 0, 1, -1, 0, 0);
            else
                CurrentNavIndex = Triangle;
            CurrentNavMesh->FindTriangle(CurrentSubNavMesh, CurrentPatrolPoint.vPointLocation, Triangle, Point, -1, 1, 0, 0,
                0x1001);
            if (Triangle < 0)
                CurrentNavMesh->FindNearestTriangle(CurrentSubNavMesh, CurrentPatrolPoint.vPointLocation, GoalNavIndex, 0, 1,
                    -1, 0, 0);
            else
                GoalNavIndex = Triangle;
            ClearArray(ForcedPath);
            ((UENavMeshPath *)CurrentNavMesh)->FindPath(CurrentSubNavMesh, CurrentNavIndex, GoalNavIndex, ForcedPath, 0,
                0, 0, this);
        }
    }
}
