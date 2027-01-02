// transition_performing.cpp -- UETransitionController works through its list of commands
// The members come from the script package. The names of the functions are invented.
#include "../pawn/ai_pawn.h"
#include "../../actor/level_infos.h"
#include "../../level/level.h"
#include "ai_controller.h"
#include "goal.h"
#include "transition_controller.h"

extern SQWORD GFrameTime;                                       // 0x111c8b38

// UETransitionController::PerformTransitions (0x331c90): runs the commands that may run together. Returns whether the
// character must not move on its own.
UBOOL UETransitionController::PerformTransitions(const FVector &Direction, MoveFlags eCurrentMoveFlag)
{
    AEPawn *EPawn = m_pOwner->EPawn;
    UBOOL bBlock = 1;
    m_bCurrentlyPerformingTransition = 1;
    if (m_CommandStack.Num()) {
        UEGoalList *Goals = m_pOwner->GoalList;
        if (Goals && Goals->pHead && Goals->pHead->m_iIDNumber != m_CommandStack(0).m_pGoalID) {
            ClearTransitions(m_pOwner->EPawn);
            return 0;
        }
        INT i = 0;
        do {
            FTransitionCommand &Command = m_CommandStack(i);
            PerformCommandAction(Command, EPawn, Direction, eCurrentMoveFlag);
            bBlock = Command.m_bBlockNormalMoveProcessing;
            if (!Command.m_bCommandDone && Command.m_bActionDone)
                TestCommandEndCondition(Command, EPawn, Direction, eCurrentMoveFlag);
            if (Command.m_bCommandDone) {
                m_eLastTransitionType = Command.m_eCurrentTransitionType;
                m_iLastCommandEndTimeStamp = (INT)GFrameTime;
                PerformCommandCleanup(Command, EPawn, eCurrentMoveFlag);
                m_CommandStack.Remove(i);
            } else if (Command.m_bContinueToExecuteCommands)
                i++;
            else
                break;
        } while (i < m_CommandStack.Num());
    }
    if (!m_CommandStack.Num()) {
        AEAIController *Owner = m_pOwner;
        Owner->m_bFreezeMovementRatio = 0;
    }
    UBOOL bBusy = bBlock ? m_CommandStack.Num() > 0 : 0;
    if (!bBusy && m_bDelayUntilNextTestTransitions)
        bBusy = 1;
    m_bCurrentlyPerformingTransition = 0;
    return bBusy;
}

// UETransitionController::SynchWithObject (0x331e50): whether the other character has come to the same command. It then
// runs the commands of both.
UBOOL UETransitionController::SynchWithObject(FTransitionCommand &sCurrentCommand, const FVector &vDirection,
    MoveFlags eCurrentMoveFlag)
{
    UBOOL bDone = 0;
    if (sCurrentCommand.m_bBool4)
        return 1;
    AEAIPawn *Other = (AEAIPawn *)sCurrentCommand.m_pObject;
    if (Other && Other->AI && Other->AI->m_pTransitionController
        && Other->AI->m_pTransitionController->m_CommandStack.Num()) {
        UETransitionController *Transitions = Other->AI->m_pTransitionController;
        if (Transitions->m_CommandStack(0).m_eCommandAction == ecaSynchronize
            && Transitions->m_CommandStack(0).m_iInt2 == sCurrentCommand.m_iInt2
            && !Transitions->m_bCurrentlyPerformingTransition) {
            FVector vOtherDirection = Transitions->m_CommandStack(0).m_vVector1;
            MoveFlags eOtherMoveFlag = (MoveFlags)Transitions->m_CommandStack(0).m_iInt3;
            Transitions->m_CommandStack(0).m_bBool4 = 1;
            Transitions->PerformTransitions(vOtherDirection, eOtherMoveFlag);
            bDone = 1;
        } else {
            sCurrentCommand.m_vVector1 = vDirection;
            sCurrentCommand.m_iInt3 = eCurrentMoveFlag;
        }
    } else
        bDone = 1;
    return bDone;
}
