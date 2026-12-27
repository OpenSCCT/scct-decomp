// base_soldier.h -- ABaseSoldier
#ifndef CAMPAIGN_GAME_AI_BASE_SOLDIER_H
#define CAMPAIGN_GAME_AI_BASE_SOLDIER_H

#include "base_civilian.h"
#include "ai_event_names.h"

class AActor;
class ABaseSoldier;
class AEBaseDoor;
class AEInfoPoint;
class UENavMesh;

// EchelonAI.BaseSoldier.SCorner: 0x98 bytes
struct FSCorner {
    INT IdxA;
    INT IdxB;
    INT Norm;
    INT TriangleIdx;
    INT BorderInfo;
    INT PeekDir;
    INT AttachedNode;
    INT iChokeID;
    INT FocusIdx;
    INT DynEventIdx;
    FVector RealNorm;
    FVector FinalLoc;
    FVector BTWNormal;
    FVector vNorm;
    FLOAT CornerDist;
    FLOAT BTWCornerDist;
    FLOAT fRatio;
    FLOAT DistOnPath;
    FLOAT DistFromPath;
    FLOAT DistFromNPC;
    FLOAT CWDist;
    FLOAT WDistFromEnemy;
    DWORD bDynEvent : 1;
    DWORD bPeekUp : 1;
    DWORD bBTW : 1;
    DWORD bChokePath : 1;
    DWORD bChokeAdvantage : 1;
    DWORD bNoFinal : 1;
    DWORD bDirectLine : 1;
    AEBaseDoor *Door;
    TArray<INT> AvoidTri;
    TArray<INT> Path;
};

// EchelonAI.BaseSoldier.SPollWorkDataCorner: 0x28 bytes
struct FSPollWorkDataCorner {
    FVector Vect;
    FVector Normal;
    FVector Focus;
    INT dir;
};

// EchelonAI.BaseSoldier.sCurDynEvent: 0x20 bytes
struct FsCurDynEvent {
    INT DynEventIdx;
    FVector Location;
    FVector Focus;
    FName Anim;
};

// EchelonAI.BaseSoldier.SPeekMem: 0x14 bytes
struct FSPeekMem {
    INT CornerIdx;
    FLOAT CDist;
    FVector EnemyLoc;
};

// EchelonAI.BaseSoldier.sAPoint: 0x14 bytes
struct FsAPoint {
    INT TriangleIdx;
    FVector Loc;
    FLOAT fDist;
};

// EchelonAI.BaseSoldier.sPollAttackPoint: 0x20 bytes
struct FsPollAttackPoint {
    INT CurrentIndex;
    INT CurrentStep;
    TArray<INT> ResultPath;
    TArray<FsAPoint> Points;
};

// EchelonAI.BaseSoldier.SPollFindCorner: 0x60 bytes
struct FSPollFindCorner {
    INT SrcIdx;
    TArray<FVector> BasePath;
    TArray<FSCorner> Corners;
    TArray<FSCorner> SortedCorners;
    INT CurrentIndex;
    INT CurrentStep;
    DWORD bAdvance : 1;
    FLOAT WDistFromEnemy;
    UENavMesh *Nav;
    FName SubNav;
    DWORD bSubNavChanged : 1;
    AActor *Target;
    AActor *RetreatHelper;
    FVector TargetLoc;
    INT TargetIdx;
    INT TargetChokeZone;
};

