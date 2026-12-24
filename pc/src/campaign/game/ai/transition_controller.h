// transition_controller.h -- UETransitionController, the animations between two ways to move
#ifndef CAMPAIGN_GAME_AI_TRANSITION_CONTROLLER_H
#define CAMPAIGN_GAME_AI_TRANSITION_CONTROLLER_H

#include "../../object/object.h"

class ULevel;
class AEAIPawn;
class AEAIController;
class AEPawn;

enum eCommandAction {
    ecaNone,
    ecaWaitForEndCondition,
    ecaPlayAnimation,
    ecaSetTweenTime,
    ecaTeleportCylinder,
    ecaRotateCylinder,
    ecaStartOverlayAnim,
    ecaMaintainLookAt,
    ecaNormalStop,
    ecaSlideToPos,
    ecaCallback,
    ecaSynchronize,
    ecaReserveCylinder,
    ecaSetCollision,
};

enum eTransitionCategory {
    etcStartWalk,
    etcStartRun,
    etc180Turn,
    etcTurnOnSpot,
    etcWalkStop,
    etcRunStop,
    etcSwitchPos,
    etcNUM_TRANSITION,
};

enum eCommandEndCondition {
    eecNone,
    eecDelay,
    eecWaitForEndAnim,
    eecWaitForAnimPos,
    eecWaitForLeftFoot,
    eecWaitForRightFoot,
    eecWaitForSpecifiedSpeed,
    eecCallback,
    eecSynchronize,
};

enum eCommandAnimType {
    eatNone,
    eatTurnLeftWalk,
    eatTurnRightWalk,
    eatTurnLeftRun,
    eatTurnRightRun,
    eatWalkStopLeft,
    eatWalkStopRight,
    eatRunStopLeft,
    eatRunStopRight,
    eatFastLookAt,
    eatStartJogTweenPos,
    eatStartJog,
    eat180DegreeTurnToBack,
    eat180DegreeTurnToFront,
    eatTurnOnSpotLeft,
    eatTurnOnSpotRight,
    eatDroneStart,
    eatDroneStop,
    eatWalkStressedStopLeft,
    eatWalkStressedStopRight,
    eatSwitchPos,
    eatDefaultWait,
};

enum eTestOrigin {
    eMove,
    eStopMovement,
};

// A function that a callback command runs, and one that says whether it is done. The parameters are a guess.
typedef UBOOL (*TransitionCallback)(AEAIPawn *EPawn, unsigned int iValue1, unsigned int iValue2);

// Echelon.ETransitionController.TransitionCommand: 0x78 bytes
struct FTransitionCommand {
    BYTE m_eEndCondition;  // eCommandEndCondition
    BYTE m_eCommandAction;  // eCommandAction
    BYTE m_eAnimation;  // eCommandAnimType
    INT m_iTransitionID;
    DWORD m_bActionDone : 1;
    DWORD m_bBlockNormalMoveProcessing : 1;
    DWORD m_bCommandDone : 1;
    DWORD m_bContinueToExecuteCommands : 1;
    DWORD m_bUsingRootMotion : 1;
    DWORD m_bSetAnimStartFrame : 1;
    BYTE m_eCurrentTransitionType;  // eTransitionCategory
    INT m_pGoalID;
    AEPawn *m_pObject;
    FVector m_vVector1;
    FVector m_vVector2;
    FVector m_vVector3;
    INT m_iInt1;
    INT m_iInt2;
    INT m_iInt3;
    INT m_iInt4;
    INT m_iInt5;
    INT m_iInt6;
    INT m_iInt7;
    FLOAT m_fFloat1;
    FLOAT m_fFloat2;
    FLOAT m_fFloat3;
    FLOAT m_fFloat4;
    FLOAT m_fFloat5;
    FLOAT m_fFloat6;
    FName m_Name1;
    DWORD m_bBool1 : 1;
    DWORD m_bBool2 : 1;
    DWORD m_bBool3 : 1;
    DWORD m_bBool4 : 1;
};

// Echelon.ETransitionController: 0x7c bytes
class UETransitionController : public UObject {
public:
    FVector m_vOldDestination;
    BYTE m_eLastTestOrigin;  // eTestOrigin
    TArrayNoInit<FTransitionCommand> m_CommandStack;
    DWORD m_bSetPhysics : 1;
    DWORD m_bInitialized : 1;
    INT m_ePhysics;
    AEAIController *m_pOwner;
    FVector m_vRootBonePosition;
    INT m_iTransitionID;
    DWORD m_bNoTransition : 1;
    DWORD m_bChangedCurrentGoalToTransition : 1;
    FName m_bOldGoalID;
    DWORD m_bCurrentTransitionCanBeInterupted : 1;
    INT m_iOldGoalPriority;
    BYTE m_eLastTransitionType;  // eTransitionCategory
    INT m_iLastCommandEndTimeStamp;
    DWORD m_bDelayUntilNextTestTransitions : 1;
    DWORD m_bCurrentlyPerformingTransition : 1;
    DWORD m_bCurrentlyHaveADummyCylinder : 1;

    DECLARE_LAZY_CLASS_IN(UETransitionController, L"Echelon")

