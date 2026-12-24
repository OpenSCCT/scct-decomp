// base_civilian_script_functions.cpp -- the functions of ABasePattern and ABaseCivilian that scripts call
// Their names, numbers and parameters come from the retail script packages. A method that a native calls has
// the name of the native.

#include "../../actor/info_points.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../level/check_result.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../mission/echelon_game_info.h"
#include "../mission/echelon_level_info.h"
#include "../objects/action_component.h"
#include "../objects/base_door.h"
#include "../objects/flash_light.h"
#include "../objects/gameplay_object.h"
#include "../objects/weapon.h"
#include "../pawn/ai_pawn.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "bark_manager.h"
#include "base_civilian.h"
#include "goal.h"
#include "pattern.h"
#include "search_manager.h"


// ABasePattern::execAIEventStressFilter (0x2a8a0) -- script native 2178.
void ABasePattern::execAIEventStressFilter(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FEAIEvent, Event);
    P_FINISH;

    AIEventStressFilter(Event);
    *(FEAIEvent *)Result = Event;
}

// ABaseCivilian::execTooMuchDamaged (0x2cc20) -- script native 1462.
void ABaseCivilian::execTooMuchDamaged(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = 0;
}

// ABaseCivilian::execIsBarkInList (0x2cc60) -- script native 3499.
void ABaseCivilian::execIsBarkInList(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(EventID);
    P_FINISH;

    *(DWORD *)Result = AI->AIManager->BarkManager->IsBarkInList(AI->EPawn, (AIEventType)EventID);
}

// ABaseCivilian::execInitSearchState (0x2ce00) -- script native 1474.
void ABaseCivilian::execInitSearchState(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI && AI->SearchManager)
        AI->SearchManager->InitSearchState();
}

// ABaseCivilian::execInitSecondarySearchState (0x2ce50) -- script native 1487.
void ABaseCivilian::execInitSecondarySearchState(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI && AI->SearchManager)
        AI->SearchManager->InitSecondarySearchState();
}

// ABaseCivilian::execCheckCircularPatterns (0x2cea0) -- script native 1480.
void ABaseCivilian::execCheckCircularPatterns(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI && AI->SearchManager)
        *(DWORD *)Result = AI->SearchManager->CheckCircularPattern();
    else
        *(DWORD *)Result = 0;
}

// ABaseCivilian::execSetTimedFocus (0x2d0a0) -- script native 1472.
void ABaseCivilian::execSetTimedFocus(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Focus);
    P_GET_FLOAT(Time);
    P_GET_UBOOL(bLock);
    P_FINISH;

    if (LockTimeFocus < 0.0f && AI->GoalList && AI->GoalList->pHead) {
        UEGoal *Goal = AI->GoalList->pHead;
        if (bLock)
            LockTimeFocus = Time;
        Goal->FocusB = Focus;
        Goal->fValueB = Time;
    }
}

// ABaseCivilian::execGetEnemyAccuracy (0x2d2a0) -- script native 1576.
void ABaseCivilian::execGetEnemyAccuracy(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI->Enemy) {
        AEPlayerController *Player = (AEPlayerController *)AI->Enemy->Controller;
        if (Player && Player->ActiveGun) {
            FLOAT Base = Player->ActiveGun->AccuracyBase;
            *(FLOAT *)Result = (Player->ActiveGun->Accuracy - Base) / (Player->ActiveGun->AccuracyMovementModifier - Base);
        }
    }
}

// ABaseCivilian::execWaitStateNotify (0x2d310) -- script native 1411.
void ABaseCivilian::execWaitStateNotify(FFrame &Stack, void *const Result)
{
    P_FINISH;

    bStateNotify = 0;
    StopPolling();
    GetStateFrame()->LatentAction = 1409;
}

// ABaseCivilian::execIsRelatedSpecialSearch (0x2d380) -- script native 3496.
void ABaseCivilian::execIsRelatedSpecialSearch(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Loc);
    P_FINISH;

    *(DWORD *)Result = 0;
    if (SpecialSearchVolume && SpecialSearchVolume->Encompasses(Loc) &&
        !SpecialSearchVolume->Encompasses(AI->EPawn->Location))
        *(DWORD *)Result = 1;
}

