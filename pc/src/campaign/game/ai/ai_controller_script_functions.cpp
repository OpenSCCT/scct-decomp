// ai_controller_script_functions.cpp -- the functions of AEAIController that scripts call
// Their names, numbers and parameters come from the retail script packages. A method that a native calls has
// the name of the native.

#include "../../actor/level_infos.h"
#include "../../math/app_math.h"
#include "../../navigation/nav_mesh.h"
#include "../../object/class.h"
#include "../../script/script_params.h"
#include "../mission/echelon_game_info.h"
#include "../objects/base_door.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"


// AEAIController::execGetOutState (0x29c8f0) -- script native 2312.
void AEAIController::execGetOutState(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(eState);
    P_FINISH;

    GetOutState(0, (ePatternState)eState);
}

// AEAIController::execAlarmPanelTouched (0x29c950) -- script native 2315.
void AEAIController::execAlarmPanelTouched(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Panel);
    P_FINISH;

    AIEvent.EventTarget = Panel;
    AIEvent.EventType = AI_PANEL_TOUCHED;
    FVector Front = (GMath.UnitCoords / Panel->Rotation).XAxis;
    AIEvent.EventLocation = Front * 50.0f + Panel->Location;
    AIManager->AIEventCallBack(this, AIEvent);
}

// AEAIController::execIsMovingBackward (0x29ca80) -- script native 2400.
void AEAIController::execIsMovingBackward(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = m_bCurrentlyMovingBackward;
}

// AEAIController::execCanPerform180DegreeTurn (0x29cac0) -- script native 2402.
void AEAIController::execCanPerform180DegreeTurn(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (EPawn)
        *(DWORD *)Result = ((AEAIPawn *)EPawn)->CanPerform180DegreeTurn();
    else
        *(DWORD *)Result = 0;
}

// AEAIController::execRequest180DegreeTurn (0x29cb10) -- script native 2401.
void AEAIController::execRequest180DegreeTurn(FFrame &Stack, void *const Result)
{
    P_FINISH;

    m_b180DegreeTurnRequested = 1;
}

// AEAIController::execCalculateLadderDestination (0x29e1c0) -- script native 1805.
void AEAIController::execCalculateLadderDestination(FFrame &Stack, void *const Result)
{
    P_FINISH;

    FVector Place;
    Place = EPawn->m_geoNormal * EPawn->m_NarrowLadderArmsZone.X + EPawn->m_geoBottomPoint;
    FLOAT Height = EPawn->m_NarrowLadderArmsZone.Z + EPawn->Location.Z;
    FLOAT Offset = Height - EPawn->m_geoBottomPoint.Z;
    FLOAT Rest = appFmod(Offset, eGame->m_NLStepSize * 2.0f);
    if (Rest > eGame->m_NLStepSize) {
        FLOAT TwoSteps = eGame->m_NLStepSize * 2.0f;
        Place.Z = Height - Rest + TwoSteps;
    } else {
        Place.Z = Height - Rest;
    }
    Place.Z -= EPawn->m_NarrowLadderArmsZone.Z;
    EPawn->m_locationEnd = Place;
    UBOOL bTooHigh;
    if (Place.Z + EPawn->m_NarrowLadderArmsZone.Z > EPawn->m_geoTopPoint.Z - 1.0)
        bTooHigh = 1;
    else
        bTooHigh = 0;
    *(DWORD *)Result = bTooHigh;
}

// AEAIController::ShouldCloseDoor, the method behind the script function
inline UBOOL AEAIController::ShouldCloseDoor(AEBaseDoor *Door)
{
    UBOOL bClose = 1;
    if (!Door)
        return 0;
    if (!Door->ClosableByNpc)
        return 0;
    if (Pattern && (Pattern->Follower || Pattern->bInAttack))
        bClose = 0;
    if (OpenDoorType)
        bClose = 0;
    return bClose;
}

// AEAIController::execShouldCloseDoor (0x2a4c30) -- script native 2314.
void AEAIController::execShouldCloseDoor(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AEBaseDoor, Door);
    P_FINISH;

    *(DWORD *)Result = ShouldCloseDoor(Door);
}

// AEAIController::execAmIOnMyNavMesh (0x2a5050) -- script native 2340.
void AEAIController::execAmIOnMyNavMesh(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(bDoNotConsiderSubNavMesh);
    P_GET_UBOOL(bAcceptSlightlyOff);
    P_GET_VECTOR_OPTX(checkLocation, GDefaultVector);
    P_FINISH;

    *(DWORD *)Result = AmIOnMyNavMesh(bDoNotConsiderSubNavMesh, bAcceptSlightlyOff, checkLocation);
}

// AEAIController::execNotifyFlareLightOut (0x2a56d0) -- script native 2344.
void AEAIController::execNotifyFlareLightOut(FFrame &Stack, void *const Result)
{
    P_FINISH;

    if (Pattern)
        Pattern->eventNotifyFlareLightOut();
}

// AEAIController::execAddGoal (0x2a5b00) -- script native 1801.
void AEAIController::execAddGoal(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(UEGoal, G);
    P_GET_UBOOL(bReplaceDefault);
    P_FINISH;

    if (!bNotResponsive) {
        if (bReplaceDefault)
            GoalList->ReplaceDefaultGoal(G);
        else
            GoalList->Insert(G);
    }
}

// AEAIController::execLockTriangle (0x2a5be0) -- script native 1806.
void AEAIController::execLockTriangle(FFrame &Stack, void *const Result)
{
    P_FINISH;

    LockTriangle(CurrentSpecialInfo);
}

// AEAIController::execGetEnemyIdx (0x2a5f90) -- script native 2404.
void AEAIController::execGetEnemyIdx(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Enemy);
    P_FINISH;

    INT Index = -1;
    if (Enemy && Enemy->bIsPawn) {
        for (INT i = 0; i < EnemyInfo.Num(); i++) {
            if (EnemyInfo(i).EPawn == Enemy) {
                Index = i;
                break;
            }
        }
    }
    *(INT *)Result = Index;
}

// AEAIController::execSetEnemy (0x2a6040) -- script native 2321.
void AEAIController::execSetEnemy(FFrame &Stack, void *const Result)
{
    P_GET_OBJECT(AActor, Enemy);
    P_GET_UBOOL_OPTX(bSendMessage, 1);
    P_FINISH;

    if (Enemy && Enemy->bIsPawn)
        SelectEnemy(Enemy, 0, bSendMessage);
}

// AEAIController::CanIBeStand, the method behind the script function
inline UBOOL AEAIController::CanIBeStand()
{
    if (CurrentNavIndex >= 0 && CurrentNavMesh->Triangles(CurrentNavIndex).bCrouchOnly)
        return 0;
    return 1;
}

// AEAIController::execCanIBeStand (0x2a9e20) -- script native 2233.
void AEAIController::execCanIBeStand(FFrame &Stack, void *const Result)
{
    P_FINISH;

    *(DWORD *)Result = CanIBeStand();
}
