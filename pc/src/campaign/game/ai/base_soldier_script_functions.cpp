// base_soldier_script_functions.cpp -- the functions of ABaseSoldier that scripts call
// Their names, numbers and parameters come from the retail script packages. A method that a native calls has
// the name of the native.

#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../objects/machinery.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "base_soldier.h"
#include "goal.h"
#include "pattern.h"


// ABaseSoldier::execClosestDistanceFromLocation (0x43450) -- script native 1685.
void ABaseSoldier::execClosestDistanceFromLocation(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(TestLoc);
    P_FINISH;

    FLOAT Distance = 100000.0f;
    INT Triangle = -1;
    FVector Point;
    UENavMesh *NavMesh = AI->CurrentNavMesh;
    NavMesh->FindTriangle(AI->CurrentSubNavMesh, TestLoc, Triangle, Point, -1, 1, 0, 0, 0x1001);
    if (Triangle < 0) {
        NavMesh->FindNearestTriangle(AI->CurrentSubNavMesh, TestLoc, Triangle, Point, 0, -1, 1, 0);
        if (Triangle >= 0)
            Distance = (TestLoc - Point).Size();
    } else {
        Distance = 0.0f;
    }
    *(FLOAT *)Result = Distance;
}

// ABaseSoldier::execSetPartner (0x43670) -- script native 1568.
void ABaseSoldier::execSetPartner(FFrame &Stack, void *const Result)
{
    P_FINISH;

    AI->SetPartner();
}

// ABaseSoldier::execWaitPartner (0x43740) -- script native 1412.
void ABaseSoldier::execWaitPartner(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(DontCheckDistance);
    P_FINISH;

    bWaitDontCheckDistance = DontCheckDistance;
    StopPolling();
    GetStateFrame()->LatentAction = 1413;
}

// ABaseSoldier::execArePawnsCloseEnough (0x43910) -- script native 1588.
void ABaseSoldier::execArePawnsCloseEnough(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(loc1);
    P_GET_VECTOR(loc2);
    P_FINISH;

    *(DWORD *)Result = (loc1 - loc2).Size() < 200.0f &&
        AI->CurrentNavMesh->IsWayFree(AI->CurrentSubNavMesh, loc1, loc2, GDefaultVector, 1, -1, -1) ? 1 : 0;
}

// ABaseSoldier::execSetCoverFireMode (0x43a30) -- script native 1561.
void ABaseSoldier::execSetCoverFireMode(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bCoverFire);
    P_FINISH;

    AI->AIManager->SetCoverFireMode(bCoverFire, AI);
}

// ABaseSoldier::execIsTeamReadyForCoverFire (0x43aa0) -- script native 1562.
void ABaseSoldier::execIsTeamReadyForCoverFire(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = AI->AIManager->IsTeamReadyForCoverFire(AI);
}

// ABaseSoldier::execPrepareTeamForCoverFire (0x43ae0) -- script native 1563.
void ABaseSoldier::execPrepareTeamForCoverFire(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bCoverFire);
    P_FINISH;

    AI->AIManager->PrepareTeamForCoverFire(bCoverFire, AI);
}

// ABaseSoldier::execIsTeamInAttackMode (0x43b50) -- script native 1566.
void ABaseSoldier::execIsTeamInAttackMode(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = AI->AIManager->IsTeamInAttackMode(AI);
}

// ABaseSoldier::execCheckForProneDive (0x43b90) -- script native 1582.
void ABaseSoldier::execCheckForProneDive(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR_REF(ProneLoc);
    P_FINISH;

    FVector Direction = (AI->EPawn->Location - AI->Enemy->Location).SafeNormal();
    FVector Location = Direction * 360.0f + AI->EPawn->Location;
    if (IsLocationReachable(Location, 0)) {
        *ProneLoc = Location;
        *(DWORD *)Result = 1;
        return;
    }
    *(DWORD *)Result = 0;
}

// ABaseSoldier::execUnLockDoor (0x443a0) -- script native 2105.
void ABaseSoldier::execUnLockDoor(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI->CurrentSpecialInfo == 0x400)
        AI->UnlockDoor(0);
}