// ABaseCivilian::execUpdateSearchPoints (0x2d440) -- script native 2231.
void ABaseCivilian::execUpdateSearchPoints(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(CurrentPosition);
    P_FINISH;

    if (AI && AI->SearchManager)
        AI->SearchManager->UpdateSearchPoints(CurrentPosition);
}

// Whether two directions point to the same side
inline bool IsSameSide(const FVector &Direction1, const FVector &Direction2)
{
    return (Direction1 | Direction2) > 0.0f ? true : false;
}

// ABaseCivilian::execBothPointInFront (0x2d560) -- script native 2243.
void ABaseCivilian::execBothPointInFront(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(point1);
    P_GET_VECTOR(point2);
    P_FINISH;

    FVector Direction1;
    FVector Direction2;
    Direction1 = point1 - AI->EPawn->Location;
    Direction2 = point2 - AI->EPawn->Location;
    *(DWORD *)Result = IsSameSide(Direction1, Direction2);
}

// ABaseCivilian::execIsInPawnZone (0x2d7b0) -- script native 2255.
void ABaseCivilian::execIsInPawnZone(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Point);
    P_FINISH;

    *(DWORD *)Result = IsInPawnZone(Point);
}

// ABaseCivilian::execIsPointInZone (0x2d840) -- script native 2286.
void ABaseCivilian::execIsPointInZone(FFrame &Stack, void *const Result)
{
    P_GET_INT(iZone);
    P_GET_VECTOR(Point);
    P_FINISH;

    INT Triangle;
    FVector PointOnMesh;
    AI->CurrentNavMesh->FindTriangle(AI->CurrentSubNavMesh, Point, Triangle, PointOnMesh, -1, 1, 0, 0, 0x1001);
    *(DWORD *)Result = Triangle < 0 ? 0 : iZone == AI->CurrentNavMesh->FindZoneOfTriangle(Triangle, -1);
}

// ABaseCivilian::execAddToChangedActors (0x2d930) -- script native 2277.
void ABaseCivilian::execAddToChangedActors(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, changedActor);
    P_GET_BYTE(ChangeType);
    P_FINISH;

    if (changedActor)
        changedActor->AddChangedActor((AIEventType)ChangeType);
}

// ABaseCivilian::execIsBodyPokable (0x2d9b0) -- script native 2279.
void ABaseCivilian::execIsBodyPokable(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, body);
    P_FINISH;

    UENavMesh *Nav = AI->CurrentNavMesh;
    INT Triangle = -1;
    UBOOL bPokable = 1;
    FVector Point;
    Nav->FindTriangle(AI->CurrentSubNavMesh, FVector(body->Location.X, body->Location.Y, body->Location.Z + 35.0f),
        Triangle, Point, -1, 1, 0, 0, 0x1001);
    if (Triangle < 0) {
        Nav->FindNearestTriangle(AI->CurrentSubNavMesh, body->Location, Triangle, Point, 0x1001, -1, 0, 0);
        if (Point == GDefaultVector || !((Point - body->Location).Size() < 70.0f))
            bPokable = 0;
    }
    if (bPokable && (body->Location - AI->EPawn->Location).Size() >= 120.0f)
        bPokable = 0;
    *(DWORD *)Result = bPokable;
}

// ABaseCivilian::execGetTOAnim (0x2dd20) -- script native 2290.
void ABaseCivilian::execGetTOAnim(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEGameplayObject, to);
    P_FINISH;

    *(FName *)Result = to->ActionComponent->Anim;
}

// ABaseCivilian::execIsInChangedActorList (0x2e320) -- script native 2298.
void ABaseCivilian::execIsInChangedActorList(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, pActor);
    P_FINISH;

    DWORD bFound = 0;
    for (AActor *Actor = Level->ChangedActorsList; Actor; Actor = Actor->nextChangedActor) {
        if (pActor == Actor) {
            bFound = 1;
            break;
        }
    }
    *(DWORD *)Result = bFound;
}

