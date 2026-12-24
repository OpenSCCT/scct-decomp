// base_civilian.h -- ABaseCivilian
#ifndef CAMPAIGN_GAME_AI_BASE_CIVILIAN_H
#define CAMPAIGN_GAME_AI_BASE_CIVILIAN_H

#include "base_pattern.h"
#include "ai_event_names.h"

class AActor;
class AEAIVolume;
class AEGameplayObject;
class AEInfoPoint;
class AEPawn;

enum eMalfunctionAction {
    MA_DONOTHING,
    MA_FIXONLY,
    MA_SEARCHONLY,
    MA_FIXANDSEARCH,
    MA_NONE,
};

// EchelonAI.BaseCivilian.SCoverLimit: 0x50 bytes
struct FSCoverLimit {
    INT StartIdx;
    INT SideIdx;
    INT NormIdx;
    INT DestIdx;
    FVector CoverStart;
    FVector CoverDir;
    FVector CoverNorm;
    FVector EndDest;
    FLOAT fDist;
    FLOAT xt;
    FLOAT CWDist;
    DWORD bCrouched : 1;
    DWORD bPeekUp : 1;
};

// EchelonAI.BaseCivilian.SPollWorkData: 0x1c bytes
struct FSPollWorkData {
    FVector Vect;
    FVector dir;
    AEInfoPoint *infopoint;
};

// EchelonAI.BaseCivilian.SPollLyingBody: 0x18 bytes
struct FSPollLyingBody {
    TArray<FVector> TestLocs;
    INT CurrentCheck;
    AEPawn *body;
    INT CurrentStep;
};

// EchelonAI.BaseCivilian.SPollGetSearchPoint: 0x1c bytes
struct FSPollGetSearchPoint {
    FVector SearchLocation;
    FVector Normal;
    AActor *Instigator;
};

// EchelonAI.BaseCivilian.SPollFindCover: 0x98 bytes
struct FSPollFindCover {
    AActor *Target;
    FVector TargetLoc;
    TArray<FSCoverLimit> Limits;
    INT CurrentIndex;
    INT CurrentStep;
    FLOAT LimitBestDist;
    FVector EndDest;
    FLOAT Bestxt;
    FSCoverLimit BestLimit;
    DWORD bAvoidCurrent : 1;
    DWORD bAvoidBehindEnemy : 1;
    DWORD bAvoidCrossingPlayerLoc : 1;
    DWORD bFarthestFromEnemy : 1;
    FLOAT fMinNearestHidingFriend;
    FLOAT fMaxWalkDist;
    FLOAT fMaxDistRatio;
};

// EchelonAI.BaseCivilian.SPollFindPath: 0x30 bytes
struct FSPollFindPath {
    INT SrcIdx;
    INT DestIdx;
    TArray<INT> CoverIdx;
    TArray<INT> PathIdx;
    TArray<INT> Edges;
    INT CurrentStep;
};

// EchelonAI.BaseCivilian.SSegment: 0xc bytes
struct FSSegment {
    INT iIdx[2];
    FLOAT fDist;
};