// EchelonAI.BaseSoldier: 0xec8 bytes
class ABaseSoldier : public ABaseCivilian {
public:
    FSPollFindCorner PollFindCorner;
    FSPollWorkDataCorner PollWorkDataCorner;
    FVector ChokeAttackLoc;
    FsPollAttackPoint PollAttackPoint;
    FEAIEvent TmpEvent;
    FsCurDynEvent CurDynEvent;
    DWORD bPeekCover : 1;
    DWORD bNeedToFire : 1;
    DWORD bNeedPeekCover : 1;
    DWORD bNeedSprayFire : 1;
    DWORD bFireRelocate : 1;
    DWORD bFastApproach : 1;
    DWORD bNeedFireRelocate : 1;
    DWORD bCheckingCover : 1;
    DWORD bPrepareToPeek : 1;
    DWORD bReadyToAdvance : 1;
    DWORD bChargeRelocate : 1;
    DWORD bGunInGeometry : 1;
    DWORD bMoveAndShoot : 1;
    DWORD bFaceBack : 1;
    DWORD bUseBestLimit : 1;
    DWORD bCoverMode : 1;
    DWORD bFirstLook : 1;
    DWORD bShotMissed : 1;
    DWORD bIsRight : 1;
    DWORD bShotWasBlocked : 1;
    DWORD bBackShoot : 1;
    DWORD bNoPeekOut : 1;
    DWORD bAvoidFinal : 1;
    DWORD bUseMachinery : 1;
    DWORD bNoStand : 1;
    DWORD bNoCrouch : 1;
    DWORD bNoCoverAvailable : 1;
    DWORD bLookAfter : 1;
    DWORD bCanRun : 1;
    DWORD bAvoidCurrent : 1;
    DWORD bAdvance : 1;
    DWORD bCoopRejection : 1;
    DWORD bPeekFocusFailed : 1;
    DWORD bPeekFocusSecondTry : 1;
    DWORD bTmpPeekUp : 1;
    DWORD bLastEventEnemy : 1;
    DWORD bGoalWaitBark : 1;
    DWORD bSecondBranchAfterReachedSearch : 1;
    DWORD bWaitDontCheckDistance : 1;
    DWORD bGoLeft : 1;
    DWORD bInSearchTeam : 1;
    DWORD bPendingFindValidFlarePoint : 1;
    DWORD bThrowFailed : 1;
    DWORD bShouldResetGoals : 1;
    DWORD bSplitting : 1;
    DWORD bEnemyHit : 1;
    DWORD bTryToAdvance : 1;
    DWORD ForcedToAdvance : 1;
    DWORD bFirstTimeChokeDoor : 1;
    DWORD bWaitGrenadeThrower : 1;
    DWORD bChoke : 1;
    DWORD bPeekInFast : 1;
    DWORD bBoneSeenFire : 1;
    DWORD bFromPeek : 1;
    DWORD bWasAttacked : 1;
    DWORD bSprayFire : 1;
    DWORD bFromFastCover : 1;
    DWORD bAttackPoint : 1;
    DWORD bAlreadyDive : 1;
    DWORD bSwitchBrainRequested : 1;
    DWORD bLastTooCloseToAim : 1;
    DWORD bCheckingNearestAttackCorner : 1;
    FLOAT TimeBeginWait;
    FLOAT LastTimedFocus;
    FLOAT FaceToFaceTimer;
    FLOAT DelayBeforeFaceToFace;
    FLOAT LostEnemyTime;
    FLOAT TimedShoot;
    FLOAT DelaySinceRelocate;
    FLOAT TimedMove;
    FLOAT fStateBeginTime;
    FLOAT PeekLookAt;
    FLOAT PeekTime;
    FLOAT LookUpTime;
    FLOAT LastShotMissed;
    FLOAT LastStepBack;
    FLOAT LastTimeBlocked;
    FLOAT TimeBeforeShoot;
    FLOAT LastLookAtTime;
    FLOAT LastTimeCoverFound;
    FLOAT WaitPartnerTimer;
    FLOAT DistanceToPartner;
    FLOAT LastTimeTooCloseToAim;
    FLOAT NextTimeA;
    FLOAT TimeInTargetView;
    FLOAT CurrentIdx;
    FLOAT TimeBeforeNxtShootOneHanded;
    FLOAT LastTimeChokePressure;
    FLOAT TimeSinceTeamNotInDanger;
    FLOAT ChargeRelocateFailedTime;
    FLOAT fTimeSinceAttack;
    INT LastDir;
    INT CriticalCorner;
    FVector LastCornerLoc;
    FVector CurrentDefendLookDir;
    FVector TempVectA;
    BYTE PeekMoveFlag;  // MoveFlags
    FSCorner PeekCorner;
    FSCorner TempCorner;
    TArrayNoInit<FVector> InvalidCorners;
    TArrayNoInit<FSPeekMem> PeekMemory;
    FVector PrimarySearchLocation;
    FVector SplitCorner;
    FVector MeetingPoint;
    TArrayNoInit<INT> SplitContour;
    INT iSplitContourIndexBegin;
    INT iSplitContourIndexEnd;
    INT iCorner1BorderIndex;
    INT iCorner2BorderIndex;
    INT MeetingBorderFirstIndex;
    TArrayNoInit<FVector> IntermediatePointList;
    TArrayNoInit<FVector> PartnerIntermediatePointList;
    FVector vCornerLeft;
    FVector vCornerRight;
    FVector vHandSignalFocus;
    INT indexLastExtContourFound;
    INT prevStep;
    AActor *PeekHelper;
    TArrayNoInit<FVector> ContourPoints;
    TArrayNoInit<INT> StrategyPath;
    ABaseSoldier *PP;
    INT iResult;
    FVector StandStillFocus;
    AEInfoPoint *FlareInfoPoint;
    AActor *CurrentTimedShootActor;
    FLOAT SplitDistance;
    INT iNbSearchEvent;
    FLOAT NextValidUseBarkSneaky;
    FLOAT NextValidUseBarkContinueSearch;
    FLOAT NextValidSingleBark;
    FLOAT NextValidStepsBark;