// ABaseCivilian::execCanHolsterFlashlight (0x2e4d0) -- script native 3457.
void ABaseCivilian::execCanHolsterFlashlight(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (!AI) {
        *(DWORD *)Result = 0;
        return;
    }
    DWORD bResult = 0;
    if (AI->GoalList) {
        UEGoal *Goal = AI->GoalList->pHead;
        if (Goal->Priority == 0 && Goal->eType == GOAL_Wait && Goal->bFlag)
            bResult = 1;
    }
    *(DWORD *)Result = bResult;
}

// ABaseCivilian::execFlashlightNotifyAction (0x2e550) -- script native 3467.
void ABaseCivilian::execFlashlightNotifyAction(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (AI && AI->EPawn) {
        if (AI->EPawn->Flashlight)
            AI->EPawn->ShowFlashlight(AI->EPawn->Flashlight->bHidden);
        else
            AI->EPawn->ShowFlashlight(1);
        AI->EPawn->ToggleLight(0);
        *(DWORD *)Result = 1;
    } else {
        *(DWORD *)Result = 0;
    }
}

// ABaseCivilian::execUpdateGoalLocation (0x2e7f0) -- script native 3462.
void ABaseCivilian::execUpdateGoalLocation(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(NewLocation);
    P_FINISH;

    if (AI && AI->GoalList && AI->GoalList->pHead) {
        UEGoal *Goal = AI->GoalList->pHead;
        if (Goal->eType == GOAL_Wait || Goal->eType == GOAL_MoveTo)
            Goal->Location = NewLocation;
        if (Goal->eType == GOAL_Wait)
            Goal->Target = 0;
    }
}

// ABaseCivilian::execIsAnyNPCFiring (0x2e890) -- script native 3474.
void ABaseCivilian::execIsAnyNPCFiring(FFrame &Stack, void *const Result)
{
    P_FINISH;

    DWORD bFiring = 0;
    for (AController *Controller = Level->ControllerList; Controller; Controller = Controller->nextController) {
        if (!Controller->bIsPlayer) {
            AEAIController *Other = (AEAIController *)Controller;
            UBOOL bDisabled = 1;
            if (Other->EPawn)
                bDisabled = Other->EPawn->bDisableAI && Other->EPawn->IsReallyDisable();
            if (Other->EPawn && !bDisabled && Other->GoalList->pHead &&
                Other->GoalList->pHead->eType == GOAL_Shoot) {
                bFiring = 1;
                break;
            }
        }
    }
    *(DWORD *)Result = bFiring;
}

// ABaseCivilian::execNearGoToFurniture (0x2e950) -- script native 3489.
void ABaseCivilian::execNearGoToFurniture(FFrame &Stack, void *const Result)
{
    P_FINISH;

    DWORD bNear = 0;
    if (AI && AI->EPawn) {
        if (AI->GoToFurniture && (AI->FurnitureGoToPoint - AI->EPawn->Location).Size() < 200.0f)
            bNear = 1;
        *(DWORD *)Result = bNear;
    }
}

// ABaseCivilian::NPCIsCrouched -- whether the character crouches or has a goal that makes it crouch
inline UBOOL ABaseCivilian::NPCIsCrouched()
{
    if (AI->GoalList && AI->GoalList->pHead) {
        UEGoal *Goal = AI->GoalList->pHead;
        if (Goal->Priority == 0)
            return AI->EPawn->bIsCrouched;
        if (Goal->MoveFlag == 9 || Goal->MoveFlag == 10)
            return 1;
    }
    return 0;
}

// ABaseCivilian::execNPCIsCrouched (0x2f510) -- script native 1679.
void ABaseCivilian::execNPCIsCrouched(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = NPCIsCrouched();
}

// ABaseCivilian::execHelp (0x2f5a0) -- script native 1683.
void ABaseCivilian::execHelp(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, npc);
    P_FINISH;

    if (npc->IsA(AEAIController::StaticClass())) {
        AEAIController *Controller = (AEAIController *)npc;
        Controller->AIEvent.EventType = AI_BACKUP_SEARCH;
        Controller->AIEvent.EventLocation = AI->Enemy->Location;
        Controller->AIManager->AIEventCallBack(Controller, Controller->AIEvent);
    }
}

