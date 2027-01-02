// ai_controller_move_views.h -- AEAIController with the methods that its own header lacks
// VIEW: a copy of AEAIController with more methods, to be joined with ai_controller.h. It takes the include guard of
// that header, so that a source reads one of the two.
#ifndef CAMPAIGN_GAME_AI_AI_CONTROLLER_H
#define CAMPAIGN_GAME_AI_AI_CONTROLLER_H

#include "../../math/bspline.h"
#include "../../actor/controllers.h"
#include "../../actor/actor.h"
#include "../event_names.h"

// VIEW: part of FBSpline, to be joined with math/bspline.h
struct FBSplineCurve : public FBSpline {
    void Init(INT Points, INT Degree, const TArray<FVector> &ControlPoints, INT Resolution);    // 0x400d80
    void GetPoint(INT Index, FVector &Point);                                                   // 0x400b40
};

class UClass;
class APawn;
class AActor;
class AEAIController;
class AEAIManager;
class AEAIPawn;
class AEBaseDoor;
class AEFurniture;
class AEGameplayObject;
class AEInfoPoint;
class AEInteractObject;
class AEPattern;
class AEPawn;
class AEPlayerController;
class AESRA;
class AEchelonGameInfo;
class UEGoalList;
class UENavMesh;
class UEPatrolInfo;
struct FSubPath;
class UEGoal;
class UESearchManager;
class UETransitionController;
class UMaterial;

enum ePatternState {
    PS_Door,
    PS_Ladder,
};

enum eFurnitureStep {
    FST_None,
    FST_TransIn,
    FST_TransOut,
    FST_On,
};

enum eFurnitureSide {
    FS_Front,
    FS_Right,
    FS_Left,
};

enum CoverAttackDir {
    CA_Off,
    CA_Left,
    CA_Right,
    CA_Up,
    CA_Waiting,
};

// Echelon.EAIController.EnemyInformation: 0x64 bytes
struct FEnemyInformation {
    AEPawn *EPawn;
    FVector LastKnownEnemyLocation;
    FLOAT LastKnownEnemyTime;
    FVector LastKnownEnemyDirection;
    FVector LastLocationEnemySeen;
    INT VisionLocation;
    INT iChokeZone;
    BYTE LastEnemyVisualEvent;  // AIEventType
    FLOAT LastTimeVisualEvent;
    FLOAT LastTimeChokeZoneChanged;
    DWORD bEnemySeen : 1;
    DWORD bSureSeen : 1;
    DWORD bEnemyBonesSeen : 1;
    DWORD bLineTrace : 1;
    FLOAT LastDamageTime[2];
    FLOAT LastShotMissedTime[2];
    FLOAT LastFootStepsTime;
    FVector LastHitLocTrace;
};

// Echelon.EAIController.PatrolPoint: 0x24 bytes
struct FPatrolPoint {
    UEPatrolInfo *pPatrolInfo;
    FVector vPointLocation;
    DWORD bReverse : 1;
    UEPatrolInfo *pPathPatrolInfo;
    INT iSubPathIndex;
    BYTE MoveFlag;  // MoveFlags
    BYTE WaitFlag;  // MoveFlags
    FLOAT fTargetRatio;
};

// Echelon.EAIController.FocusPoint: 0x10 bytes
struct FFocusPoint {
    AEInfoPoint *infopoint;
    DWORD bStillValidForPatrol : 1;
    DWORD bValidForNextFocus : 1;
    FLOAT fDistance;
    FLOAT fDot;
};

// Echelon.EAIController.Modifiers: 0x20 bytes
struct FModifiers {
    FLOAT LightingMod;
    FLOAT ExposureMod;
    FLOAT MouvMod;
    FLOAT FovMod;
    FLOAT Luminosity;
    FLOAT VisibilityFactor;
    BYTE EventType;  // AIEventType
    INT iActorPointer;
};

// Echelon.EAIController.bbox: 0x9c bytes
struct Fbbox {
    FVector aVect[8];
    FVector Start;
    FVector dir;
    FVector tangeant1;
    FVector tangeant2;
    FVector bestTangeant;
};

// Echelon.EAIController.SMirror: 0x38 bytes
struct FSMirror {
    AEGameplayObject *MirRef;
    FVector Source;
    INT EnemyIdx;
    FVector Viewer;
    FVector ProjPoint;
    FVector SeePoint;
};

// Echelon.EAIController.TangeantInfo: 0x14 bytes
struct FTangeantInfo {
    INT Result;
    AActor *AvoidActor;
    FVector tangeant;
};

