// ai_pawn_switch_pos.cpp -- AEAIPawn: two pawns that block each other change places
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../math/core_math.h"
#include "../../math/segment_distance.h"
#include "../../object/class.h"
#include "../ai/ai_controller.h"
#include "../ai/ai_manager.h"
#include "../ai/goal.h"
#include "../ai/pattern.h"
#include "../ai/transition_controller.h"
#include "ai_pawn.h"

// The way from one point to another. Retail's FVector::operator- is always expanded; the one of core_math.h is only inline
// and stays a call here. The name is invented.
static __forceinline FVector Difference(const FVector &To, const FVector &From)
{
    return FVector(To.X - From.X, To.Y - From.Y, To.Z - From.Z);
}

// AEAIPawn::TestForSwitchPos: when another pawn stands in the way, the two change places or change their brains, or the
// other one learns that it blocks the way. The C++ block of the script class declares it.
UBOOL AEAIPawn::TestForSwitchPos(AEAIPawn *EPawn, eTestOrigin eOrigin, MoveFlags eCurrentMoveFlag,
    const FVector &vOldDestination, const FVector &vCurrentDestination, const FVector &vCurrentDirection,
    const FVector &vWantedDirection, FVector vDistToGoal, UBOOL bNeedToStopAtGoal, UBOOL bGoingToFurniture)
{
    static FName s_Grabbed(L"s_Grabbed", FNAME_Intrinsic);
    AEAIPawn *Other;
    if (EPawn->AI && (Other = (AEAIPawn *)EPawn->AI->LastAvoidObject) != 0 && Other->bIsNPCPawn && !eOrigin
        && EPawn->AI->ObstacleTimer < 0.0f && !Other->IsInState(s_Grabbed) && Other->AI
        && (Other->Velocity == GDefaultVector || Other->AI->LastAvoidObject == EPawn)) {
        FVector Delta = Difference(Other->Location, EPawn->Location);
        Delta.Z = 0.0f;
        if (Delta.Size2D() < 72.0f && (Delta | EPawn->Velocity) >= 0.0f) {
            UBOOL bSwitch = 1;
            FVector ToGoal = Difference(vCurrentDestination, EPawn->Location);
            if (Difference(EPawn->AI->AdjustedDestination, Other->Location).Size2D() < Other->CollisionRadius) {
                FLOAT Alpha;
                PointToSegmentDistance(EPawn->Location, Other->Location, EPawn->AI->AdjustedDestination, Alpha);
                if (Alpha > 0.0f && Alpha < 1.0f)
                    bSwitch = 0;
            }
            if ((ToGoal | Delta) >= 0.0f) {
                if (bSwitch) {
                    if (!(EPawn->m_pLastSwicthPawn == Other && EPawn->m_fLastSwitchTimer > 0.0f)
                        && CanPerformSwitchTransition(Other) && CanPerformSwitchTransition(EPawn)) {
                        if (EPawn->CanSwitchBrain(Other)) {
                            EPawn->AI->m_bNeedToSwitchBrain = 1;
                            EPawn->AI->m_pSwitchTarget = Other->AI;
                            EPawn->m_fLastSwitchTimer = 0.2f;
                            Other->m_fLastSwitchTimer = 0.2f;
                            EPawn->m_pLastSwicthPawn = Other;
                            Other->m_pLastSwicthPawn = EPawn;
                            return 1;
                        }
                        EPawn->m_pLastSwicthPawn = Other;
                        EPawn->m_fLastSwitchTimer = 5.0f;
                        Other->m_pLastSwicthPawn = EPawn;
                        Other->m_fLastSwitchTimer = 5.0f;
                        PushSwitchPosTransition(EPawn, Other, eCurrentMoveFlag);
                        PushSwitchPosTransition(Other, EPawn, eCurrentMoveFlag);
                        UETransitionController *Controller = Other->AI->m_pTransitionController;
                        for (INT i = 0; i < Controller->m_CommandStack.Num(); i++) {
                            FTransitionCommand &Command = Controller->m_CommandStack(i);
                            Command.m_eCurrentTransitionType = etcSwitchPos;
                        }
                        return 1;
                    }
                    EPawn->AI->ObstacleTimer = 0.5f;
                    FEAIEvent Event;
                    appMemzero(&Event, sizeof(Event));
                    Event.EventTarget = EPawn;
                    Event.EventType = AI_REQUEST_SWITCH_BRAIN;
                    EPawn->AI->AIManager->AIEventCallBack(Other->AI, Event);
                    return 0;
                }
                EPawn->AI->ObstacleTimer = 0.5f;
            }
        }
    }
    return 0;
}