// ABaseCivilian::execNPCSeeEnemy (0x2f680) -- script native 1565.
void ABaseCivilian::execNPCSeeEnemy(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = 0;
    FCheckResult Hit(1.0f);
    FVector EyeLocation;
    FVector EyeDirection;
    if (AI && AI->EPawn) {
        AI->EPawn->GetEyeInfo(EyeLocation, EyeDirection);
        FVector Start = EyeLocation;
        APawn *Enemy = AI->Enemy;
        if (Enemy && Enemy->bIsPawn) {
            ((AEPawn *)Enemy)->GetEyeInfo(EyeLocation, EyeDirection);
            XLevel->SingleLineCheck(Hit, AI->EPawn, EyeLocation, Start, 0x80028, GDefaultVector);
            if (!Hit.Actor)
                *(DWORD *)Result = 1;
        }
    }
}

// ABaseCivilian::execNPCSeePoint (0x2f7e0) -- script native 2281.
void ABaseCivilian::execNPCSeePoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Point);
    P_GET_OBJECT(AActor, Target);
    P_GET_UBOOL(bTestStand);
    P_GET_UBOOL(bOkIfPlayer);
    P_FINISH;

    FCheckResult Hit(1.0f);
    FVector EyeLocation, EyeDirection;
    if (bTestStand)
        EyeLocation = FVector(AI->EPawn->Location.X, AI->EPawn->Location.Y,
            AI->EPawn->StandHeight * 2.0f - AI->EPawn->CollisionHeight + AI->EPawn->Location.Z);
    else
        AI->EPawn->GetEyeInfo(EyeLocation, EyeDirection);
    XLevel->SingleLineCheck(Hit, AI->EPawn, Point, EyeLocation, 0x80000, GDefaultVector);
    if (Hit.Actor && Hit.Actor != Target && (!bOkIfPlayer || !Hit.Actor->bIsPlayerPawn)) {
        *(DWORD *)Result = 0;
        return;
    }
    *(DWORD *)Result = 1;
}

// ABaseCivilian::execFindCover (0x2fdc0) -- script native 1463.
void ABaseCivilian::execFindCover(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Source);
    P_GET_VECTOR(InitialPos);
    P_GET_UBOOL(bAvoidCurrentCover);
    P_FINISH;

    PollResult = 0;
    if (AI->CurrentNavIndex >= 0) {
        bPolling = 1;
        PollFindCover.Target = Source;
        PollWorkData.Vect = InitialPos;
        VirtualSlot176();
        PollFindCover.bAvoidCurrent = bAvoidCurrentCover;
        if (!AI->AIManager->FindCoverLocked)
            AI->AIManager->FindCoverLocked = AI->EPawn;
        GetStateFrame()->LatentAction = 1475;
    }
}

// ABaseCivilian::execGetPrimarySearchPoint (0x304e0) -- script native 1470.
void ABaseCivilian::execGetPrimarySearchPoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(SearchLocation);
    P_GET_VECTOR(Normal);
    P_GET_OBJECT(AActor, Instigator);
    P_GET_VECTOR(InitialPos);
    P_FINISH;

    PollGetSearchPoint.SearchLocation = SearchLocation;
    PollGetSearchPoint.Instigator = Instigator;
    PollGetSearchPoint.Normal = Normal;
    PollWorkData.Vect = InitialPos;
    AI->SearchManager->InitSearchRequest();
    GetStateFrame()->LatentAction = 1477;
    bPolling = 1;
}

// ABaseCivilian::execGetSecondarySearchPoint (0x306e0) -- script native 1486.
void ABaseCivilian::execGetSecondarySearchPoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(InitialPos);
    P_GET_VECTOR_OPTX(Direction, GDefaultVector);
    P_FINISH;

    PollGetSearchPoint.Normal = Direction;
    PollWorkData.Vect = InitialPos;
    AI->SearchManager->InitSearchRequest();
    GetStateFrame()->LatentAction = 1479;
    bPolling = 1;
}