// Echelon.EAIController: 0xb38 bytes
class AEAIController : public AAIController {
public:
    FLOAT CheckEnemyBones_PerfTimer;
    FLOAT ExecGoal_Anim_PerfTimer;
    FLOAT ExecGoal_Wait_PerfTimer;
    FLOAT ExecGoal_Patrol_PerfTimer;
    FLOAT ExecGoal_MoveTo_PerfTimer;
    FLOAT ExecGoal_Shoot_PerfTimer;
    FLOAT CheckIntersectionsFRED_PerfTimer;
    FLOAT CheckIntersectionsNAM_PerfTimer;
    FLOAT IntersectRayWithActorBox_PerfTimer;
    FLOAT CheckCollisions_PerfTimer;
    FLOAT AvoidIndirectMovingObjects_PerfTimer;
    FLOAT AvoidMovingObjects_PerfTimer;
    FLOAT SubGoal_NavigateTo_PerfTimer;
    FLOAT SetNewDestIfCurDestOccupied_PerfTimer;
    FLOAT ABaseSoldierDetectSplit_PerfTimer;
    FLOAT ABaseSoldierSetCorners_PerfTimer;
    FLOAT Controller_PerfTimer;
    FSMirror CurrentMirror;
    DWORD bCheckMirrorInProgress : 1;
    INT CurrMirrorIdx;
    INT iCurrentShadowLight;
    AEPawn *EPawn;
    AEchelonGameInfo *eGame;
    AEAIManager *AIManager;
    AEPattern *ExclusivePattern;
    AEPattern *Pattern;
    FEAIEvent AIEvent;
    FVector StrictFocus;
    UEGoalList *GoalList;
    FLOAT EnvironmentCheckTimer;
    TArrayNoInit<AEAIController *> aoCloseControllers;
    DWORD bPerifericViewEnable : 1;
    FLOAT TempFloat;
    DWORD TempBool : 1;
    DWORD m_bGoalUsesDummyActor : 1;
    TArrayNoInit<FEnemyInformation> EnemyInfo;
    INT iEnemy;
    INT iEnemyUpdateIndex;
    INT iOtherEnemy;
    FLOAT TimePlayerFirstSeen;
    FLOAT LastTimeAvoid;
    FLOAT LastFinalATime;
    DWORD bInTransition : 1;
    DWORD bNotResponsive : 1;
    DWORD bInFlashLightVolume : 1;
    DWORD bIsAboutToLostThePlayer : 1;
    DWORD bDecreaseSpeed : 1;
    DWORD bAimAt : 1;
    DWORD bNotifyAction : 1;
    DWORD bNoSlowDown : 1;
    UENavMesh *CurrentNavMesh;
    FName CurrentSubNavMesh;
    INT CurrentNavIndex;
    INT GoalNavIndex;
    INT BckpGoalNavIndex;
    DWORD bNeedNewPath : 1;
    FLOAT StopMovementTimer;
    TArrayNoInit<INT> TrianglesToDisable;
    FVector AdjustedDestination;
    FVector BckpAdjustedDestination;
    FVector PrevDestination;
    FVector PrevAverage;
    FVector NavMeshIntersect;
    AActor *LastAvoidObject;
    DWORD bLastIsLeft : 1;
    FLOAT ObstacleTimer;
    FLOAT BlendingRatio;
    FLOAT NPCFinalDist;
    TArrayNoInit<INT> ForcedPath;
    BYTE LastMoveFlag;  // MoveFlags
    AActor *FollowTargetVelocity;
    FVector LastAlternateDestination;
    FVector LastAvoidedDestination;
    INT HintTriangle;
    DWORD bSecondTry : 1;
    FLOAT LastEnemyChangedTime;
    FVector MovingDest;
    INT LastDeltaRot;
    DWORD m_bAuthorizeInstantPathFinding : 1;
    TArrayNoInit<AActor *> IgnoredActors;
    AEPlayerController *LinkedPlayer;
    TArrayNoInit<Fbbox> BoxList;
    FVector aVect[20];
    INT dir[30];
    FVector prevDir;
    INT iPrevDir;
    FRotator prevRotator;
    DWORD bUseModif : 1;
    TArrayNoInit<FVector> debugVectors;
    INT CurrentSpecialInfo;
    DWORD bFlashlight : 1;
    DWORD bLadderMode : 1;
    INT LockedTriangle[2];
    DWORD bSlidingDown : 1;
    DWORD bGoFast : 1;
    DWORD bShouldGoDown : 1;
    DWORD bDirectionDown : 1;
    FVector vLadderOutPoint;
    FVector vLadderOutDir;
    DWORD bOnLadder : 1;
    DWORD bBedMode : 1;
    DWORD bSleeping : 1;
    DWORD bGoingToBed : 1;
    DWORD bBedUseRight : 1;
    BYTE FurnitureStep;  // eFurnitureStep
    DWORD bChairMode : 1;
    DWORD bSitting : 1;
    BYTE FurnitureSide;  // eFurnitureSide
    FVector FurnitureGoToPoint;
    DWORD bRightFootStop : 1;
    DWORD bStopRightFoot : 1;
    INT iRotationSpeed;
    FLOAT fStartTweenTime;
    AEFurniture *CurrentFurniture;
    AEFurniture *GoToFurniture;
    DWORD bDoorMode : 1;
    INT DoorTriangle[2];
    INT DoorCloseTriangle[2];
    DWORD bWillUseDoor : 1;
    DWORD bUseDoorOpener : 1;
    DWORD bProcessDoor : 1;
    DWORD bShouldCloseDoor : 1;
    FLOAT CloseDoorTimer;
    FVector vDoorOpener;
    AEInteractObject *DoorInteract;
    AEBaseDoor *baseDoor;
    AEBaseDoor *CurrentZoneDoor;
    FVector CurrentDoorMiddle;
    FVector vDoorMiddle;
    FVector vCloseDoorMiddle;
    AEBaseDoor *DoorToBeClosed;
    DWORD bNeedCheckForDoor : 1;
    TArrayNoInit<INT> BackupPath;
    INT BackupGoalNavIndex;
    FVector vDoorSideLocation;
    INT iDestTriangleNeedingDoor;
    BYTE OpenDoorType;  // eOpenDoorType
    DWORD bDoorRelease : 1;
    DWORD bDoorReverse : 1;
    DWORD bDoorBlocked : 1;
    DWORD bDoorFollowerReady : 1;
    DWORD bDoorLeaderReady : 1;
    DWORD bDoorOpen : 1;
    DWORD bBlockedDoor : 1;
    INT iDoorEntryZone;
    INT iDoorOutroZone;
    AEBaseDoor *BlockedDoor;
    FLOAT BlockedDoorTime;
    DWORD bIsPathToDoor : 1;
    DWORD bJumpMode : 1;
    DWORD bWasJumpingLastFrame : 1;
    INT iJumpYawTarget;
    FLOAT fJumpHeight;
    FRotator RotJumpInit;
    FRotator RotTemp;
    FLOAT fJumpTurnEnd;
    DWORD bThrowingDone : 1;
    AEGameplayObject *prevHandItem;
    FName ThrowAnim;
    FVector vThrowVelocity;
    FVector Gravity;
    INT DodgingCounter;
    FVector PrevDodgingDir;
    DWORD bIsDodging : 1;
    INT StopCounter;
    INT LastGoalStatus;
    BYTE LastGoalType;  // GoalType
    FName LastGoalID;
    FName LastTransKey;
    FBSplineCurve PatrolSpline;
    DWORD bPatrolPlayAnim : 1;
    DWORD bPatrolTurnToFocus : 1;
    DWORD bPatrolSleep : 1;
    INT iCurrentPatrolAnim;
    INT iCurrentPatrolCycle;
    AESRA *currentSRA;
    FLOAT fLastSRATimer;
    DWORD bNeededByOtherNPC : 1;
    TArrayNoInit<FModifiers> ModifierList;
    DWORD bFiring : 1;
    DWORD bCoverFire : 1;
    DWORD bShootTarget : 1;
    FVector TargetPosition;
    INT FireLocation;
    FLOAT NextFireTime;
    FLOAT MinTimeBeforeStop;
    INT iCurrentBone;
    DWORD bAboutToShotBlock : 1;
    DWORD bTraceBoneCached : 1;
    DWORD bFired : 1;
    INT abHitHistory[10];
    INT iCurrentHistoryIndex;
    INT iNbHitHistory;
    INT iNbROFHistory;
    FLOAT NextPauseTime;
    BYTE eCurrentROF;  // eRateOfFireMode
    DWORD bFirstHit : 1;
    AActor *CachedHitActor;
    INT CachedPillTag;
    FVector CachedHitLocation;
    FVector CachedHitNormal;
    FVector CachedStartTrace;
    FVector CachedEndTrace;
    UMaterial *CachedHitMaterial;
    DWORD CachedIntimidationFire : 1;
    FLOAT CachedBulletDamage;
    DWORD CachedProjHit : 1;
    FPatrolPoint CurrentPatrolPoint;
    DWORD bSwitchFocus : 1;
    FVector PrevStrictFocus;
    FVector AimOriginalDir;
    DWORD bFocusWithGun : 1;
    DWORD bListFilled : 1;
    TArrayNoInit<FFocusPoint> FocusPointList;
    INT FocusFrameCount;
    DWORD bFocusNoisy : 1;
    DWORD bFirstTime : 1;
    DWORD bAtLeastOneValid : 1;
    FLOAT FocusTimer;
    INT invalidCounter;
    AEAIPawn *AISPartner;
    INT SearchMemberID;
    INT iLastSide;
    FLOAT AccelerateTimer;
    DWORD bInside : 1;
    FLOAT SearchStopTimer;
    DWORD bSearch2by2 : 1;
    FLOAT WalkRatio;
    DWORD bPatternControlSpeed : 1;
    UESearchManager *SearchManager;
    AActor *TargetActorToFire;
    DWORD bTestFlashlight : 1;
    FLOAT AICycles;
    TArrayNoInit<FVector> DrawZones;
    UETransitionController *m_pTransitionController;
    DWORD m_bLookAtActive : 1;
    DWORD m_bLookingRight : 1;
    INT m_iNumFrameResetSpeed;
    FLOAT m_fLastFramePatrolMoveRatioMult;
    FLOAT m_fNoAimTime;
    FLOAT m_fMovementNoiseSeed;
    DWORD m_bFreezeMovementRatio : 1;
    FLOAT m_fTorsoRotation;
    DWORD m_bTurningAnticipationFocusPointActive : 1;
    FVector m_vTurningAnticipationFocusPoint;
    FLOAT m_fStressGunUpTimer;
    FLOAT m_fStressSwitchFocusTimer;
    FVector m_vStressLookAtDir;
    FLOAT m_fStressTargetRatio;
    FLOAT m_fStressRatioSpeed;
    INT m_iCachedPathStart;
    INT m_iCachedPathEnd;
    FLOAT m_fCachedPathDist;
    TArrayNoInit<FVector> m_vCachedPath;
    DWORD m_b180DegreeTurnRequested : 1;
    DWORD m_bPerforming180DegreeTurn : 1;
    DWORD m_bCurrentlyMovingBackward : 1;
    DWORD m_bFollowWall : 1;
    TArrayNoInit<INT> m_iWallPresent;
    TArrayNoInit<FVector> m_vFollowWallPath;
    INT m_iFollowingRightWall;
    DWORD m_bResetRootBone : 1;
    DWORD m_bTeleportedThisFrame : 1;
    DWORD m_bNeedToSwitchBrain : 1;
    AEAIController *m_pSwitchTarget;
    FVector TmpVector0;
    FVector TmpVector1;
    FVector TmpVector2;

