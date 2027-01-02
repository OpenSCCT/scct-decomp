// ai_controller_run_goal.cpp -- AEAIController carries out the goal at the head of its list
#include "../pawn/echelon_pawn.h"
#include "ai_controller_action_views.h"
#include "ai_manager.h"
#include "goal.h"
#include "pattern.h"
#include "transition_controller.h"

// AEAIController::RunGoal (0x2bb050) -- runs one step of the first goal and tells the manager when it is complete or
// has failed. A controller that does not respond keeps its transition going. The name is invented.
void AEAIControllerView::RunGoal()
{
    if (!bNotResponsive) {
        UEGoal *Goal = 0;
        if (GoalList)
            Goal = GoalList->pHead;
        INT Result = 0;
        if (Goal) {
            if (!Goal->bCompleted) {
                switch (Goal->eType) {
                case GOAL_Wait:
                    Result = WaitForGoal(Goal);
                    break;
                case GOAL_Patrol:
                    Result = FollowPatrol(Goal);
                    break;
                case GOAL_Anim:
                    Result = PlayGoalAnim(Goal);
                    break;
                case GOAL_MoveTo:
                    Result = MoveToGoal(Goal);
                    break;
                case GOAL_Shoot:
                    Result = ShootAtGoal(Goal);
                    break;
                case GOAL_ThrowGrenade:
                    Result = ThrowGoalGrenade(Goal);
                    break;
                case GOAL_UseMachinery:
                    Result = UseMachinery(Goal);
                    break;
                }
            } else {
                Result = 1;
            }
        }

        UBOOL bTell = 1;
        if (Pattern)
            bTell = !(Pattern->bDefault && Pattern->bPolling && Goal->Priority
                && (!Goal->Next || !Goal->Next->Priority));
        switch (Result) {
        case 1:
            if (bTell) {
                AIEvent.Label = Goal->GoalID;
                AIEvent.EventType = AI_GOAL_COMPLETE;
                AIManager->AIEventCallBack(this, AIEvent);
            }
            break;
        case 2:
            if (bTell) {
                AIEvent.Label = Goal->GoalID;
                AIEvent.EventType = AI_GOAL_FAILURE;
                AIManager->AIEventCallBack(this, AIEvent);
            }
            break;
        }
    } else if (m_pTransitionController->IsInTransition()
               && !m_pTransitionController->m_bCurrentTransitionCanBeInterupted) {
        m_pTransitionController->PerformTransitions(EPawn->Rotation.Vector(), (MoveFlags)1);
    }
}
