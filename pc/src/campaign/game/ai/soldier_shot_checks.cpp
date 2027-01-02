// soldier_shot_checks.cpp -- whether a soldier can shoot, get near or stay at its corner
#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../core/compiled_out_check.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../interactions/interact_object.h"
#include "../objects/base_door.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"
#include "soldier_views.h"

// ABaseSoldier::CanIDoFinalApproach (0x453c0): named by the script native 2107, which calls it. The
// second argument is a flag despite its name there. FAKEMATCH: the check stands for an assertion
// that this build leaves out.
UBOOL ABaseSoldier::CanIDoFinalApproach(AEAIController *Controller, FLOAT &DiffDist)
{
    check(AI);
    INT &bTooFar = (INT &)DiffDist;
    UBOOL bResult = 0;
    bTooFar = 0;
    if (!AI->AIManager->GrenadeThrower) {

        AEPawn *Other = Controller->AIManager->FindFinalApproachNPC((AEPawn *)Controller->Enemy);
        if (Other && (Other->GroupID != Controller->EPawn->GroupID || Other->CurrentEAIZone != Controller->EPawn->CurrentEAIZone))
            goto Done;
        { 

            INT Triangle = -1;
            FVector Point;
            UENavMesh *NavMesh = Controller->CurrentNavMesh;
            NavMesh->FindTriangle(Controller->CurrentSubNavMesh,
                Controller->EnemyInfo(Controller->iEnemy).LastKnownEnemyLocation, Triangle, Point, -1, 1, 0, 0, 0x1001);
            if (Triangle >= 0) {
                bResult = 1;
            } else {
                NavMesh->FindNearestTriangle(Controller->CurrentSubNavMesh,
                    Controller->EnemyInfo(Controller->iEnemy).LastKnownEnemyLocation, Triangle, &Point, 0, -1, 1, 0);
                FLOAT Distance = (Point - Controller->EnemyInfo(Controller->iEnemy).LastKnownEnemyLocation).Size();
                if (Triangle >= 0 && Distance < 200.0f)
                    bResult = 1;
                else
                    bTooFar = 1;
            }
        }
    }
Done:
    return bResult;
}

// ABaseSoldier::execCanNPCShoot (0x45540): script native 1596, named by the script package.
void ABaseSoldier::execCanNPCShoot(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT_OPTX(APawn, _Enemy, AI ? (APawn *)AI->Enemy : 0);
    P_GET_STRUCT_OPTX(FVector, SourceLoc, AI->EPawn->Location);
    P_FINISH;

    FCheckResult Hit(1.0f);
    *(DWORD *)Result = 0;
    if (_Enemy) {
        INT Index = ((AEAIControllerView *)AI)->GetEnemyInfoIndex(_Enemy);
        if (Index >= 0) {
            FVector Start = SourceLoc + FVector(0.0f, 0.0f, AI->EPawn->CollisionHeight * 0.5f);
            FVector Target = AI->EnemyInfo(Index).LastKnownEnemyLocation;
            XLevel->SingleLineCheck(Hit, AI->EPawn, Target, Start, 0x40000, GDefaultVector);
            *(DWORD *)Result = !Hit.Actor || Hit.Actor == _Enemy || Hit.Actor->bIsPlayerPawn ? 1 : 0;
        }
    }
}

// ABaseSoldier::execTooCloseToAim (0x45770): script native 2106, named by the script package.
void ABaseSoldier::execTooCloseToAim(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Loc);
    P_FINISH;

    bLastTooCloseToAim = 0;
    if (AI->EPawn->CurrentWeapon) {
        FCheckResult Hit;
        FVector Dir, Side, Place, Start, End;
        Dir = Loc - AI->EPawn->Location;
        Dir.Z = 0.0f;
        Dir = Dir.SafeNormal();
        Side = Dir ^ FVector(0.0f, 0.0f, -1.0f);
        Place = AI->EPawn->Location + Side.SafeNormal() * 15.0f;
        Start = Place + FVector(0.0f, 0.0f, AI->EPawn->CollisionHeight * 0.6f);
        End = Start + Dir * (AI->EPawn->CurrentWeapon->MuzzleOffset.X + 55.0f);
        XLevel->SingleLineCheck(Hit, AI->EPawn, End, Start, 0x20008, GDefaultVector);
        bLastTooCloseToAim = Hit.Actor != 0;
    }
    *(DWORD *)Result = bLastTooCloseToAim;
}

// ABaseSoldier::CurrentCornerIsValid (0x46150): named by the script native that calls it.
UBOOL ABaseSoldier::CurrentCornerIsValid(UENavMesh *NavMesh, FSCorner &Corner, const FVector &TargetLoc)
{
    FVector EdgeDir, NormDir, TargetDir;
    if (Corner.bPeekUp) {
        TargetDir = (TargetLoc - NavMesh->Vertices(Corner.IdxA)).SafeNormal();
        NormDir = (NavMesh->Vertices(Corner.IdxA) - NavMesh->Vertices(Corner.Norm)).SafeNormal();
        return (NormDir | TargetDir) > 0.2f ? 1 : 0;
    }
    EdgeDir = (NavMesh->Vertices(Corner.IdxA) - NavMesh->Vertices(Corner.IdxB)).SafeNormal();
    NormDir = (NavMesh->Vertices(Corner.Norm) - NavMesh->Vertices(Corner.IdxA)).SafeNormal();
    TargetDir = TargetLoc + EdgeDir * 70.0f;
    TargetDir = (TargetDir - NavMesh->Vertices(Corner.IdxA)).SafeNormal();
    FLOAT NormDot = NormDir | TargetDir;
    UBOOL bBehindEdge = (EdgeDir | TargetDir) > -0.1f;
    UBOOL bInFront = NormDot > 0.1f;
    if (!bBehindEdge) {
        if (Corner.RealNorm != GDefaultVector) { 
        FVector Away;
        Away = (Corner.RealNorm - TargetLoc).SafeNormal();
        FVector Across = Away ^ FVector(0.0f, 0.0f, -1.0f);

        EdgeDir = (NavMesh->Vertices(Corner.IdxA) - Corner.RealNorm).SafeNormal();
        NormDir = (NavMesh->Vertices(Corner.IdxB) - Corner.RealNorm).SafeNormal();
        FLOAT SideA = EdgeDir | Across;
        FLOAT SideB = NormDir | Across;
        if (SideA > 0.0f && SideB < 0.0f || SideA < 0.0f && SideB > 0.0f)
            bBehindEdge = 1;
        }
    }
    return bBehindEdge && bInFront;
}