// ABaseSoldier::execPathGoingThroughtLadder (0x44db0) -- script native 3478.
void ABaseSoldier::execPathGoingThroughtLadder(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = PathGoingThroughtLadder((TArrayNoInit<INT> &)TempCorner.Path);
}

// ABaseSoldier::execAmIBestNPCToAdvance (0x44e00) -- script native 1580.
void ABaseSoldier::execAmIBestNPCToAdvance(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = AI->AIManager->AmIBestNPCToAdvance(AI) != 0;
}

// ABaseSoldier::execMergeAttackingGroups (0x44e80) -- script native 1523.
void ABaseSoldier::execMergeAttackingGroups(FFrame &Stack, void *const Result)
{
    P_FINISH;

    AI->AIManager->MergeAttackingGroups(AI->EPawn);
}

// ABaseSoldier::execShouldIBeFiring (0x44ec0) -- script native 1678.
void ABaseSoldier::execShouldIBeFiring(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(TargetLoc);
    P_FINISH;

    *(DWORD *)Result = 1;
    if (AI->EPawn->CurrentWeapon && AI->bFiring) {
        if ((TargetLoc - AI->EPawn->CurrentWeapon->LastHitLocation).Size() > 150.0f)
            *(DWORD *)Result = 0;
    }
}

// ABaseSoldier::execCheckForMachineryAround (0x44f90) -- script native 1677.
void ABaseSoldier::execCheckForMachineryAround(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT_REF(AActor, Machine);
    P_FINISH;

    *Machine = (AActor *)AI->EPawn->Machinery;
    *(UBOOL *)Result = 1;
}

// ABaseSoldier::execShootMoveTo (0x450e0) -- script native 1674.
void ABaseSoldier::execShootMoveTo(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bShoot);
    P_GET_VECTOR_OPTX(Focus, GDefaultVector);
    P_GET_UBOOL(NoTweenTest);
    P_GET_UBOOL(bForceFire);
    P_FINISH;

    if (AI->GoalList && AI->GoalList->pHead && AI->GoalList->pHead->eType == GOAL_MoveTo) {
        UEGoal *Goal = AI->GoalList->pHead;
        Goal->bFlagE = bShoot;
        Goal->bFlagF = NoTweenTest;
        Goal->bFlagG = bForceFire;
        if (Focus != GDefaultVector)
            Goal->FocusB = Focus;
    }
}

// ABaseSoldier::execGunIsInGeometry (0x45730) -- script native 1496.
void ABaseSoldier::execGunIsInGeometry(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = AI->GunIsInGeometry();
}

// ABaseSoldier::execCheckNearestAttackCorner (0x465e0) -- script native 1491.
void ABaseSoldier::execCheckNearestAttackCorner(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Target);
    P_GET_NAME(SubNav);
    P_GET_VECTOR(initCornerLoc);
    P_GET_VECTOR(initNormal);
    P_GET_VECTOR(initFocus);
    P_GET_INT(initPeekDir);
    P_GET_OBJECT(AActor, RetreatHelper);
    P_GET_INT_OPTX(TargetChokeZone, -1);
    P_FINISH;

    PollResult = 0;
    VirtualSlot174();
    if (AI->CurrentNavIndex >= 0) {
        PollFindCorner.Target = Target;
        PollFindCorner.bSubNavChanged = 0;
        PollFindCorner.RetreatHelper = RetreatHelper;
        PollFindCorner.TargetChokeZone = -1;
        if (TargetChokeZone >= 0 && AI->EnemyInfo(AI->iEnemy).LastTimeChokeZoneChanged > 0.0f)
            PollFindCorner.TargetChokeZone = TargetChokeZone;
        if (SubNav != AI->CurrentSubNavMesh) {
            PollFindCorner.bSubNavChanged = 1;
            PollFindCorner.RetreatHelper = RetreatHelper;
        }
        if (!AI->AIManager->FindCornerLocked && !AI->AIManager->AICtrlFindCornerList.Num())
            AI->AIManager->FindCornerLocked = AI->EPawn;
        PollFindCorner.Nav = AI->CurrentNavMesh;
        PollFindCorner.SubNav = SubNav;
        GetStateFrame()->LatentAction = 1492;
        bPolling = 1;
    }
}