    virtual ~UETransitionController() { ConditionalDestroy(); }

    UETransitionController(ULevel *L);
    UETransitionController();
    void TestWhichFootIsOnFloor(UBOOL &bLeftFoot, UBOOL &bRightFoot, AEPawn *EPawn,
        MoveFlags eCurrentMoveFlag);
    UBOOL PlayAnimation(FTransitionCommand &sCurrentCommand, AEPawn *EPawn,
        const FVector &Direction, MoveFlags eCurrentMoveFlag);
    void PlayFastLookAtAnim(FTransitionCommand &sCurrentCommand, AEPawn *EPawn,
        const FVector &Direction);
    void MaintainLookAt(AEPawn *EPawn, const FVector &Direction);
    void TeleportCylinder(AEPawn *EPawn, const FVector &vDirection, FVector &vOffset,
        FVector &vVelocity, MoveFlags eCurrentMoveFlag, UBOOL bNoTest, UBOOL bOffsetIsAPosition);
    void RotateCylinder(FTransitionCommand &sCommand, AEPawn *EPawn);
    void PerformCommandAction(FTransitionCommand &sCurrentCommand, AEPawn *EPawn,
        const FVector &vDirection, MoveFlags eCurrentMoveFlag);
    void TestCommandEndCondition(FTransitionCommand &sCurrentCommand, AEPawn *EPawn,
        const FVector &vDirection, MoveFlags eCurrentMoveFlag);
    void PerformCommandCleanup(FTransitionCommand &sCurrentCommand, AEPawn *EPawn,
        MoveFlags eCurrentMoveFlag);
    void PerformNormalStop(FTransitionCommand &sCommand, AEPawn *EPawn, const FVector &vDirection);
    void PerformSlideToCommand(FTransitionCommand &sCurrentCommand, AEPawn *EPawn);
    UBOOL PlayStopAnimation(FTransitionCommand &sCurrentCommand, AEPawn *EPawn,
        const FVector &Direction);
    UBOOL SynchWithObject(FTransitionCommand &sCurrentCommand, const FVector &vDirection,
        MoveFlags eCurrentMoveFlag);
    void PerformSetCollisionCommand(FTransitionCommand &sCurrentCommand, AEPawn *EPawn);
    void PushWaitCommand(eCommandAction eAction, eCommandEndCondition eEndCondition, FLOAT fTime,
        UBOOL bFinishCurrentCycle = 0);
    void PushEmptyCommand();
    void PushSetTweenCommand(FLOAT fTween, eCommandEndCondition eEndCondition = eecNone);
    void PushAnimationCommand(const FVector &StartDirection, eCommandAnimType eAnim,
        FLOAT fEndPosition = 1.0f, FLOAT fNextAnimStartFrame = 0.0f, FLOAT fTween = 0.15f,
        FLOAT fAnimRate = 1.0f);
    void PushTeleportCommand(FVector &vOffset, FVector &vVelocity, UBOOL bNoTest = 0,
        UBOOL bOffsetIsAPosition = 0);
    void PushOverlayAnimCommand(FName &AnimName, FLOAT fAnimGroundSpeed, FLOAT fStartRatio,
        FLOAT fTargetRatio, FLOAT fRatioSpeed, FLOAT fChannelZeroPos, UBOOL bStopAtTargetRatio = 1);
    void PushMaintainLookAtCommand(FLOAT fTime, UBOOL bBlockNormalProcessing = 0);
    void PushRotateCommand(FVector &vFinalDirection, FVector &vOriginalDirection,
        FLOAT fRotationTime = 0.0f);
    void PushNormalStopCommand(FLOAT fAlphaAccel, FLOAT fTime, FVector vGoalPos,
        FLOAT fAnimStopDist, FLOAT fSmallStepAnimSpeed, UBOOL bResetAnimChannel = 1);
    void PushSlideToCommand(FVector vDest, FLOAT fTime);
    void PushCallback(AEAIPawn *EPawn, TransitionCallback pActionCallback, unsigned int iActionValue1,
        unsigned int iActionValue2, TransitionCallback pEndConditionCallback, unsigned int iEndValue1,
        unsigned int iEndValue2);
    void PushSynchCommand(AEAIPawn *pOther, INT iID = 0);
    void PushReserveCylinderCommand(const FVector &vPosition, UBOOL bReserve);
    void PushSetCollisionCommand(UBOOL bCollide, FLOAT fCollisionRadius, FLOAT fCollisionHeight);
    UBOOL PerformTransitions(const FVector &Direction, MoveFlags eCurrentMoveFlag);
    UBOOL TestForTransition(eTestOrigin eOrigin, const FVector &Destination,
        const FVector &Direction, MoveFlags eCurrentMoveFlag, const FVector &vDistToGoal,
        UBOOL bNeedToStopAtGoal, FLOAT fTargetMovementRatio, UBOOL bGoingFurniture = 0);
    UBOOL IsInTransition();
    void ClearTransitions(AEPawn *EPawn);
    UBOOL NeedToPauseBrain();
    void IncrementTransitionCounter();
};

#endif // CAMPAIGN_GAME_AI_TRANSITION_CONTROLLER_H