// ABaseCivilian::execUpdateSearch (0x30860) -- script native 1473.
void ABaseCivilian::execUpdateSearch(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(SearchLocation);
    P_GET_VECTOR(Normal);
    P_GET_OBJECT(AActor, Instigator);
    P_GET_VECTOR(InitialPos);
    P_FINISH;

    PollGetSearchPoint.SearchLocation = SearchLocation;
    PollGetSearchPoint.Instigator = Instigator;
    PollGetSearchPoint.Normal = Normal;
    PollWorkData.Vect = InitialPos;
    AI->SearchManager->InitSearchRequest();
    GetStateFrame()->LatentAction = 1478;
    bPolling = 1;
}

// ABaseCivilian::execCheckCoverInfos (0x30b70) -- script native 1468.
void ABaseCivilian::execCheckCoverInfos(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = 0;
}

// ABaseCivilian::execFindLocation (0x30cd0) -- script native 1466. The parameter is called Result in the scripts.
void ABaseCivilian::execFindLocation(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR_REF(Location);
    P_FINISH;

    *(DWORD *)Result = 1;
}

// ABaseCivilian::execCheckEnemyGunReloading (0x30d40) -- script native 1558.
void ABaseCivilian::execCheckEnemyGunReloading(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = CheckEnemyGunReloading(AI->Enemy);
}

// ABaseCivilian::CheckEnemyGunOut -- whether the enemy holds a drawn weapon
inline UBOOL ABaseCivilian::CheckEnemyGunOut()
{
    APawn *Enemy = AI->Enemy;
    if (Enemy) {
        if (Enemy->bIsPlayerPawn) {
            if (Enemy->Controller)
                return ((AEPlayerController *)Enemy->Controller)->bDrawWeapon;
        } else if (Enemy->bIsPawn) {
            return 1;
        }
    }
    return 0;
}

// ABaseCivilian::execCheckEnemyGunOut (0x30d90) -- script native 1557.
void ABaseCivilian::execCheckEnemyGunOut(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = CheckEnemyGunOut();
}

// ABaseCivilian::execCheckThreat (0x31260) -- script native 1464.
void ABaseCivilian::execCheckThreat(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Source);
    P_FINISH;

    *(DWORD *)Result = 0;
}

// ABaseCivilian::execReviveNPC (0x312d0) -- script native 1465.
void ABaseCivilian::execReviveNPC(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, npc);
    P_FINISH;

    if (npc && npc->bIsNPCPawn)
        ((AEAIController *)((APawn *)npc)->Controller)->eventRevive(AI ? AI->Pawn : 0);
}

// ABaseCivilian::execIsPointBetweenNPCAndEnemy (0x317d0) -- script native 1574.
void ABaseCivilian::execIsPointBetweenNPCAndEnemy(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Point);
    P_FINISH;

    FVector ToEnemy = (AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation - AI->EPawn->Location).SafeNormal();
    FVector ToPoint = (Point - AI->EPawn->Location).SafeNormal();
    FVector FromEnemy = (Point - AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation).SafeNormal();
    if ((ToEnemy | ToPoint) > 0.0f && (FromEnemy | -ToEnemy) > 0.0f) {
        *(DWORD *)Result = 1;
        return;
    }
    *(DWORD *)Result = 0;
}

// ABaseCivilian::execNPCFaceBackEnemy (0x31980) -- script native 1573.
void ABaseCivilian::execNPCFaceBackEnemy(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector ToEnemy = (AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation - AI->EPawn->Location).SafeNormal();
    FVector Facing = (GMath.UnitCoords / AI->EPawn->Rotation).XAxis;
    if ((ToEnemy.X * Facing.X + Facing.Y * ToEnemy.Y + Facing.Z * ToEnemy.Z) < -0.2f)
        *(DWORD *)Result = 1;
    else
        *(DWORD *)Result = 0;
}

// ABaseCivilian::execEnemyFaceBackNPC (0x31aa0) -- script native 2378.
void ABaseCivilian::execEnemyFaceBackNPC(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector FromEnemy = (AI->EPawn->Location - AI->EnemyInfo(AI->iEnemy).LastKnownEnemyLocation).SafeNormal();
    FVector Facing = (GMath.UnitCoords / AI->EnemyInfo(AI->iEnemy).EPawn->Rotation).XAxis;
    if ((FromEnemy.X * Facing.X + Facing.Y * FromEnemy.Y + Facing.Z * FromEnemy.Z) < -0.2f)
        *(DWORD *)Result = 1;
    else
        *(DWORD *)Result = 0;
}