// ABaseSoldier::execGetRelocatePos (0x46fc0) -- script native 2112.
void ABaseSoldier::execGetRelocatePos(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(DestLoc);
    P_FINISH;

    FVector Found;
    FVector Point;
    FVector Place = DestLoc;
    FVector End;
    FCheckResult Hit(1.0f);
    INT Triangle = -1;
    End = FVector(DestLoc.X, DestLoc.Y, DestLoc.Z - 200.0f);
    XLevel->SingleLineCheck(Hit, 0, End, DestLoc, 0x8008, GDefaultVector);
    if (Hit.Actor)
        Place = FVector(Hit.Location.X, Hit.Location.Y, Hit.Location.Z + 10.0f);
    AI->CurrentNavMesh->FindTriangle(AI->CurrentSubNavMesh, Place, Triangle, Point, -1, 0, 0, 0, 0x1019);
    if (Triangle < 0) {
        AI->CurrentNavMesh->FindNearestTriangle(AI->CurrentSubNavMesh, Place, Triangle, Point, 0x1019, -1, 1, 0);
        if (Triangle < 0)
            Found = AI->EPawn->Location;
        else
            Found = FVector(Point.X, Point.Y, Point.Z + 10.0f);
    } else {
        Found = Place;
    }
    *(FVector *)Result = Found;
}

// ABaseSoldier::execWhatKindOfProbe (0x475d0) -- script native 2101.
void ABaseSoldier::execWhatKindOfProbe(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Source);
    P_GET_VECTOR(Destination);
    P_FINISH;

    *(INT *)Result = 2;
}

// ABaseSoldier::execFindClosestContourPoint (0x47650) -- script native 1510.
void ABaseSoldier::execFindClosestContourPoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Location);
    P_FINISH;

    *(FVector *)Result = GDefaultVector;
}

// ABaseSoldier::execGetChokeAttackPoint (0x477f0) -- script native 2115.
void ABaseSoldier::execGetChokeAttackPoint(FFrame &Stack, void *const Result)
{
    P_FINISH;

    PollResult = 0;
    if (AI->EnemyInfo(AI->iEnemy).iChokeZone >= 0 && CurrentNPCChokeZone >= 0) {
        bPolling = 1;
        ChokeAttackLoc = GDefaultVector;
        PollAttackPoint.CurrentIndex = 0;
        PollAttackPoint.CurrentStep = 0;
        GetStateFrame()->LatentAction = 2116;
    }
}

// ABaseSoldier::execCanIDoFinalApproach (0x49500) -- script native 2107.
void ABaseSoldier::execCanIDoFinalApproach(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FLOAT DiffDist;
    UBOOL bResult = 0;
    if (AI)
        bResult = CanIDoFinalApproach(AI, DiffDist);
    *(DWORD *)Result = bResult;
}

// ABaseSoldier::execCurrentCornerIsValid (0x49550) -- script native 1493.
void ABaseSoldier::execCurrentCornerIsValid(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(TargetLoc);
    P_FINISH;

    *(DWORD *)Result = CurrentCornerIsValid(AI->CurrentNavMesh, PeekCorner, TargetLoc);
}

// ABaseSoldier::execComputePeekingFocus (0x4b610) -- script native 1564.
void ABaseSoldier::execComputePeekingFocus(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR_REF(CornerFocus);
    P_GET_UBOOL(bPeekUp);
    P_GET_VECTOR_OPTX(TargetLoc, AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation);
    P_FINISH;

    INT iUnknown;
    UBOOL bCrouch = 0;
    if (PeekMoveFlag == MOVE_CrouchWalk)
        bCrouch = 1;
    FindPeekingFocus(AI->CurrentNavMesh, AI->CurrentSubNavMesh, PeekCorner, TargetLoc, *CornerFocus, iUnknown, bPeekUp, 0,
                     bCrouch, 0);
}

// ABaseSoldier::execShouldForceFire (0x4bf10) -- script native 3494.
void ABaseSoldier::execShouldForceFire(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR_OPTX(StartLoc, AI->EPawn->Location);
    P_FINISH;

    *(DWORD *)Result = ShouldForceFire(StartLoc);
}

// ABaseSoldier::execComputeFocus (0x4c6d0) -- script native 2113.
void ABaseSoldier::execComputeFocus(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(DestLoc);
    P_GET_VECTOR_REF(NewFocus);
    P_FINISH;

    *(DWORD *)Result = ComputeFocus(DestLoc, *NewFocus);
}

