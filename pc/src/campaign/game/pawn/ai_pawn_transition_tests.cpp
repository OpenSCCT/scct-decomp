// ai_pawn_transition_tests.cpp -- AEAIPawn: whether a pawn may start one of the movements between two ways of walking
#include <math.h>
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../math/core_math.h"
#include "../../math/segment_distance.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../ai/ai_controller.h"
#include "../ai/ai_manager.h"
#include "../ai/goal.h"
#include "../ai/pattern.h"
#include "../ai/transition_controller.h"
#include "ai_pawn.h"

// VIEW: part of AEAIController, to be joined with ../ai/ai_controller.h. The names are invented after the members.
class FTurnState {
public:
    UBOOL IsMovingBackward() const;          // 0x29c060
    UBOOL Is180DegreeTurnRequested() const;  // 0x29c080
};

// AEAIPawn::TestForStartWalk: a walk starts when the pawn stands and its new destination is more than 20 units away.
// The C++ block of the script class declares it.
UBOOL AEAIPawn::TestForStartWalk(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture)
{
    AEAIController *AI;
    if (!EPawn || (AI = EPawn->AI) == 0)
        return 0;
    if (vOldDestination != vCurrentDestination) {
        EPawn->m_bDontStopForThisDestination = 0;
        if (!eOrigin) {
            FVector Way = vCurrentDestination - EPawn->Location;
            if (fabs(Way.Z) < EPawn->CollisionHeight * 1.5)
                Way.Z = 0.0f;
            if (EPawn->Velocity.SizeSquared() < 10.0f && (Way | Way) > 400.0f) {
                UETransitionController *Controller = AI->m_pTransitionController;
                BYTE Last = Controller->m_eLastTransitionType;
                if (((Last == etcStartWalk || Last == etcStartRun)
                        && GFrameTime - Controller->m_iLastCommandEndTimeStamp > 5)
                    || (Last != etcStartWalk && Last != etcStartRun)) {
                    if (eCurrentMoveFlag == MOVE_StandWalk || eCurrentMoveFlag == MOVE_StandWalkSlow
                        || eCurrentMoveFlag == MOVE_StandWalkSearch
                        || eCurrentMoveFlag == MOVE_StandWalkSearchStressed
                        || eCurrentMoveFlag == MOVE_StandWalkStressed || eCurrentMoveFlag == MOVE_SearchApproach
                        || eCurrentMoveFlag == MOVE_FollowerSearchStressed) {
                        if (AI->ObstacleTimer > 0.0f)
                            AI->ObstacleTimer = 0.0f;
                        return 1;
                    }
                }
            }
        }
    }
    return 0;
}

// AEAIPawn::TestForStartRun: a run starts when the pawn stands and its new destination is more than 125 units away. The
// C++ block of the script class declares it.
UBOOL AEAIPawn::TestForStartRun(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture)
{
    if (!EPawn || !EPawn->AI)
        return 0;
    if (vOldDestination != vCurrentDestination) {
        EPawn->m_bDontStopForThisDestination = 0;
        if (!eOrigin) {
            FVector Way = vCurrentDestination - EPawn->Location;
            if (fabs(Way.Z) < EPawn->CollisionHeight * 1.5)
                Way.Z = 0.0f;
            FLOAT Distance = Way.SizeSquared();
            if (EPawn->Velocity.SizeSquared() < 10.0f
                && (eCurrentMoveFlag == MOVE_CombatFastJog || eCurrentMoveFlag == MOVE_StandJog)) {
                if (Distance > 15625.0f)
                    return 1;
                EPawn->m_bDontStopForThisDestination = 1;
            }
        }
    }
    return 0;
}