// ABaseCivilian::execPointIsBehindNPC (0x31bd0) -- script native 2276.
void ABaseCivilian::execPointIsBehindNPC(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(PointToTest);
    P_GET_INT_OPTX(degree, 90);
    P_FINISH;

    FLOAT Limit = DegreesToRadians((FLOAT)Min(degree, 180));
    FVector Direction = (PointToTest - AI->EPawn->Location).SafeNormal();
    FVector Front = (GMath.UnitCoords / AI->EPawn->Rotation).XAxis;
    if (Direction.X * Front.X + Front.Y * Direction.Y + Front.Z * Direction.Z < Limit) {
        *(DWORD *)Result = 1;
        return;
    }
    *(DWORD *)Result = 0;
}

// ABaseCivilian::execPointInLightSwitchVolume (0x322c0) -- script native 2245.
void ABaseCivilian::execPointInLightSwitchVolume(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(searchPoint);
    P_GET_OBJECT(AEGameplayObject, LightSwitch);
    P_FINISH;

    AEAIVolume *Volume = 0;
    for (INT i = 0; i < Level->SwitchLightVolume.Num(); i++) {
        if (Level->SwitchLightVolume(i)->SwitchObject &&
            ((AEGameplayObject *)Level->SwitchLightVolume(i)->SwitchObject)->HasPower()) {
            Volume = Level->SwitchLightVolume(i);
            if (Volume->SwitchObject == LightSwitch && Volume->Encompasses(searchPoint)) {
                FName OffState(L"s_Off", FNAME_Add);
                if (Volume->SwitchObject->IsInState(OffState)) {
                    *(DWORD *)Result = 1;
                    return;
                }
                break;
            }
        }
    }
    *(DWORD *)Result = 0;
}

// ABaseCivilian::execFrontVectorFromOrientation (0x32400) -- script native 2242.
void ABaseCivilian::execFrontVectorFromOrientation(FFrame &Stack, void *const Result)
{
    P_GET_ROTATOR(Orientation);
    P_FINISH;

    *(FVector *)Result = Orientation.Vector().SafeNormal() * 200.0f + AI->EPawn->Location;
}

// ABaseCivilian::execIsPatternWaitingForGoal (0x32ac0) -- script native 3497.
void ABaseCivilian::execIsPatternWaitingForGoal(FFrame &Stack, void *const Result)
{
    P_FINISH;

    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
    UBOOL bWaiting = 0;
    for (INT i = 0; i < Info->Patterns.Num(); i++) {
        AEPattern *Pattern = (AEPattern *)Info->Patterns(i).ScriptedPattern;
        if (Pattern && Pattern->GetStateFrame()->LatentAction == 1414 &&
            Pattern->Members[Pattern->CurrentCharacter] == AI) {
            bWaiting = 1;
            break;
        }
    }
    *(DWORD *)Result = bWaiting;
}

// ABaseCivilian::execIsUsingDoor (0x33450) -- script native 2295.
void ABaseCivilian::execIsUsingDoor(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT_REF(AActor, pDoor);
    P_GET_VECTOR_REF(vDoorMiddle);
    P_FINISH;

    UBOOL bUsing = 0;
    if (AI->CurrentSpecialInfo == 0x400) {
        *pDoor = AI->CurrentZoneDoor;
        *vDoorMiddle = AI->vDoorMiddle;
        bUsing = 1;
    }
    *(DWORD *)Result = bUsing;
}

// ABaseCivilian::execIsNPCReachable (0x33550) -- script native 3504.
void ABaseCivilian::execIsNPCReachable(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEPawn, npc);
    P_FINISH;

    UBOOL bReachable = 0;
    if (npc && npc->bIsNPCPawn) {
        AEAIController *Other = ((AEAIPawn *)npc)->AI;
        if (Other->CurrentNavMesh == AI->CurrentNavMesh) {
            INT Index = AI->CurrentNavMesh->FindSubNavMesh(AI->CurrentSubNavMesh);
            if (Index < 0 ||
                (AI->CurrentNavMesh->Triangles(Other->CurrentNavIndex).SubNavMeshMask & (1 << Index)))
                bReachable = 1;
        }
    }
    *(DWORD *)Result = bReachable;
}