// EchelonAI.BaseCivilian: 0xa94 bytes
class ABaseCivilian : public ABasePattern {
public:
    INT BackupStep;
    INT CurrentIdx;
    INT SearchPointZone;
    INT iCurrentMember;
    INT BestLimit;
    FLOAT WaitModeBeginTime;
    FLOAT LastSearchWait;
    FLOAT fTimeBeginState;
    FLOAT LockTimeFocus;
    FLOAT fSearchTeam_TooCloseDist;
    FLOAT fSearchTeam_SlowDownDist;
    FLOAT fSearchTeam_FollowLeaderSpeed;
    FLOAT fGenericPerStateTimer;
    FLOAT fCivilianHideStartTime;
    FLOAT m_f180DegreeTurnTimer;
    FLOAT LastBackShoot;
    FLOAT EndSearchTime;
    FLOAT FollowTime;
    FLOAT LastTimeMoving;
    FLOAT TmpFloat;
    DWORD bLookAtEnemy : 1;
    DWORD bStateNotify : 1;
    DWORD bFastCover : 1;
    DWORD bFollowSearch : 1;
    DWORD bJogSearch : 1;
    DWORD bTookDamage : 1;
    DWORD bCrouchSearch : 1;
    DWORD bShouldHandleOtherEnemy : 1;
    DWORD bPointSeen : 1;
    DWORD bNeedReload : 1;
    DWORD bInfiniteSearch : 1;
    DWORD bCheckedForLightVolume : 1;
    DWORD bWasAlreadyInAttack : 1;
    DWORD bTmpBool : 1;
    DWORD bAllowNotifyAction : 1;
    DWORD bWallMineShoot : 1;
    DWORD bONMEndSearch : 1;
    FVector EnemyUsedForLimit;
    AActor *FollowTarget;
    FVector m_vLeaderSearchDest;
    AActor *TmpActor;
    AEAIVolume *SpecialSearchVolume;
    DWORD bSpecialSearch : 1;
    FName SpecialSearchAnimation;
    AActor *CurrentEnemy;
    INT SearchSwitchCount;
    INT SearchEventCount;
    FLOAT LastReactEventTime;
    DWORD bSearchLockEnemy : 1;
    FRotator TmpRotator;
    FVector TmpVectDest;
    FVector TempEventLocation;
    FVector LightSwitchLocation;
    FRotator LightSwitchRotation;
    AEGameplayObject *LightSwitch;
    INT CurrentOwnerID;
    AEGameplayObject *TriggerObject;
    DWORD bFollowBackward : 1;
    FLOAT NextSwitchDirection;
    FLOAT MinBackwardStop;
    DWORD bWaitFocus : 1;
    DWORD bShouldLitFlare : 1;
    FVector FlareLocation;
    DWORD bPendingFindValidFlarePoint : 1;
    DWORD bThrowFailed : 1;
    FLOAT FlareFlyingTime;
    DWORD bUseFlareOnce : 1;
    FVector vSUFPawnLocation;
    FVector vSUFDestination;
    TArrayNoInit<INT> aPathIndex;
    TArrayNoInit<FVector> aPathVect;
    TArrayNoInit<INT> Path;
    TArrayNoInit<FVector> PathVect;
    FLOAT fDistanceToDest;
    INT iDarkSpot;
    INT iLitSpot;
    FLOAT fLastCheckDistance;
    FLOAT fLastTurnOnFlashlightTime;
    FLOAT bFlashlightTimer;
    INT PatrolIndex;
    INT PatrolNode;
    DWORD PatrolReverse : 1;
    INT PatrolSplinePointIndex;
    INT PatrolSubpath;
    INT SearchRicochetNb;
    DWORD bJumping : 1;
    AEInfoPoint *SecondBranchSearchPoint;
    AEInfoPoint *SecondBranchFocusPoint;
    TArrayNoInit<AActor *> SeenActors;
    TArrayNoInit<FVector> DebugExitDoor;
    FSPollFindCover PollFindCover;
    FSPollFindPath PollFindPath;
    FSPollGetSearchPoint PollGetSearchPoint;
    FSPollLyingBody PollLyingBody;
    FSPollWorkData PollWorkData;
    FLOAT afMalfunctionMemory[5];
    DWORD bSSFPostSearchSent : 1;

    virtual ~ABaseCivilian() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x3bc20
    virtual void VirtualSlot167();  // 167: 0x2cb10
    virtual void ResetPattern();  // 169: 0x32da0
    virtual void StopPolling();  // 170: 0x2cb60
    virtual BYTE GetOpenDoorType(INT iOutroZone);  // 171: 0x32d60
    virtual void VirtualSlot176();  // 176: 0x35810

    // New virtual functions, with their slots.
    virtual void VirtualSlot177(INT);  // 177: 0x40f50