    virtual ~AEAIController() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void VirtualSlot29();  // 29: 0x2b7760
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x2bb320
    virtual void PostScriptDestroyed();  // 61: 0x2bc060
    virtual FLOAT GetSpeedBonus();  // 172: 0x2a3620
    virtual void VirtualSlot173(INT, INT, INT, INT, INT, INT);  // 173: 0x2a5c50
    virtual void VirtualSlot174(INT, INT);  // 174: 0x2a33a0
    virtual void VirtualSlot175(INT);  // 175: 0x29cbd0
    virtual UBOOL IsTriangleLocked(INT TriangleIdx);  // 176: 0x29c3f0
    virtual void VirtualSlot177(INT);  // 177: 0x2ae940

    void execAddGoal(FFrame &Stack, void *const Result);
    void execAddMemoryEvent(FFrame &Stack, void *const Result);
    void execUpdateEnemyLocation(FFrame &Stack, void *const Result);
    void execGetOutState(FFrame &Stack, void *const Result);
    void execSetSpecialOpenDoorLocation(FFrame &Stack, void *const Result);
    void execShouldCloseDoor(FFrame &Stack, void *const Result);
    void execAlarmPanelTouched(FFrame &Stack, void *const Result);
    void execSetEnemy(FFrame &Stack, void *const Result);
    void execAmIOnMyNavMesh(FFrame &Stack, void *const Result);
    void execAddEnemyInfo(FFrame &Stack, void *const Result);
    void execGetEnemyIdx(FFrame &Stack, void *const Result);
    void execInitialSetup(FFrame &Stack, void *const Result);
    void execUpdateCurrentNavIndex(FFrame &Stack, void *const Result);
    void execCalculateLadderDestination(FFrame &Stack, void *const Result);
    void execLockTriangle(FFrame &Stack, void *const Result);
    void execUnLockTriangle(FFrame &Stack, void *const Result);
    void execCanIBeStand(FFrame &Stack, void *const Result);
    void execRestorePath(FFrame &Stack, void *const Result);
    void execNotifyFlareLightOut(FFrame &Stack, void *const Result);
    void execIsMovingBackward(FFrame &Stack, void *const Result);
    void execRequest180DegreeTurn(FFrame &Stack, void *const Result);
    void execCanPerform180DegreeTurn(FFrame &Stack, void *const Result);
    void execGoalDistanceOnPath(FFrame &Stack, void *const Result);
    void execIsWaitingForDoor(FFrame &Stack, void *const Result);
    void execTestLadderOutLocation(FFrame &Stack, void *const Result);