// ABaseCivilian::execSeenTarget (0x35010) -- script native 3473.
void ABaseCivilian::execSeenTarget(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, pActor);
    P_FINISH;

    UBOOL bSeen = 0;
    if (!pActor) {
        *(DWORD *)Result = bSeen;
        return;
    }
    for (INT i = 0; i < SeenActors.Num(); i++) {
        if (SeenActors(i) == pActor) {
            bSeen = 1;
            break;
        }
    }
    *(DWORD *)Result = bSeen;
}

// ABaseCivilian::execMinEnemiesDist (0x35720) -- script native 1494.
void ABaseCivilian::execMinEnemiesDist(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Loc);
    P_GET_INT_REF(EnemyIdx);
    P_GET_UBOOL(bUseLastKnown);
    P_FINISH;

    INT NearestIdx = -1;
    *(FLOAT *)Result = MinEnemiesDist(NearestIdx, Loc, bUseLastKnown, 0);
    *EnemyIdx = NearestIdx;
}

// ABaseCivilian::execFindLocationForLyingBody (0x35860) -- script native 1483.
void ABaseCivilian::execFindLocationForLyingBody(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Source);
    P_GET_VECTOR(InitialPos);
    P_FINISH;

    PollResult = 0;
    bPolling = 1;
    if (Source->bIsNPCPawn) {
        PollLyingBody.CurrentStep = 0;
        PollLyingBody.CurrentCheck = 0;
        TArray<FVector> &TestLocs = PollLyingBody.TestLocs;
        TestLocs.ArrayNum = 0;
        PollLyingBody.body = (AEPawn *)Source;
        PollWorkData.Vect = GDefaultVector;
        GetStateFrame()->LatentAction = 1484;
    }
}

// ABaseCivilian::execIsActorGoingInMyDirection (0x35b60) -- script native 1481.
void ABaseCivilian::execIsActorGoingInMyDirection(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Target);
    P_FINISH;

    *(DWORD *)Result = IsActorGoingInMyDirection(Target, 0);
}

// ABaseCivilian::execFindFlarePoint (0x35c60) -- script native 2291.
void ABaseCivilian::execFindFlarePoint(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(SearchLocation);
    P_GET_VECTOR_REF(FlarePoint);
    P_FINISH;

    *(DWORD *)Result = FindFlarePoint(SearchLocation, *FlarePoint);
}

// ABaseCivilian::execAddToMoveLocations (0x39970) -- script native 2299.
void ABaseCivilian::execAddToMoveLocations(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Location);
    P_FINISH;

    AI->SearchManager->LastMoveLocations.AddItem(Location);
}

// ABaseCivilian::execCheckForDive (0x3a4b0) -- script native 1556.
void ABaseCivilian::execCheckForDive(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(FinalLoc);
    P_GET_FLOAT_REF(dist);
    P_FINISH;

    UBOOL bReachable = 0;
    FLOAT Distance = (AI->EPawn->Location - FinalLoc).Size2D();
    if (Distance < 355.0f && Distance > 345.0f)
        bReachable = IsLocationReachable(FinalLoc, 0);
    *dist = Distance;
    *(DWORD *)Result = bReachable;
}

// ABaseCivilian::execFindExitDoorPoint (0x3a820) -- script native 2292.
void ABaseCivilian::execFindExitDoorPoint(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, pDoor);
    P_GET_VECTOR(vDoorMiddle);
    P_GET_VECTOR_REF(OutVector);
    P_GET_INT_REF(GoBack);
    P_FINISH;

    *(DWORD *)Result = FindExitDoorPoint(pDoor, vDoorMiddle, *OutVector, *GoBack);
}