// ABaseSoldier::execCheckNPCIsInLineOfFire (0x509e0) -- script native 1559.
void ABaseSoldier::execCheckNPCIsInLineOfFire(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL_OPTX(bCheckCorner, 1);
    P_GET_OBJECT(APawn, _Enemy);
    P_FINISH;

    if (_Enemy && !_Enemy->bIsPawn)
        _Enemy = 0;
    *(DWORD *)Result = CheckNPCIsInLineOfFire(bCheckCorner, _Enemy);
}

// ABaseSoldier::execComputePortalFocus (0x51580) -- script native 3486.
void ABaseSoldier::execComputePortalFocus(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(DestLoc);
    P_GET_VECTOR_REF(NewFocus);
    P_FINISH;

    *(DWORD *)Result = ComputePortalFocus(DestLoc, *NewFocus);
}

// ABaseSoldier::execDetectCorners (0x51630) -- script native 1490.
void ABaseSoldier::execDetectCorners(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(SearchLoc);
    P_GET_VECTOR(SearchFoc);
    P_GET_VECTOR_REF(NearestCornerLoc);
    P_GET_INT_REF(dir);
    P_GET_VECTOR_REF(lookDir);
    P_GET_FLOAT_REF(ReachDist);
    P_FINISH;

    DetectCorners(SearchLoc, SearchFoc, *NearestCornerLoc, *dir, *lookDir, *ReachDist);
}

// ABaseSoldier::execIsThereContourBetweenPoints (0x517b0) -- script native 1512.
void ABaseSoldier::execIsThereContourBetweenPoints(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(loc1);
    P_GET_VECTOR(loc2);
    P_FINISH;

    INT Index;
    UBOOL bFound;
    *(DWORD *)Result = IsThereContourBetweenPoints(loc1, loc2, Index, bFound, -1);
}

// ABaseSoldier::execDetectSplit (0x51860) -- script native 1500.
void ABaseSoldier::execDetectSplit(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(SearchLoc);
    P_GET_VECTOR_REF(Corner1);
    P_GET_VECTOR_REF(Corner2);
    P_GET_VECTOR_REF(MeetingPointEnd);
    P_FINISH;

    *(DWORD *)Result = DetectSplit(SearchLoc, *Corner1, *Corner2, *MeetingPointEnd);
}

// ABaseSoldier::execSetCorners (0x51980) -- script native 1586.
void ABaseSoldier::execSetCorners(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Destination);
    P_GET_VECTOR(Corner1);
    P_GET_VECTOR(Corner2);
    P_FINISH;

    *(DWORD *)Result = SetCorners(Destination, Corner1, Corner2);
}

// ABaseSoldier::execCheckIfLeaderShouldTalk (0x52700) -- script native 1684.
void ABaseSoldier::execCheckIfLeaderShouldTalk(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = 1;
    TArray<AEAIPawn *> Members;
    INT Count = 0;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (AI->EPawn->GroupID == Member->EPawn->GroupID) {
            Count++;
            if (Member->EnemyInfo(Member->iEnemy).LastEnemyVisualEvent > 3) {
                *(DWORD *)Result = 0;
                break;
            }
        }
    }
    if (Count == 0)
        *(DWORD *)Result = 0;
}

// ABaseSoldier::execCheckIfTeamIsInAttack (0x52810) -- script native 1522.
void ABaseSoldier::execCheckIfTeamIsInAttack(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEPawn, TestNPC);
    P_FINISH;

    UBOOL bInAttack = 0;
    TArray<AEAIPawn *> Members;
    AI->AIManager->GetGroupMembers(TestNPC, Members, 0, 1);
    Members.AddItem((AEAIPawn *)TestNPC);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member && Member->Pattern && Member->EPawn && TestNPC->GroupID == Member->EPawn->GroupID &&
            Member->Pattern->bInAttack)
            bInAttack = 1;
    }
    *(DWORD *)Result = bInAttack;
}