    void ClearGoalActor();  // the name is invented
    // Put in line everywhere; the names are invented.
    void SetLastKnownEnemyLocation(INT Index, const FVector &Place) { EnemyInfo(Index).LastKnownEnemyLocation = Place; }
    void SetLastKnownEnemyTime(INT Index, FLOAT Time) { EnemyInfo(Index).LastKnownEnemyTime = Time; }
    INT GetEnemyIndex(AEPawn *EnemyPawn)  // put in line; the name is invented
    {
        for (INT i = 0; i < EnemyInfo.Num(); i++) {
            if (EnemyInfo(i).EPawn == EnemyPawn)
                return i;
        }
        return -1;
    }
    UBOOL IsEnemyUnconscious(INT EnemyIndex)  // put in line; the name is invented
    {
        FName State(L"s_Unconscious", FNAME_Add);
        return ((UObject *)EnemyInfo(EnemyIndex).EPawn)->IsInState(State);
    }
    INT FindEnemyIndex(AEPawn *EnemyPawn)
    {
        INT Index = 0;
        for (INT i = 0; i < EnemyInfo.Num(); i++) {
            if (EnemyInfo(i).EPawn == EnemyPawn) {
                Index = i;
                break;
            }
        }
        return Index;
    }
    // 0x29a640; it does nothing and its name is invented
    void NoteEvent(INT EventType);
    // Names without a script native of the same name are invented.
    // 0x29a8f0
    void ReplaceIdleAnim(FName &Anim, UBOOL &bLookAround);
    // 0x29b930
    void GetThrowVelocity(FVector &Velocity, const FVector &From, const FVector &To, FLOAT Time);
    // 0x29bf40
    void SetMoveFlag(INT MoveFlag);
    // 0x29a4f0; the name is invented
    void StopScriptedPatterns(AEAIController *AI);
    // 0x29a7d0; the name is invented
    INT GetVisibilityLevel(FLOAT Visibility);
    // 0x29a850; the name is invented
    FLOAT GetDistanceFactor(FLOAT Light, FLOAT Distance, FLOAT MaxDistance);
    // 0x29a8d0; the name is invented
    FSubPath *GetCurrentSubPath();
    // 0x29ba10; the name is invented
    void GetBoundingBox(FBox &Box, AActor *Actor);
    // 0x29ba90; the name is invented
    FLOAT GetBoxRadius(const FBox &Box, AActor *Actor);
    // 0x29bb70; the name is invented
    void GetTangentPoints(AActor *From, AActor *Around, FVector &Left, FVector &Right);
    // 0x29bcd0; the name is invented
    FVector ChooseSide(const FVector &From, const FVector &To, const FVector &Left, const FVector &Right,
        UBOOL bUseVelocity);
    // 0x29c660; the name is invented
    FName GetStressName();
    // 0x29c710; the name is invented
    UBOOL GetCommonEnd(const FVector *Lines, const INT &Count, FVector &Common);
    // 0x29ec20; the name is invented
    FLOAT GetSpeedFactor(AActor *Actor);
    // 0x29eea0; the name is invented
    INT GetVisibility(const FVector &From, const FVector &Place);
    INT FindPatrol(FName PatrolID);  // put in line where it is used; the name is invented
    // 0x29efe0; the name is invented
    UBOOL GetNextPatrolIndex(FName PatrolID, INT &Index, UBOOL &bBackward, UBOOL bNext);
    // 0x29f240; the name is invented
    UEPatrolInfo *GetPatrolInfo(UEGoal *Goal, INT Index);
    // 0x2a0cd0; the name is invented
    void GetEyeFocus(FVector &Focus);
    // 0x2a28e0; the name is invented
    UBOOL IsDoorBlocked(AEBaseDoor *Door);
    // 0x2a40f0; the name is invented
    UBOOL CanStandHere();
    // 0x29e120
    void UpdateCurrentNavIndex();
    // 0x29e380
    void UnLockTriangle();
    // 0x29e410; the name is invented
    UBOOL HasTriangleFlags(INT TriangleIdx, INT Flags);
    // 0x29e690; the name is invented
    void UpdateEnemyInfo(INT EnemyIndex, UBOOL a, UBOOL b, UBOOL c, UBOOL d);
    // 0x29fdf0; the name is invented
    void NoteEnemyDead(UBOOL bUnused);
    // 0x2a27a0
    UBOOL IsWaitingForDoor();
    // 0x2a60d0; the name is invented
    void NoteEnemyLost(BYTE VisualEvent, INT EnemyIndex);
    // 0x2a6380; the name is invented
    INT ChooseSubPath(UEGoal *Goal);
    // 0x2a71d0; the name is invented
    void StopMoving(UBOOL bStopPawn);
    // 0x2a9220; the name is invented
    void UpdateFeetIK();
    // 0x2af610; the name is invented
    void RemoveCloseController(AEAIController *Other);
    // 0x2b29a0; the name is invented
    void CollectFocusPoints();
    // 0x29f270; the name is invented
    void FindSplineIndex(UEGoal *Goal, FLOAT Distance);
    // 0x29f430; the name is invented
    UBOOL IsFocusValid();
    // 0x2a0e40; the name is invented
    UBOOL WillPassPlace(FVector Place, const FVector &Way, AEPawn *Mover);
    // 0x2a1140; the name is invented
    UBOOL IsInDoorway(AEPawn *Other, AEBaseDoor *Door);
    // 0x2a1c90; the name is invented
    UBOOL ReachChair(FVector Place, AEFurniture *Furniture);
    // 0x2a1ff0; the name is invented
    UBOOL ReachBed(FVector Place, AEFurniture *Furniture);
    // 0x2a4120; the name is invented
    UBOOL FindSpecialTriangle(INT &TriangleIdx, INT &PathIndex);
    // 0x2a7ff0; the name is invented
    INT AvoidObjects(FVector &From, FVector &To, FVector &Point, INT &Count, UBOOL bLeft, AActor *Avoided, INT Depth,
    FTangeantInfo *Other);
    // 0x2a9130; the name is invented
    INT AvoidOnSide(FVector &Point, FVector &From, FVector &To, INT &Count, UBOOL bLeft);
    // 0x2a9350; the name is invented
    UBOOL LeaveFurniture(FVector Place, AEFurniture *Furniture);
    // 0x2a9e80; the name is invented
    UBOOL GetSpecialEdge(FVector &Point, FLOAT &Distance, const FVector &Place);
    // 0x2a9f50; the name is invented
    FLOAT GetPathLength(const FVector &From, const FVector &To, TArray<INT> &Path, TArray<FVector> &Points,
    UBOOL bUnknown);
    // 0x2abcb0; the name is invented
    UBOOL Wait(FVector FocusPlace, UBOOL bUnknown2, FName AnimName, UBOOL bUnknown4, FVector TurnTo, INT iUnknown6,
    INT iUnknown7);
    // 0x2ace30; the name is invented
    UBOOL GoToDoorOpener(FVector &Destination);
    // 0x2adbe0; the name is invented
    void Shoot(AActor *Target, INT Mode, UBOOL bUnknown3, UBOOL bUnknown4, UBOOL bUnknown5, UBOOL bUnknown6);
    // 0x2aed80
    FLOAT GoalDistanceOnPath();
    // 0x2b1640; the name is invented
    UBOOL UseMachinery(UEGoal *Goal);
    // 0x2b2a30; the name is invented
    INT ChooseSideAround(FVector &Point, FVector &From, FVector &To);
    // 0x2b2cf0; the name is invented
    void CloseDoorInWay();
    // 0x29a650
    UBOOL WasJustRendered();
    // 0x29bff0
    INT FindTriangle(FName AreaName, const FVector &Place, FVector *Nearest);
    // 0x29c090
    void AimTorso(FLOAT Alpha, UBOOL bRight, UBOOL bSnap, FLOAT Time);
    // 0x29c2f0
    void EndAim();
    // 0x29f120
    UBOOL ShouldStopAtPoint(const struct FsPatrol *Patrol, UEGoal *Goal);
    // 0x29a700
    UBOOL IsInChangedActorsList(AActor *Actor);
    // 0x2a5130
    UBOOL SwitchBrain(AEAIController *Other);
    // 0x29c360
    UBOOL IsJustBelow(AActor *Actor, FVector Place);
    // 0x29c5d0
    void ResetShooting();
    // 0x29cb90
    UBOOL IsIdle();
    // 0x29eac0
    UBOOL UpdateEnemyPlace(AEPawn *EnemyPawn, FVector Place, FLOAT Time);
    // 0x29eb70
    FLOAT GetHeightFactor(AActor *Actor, FLOAT Distance, FLOAT MaxDistance);
    // 0x29ed20
    FLOAT GetAngleFactor(FVector Place, INT EnemyIndex, INT Unused1, INT Unused2);
    // 0x29edd0
    FLOAT GetFogFactor(FLOAT Distance);
    // 0x29f670
    FVector GetDefaultFocus(UBOOL bAtFeet);
    // 0x29f800
    void ResetFocusPoints(UBOOL bPatrol);
    // 0x2a10f0
    UBOOL CanSetOffFeetIK();
    // 0x2a2850
    void LeaveDoor();
    // 0x2a3090
    AActor *GetTouchedInertNPC();
    // 0x2a3340
    void AddShotResult(UBOOL bHit);
    // 0x2a5a90
    void FadeOutAim(UBOOL bKeepChannel);
    // 0x2a61d0
    FVector GetGoalFocus(UEGoal *Goal);
    // 0x2a62b0
    FVector GetFocusInFrontOf(AActor *Actor);
    // 0x2ac3b0
    void AddEnemyTriangles(INT Unused, TArray<INT> &TriangleList);
    // 0x2acda0
    void GetWholePath(TArray<INT> &Path);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x29b8c0
    void SetPartner();
    // 0x29c420
    void GetOutState(INT iUnknown, ePatternState eState);
    // 0x29d2c0
    UBOOL AmIOnMyNavMesh(UBOOL bDoNotConsiderSubNavMesh, UBOOL bAcceptSlightlyOff, FVector
        checkLocation);
    // 0x29e090
    void AddGoal(UEGoal *Goal, UBOOL bUnknown);
    // 0x29e320
    void LockTriangle(INT TriangleIdx);
    // 0x29e490
    void SelectEnemy(AActor *Enemy, UBOOL a, UBOOL b);
    // 0x2a26b0
    void UnlockDoor(UBOOL bUnknown);
    // 0x2a6180
    void UpdateEnemy(AActor *Enemy, UBOOL a, UBOOL b, UBOOL c, UBOOL d);
    // 0x2a9cf0
    UBOOL GunIsInGeometry();
    // 0x2b34b0
    void AddEnemy(AActor *Enemy);

