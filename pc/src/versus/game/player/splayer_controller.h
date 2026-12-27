// splayer_controller.h -- ASPlayerController and the moves that it saves
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetTransform, FormatBytes, CheckLedge, TraceWall, FindWall, CheckZipLine, CheckPipe,
// CheckNarrowLadder, CheckTopPipe, CheckTopLadder, CheckBackFeetLedge, CheckFeetLedge,
// CheckHandOverHand, ReadAxes, SignedTurn, MoveOnServer, ServerMove, SendMove, GetFreeMove,
// GetBaseView, GetApproachCamView, GetUsedCamView, GetMiradorView, GetSpectatorView,
// TestTopLadder, UpdatePlayersHeard, CanListenSpyBulletedGuy, CanTalkToGuy, IsChattingWith,
// ValidateViewTarget.
#ifndef VERSUS_GAME_PLAYER_SPLAYER_CONTROLLER_H
#define VERSUS_GAME_PLAYER_SPLAYER_CONTROLLER_H

#include "../../actor/controller.h"
#include "../../actor/info.h"
#include "../../core/string_no_init.h"

class ASGoggle;
class ASInteractObject;
class ASInteractionManager;
class ASLogManager;
class ASPlayerCam;
class ASRJ45Checker;
class ASSavedMove;
class USXBoxLiveRef;

// SBase.SPlayerController.BigServerMoveStruct
struct FBigServerMoveStruct {
    FLOAT MSATime;
    FLOAT TimeStamp;
    INT View;
    INT Val0;
    INT Val1;
    INT iDiversInfos;
    FVector InAccel;
    FVector ClientLoc;
    FVector Vel;
    FVector ZipP1;
    FVector DifZipP2;
    FVector vect3;
    FVector vectUnit;
};

// SBase.SPlayerController.DamageInfos
struct FDamageInfos {
    BYTE DamageType;
    INT Damage;
    INT PillTag;
    INT Time;
};

// SBase.SPlayerController, 0xc70 bytes
class ASPlayerController : public APlayerController {
public:
    virtual ~ASPlayerController();
    virtual void GetTransform(FVector &OutLocation, FRotator &OutRotation);
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PlayerCalcView(AActor *&ViewActor, FVector &CameraLocation,
        FRotator &CameraRotation, UBOOL bUpdate);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FString FormatBytes(const void *Bytes, INT Count);
    UBOOL CheckBarrier(FGeometricElement *Element, const FVector &Center,
        FGeometricElement *Second, FLOAT Radius);
    UBOOL CheckLedge(FGeometricElement *Element, FGeometricElement *Second);
    INT TraceWall(FVector &HitLocation, FVector &HitNormal, const FVector &End,
        const FVector &Start);
    INT FindWall(FVector &Direction);
    UBOOL CheckZipLine(FGeometricElement *Element, FGeometricElement *Second,
        const FVector &Center, FLOAT Radius);
    UBOOL CheckPipe(FGeometricElement *Element, FGeometricElement *Second, const FVector &Center,
        FLOAT Radius);
    UBOOL CheckNarrowLadder(FGeometricElement *Element, FGeometricElement *Second,
        const FVector &Center, FLOAT Radius);
    void CheckTopPipe(FGeometricElement *Element, const FVector &Center, FLOAT Radius);
    void CheckTopLadder(FGeometricElement *Element, const FVector &Center, FLOAT Radius);
    bool CheckBackFeetLedge(FGeometricElement *Element, const FVector &Center, FLOAT Radius);
    void CheckFeetLedge(FGeometricElement *Element, const FVector &Center, FLOAT Radius);
    UBOOL CheckHandOverHand(FGeometricElement *Element, FGeometricElement *Second,
        const FVector &Center, FLOAT Radius);
    void ReadAxes(FLOAT DeltaTime);
    FRotator SignedTurn(FRotator Turn);
    void MoveOnServer(BYTE bNewJump, FLOAT DeltaTime, FVector NewAccel);
    void ServerMove(FLOAT TimeStamp, FVector InAccel, FVector ClientLoc, INT View,
        BYTE DiversInfos, BYTE OldTimeDelta, INT OldAccel, BYTE bMove);
    void SendMove(FLOAT TimeStamp, FLOAT DeltaTime, FVector &InAccel, FVector Velocity,
        BYTE DiversInfos);
    BYTE CheckIfCanInteractWithMate(AActor *&MateFound, UBOOL ForHud);
    ASSavedMove *GetFreeMove();
    FVector WorldToScreen(FVector Point, FVector CameraLocation, FRotator CameraRotation);
    void GetBaseView(AActor *&OutActor, FVector &OutLocation, FRotator &OutRotation, UBOOL bUpdate);
    void GetApproachCamView(AActor *&OutActor, FVector &OutLocation, FRotator &OutRotation,
        UBOOL bUpdate);
    void GetUsedCamView(AActor *&OutActor, FVector &OutLocation, FRotator &OutRotation,
        UBOOL bUpdate);
    void GetMiradorView(AActor *&OutActor, FVector &OutLocation, FRotator &OutRotation,
        UBOOL bUpdate);
    void GetSpectatorView(AActor *&OutActor, FVector &OutLocation, FRotator &OutRotation,
        UBOOL bUpdate);
    bool TestTopLadder(INT &iCanUncrouch);
    void UpdatePlayersHeard();
    UBOOL CanListenSpyBulletedGuy() const { return bCanListenSpyBulletedGuy; }
    UBOOL CanTalkToGuy() const { return bCanTalkToGuy; }
    void ClientDamageHudEffect(INT DamageType);
    UBOOL IsChattingWith(ASPlayerController *Other);
    void ValidateViewTarget();