// ABaseSoldier::execStopFinalApproach (0x52970) -- script native 1673.
void ABaseSoldier::execStopFinalApproach(FFrame &Stack, void *const Result)
{
    P_FINISH;

    TArray<AEAIPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (AI->EPawn->GroupID == Member->EPawn->GroupID && AI->Enemy == Member->Enemy) {
            AI->AIEvent.EventType = AI_STOP_FINAL;
            AI->AIEvent.EventTarget = AI->EPawn;
            AI->AIManager->AIEventCallBack(Member, AI->AIEvent);
        }
    }
}

// ABaseSoldier::execTeamSeeEnemy (0x52a90) -- script native 1504.
void ABaseSoldier::execTeamSeeEnemy(FFrame &Stack, void *const Result)
{
    P_FINISH;

    TArray<AEAIPawn *> Members;
    *(DWORD *)Result = 0;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    Members.AddItem((AEAIPawn *)AI->EPawn);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (AI->EPawn->GroupID == Member->EPawn->GroupID &&
            Member->EnemyInfo(Member->iEnemy).LastEnemyVisualEvent > 3) {
            *(DWORD *)Result = 1;
            break;
        }
    }
}

// ABaseSoldier::execCheckFurthestMemberDist (0x52bf0) -- script native 1670.
void ABaseSoldier::execCheckFurthestMemberDist(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = 0;
    AEAIController *Furthest = 0;
    TArray<AEAIPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    Members.AddItem((AEAIPawn *)AI->EPawn);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (AI->EPawn->GroupID == Member->EPawn->GroupID && Member->Pattern->bFinalApproach && Member->Pattern->FinalIsRight >= 0
            && Member->NPCFinalDist > AI->NPCFinalDist)
            Furthest = Member;
    }
    if (Furthest)
        *(FLOAT *)Result = Furthest->NPCFinalDist - AI->NPCFinalDist;
}

// ABaseSoldier::execFindGoToFlarePoint (0x53dc0) -- script native 1511.
void ABaseSoldier::execFindGoToFlarePoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(SearchLocation);
    P_FINISH;

    *(AEInfoPoint **)Result = 0;
}

// ABaseSoldier::execCheckTeamTimeTargetView (0x543b0) -- script native 2109.
void ABaseSoldier::execCheckTeamTimeTargetView(FFrame &Stack, void *const Result)
{
    P_FINISH;

    TArray<AEAIPawn *> Members;
    DWORD bInView = 0;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 1);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (AI->EPawn->GroupID == Member->EPawn->GroupID && Member->Pattern && Member->Pattern->bIsSoldier &&
            ((ABaseSoldier *)Member->Pattern)->TimeInTargetView > 2.0f && !bCoverFireNeeded &&
            !bPrepareForCoverFire) {
            bInView = 1;
            break;
        }
    }
    *(DWORD *)Result = bInView;
}

// ABaseSoldier::execTeamIsAlreadyFighting (0x54660) -- script native 1595.
void ABaseSoldier::execTeamIsAlreadyFighting(FFrame &Stack, void *const Result)
{
    P_FINISH;

    TArray<AEAIPawn *> Members;
    *(DWORD *)Result = 0;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (AI->EPawn->GroupID == Member->EPawn->GroupID) {
            FName FireState(L"s_Fire", FNAME_Add);
            if (Member->Pattern->IsInState(FireState) && Member->EnemyInfo(Member->iEnemy).LastEnemyVisualEvent > 3) {
                *(DWORD *)Result = 1;
                break;
            }
        }
    }
}

// ABaseSoldier::execSetPeekingMemory (0x54780) -- script native 1571.
void ABaseSoldier::execSetPeekingMemory(FFrame &Stack, void *const Result)
{
    P_GET_INT(idx);
    P_GET_VECTOR(EnemyLoc);
    P_FINISH;

    FSPeekMem Memory;
    Memory.CornerIdx = idx;
    Memory.EnemyLoc = EnemyLoc;
    Memory.CDist = PeekCorner.CornerDist;
    PeekMemory.AddItem(Memory);
}

// ABaseSoldier::execFindValidFlarePoint (0x59810) -- script native 2100.
void ABaseSoldier::execFindValidFlarePoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(SearchLocation);
    P_GET_VECTOR_REF(FlarePoint);
    P_FINISH;

    *(INT *)Result = FindValidFlarePoint(SearchLocation, *FlarePoint);
}