// ABaseCivilian::execFindExitDoorLocation (0x3a930) -- script native 2296.
void ABaseCivilian::execFindExitDoorLocation(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, pDoor);
    P_GET_VECTOR(vDoorMiddle);
    P_GET_VECTOR(vLocationSide);
    P_GET_VECTOR_REF(OutVector);
    P_FINISH;

    *(DWORD *)Result = FindExitDoorLocation(pDoor, vDoorMiddle, vLocationSide, *OutVector);
}

// ABaseCivilian::execStopTeamAttack (0x3b0d0) -- script native 1682.
void ABaseCivilian::execStopTeamAttack(FFrame &Stack, void *const Result)
{
    P_FINISH;

    TArray<AEAIPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member && Member->Pattern && Member->Pattern->bInAttack && AI->EPawn->GroupID == Member->EPawn->GroupID) {
            AI->AIEvent.EventType = AI_STOP_ATTACK;
            AI->AIEvent.EventTarget = AI->EPawn;
            AI->AIManager->AIEventCallBack(Member, AI->AIEvent);
        }
    }
}

// ABaseCivilian::execBroadcastEventToGroup (0x40e40) -- script native 2285.
void ABaseCivilian::execBroadcastEventToGroup(FFrame &Stack, void *const Result)
{
    P_GET_STRUCT(FEAIEvent, AIEvent);
    P_FINISH;

    TArray<AEAIPawn *> Members;
    AI->AIManager->GetGroupMembers(AI->EPawn, Members, 0, 0);
    for (INT i = 0; i < Members.Num(); i++) {
        AEAIController *Member = (AEAIController *)Members(i)->Controller;
        if (Member && Member->Pattern && Members(i)->GroupID == AI->EPawn->GroupID)
            Member->Pattern->eventEventCallBack(AIEvent, AI);
    }
}

// ABaseCivilian::ShouldSwitchChromatic, the method behind the script function
inline UBOOL ABaseCivilian::ShouldSwitchChromatic(const FVector &searchPoint,
    AEGameplayObject *&ChromaticObj)
{
    if (FindChromaticObj(searchPoint, ChromaticObj)) {
        if (IsBehindChromaticObj(ChromaticObj))
            ChromaticObj = (AEGameplayObject *)ChromaticObj->Owner;
        return 1;
    }
    return 0;
}

// ABaseCivilian::execShouldSwitchChromatic (0x419d0) -- script native 2325.
void ABaseCivilian::execShouldSwitchChromatic(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(searchPoint);
    P_GET_OBJECT_REF(AEGameplayObject, ChromaticObj);
    P_FINISH;

    *(DWORD *)Result = ShouldSwitchChromatic(searchPoint, *ChromaticObj);
}

// ABaseCivilian::execTeamAlreadySearchingLoc (0x41d80) -- script native 3476.
void ABaseCivilian::execTeamAlreadySearchingLoc(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(Loc);
    P_FINISH;

    *(DWORD *)Result = TeamAlreadySearchingLoc(Loc);
}

// ABaseCivilian::execFindArmedNPCToHelpAtLocation (0x42950) -- script native 1460.
void ABaseCivilian::execFindArmedNPCToHelpAtLocation(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT_REF(AActor, npc);
    P_GET_VECTOR(vTargetLocation);
    P_FINISH;

    *npc = 0;
    *(DWORD *)Result = FindArmedNPCToHelpAtLocation(*npc, vTargetLocation);
}

// ABaseCivilian::execCheckAlarmSwitch (0x42a00) -- script native 1461.
void ABaseCivilian::execCheckAlarmSwitch(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT_REF(AActor, Panel);
    P_GET_VECTOR_REF(PanelLoc);
    P_GET_FLOAT_OPTX(MaxDist, 4500.0f);
    P_GET_UBOOL(bInSameZone);
    P_FINISH;

    *(DWORD *)Result = CheckAlarmSwitch(*Panel, *PanelLoc, MaxDist, bInSameZone);
}

// ABaseCivilian::execInDoorRadius (0x42b00) -- script native 1587.
void ABaseCivilian::execInDoorRadius(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(TestLoc);
    P_FINISH;

    AActor *Door;
    FVector Point;
    *(DWORD *)Result = InDoorRadius(TestLoc, Door, Point, 0) != 0;
}