// AEAIPawn::TestFor180DegreeTurn: when the controller asks for the turn. The C++ block of the script class declares it.
UBOOL AEAIPawn::TestFor180DegreeTurn(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture)
{
    if (EPawn->AI && !eOrigin && ((FTurnState *)EPawn->AI)->Is180DegreeTurnRequested() && !bGoingToFurniture
        && EPawn->CanPerform180DegreeTurn()
        && (eCurrentMoveFlag == MOVE_StandWalkSearchStressed || eCurrentMoveFlag == MOVE_FollowerSearchStressed))
        return 1;
    return 0;
}

// AEAIPawn::TestForTurnOnSpot: when the pawn stops and looks another way than it should. The C++ block of the script
// class declares it.
UBOOL AEAIPawn::TestForTurnOnSpot(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture)
{
    if (EPawn->AI && !EPawn->m_bBlockTurnOnSpot && eOrigin == eStopMovement && !EPawn->bGunUp
        && (!EPawn->AI->Pattern || !EPawn->AI->Pattern->bInAttack)
        && (vCurrentDirection | vWantedDirection) < 0.996f)
        return 1;
    return 0;
}

// AEAIPawn::TestWalkFinalFrame: whether the walk ends on the foot that the stop needs. The C++ block of the script class
// declares it.
UBOOL AEAIPawn::TestWalkFinalFrame(FLOAT fPercentAtGoal, UBOOL bRight, FLOAT fSlowdownDistance)
{
    fPercentAtGoal += 0.1f;
    if (fPercentAtGoal >= 1.0f)
        fPercentAtGoal -= 1.0f;
    FLOAT Margin = 0.0f;
    if (fSlowdownDistance < 50.0f)
        Margin = fSlowdownDistance * 0.02f * 0.4;
    if (bRight) {
        if (fPercentAtGoal < 0.05f || fPercentAtGoal > 0.95f - Margin)
            return 1;
    } else if (fPercentAtGoal < 0.55f && fPercentAtGoal > 0.45f - Margin) {
        return 1;
    }
    return 0;
}

// AEAIPawn::TestRunStopFeet: whether a run that stops now ends on the right foot. The C++ block of the script class
// declares it.
UBOOL AEAIPawn::TestRunStopFeet(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed, FLOAT fDistance,
    FLOAT &fStopTime, UBOOL bRight)
{
    return TestRunFinalFrame(ComputeAnimPercent(SmallStepAnim, fInitialSpeed, fFinalSpeed, fDistance, fStopTime),
        bRight, fDistance);
}

// AEAIPawn::TestWalkStopFeet: whether a walk that stops now ends on the right foot. The C++ block of the script class
// declares it.
UBOOL AEAIPawn::TestWalkStopFeet(FName &SmallStepAnim, FLOAT fInitialSpeed, FLOAT fFinalSpeed, FLOAT fDistance,
    FLOAT &fStopTime, UBOOL bRight)
{
    return TestWalkFinalFrame(ComputeAnimPercent(SmallStepAnim, fInitialSpeed, fFinalSpeed, fDistance, fStopTime),
        bRight, fDistance);
}

// AEAIPawn::CanPerformSwitchTransition: whether the pawn may change places with another one. The C++ block of the
// script class declares it.
UBOOL AEAIPawn::CanPerformSwitchTransition(AEAIPawn *EPawn)
{
    UBOOL bCan = 1;
    static FName NAME_Groggy(L"s_Groggy", FNAME_Intrinsic);
    if (EPawn && EPawn->AI && EPawn->AI->GoalList) {
        UEGoal *Goal = EPawn->AI->GoalList->pHead;
        if (Goal && (Goal->eType == 4 || Goal->eType == 8 || Goal->eType == 9))
            bCan = 0;
        if (EPawn->AI->m_pTransitionController->IsInTransition())
            return 0;
    }
    if (bCan) {
        if (EPawn && EPawn->AI && EPawn->AI->Pattern && !EPawn->AI->Pattern->eventCanPerformSwitchTransition())
            return 0;
        if (EPawn->AI->GetStateName() == NAME_Groggy || EPawn->AI->bLadderMode)
            return 0;
    }
    return bCan;
}