    virtual ~ABaseSoldier() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x551f0
    virtual void VirtualSlot167();  // 167: 0x494c0
    virtual UBOOL VirtualSlot168();  // 168: 0x430a0
    virtual void ResetPattern();  // 169: 0x44300
    virtual void StopPolling();  // 170: 0x43040
    virtual UBOOL CheckConeOfVision(FVector &Point, INT EnemyIndex);  // 172: 0x443e0
    virtual void VirtualSlot174();  // 174: 0x53b50
    virtual void CheckForDrawGun(UBOOL bArgument);  // 175: 0x48c40
    virtual void VirtualSlot176();  // 176: 0x4ba30

    void execSetCoverFireMode(FFrame &Stack, void *const Result);
    void execPrepareTeamForCoverFire(FFrame &Stack, void *const Result);
    void execRelocateOnCorner(FFrame &Stack, void *const Result);
    void execComputePeekingFocus(FFrame &Stack, void *const Result);
    void execSetPeekingMemory(FFrame &Stack, void *const Result);
    void execFindCloseMove(FFrame &Stack, void *const Result);
    void execCheckForProneDive(FFrame &Stack, void *const Result);
    void execCurrentCornerIsValid(FFrame &Stack, void *const Result);
    void execLocationIsOkForProne(FFrame &Stack, void *const Result);
    void execDetectCorners(FFrame &Stack, void *const Result);
    void execCheckBestDefendLookDir(FFrame &Stack, void *const Result);
    void execCheckSpaceForSpray(FFrame &Stack, void *const Result);
    void execGetRollLocation(FFrame &Stack, void *const Result);
    void execIsTeamInDanger(FFrame &Stack, void *const Result);
    void execCanNPCShoot(FFrame &Stack, void *const Result);
    void execRequestFinalApproach(FFrame &Stack, void *const Result);
    void execSetFinalApproachPath(FFrame &Stack, void *const Result);
    void execShootMoveTo(FFrame &Stack, void *const Result);
    void execFindFinalFocus(FFrame &Stack, void *const Result);
    void execCheckForMachineryAround(FFrame &Stack, void *const Result);
    void execShouldIBeFiring(FFrame &Stack, void *const Result);
    void execClosestDistanceFromLocation(FFrame &Stack, void *const Result);
    void execCanHandleChokeDoor(FFrame &Stack, void *const Result);
    void execShouldIThrowFragGrenade(FFrame &Stack, void *const Result);
    void execGetRelocatePos(FFrame &Stack, void *const Result);
    void execComputeFocus(FFrame &Stack, void *const Result);
    void execGetAttackPoint(FFrame &Stack, void *const Result);
    void execComputePortalFocus(FFrame &Stack, void *const Result);
    void execShouldForceFire(FFrame &Stack, void *const Result);
    void execSwitchWithOtherEnemy(FFrame &Stack, void *const Result);
    void execDetectSplit(FFrame &Stack, void *const Result);
    void execSetCorners(FFrame &Stack, void *const Result);
    void execArePawnsCloseEnough(FFrame &Stack, void *const Result);
    void execFindGoToFlarePoint(FFrame &Stack, void *const Result);
    void execFindValidFlarePoint(FFrame &Stack, void *const Result);
    void execWhatKindOfProbe(FFrame &Stack, void *const Result);
    void execIsThereContourBetweenPoints(FFrame &Stack, void *const Result);
    void execFindClosestContourPoint(FFrame &Stack, void *const Result);
    void execGetFinalApproachDiffDist(FFrame &Stack, void *const Result);
    void execCornerCanSeePoint(FFrame &Stack, void *const Result);
    void execCheckIfTeamIsInAttack(FFrame &Stack, void *const Result);
    void execShouldWeGoForOtherEnemy(FFrame &Stack, void *const Result);
    void execSetTimedShoot(FFrame &Stack, void *const Result);
    void execTooCloseToAim(FFrame &Stack, void *const Result);
    void execCheckNearestAttackCorner(FFrame &Stack, void *const Result);
    void execShouldNPCAdvance(FFrame &Stack, void *const Result);
    void execWaitPartner(FFrame &Stack, void *const Result);
    void execCheckNPCIsInLineOfFire(FFrame &Stack, void *const Result);
    void execGunIsInGeometry(FFrame &Stack, void *const Result);
    void execIsTeamReadyForCoverFire(FFrame &Stack, void *const Result);
    void execIsTeamInAttackMode(FFrame &Stack, void *const Result);
    void execTestPeekingLocation(FFrame &Stack, void *const Result);
    void execAmIBestNPCToAdvance(FFrame &Stack, void *const Result);
    void execTeamIsAlreadyFighting(FFrame &Stack, void *const Result);
    void execTeamSeeEnemy(FFrame &Stack, void *const Result);
    void execCheckFurthestMemberDist(FFrame &Stack, void *const Result);
    void execCanHitEnemyStand(FFrame &Stack, void *const Result);
    void execStopFinalApproach(FFrame &Stack, void *const Result);
    void execUpdateFinalApproachPath(FFrame &Stack, void *const Result);
    void execCheckIfLeaderShouldTalk(FFrame &Stack, void *const Result);
    void execCanIDoFinalApproach(FFrame &Stack, void *const Result);
    void execCheckForRadioCall(FFrame &Stack, void *const Result);
    void execCheckTeamTimeTargetView(FFrame &Stack, void *const Result);
    void execPathGoingThroughtLadder(FFrame &Stack, void *const Result);
    void execSetPartner(FFrame &Stack, void *const Result);
    void execMergeAttackingGroups(FFrame &Stack, void *const Result);
    void execIsTeamReadyForFinalApproach(FFrame &Stack, void *const Result);
    void execUnLockDoor(FFrame &Stack, void *const Result);
    void execGetChokeAttackPoint(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x453c0
    UBOOL CanIDoFinalApproach(AEAIController *Controller, FLOAT &DiffDist);
    // 0x46150
    UBOOL CurrentCornerIsValid(UENavMesh *NavMesh, FSCorner &Corner, const FVector &TargetLoc);
    // 0x49220
    UBOOL ShouldForceFire(FVector StartLoc);
    // 0x4a300
    UBOOL ComputeFocus(FVector DestLoc, FVector &NewFocus);
    // 0x4a7f0
    INT FindPeekingFocus(UENavMesh *NavMesh, FName SubNavMesh, FSCorner &Corner, const FVector
        &TargetLoc, FVector &CornerFocus, INT &iUnknown7, UBOOL bPeekUp, INT iUnknown8, UBOOL
        bCrouch, INT iUnknown10);
    // 0x4b730
    UBOOL CheckNPCIsInLineOfFire(UBOOL bCheckCorner, APawn *_Enemy);
    // 0x4c5d0
    UBOOL ComputePortalFocus(FVector DestLoc, FVector &NewFocus);
    // 0x4c780
    void DetectCorners(const FVector &SearchLoc, const FVector &SearchFoc, FVector
        &NearestCornerLoc, INT &dir, FVector &lookDir, FLOAT &ReachDist);
    // 0x4d4b0
    UBOOL IsThereContourBetweenPoints(FVector loc1, FVector loc2, INT &Index, UBOOL &bUnknown,
        INT iUnknown);
    // 0x4dfb0
    UBOOL DetectSplit(FVector SearchLoc, FVector &Corner1, FVector &Corner2, FVector
        &MeetingPointEnd);
    // 0x4f2d0
    UBOOL SetCorners(FVector Destination, FVector Corner1, FVector Corner2);
    // 0x52fe0
    void FindFinalApproachPath(INT &bUnknown, INT &bRight, INT iUnknown, UBOOL bLeader);
    // 0x53c00
    INT FindValidFlarePoint(FVector SearchLocation, FVector &FlarePoint);

    // Events that the scripts define.
    void eventLookForPlayer()
    {
        ProcessEvent(FindFunctionChecked(ECHELONAI_LookForPlayer), 0);
    }

    // Methods that retail has only inside its script natives, whose names they carry.
    UBOOL SetFinalApproachPath(UBOOL bLeader);;
    UBOOL ArePawnsCloseEnough(const FVector &loc1, const FVector &loc2);

    DECLARE_LAZY_CLASS_IN(ABaseSoldier, L"EchelonAI")
};

#endif // CAMPAIGN_GAME_AI_BASE_SOLDIER_H