    // Events: each calls the script function of its name.
    void eventClientShake(INT strenght, INT speed, INT FadeOut, UBOOL bTilt, UBOOL bShake,
        UBOOL bRumble);
    void eventAddMessageOnHud(INT Message);
    void eventGoInSmoke(FLOAT _fTimeCough, FLOAT _fTimeStandUp, FLOAT _fTimeMoveHud,
        FLOAT _brouillagevue);
    void eventPlayerAreReady(ASPlayerController *Other);
    void eventtravelFinished(INT key1, INT key2);
    void eventScriptMyServerMoveWithPCRot(FLOAT TimeStamp, FVector ClientLoc, INT View,
        BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel);
    void eventScriptMyServerMove(FLOAT TimeStamp, FVector InAccel, FVector ClientLoc, INT View,
        BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel);
    void eventScriptMyShortServerMove(FLOAT TimeStamp, FVector ClientLoc, INT View,
        BYTE DiversInfos, UBOOL bSendOldMove, BYTE OldTimeDelta, INT OldAccel);
    void eventScriptBigServerMove(FLOAT TimeStamp, FVector InAccel, FVector ClientLoc, FVector Vel,
        INT View, BYTE DiversInfos, INT Action1, INT Action2, INT Action3, INT Action4,
        INT Action5, INT Action6, INT NbAction);
    void eventScriptUnreliableReplicateBigServerMove(FBigServerMoveStruct BSMToResend);
    void eventScriptMyClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX, FLOAT ClientLocY,
        FLOAT ClientLocZ, FLOAT ClientVelX, FLOAT ClientVelY, FLOAT ClientVelZ,
        AActor *ClientBase);
    void eventScriptMyShortClientAdjustPosition(FLOAT TimeStamp, FLOAT ClientLocX,
        FLOAT ClientLocY, FLOAT ClientLocZ, AActor *ClientBase);
    void eventReinitPawnBecauseOfDivergences();
    void eventHandOverHand();
    void eventFeetLedge();
    void eventTopLadder();
    void eventTopPipe(UBOOL bLeft);
    void eventNarrowLadder();
    void eventPipe(FVector locationEnd, FRotator orientationEnd);
    void eventZipLine(FVector locationEnd, FRotator orientationEnd);
    void eventLedge();
    void eventWaistLedge(UBOOL bCanGoNoCrouch);
    void eventAutoFeetLedge();
    void eventClientStopRM(INT TheAction);
    void eventSendPawnActions(ASBasePawn *WhichPawn, INT Val0, INT Val1,
        FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient, AActor *Target,
        AActor *AttackedBy, INT iSpecialYaw);
    void eventSendPawnPosition(ASBasePawn *WhichPawn, FCompressedPosition CompPosition);
    void eventSendPawnPositionAndActions(ASBasePawn *WhichPawn, FCompressedPosition CompPosition,
        INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange, BYTE ZoneConfigForClient,
        AActor *Target, AActor *AttackedBy, INT iSpecialYaw);
    void eventReliableSendPawnPositionAndActions(ASBasePawn *WhichPawn,
        FCompressedPosition CompPosition, INT Val0, INT Val1, FLOAT fRepTimeOfLastActionChange,
        BYTE ZoneConfigForClient, AActor *Target, AActor *AttackedBy, INT iSpecialYaw);
    void eventTopPipeCrouch(UBOOL bLeft);
    void eventOrthoPipeH(UBOOL bToLeft);
    UBOOL eventCanInteract();
    INT eventGetObjectivesLeft();
    void eventClientChaffed();
    void eventForceRotateTo(FRotator Rot, INT Side, INT Step);
    FLOAT eventGetSpeedMode();
    void eventHearPC(ASPlayerController *PCToTalkWith, UBOOL bHear);
    void eventScriptMyProcessMove(FLOAT DeltaTime, FVector newAccel);

    // Functions that scripts call.
    void execAreaIsSafeToInteract(FFrame &Stack, void *const Result);
    void execBigServerMove(FFrame &Stack, void *const Result);
    void execCheckArmsZone(FFrame &Stack, void *const Result);
    void execCheckBTW(FFrame &Stack, void *const Result);
    void execCheckBTWCorner(FFrame &Stack, void *const Result);
    void execCheckBTWEyes(FFrame &Stack, void *const Result);
    void execCheckBackFeetZone(FFrame &Stack, void *const Result);
    void execCheckBarrier(FFrame &Stack, void *const Result);
    void execCheckCeilingForLadder(FFrame &Stack, void *const Result);
    void execCheckFeetZone(FFrame &Stack, void *const Result);
    void execCheckForOtherPipeV(FFrame &Stack, void *const Result);
    void execCheckGEForWallJump(FFrame &Stack, void *const Result);
    void execCheckIfCanInteractWithMate(FFrame &Stack, void *const Result);
    void execCheckRoomToChangePipeV(FFrame &Stack, void *const Result);
    void execCheckRoomToChangeSideLadder(FFrame &Stack, void *const Result);
    void execCheckWallJump(FFrame &Stack, void *const Result);
    void execClientDamageHudEffect(FFrame &Stack, void *const Result);
    void execCloseMagmaMenu(FFrame &Stack, void *const Result);
    void execForceLeaveMatch(FFrame &Stack, void *const Result);
    void execGetBestMineIndexToRemove(FFrame &Stack, void *const Result);
    void execGetEAXStatus(FFrame &Stack, void *const Result);
    void execGetLockedPad(FFrame &Stack, void *const Result);
    void execGetShouldShowMenu(FFrame &Stack, void *const Result);
    void execIsDedicatedServerMode(FFrame &Stack, void *const Result);
    void execLoadingHasBegun(FFrame &Stack, void *const Result);
    void execLockCurrentPad(FFrame &Stack, void *const Result);
    void execMyReplicateMove(FFrame &Stack, void *const Result);
    void execMyReplicateMoveWithoutMoving(FFrame &Stack, void *const Result);
    void execMyServerMove(FFrame &Stack, void *const Result);
    void execMyServerMoveWithPCRot(FFrame &Stack, void *const Result);
    void execNativeComputeControlVariables(FFrame &Stack, void *const Result);
    void execNativeComputeSquinting(FFrame &Stack, void *const Result);
    void execNativeFindTargetToSnap(FFrame &Stack, void *const Result);
    void execNativeGlobalPlayerCalcView(FFrame &Stack, void *const Result);
    void execNativePlayerInput(FFrame &Stack, void *const Result);
    void execNativeRotationCameraDefenseur(FFrame &Stack, void *const Result);
    void execNbPendingClientOnServer(FFrame &Stack, void *const Result);
    void execOpenMagmaMenu(FFrame &Stack, void *const Result);
    void execRumbleEnable(FFrame &Stack, void *const Result);
    void execRumblePadStart(FFrame &Stack, void *const Result);
    void execRumblePadStop(FFrame &Stack, void *const Result);
    void execRumblePadTest(FFrame &Stack, void *const Result);
    void execRumblePadTime(FFrame &Stack, void *const Result);
    void execRumblePadUpdate(FFrame &Stack, void *const Result);
    void execScreenshot(FFrame &Stack, void *const Result);
    void execSetClientShouldShowMenu(FFrame &Stack, void *const Result);
    void execSetEAXStatus(FFrame &Stack, void *const Result);
    void execSetPadToLock(FFrame &Stack, void *const Result);
    void execSetScreenOffset(FFrame &Stack, void *const Result);
    void execTestTopLedge(FFrame &Stack, void *const Result);
    void execUnlockCurrentPad(FFrame &Stack, void *const Result);
    void execUnreliableReplicateBigServerMove(FFrame &Stack, void *const Result);
    void execacceptClientsConnections(FFrame &Stack, void *const Result);
    void execbCanGoInPipe4(FFrame &Stack, void *const Result);
    void execbCanTakeLedgeFromPipe(FFrame &Stack, void *const Result);
    void execbTestCanFireInBTW(FFrame &Stack, void *const Result);
    void execbTestGrabLedgeGeo(FFrame &Stack, void *const Result);
    void execbTestTopLadder(FFrame &Stack, void *const Result);
    void execcanStartTravelOnServer(FFrame &Stack, void *const Result);
    void execrefuseClientsConnections(FFrame &Stack, void *const Result);
    void execresetClientPending(FFrame &Stack, void *const Result);
    void execresetSecureKey(FFrame &Stack, void *const Result);
    void execunregisterClientTravel(FFrame &Stack, void *const Result);

    BYTE GrabReleaseMethode;
    BYTE LocToRelease;
    BYTE FRDir;
    ASSavedMove *UpdatingSMove;
    ASSavedMove *FirstSMove;
    ASSavedMove *LastSMove;
    FVector vUpdateLocation;
    FVector vUpdateVelocity;
    FVector vCamLocation;
    FRotator rCamRotation;
    AActor *aUpdateBase;
    ASPlayerController *PCChattingWith[3];
    ASRJ45Checker *rj45checker;
    USound *Snd_OpenInteraction;
    USound *Snd_OpenInventaire;
    USound *Snd_OpenBackPack;
    FBigServerMoveStruct BSMS;
    FDamageInfos LastDamages[10];
    FName RPreviousState;
    ASBasePawn *SBPawn;
    ASBasePawn *TargetPawn;
    ASBasePawn *SpecTarget;
    BYTE SPawnType;
    AActor *VoiceChatTarget;
    AActor *ActorPassedByMirrorState;
    ASInteractObject *UsedInterraction;
    APlayerController *PC_spectated;
    ASInteractionManager *IManager;
    ASPlayerCam *m_camera;
    ASGoggle *Goggle;
    ASLogManager *PlayerLog;
    USXBoxLiveRef *LiveService;
    FStringNoInit TextGadgetRefillDoneOnMate;
    FStringNoInit TextNoSurface;
    FStringNoInit TextTooFar;
    FStringNoInit TextNoModemLeft;
    FStringNoInit TextJammered;
    FStringNoInit TextModemCantSee;
    FStringNoInit TextNeutralizationInProgress;
    FStringNoInit TextAlreadyNeutralized;
    FStringNoInit TextWrongPosition;
    FStringNoInit ERAllObjectives;
    FStringNoInit ER1Objective;
    FStringNoInit ERAlarmsAndObjectives;
    FStringNoInit ERAlarmsOnly;
    FStringNoInit EROff;
    FStringNoInit MineOff;
    FStringNoInit SpyTrapOff;
    FStringNoInit PresDetectOff;
    FStringNoInit MissionFailed;
    FStringNoInit MissionSuccessful;
    FStringNoInit ServerQuit;
    FStringNoInit ClientQuitByServer;
    FStringNoInit TextNoStickyCamAvailable;
    FStringNoInit TextCantSpawnStickyCam;
    FRotator MyDesiredRotation;
    FRotator LocalMyDesiredRotation;
    FRotator AttBestTargetRotation;
    FRotator FRTarget;
    FVector vCamLocWhenFallingDead;
    FVector OffSetWeaponGrab;
    FVector vWallNormal;
    FVector vNormalFence;
    FVector vLastTargetLoc;
    FVector TargetDistance;
    FVector vOldAccel;
    FVector vPendingAccel;
    USound *Snd_ZoomIn;
    USound *Snd_BinocularBreath;
    USound *Snd_BinocularStrongBreath;
    USound *Snd_BinocularInspire;
    USound *snd_HeartBeat;
    USound *SND_BriseNuque;
    USound *Snd_FlashBangSiffle;
    USound *Snd_TubSlide;
    USound *Snd_ZLine_Gliss;
    USound *VictoryMusic;
    USound *LooseMusic;
    USound *Snd_VoiceHacking;
    FLOAT fRespawnZLocation;
    FLOAT fMaxTimeMaintainingPawn;
    FLOAT TimeShockForGrab;
    FLOAT fGrabInvulneralbilityTimeAfterStickyShock;
    FLOAT fGrabDate;
    FLOAT fRespawnDate;
    FLOAT fLastTimePhysicsChecked;
    FLOAT fCrouchButtonTime;
    FLOAT fRollingButtonTime;
    FLOAT MirrorStateAcknowledgementTime;
    FLOAT MirrorStateLastTime;
    FLOAT BigServerMoveLastActionTime;
    FLOAT fZMaxFalling;
    FLOAT fLastMovementTime;
    FLOAT fPendingDeltaTime;
    FLOAT fTempsAvantClignote;
    FLOAT m_LastSpecialMoveTime;
    FLOAT m_LastRollingTime;
    FLOAT fTimeBetweenTwoRolls;
    FLOAT fTimeOfBlast;
    FLOAT fLastElbowAttackTime;
    FLOAT fTimeBetweenElbowAttack;
    FLOAT fWakeInvulnerabilityTime;
    FLOAT MinSpeedInCrouch;
    FLOAT MinSpeedStand;
    FLOAT DES_fJumelleSpeed_Def_Zoom1;
    FLOAT DES_fJumelleSpeed_Def_Zoom2;
    FLOAT DES_fJumelleSpeed_Def_Zoom3;
    FLOAT DES_fJumelleSpeed_Att_Zoom1;
    FLOAT DES_fJumelleSpeed_Att_Zoom2;
    FLOAT DES_fJumelleSpeed_Att_Zoom3;
    FLOAT DES_fSeuilFlashBang_Cos;
    FLOAT DES_fDureeFlashBang;
    FLOAT DES_fDureeFlashBangNight;
    FLOAT fGrabDistance;
    FLOAT fGrabHalfAngle;
    FLOAT fChargeDuration;
    FLOAT iChargeDamage;
    FLOAT fChargeTempsRotationPersonne;
    FLOAT fChargeTempsRotationEnnemi;
    FLOAT fChargeSeuilPad;
    FLOAT fGrabFromLedgeDist1;
    FLOAT fGrabFromLedgeDist2;
    FLOAT fGrabFromLedgeHalfAngle;
    FLOAT fElbowDamage;
    FLOAT LastUpdateButton;
    FLOAT aStrafeRoulade;
    FLOAT aForwardRoulade;
    FLOAT aTurnPrevious;
    FLOAT fHysteresisDiffSpeed;
    FLOAT DefenderFOV;
    FLOAT SpyFOV;
    FLOAT LastDesiredRotationUpdate;
    FLOAT fSnapAngleX;
    FLOAT fSnapAngleY;
    FLOAT fSnapCoef;
    FLOAT fPrevTurnValue;
    FLOAT fPrevLookUpValue;
    FLOAT fDefReticleYawSpringFactor;
    FLOAT fDefReticlePitchSpringFactor;
    FLOAT fMaxFastTurnBackSpeed;
    FLOAT fTimeToFullFastTurnBack;
    FLOAT fFastTurnBackSpringFactor;
    FLOAT fFastTurnBackDoubleTapSpeed;
    FLOAT fTempsPadMax;
    FLOAT fPadAcceleration;
    FLOAT fTurnValueTramePrecedente;
    FLOAT fLookUpValueTramePrecedente;
    FLOAT FRStepTime;
    FLOAT FRTimeElapsed;
    FLOAT DurationStatic;
    FLOAT DurationForSquinting;
    FLOAT BinocularSwitchTimer;
    FLOAT fBinocularVisionFOV;
    FLOAT fPreviousBinocularVisionFOV;
    FLOAT fBinocularZoomEffectTime;
    FLOAT fBinocularKickTime;
    FLOAT AudioZoomFactor;
    FLOAT BinocularTimeBetweenFire;
    FLOAT BinocularWaitFireTime;
    FLOAT BinocularTotalKickTime;
    FLOAT BinocularKickAmplitude;
    FLOAT BinocularKickFOVAmplitude;
    FLOAT BinocularWalkSpeed;
    FLOAT BinocularBreathAmplitudeZoom1;
    FLOAT BinocularBreathAmplitudeZoom2;
    FLOAT BinocularBreathAmplitudeZoom3;
    FLOAT BinocularBreathFactorUp;
    FLOAT BinocularBreathFactorRight;
    FLOAT BinocularBreath;
    FLOAT BinocularHoldBreathTime;
    FLOAT BinocularCannotBlockTime;
    FLOAT BinocularBreathLastTimeSeconds;
    FLOAT BlastDistMax;
    FLOAT BlastSpeedMax;
    FLOAT BlastSpeedMin;
    FLOAT fThrowForce;
    FLOAT MinimumThrowObjectDelay;
    FLOAT MaximumThrowObjectDelay;
    FLOAT TimerUSe;
    FLOAT fDistanceToRoll;
    FLOAT fDistanceForContextualJump;
    FLOAT TimeChoiceGadget;
    FLOAT TimeUsing;
    FLOAT LastMuteUpdate;
    FLOAT fSmoke_FallDate;
    FLOAT fSmoke_EndOfCoughDate;
    FLOAT fSmoke_NextMovementCoughDate;
    FLOAT fTimeWhenHit;
    FLOAT AdrenalineTime;
    FLOAT AdrenalineFactor;
    FLOAT TimeShock;
    FLOAT fLastTimeWakeUp;
    FLOAT TempsInvulSticky;
    FLOAT RealTimeInvulSticky;
    FLOAT TimeSkipTick;
    FLOAT fVibrationTempsLimite;
    FLOAT fGEZLocation;
    FLOAT fLastChargingTime;
    FLOAT fLastBerserkTime;
    FLOAT fSecondBetweenTwoBerserks;
    FLOAT fSecondBetweenChargeAndBerserk;
    FLOAT fSwitchROFPause;
    FLOAT fNbSecondsbetweenDropAttackBeforePawnDies;
    FLOAT fDateFireMode;
    FLOAT fLeftTimeForSecondPhysics;
    FLOAT fDateLaunchedLastQuickGadget;
    FLOAT lastCameraReplicationPositionTime;
    FLOAT fDistToTalkWhenOnGround;
    FLOAT fLyingOnGroundDuration;
    FLOAT fKOAfterBerserkOrCharge;
    FLOAT fKOAfterCounterGrab;
    FLOAT fLyingOnGroundTime;
    FLOAT fLastTimeMoved;
    FLOAT fTimeMissionMessage;
    FLOAT fMaxDistToShortLadder;
    FLOAT fRainFreezeFactor;
    FLOAT fLastTimeOnAMover;
    FLOAT fTimeOfLastLanding;
    FLOAT fTimeBetweenLandAndJump;
    INT iNbDropAttackBeforePawnDies;
    INT iGrabAreaShift;
    INT RespawnTimeCount;
    INT iElbow_TimeForKO;
    INT iElbow_NbHitsMaxPerTime;
    INT iSecondBetweenTwoChargesWithEnnemy;
    INT iSecondBetweenTwoChargesWithoutEnnemy;
    INT iOldMove;
    INT iRealMove;
    INT iHoistClimbType;
    INT NbBasicMineInMapIOwn;
    INT NbTrapMineInMapIOwn;
    INT FRStep;
    INT FRSide;
    INT BinocularNoiseDuration;
    INT iTimeToStopStickyShock;
    INT iTimeElecStickyShock;
    INT iTimeEndSlowDownShock;
    INT iMove;
    INT iVibrationPriorite;
    INT iDateCheckBinoculars;
    INT iGrabMyCounterGrabValue;
    INT iGrabMateCounterGrabValue;
    FLOAT fGrabMatchStartedTime;
    FLOAT fGrabCounterGrabMatchDuration;
    INT iHealShot;
    INT fTimeToStopJammer;
    INT fJammerDuration;
    BYTE bHoldBreath;
    BYTE bOldHoldBreath;
    BYTE bFireMode;
    BYTE bCrouch;
    BYTE bRoll;
    BYTE bUsing;
    BYTE bUseGadget;
    BYTE bOldUseGadget;
    BYTE bUnCrouchAndUnDraw;
    BYTE bUseBackToWall;
    BYTE bReload;
    BYTE bROF;
    BYTE bSpecialsChat;
    BYTE OldbSpecialsChat;
    BYTE bToggleUsing;
    BYTE oldbUsing;
    BYTE bToggleBTW;
    BYTE oldbUseBackToWall;
    BYTE bLogFiremode;
    BYTE NumberOfBigServerMoveToReSend;
    BYTE ePendingPhysics;
    BYTE PendingDiversInfo;
    BYTE Previous_BT_Up;
    BYTE Previous_BT_Down;
    BYTE bZoomIn;
    BYTE bZoomOut;
    BITFIELD bQuickTurn : 1;
    BITFIELD bAlreadyReceivedEventTopSynchro : 1;
    BITFIELD bCanListenSpyBulletedGuy : 1;
    BITFIELD bCanTalkToGuy : 1;
    BITFIELD bInstantRespawn : 1;
    BITFIELD bCrouchWithRoll : 1;
    BITFIELD bCanComputeRollButton : 1;
    BITFIELD bRollAction : 1;
    BITFIELD bWantsToMove : 1;
    BITFIELD bWaitingForReinit : 1;
    BITFIELD bGrabIsReleasing : 1;
    BITFIELD bCanCheckUsingButton : 1;
    BITFIELD bIsCharging : 1;
    BITFIELD bUse_OldTrame : 1;
    BITFIELD BT_UseJusteAppuye : 1;
    BITFIELD bFinDeChargeEnCours : 1;
    BITFIELD bCanStop : 1;
    BITFIELD bSnappedToTarget : 1;
    BITFIELD bAttTargetEnemy : 1;
    BITFIELD bNoReticule : 1;
    BITFIELD bLaserEtaitAllume : 1;
    BITFIELD AutoCenterView : 1;
    BITFIELD bCenteringView : 1;
    BITFIELD bElbowBackward : 1;
    BITFIELD bLaserPreviously : 1;
    BITFIELD bBinocularVision : 1;
    BITFIELD bChangeZoom : 1;
    BITFIELD bBinocularKick : 1;
    BITFIELD bJustWasHoldBreath : 1;
    BITFIELD BinocularBreathUp : 1;
    BITFIELD BinocularBreathRight : 1;
    BITFIELD bBinocularWaitForEndInspire : 1;
    BITFIELD bRemindDrawWeapon : 1;
    BITFIELD bBlockControlForJump : 1;
    BITFIELD bUsingNow : 1;
    BITFIELD bTeamVoiceChatState : 1;
    BITFIELD btoCought : 1;
    BITFIELD bTestBackFeetGrab : 1;
    BITFIELD bFindGE : 1;
    BITFIELD bVibrationActive : 1;
    BITFIELD bTransitionFinished : 1;
    BITFIELD bInvertVerticalAxis : 1;
    BITFIELD bForceFireMode : 1;
    BITFIELD bForceLaserFireMode : 1;
    BITFIELD bTestBoutonLache : 1;
    BITFIELD bForceExitFireMode : 1;
    BITFIELD bNewProfile : 1;
    BITFIELD bReadyToPlayAgain : 1;
    BITFIELD bViewingHelp : 1;
    BITFIELD bInSmoke : 1;
    BITFIELD bQuickGadgetQuery : 1;
    BITFIELD bWaistLedgeCanGoUnCrouch : 1;
    BITFIELD bTazered : 1;
    BITFIELD bJammered : 1;
    BITFIELD bPhysicsChangeWithinPhysics : 1;
    BITFIELD bEndOfFade : 1;
    BITFIELD bLineEffect : 1;
    BITFIELD bGameEnded : 1;
    BITFIELD bDebug_InfosSpec : 1;
    BITFIELD bInvertHorizontalAxisCamSpy : 1;
    BITFIELD bShootedPawn : 1;
    BITFIELD bLocalShootedPawn : 1;
    BITFIELD PlayerReady : 1;
    BITFIELD SlotsInitialized : 1;
    BITFIELD MuteInitialized : 1;
    BITFIELD bForceReplicationForSpecTarget : 1;
    BITFIELD AllPlayersAtStart : 1;
    BITFIELD bChangeROF : 1;
    BITFIELD bFirstPersonWithPawn : 1;
    BITFIELD bFastSpeed : 1;
    BITFIELD bEndGame : 1;
    BITFIELD bDedicatedServerinSpyingMode : 1;
    FLOAT fLastPressedUseButton;
    UClass *SpyGadgets[4];
    UClass *MercGadgets[4];
    UClass *SpyWeapon;
    UClass *MercWeapon;
    UBOOL eventbIsDamageVolumeSensitive();
    void eventFenceTop(FVector locationEnd, FRotator orientationEnd);
    void eventChangeLedge(INT iType, FVector P1, FVector P2);
    UBOOL eventMyNotifyLanded(FVector HitNormal, FLOAT fTimeLeft, AActor *LandedOn);
};

// SBase.SSavedMove, 0x310 bytes
class ASSavedMove : public AInfo {
public:
    virtual ~ASSavedMove();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASSavedMove *NextMove;
    FLOAT TimeStamp;
    BYTE SavedPhysics;
    BYTE ZoneConfig;
    FVector SavedLocation;
};

#endif