    // Events that the scripts define.
    void eventRevive(APawn *reviver)
    {
        struct {
            APawn *reviver;
        } Parms;
        Parms.reviver = reviver;
        ProcessEvent(FindFunctionChecked(ECHELON_Revive), &Parms);
    }
    void eventGotoStateSafe(FName State)
    {
        struct {
            FName State;
        } Parms;
        Parms.State = State;
        ProcessEvent(FindFunctionChecked(ECHELON_GotoStateSafe), &Parms);
    }
    void eventGoOnChair(UBOOL bGoIntoChair)
    {
        struct {
            UBOOL bGoIntoChair;
        } Parms;
        Parms.bGoIntoChair = bGoIntoChair;
        ProcessEvent(FindFunctionChecked(ECHELON_GoOnChair), &Parms);
    }
    void eventGoOnBed(UBOOL bGoIntoBed)
    {
        struct {
            UBOOL bGoIntoBed;
        } Parms;
        Parms.bGoIntoBed = bGoIntoBed;
        ProcessEvent(FindFunctionChecked(ECHELON_GoOnBed), &Parms);
    }
    void eventGoOnLadder(UBOOL bGoUp)
    {
        struct {
            UBOOL bGoUp;
        } Parms;
        Parms.bGoUp = bGoUp;
        ProcessEvent(FindFunctionChecked(ECHELON_GoOnLadder), &Parms);
    }
    void eventSetFeetIK(UBOOL in_activate)
    {
        struct {
            UBOOL in_activate;
        } Parms;
        Parms.in_activate = in_activate;
        ProcessEvent(FindFunctionChecked(ECHELON_SetFeetIK), &Parms);
    }
    void eventSetDoorInteractionLocation(BYTE openType)
    {
        struct {
            BYTE openType;
        } Parms;
        Parms.openType = openType;
        ProcessEvent(FindFunctionChecked(ECHELON_SetDoorInteractionLocation), &Parms);
    }
    void eventNotifyShotJustMissed(APawn *Instigator)
    {
        struct {
            APawn *Instigator;
        } Parms;
        Parms.Instigator = Instigator;
        ProcessEvent(FindFunctionChecked(ECHELON_NotifyShotJustMissed), &Parms);
    }
    void eventInitPatrolNetwork(FName PatrolPointTag)
    {
        struct {
            FName PatrolPointTag;
        } Parms;
        Parms.PatrolPointTag = PatrolPointTag;
        ProcessEvent(FindFunctionChecked(ECHELON_InitPatrolNetwork), &Parms);
    }
    void eventAttackFromCover(BYTE dir)
    {
        struct {
            BYTE dir;
        } Parms;
        Parms.dir = dir;
        ProcessEvent(FindFunctionChecked(ECHELON_AttackFromCover), &Parms);
    }
    UBOOL eventSelectItem(UClass *ItemClass)
    {
        struct {
            UClass *ItemClass;
            UBOOL ReturnValue;
        } Parms;
        Parms.ItemClass = ItemClass;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_SelectItem), &Parms);
        return Parms.ReturnValue;
    }
    void eventDropSelectedItem(FVector DropVelocity)
    {
        struct {
            FVector DropVelocity;
        } Parms;
        Parms.DropVelocity = DropVelocity;
        ProcessEvent(FindFunctionChecked(ECHELON_DropSelectedItem), &Parms);
    }
    void eventSetGrenadeTime(FLOAT Time)
    {
        struct {
            FLOAT Time;
        } Parms;
        Parms.Time = Time;
        ProcessEvent(FindFunctionChecked(ECHELON_SetGrenadeTime), &Parms);
    }
    void eventStartedMoving()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_StartedMoving), 0);
    }
    void eventStoppedMoving()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_StoppedMoving), 0);
    }
    FLOAT eventGetPersonalityUpdateTime()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetPersonalityUpdateTime), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventTargetIsFiring()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_TargetIsFiring), &Parms);
        return Parms.ReturnValue;
    }
    void eventCheckHidePoints()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_CheckHidePoints), 0);
    }
    UBOOL eventInitInteraction(AActor *InteractObject)
    {
        struct {
            AActor *InteractObject;
            UBOOL ReturnValue;
        } Parms;
        Parms.InteractObject = InteractObject;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_InitInteraction), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventBeginInteraction()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_BeginInteraction), &Parms);
        return Parms.ReturnValue;
    }
    void eventUnlockLadder()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_UnlockLadder), 0);
    }
    void eventSetCurrentLadder(INT LadderID)
    {
        struct {
            INT LadderID;
        } Parms;
        Parms.LadderID = LadderID;
        ProcessEvent(FindFunctionChecked(ECHELON_SetCurrentLadder), &Parms);
    }
    void eventClimbLadder(UBOOL bClimbingUp)
    {
        struct {
            UBOOL bClimbingUp;
        } Parms;
        Parms.bClimbingUp = bClimbingUp;
        ProcessEvent(FindFunctionChecked(ECHELON_ClimbLadder), &Parms);
    }
    void eventThrowObject()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_ThrowObject), 0);
    }
    FLOAT eventGetMaximumAimAngle()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetMaximumAimAngle), &Parms);
        return Parms.ReturnValue;
    }
    FLOAT eventGetMaximumLookAtAngle()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetMaximumLookAtAngle), &Parms);
        return Parms.ReturnValue;
    }
    void eventGoConveyor()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_GoConveyor), 0);
    }
    BYTE eventPlaceWallMine(FVector Location)
    {
        struct {
            FVector Location;
            BYTE ReturnValue;
        } Parms;
        Parms.Location = Location;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_PlaceWallMine), &Parms);
        return Parms.ReturnValue;
    }
    BYTE eventThrowGrenade(FVector Direction)
    {
        struct {
            FVector Direction;
            BYTE ReturnValue;
        } Parms;
        Parms.Direction = Direction;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_ThrowGrenade), &Parms);
        return Parms.ReturnValue;
    }

    // Methods that retail has only inside its script natives, whose names they carry.
    UBOOL CanIBeStand();
    UBOOL ShouldCloseDoor(AEBaseDoor *Door);

    DECLARE_LAZY_CLASS_IN(AEAIController, L"Echelon")
};

#endif // CAMPAIGN_GAME_AI_AI_CONTROLLER_H