    void execIsUsingDoor(FFrame &Stack, void *const Result);
    void execFindExitDoorLocation(FFrame &Stack, void *const Result);
    void execGetLeaderOffsetLocation(FFrame &Stack, void *const Result);
    void execFindExitDoorPoint(FFrame &Stack, void *const Result);
    void execExitDoorRadius(FFrame &Stack, void *const Result);
    void execShouldUseTeamDoorOpening(FFrame &Stack, void *const Result);
    void execInDoorRadius(FFrame &Stack, void *const Result);
    void execCanAimLocation(FFrame &Stack, void *const Result);
    void execIsInChangedActorList(FFrame &Stack, void *const Result);
    void execTeamAlreadySearchingLoc(FFrame &Stack, void *const Result);
    void execAddToMoveLocations(FFrame &Stack, void *const Result);
    void execFindFlarePoint(FFrame &Stack, void *const Result);
    void execGetFocusInfo(FFrame &Stack, void *const Result);
    void execGetTOAnim(FFrame &Stack, void *const Result);
    void execGetTORotationFocus(FFrame &Stack, void *const Result);
    void execShouldUseFlashLight(FFrame &Stack, void *const Result);
    void execGetTOLocation(FFrame &Stack, void *const Result);
    void execReviveNPC(FFrame &Stack, void *const Result);
    void execSameNPCPortalZone(FFrame &Stack, void *const Result);
    void execContinueAfterSpecialSearch(FFrame &Stack, void *const Result);
    void execGetPlayerVisiblePoint(FFrame &Stack, void *const Result);
    void execIsPointInZone(FFrame &Stack, void *const Result);
    void execFindLocation(FFrame &Stack, void *const Result);
    void execShouldIKick(FFrame &Stack, void *const Result);
    void execFindBackDest(FFrame &Stack, void *const Result);
    void execCheckThreat(FFrame &Stack, void *const Result);
    void execHandSignal(FFrame &Stack, void *const Result);
    void execFindExitLadderPoint(FFrame &Stack, void *const Result);
    void execDoEnemyLocationDeduction(FFrame &Stack, void *const Result);
    void execUpdateGoalLocation(FFrame &Stack, void *const Result);
    void execCheckForGrenadeDive(FFrame &Stack, void *const Result);
    void execBroadcastEventToGroup(FFrame &Stack, void *const Result);
    void execCheckIfInSameTeamChokeZone(FFrame &Stack, void *const Result);
    void execFindPointOnPath(FFrame &Stack, void *const Result);
    void execCheckAlarmSwitch(FFrame &Stack, void *const Result);
    void execCheckIfTeamIsResponsive(FFrame &Stack, void *const Result);
    void execSeenTarget(FFrame &Stack, void *const Result);
    void execNPCSeePoint(FFrame &Stack, void *const Result);
    void execFindFollowerFocusPoint(FFrame &Stack, void *const Result);
    void execIsBodyPokable(FFrame &Stack, void *const Result);
    void execComputeSearchFocus(FFrame &Stack, void *const Result);
    void execAddToChangedActors(FFrame &Stack, void *const Result);
    void execPointIsBehindNPC(FFrame &Stack, void *const Result);
    void execIsInPawnZone(FFrame &Stack, void *const Result);
    void execCanLitFlare(FFrame &Stack, void *const Result);
    void execShouldSwitchChromatic(FFrame &Stack, void *const Result);
    void execFindArmedNPCToHelpAtLocation(FFrame &Stack, void *const Result);
    void execPointInLightSwitchVolume(FFrame &Stack, void *const Result);
    void execLocationIsOccupied(FFrame &Stack, void *const Result);
    void execShouldSwitchLight(FFrame &Stack, void *const Result);
    void execBothPointInFront(FFrame &Stack, void *const Result);
    void execFrontVectorFromOrientation(FFrame &Stack, void *const Result);
    void execIsRelatedSpecialSearch(FFrame &Stack, void *const Result);
    void execMinEnemiesDist(FFrame &Stack, void *const Result);
    void execHelp(FFrame &Stack, void *const Result);
    void execIsBarkInList(FFrame &Stack, void *const Result);
    void execIsNPCReachable(FFrame &Stack, void *const Result);
    void execUpdateSearchPoints(FFrame &Stack, void *const Result);
    void execCheckForSpecialSearch(FFrame &Stack, void *const Result);
    void execCheckForStayDive(FFrame &Stack, void *const Result);
    void execIsPointBetweenNPCAndEnemy(FFrame &Stack, void *const Result);
    void execCheckIfWayIsFree(FFrame &Stack, void *const Result);
    void execFindLocationForLyingBody(FFrame &Stack, void *const Result);
    void execIsActorInMyFOV(FFrame &Stack, void *const Result);
    void execCheckForDive(FFrame &Stack, void *const Result);
    void execUpdateSearch(FFrame &Stack, void *const Result);
    void execSetCoverLocation(FFrame &Stack, void *const Result);
    void execIsActorGoingInMyDirection(FFrame &Stack, void *const Result);
    void execSetTimedFocus(FFrame &Stack, void *const Result);
    void execCheckNPCIsInTarget(FFrame &Stack, void *const Result);
    void execGetSecondarySearchPoint(FFrame &Stack, void *const Result);
    void execGetPrimarySearchPoint(FFrame &Stack, void *const Result);
    void execFindCover(FFrame &Stack, void *const Result);
    void execCheckEnemyForAlarm(FFrame &Stack, void *const Result);
    void execIsPatternWaitingForGoal(FFrame &Stack, void *const Result);
    void execAmICloserToLeaderDestination(FFrame &Stack, void *const Result);
    void execShouldSwitchWithLeader(FFrame &Stack, void *const Result);
    void execNearGoToFurniture(FFrame &Stack, void *const Result);
    void execAreOrganicEventsNear(FFrame &Stack, void *const Result);
    void execIsAnyNPCFiring(FFrame &Stack, void *const Result);
    void execFlashlightNotifyAction(FFrame &Stack, void *const Result);
    void execReachedSearchSpotStressed(FFrame &Stack, void *const Result);
    void execReachedSearchLook(FFrame &Stack, void *const Result);
    void execCanHolsterFlashlight(FFrame &Stack, void *const Result);
    void execAddEventToMalfunctionMemory(FFrame &Stack, void *const Result);
    void execQueryMalfunctionMemory(FFrame &Stack, void *const Result);
    void execNeedToReload(FFrame &Stack, void *const Result);
    void execSetSearchAwareness(FFrame &Stack, void *const Result);
    void execShouldIlluminateSelf(FFrame &Stack, void *const Result);
    void execStopTeamAttack(FFrame &Stack, void *const Result);
    void execNPCLocationIsSafe(FFrame &Stack, void *const Result);
    void execNPCIsCrouched(FFrame &Stack, void *const Result);
    void execGetEnemyAccuracy(FFrame &Stack, void *const Result);
    void execEnemyFaceBackNPC(FFrame &Stack, void *const Result);
    void execNPCFaceBackEnemy(FFrame &Stack, void *const Result);
    void execNPCSeeEnemy(FFrame &Stack, void *const Result);
    void execCheckEnemyGunReloading(FFrame &Stack, void *const Result);
    void execCheckEnemyGunOut(FFrame &Stack, void *const Result);
    void execCheckCircularPatterns(FFrame &Stack, void *const Result);
    void execInitSecondarySearchState(FFrame &Stack, void *const Result);
    void execInitSearchState(FFrame &Stack, void *const Result);
    void execCheckEnemySeeMe(FFrame &Stack, void *const Result);
    void execCheckCoverInfos(FFrame &Stack, void *const Result);
    void execTooMuchDamaged(FFrame &Stack, void *const Result);
    void execAmIAloneInTeam(FFrame &Stack, void *const Result);
    void execWaitStateNotify(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x2cce0
    UBOOL CheckEnemyGunReloading(APawn *Enemy);
    // 0x2d6a0
    UBOOL IsInPawnZone(const FVector &Point);
    // 0x2f3e0
    UBOOL PathGoingThroughtLadder(TArrayNoInit<INT> &Path);
    // 0x2fcb0
    FLOAT MinEnemiesDist(INT &EnemyIdx, FVector Loc, UBOOL bUseLastKnown, UBOOL bUnknown);
    // 0x31370
    UBOOL IsActorGoingInMyDirection(AActor *Target, UBOOL bUnknown);
    // 0x33140
    INT FindFlarePoint(FVector SearchLocation, FVector &FlarePoint);
    // 0x33340
    UBOOL FindChromaticObj(const FVector &searchPoint, AEGameplayObject *&ChromaticObj);
    // 0x367b0
    UBOOL IsLocationReachable(FVector &Location, UBOOL bUnknown);
    // 0x388d0
    UBOOL IsBehindChromaticObj(AEGameplayObject *ChromaticObj);
    // 0x38a50
    UBOOL FindExitDoorPoint(AActor *pDoor, FVector vDoorMiddle, FVector &OutVector, INT &GoBack);
    // 0x39500
    UBOOL FindExitDoorLocation(AActor *pDoor, FVector vDoorMiddle, FVector vLocationSide, FVector
        &OutVector);
    // 0x3afc0
    UBOOL TeamAlreadySearchingLoc(const FVector &Loc);
    // 0x40120
    UBOOL FindArmedNPCToHelpAtLocation(AActor *&npc, const FVector &vTargetLocation);
    // 0x403e0
    UBOOL CheckAlarmSwitch(AActor *&Panel, FVector &PanelLoc, FLOAT MaxDist, UBOOL bInSameZone);
    // 0x41aa0
    UBOOL InDoorRadius(FVector TestLoc, AActor *&Door, FVector &Point, UBOOL bUnknown);

    // Events that the scripts define.
    BYTE eventGetOpenDoorType(INT iOutroZone)
    {
        struct {
            INT iOutroZone;
            BYTE ReturnValue;
        } Parms;
        Parms.iOutroZone = iOutroZone;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELONAI_GetOpenDoorType), &Parms);
        return Parms.ReturnValue;
    }

    // Methods that retail has only inside its script natives, whose names they carry.
    UBOOL IsUsingDoor(AActor *&pDoor, FVector &vDoorMiddle);;
    UBOOL ExitDoorRadius(FVector &Dest, INT &GoBack);;
    UBOOL ShouldSwitchChromatic(const FVector &searchPoint, AEGameplayObject *&ChromaticObj);
    UBOOL NPCIsCrouched();
    UBOOL CheckEnemyGunOut();

    DECLARE_LAZY_CLASS_IN(ABaseCivilian, L"EchelonAI")
};

#endif // CAMPAIGN_GAME_AI_BASE_CIVILIAN_H
