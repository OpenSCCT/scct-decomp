// transition_commands.cpp -- UETransitionController puts commands at the end of its list
// The members come from the script package. The names of the functions are invented.
#include "../../actor/level_infos.h"
#include "../pawn/ai_pawn.h"
#include "ai_controller.h"
#include "transition_controller.h"

// UETransitionController::PushMaintainLookAtCommand (0x331840): keeps the head turned for a time.
void UETransitionController::PushMaintainLookAtCommand(FLOAT fTime, UBOOL bBlockNormalProcessing)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaMaintainLookAt;
    Command.m_eEndCondition = eecDelay;
    Command.m_fFloat1 = fTime;
    Command.m_bBlockNormalMoveProcessing = bBlockNormalProcessing;
}

// UETransitionController::PushSlideToCommand (0x331880): moves the body to a place within a time.
void UETransitionController::PushSlideToCommand(FVector vDest, FLOAT fTime)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaSlideToPos;
    Command.m_fFloat1 = fTime;
    Command.m_vVector1 = vDest;
    Command.m_fFloat3 = 0.0f;
}

// UETransitionController::PushAnimationCommand (0x3318d0): plays an animation, whole or up to a part of its length.
void UETransitionController::PushAnimationCommand(const FVector &StartDirection, eCommandAnimType eAnim,
    FLOAT fEndPosition, FLOAT fNextAnimStartFrame, FLOAT fTween, FLOAT fAnimRate)
{
    if (eAnim != eatNone) {
        PushEmptyCommand();
        FTransitionCommand &Command = m_CommandStack.Last();
Command.m_fFloat2 = fNextAnimStartFrame;
        Command.m_fFloat3 = fEndPosition;
        Command.m_fFloat5 = fTween;
        Command.m_eAnimation = eAnim;
        Command.m_eEndCondition = fEndPosition == 1.0f ? eecWaitForEndAnim : eecWaitForAnimPos;
        Command.m_eCommandAction = ecaPlayAnimation;
        Command.m_vVector1 = StartDirection;
        Command.m_bSetAnimStartFrame = fNextAnimStartFrame == 0.0f ? false : true;
        Command.m_bBool4 = 0;
        Command.m_fFloat6 = fAnimRate;
        Command.m_vVector1.Normalize();
    }
}

// UETransitionController::PushSetTweenCommand (0x331990): sets the time in which the next animation fades in.
void UETransitionController::PushSetTweenCommand(FLOAT fTween, eCommandEndCondition eEndCondition)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaSetTweenTime;
    Command.m_fFloat5 = fTween;
    Command.m_eEndCondition = eEndCondition;
}

// UETransitionController::PushNormalStopCommand (0x331af0): comes to a stop at a place.
void UETransitionController::PushNormalStopCommand(FLOAT fAlphaAccel, FLOAT fTime, FVector vGoalPos,
    FLOAT fAnimStopDist, FLOAT fSmallStepAnimSpeed, UBOOL bResetAnimChannel)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaNormalStop;
    Command.m_fFloat1 = fTime;
    Command.m_fFloat3 = -m_pOwner->Level->m_dT;
    Command.m_fFloat2 = fAlphaAccel;
    Command.m_vVector1 = vGoalPos;
    Command.m_fFloat4 = fAnimStopDist;
    Command.m_fFloat5 = fSmallStepAnimSpeed;
    Command.m_bBool1 = bResetAnimChannel;
}

// UETransitionController::PushCallback (0x331b70): runs a function, until a second one says that it is done.
void UETransitionController::PushCallback(AEAIPawn *EPawn, TransitionCallback pActionCallback,
    unsigned int iActionValue1, unsigned int iActionValue2, TransitionCallback pEndConditionCallback,
    unsigned int iEndValue1, unsigned int iEndValue2)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaCallback;
    Command.m_pObject = EPawn;
    Command.m_iInt2 = (INT)pActionCallback;
    Command.m_iInt3 = iActionValue1;
    Command.m_iInt4 = iActionValue2;
    Command.m_iInt5 = (INT)pEndConditionCallback;
    Command.m_iInt6 = iEndValue1;
    Command.m_iInt7 = iEndValue2;
}

// UETransitionController::PushSynchCommand (0x331bc0): waits until another character comes to the same command.
void UETransitionController::PushSynchCommand(AEAIPawn *pOther, INT iID)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaSynchronize;
    Command.m_eEndCondition = eecSynchronize;
    Command.m_pObject = pOther;
    Command.m_iInt2 = iID;
    Command.m_bBool4 = 0;
}

// UETransitionController::PushReserveCylinderCommand (0x331c00): keeps a place free, or gives it up.
void UETransitionController::PushReserveCylinderCommand(const FVector &vPosition, UBOOL bReserve)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaReserveCylinder;
    Command.m_vVector1 = vPosition;
    Command.m_bBool2 = bReserve;
}

// UETransitionController::PushSetCollisionCommand (0x331c50): changes the cylinder of the character.
void UETransitionController::PushSetCollisionCommand(UBOOL bCollide, FLOAT fCollisionRadius, FLOAT fCollisionHeight)
{
    PushEmptyCommand();
    FTransitionCommand &Command = m_CommandStack.Last();
    Command.m_eCommandAction = ecaSetCollision;
    Command.m_bBool2 = bCollide;
    Command.m_fFloat2 = fCollisionHeight;
    Command.m_fFloat3 = fCollisionRadius;
}
