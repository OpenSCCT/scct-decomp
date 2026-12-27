// spawns.h -- the pawns of both teams
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// IsBlockedBy, NotifyAnimEnd, TickSimulated, TickSpecial, startNewPhysics,
// UpdateMovementAnimation, ResetWalkingChannels, ResetLocomotionChannels, AnimateHanging,
// AnimateAgainstWall, AnimateClimbing, AnimateGrabbed, physWalkingSimulated, FindClimbables,
// ResetCollisionToDefault, ChooseDeathDirection, physReposition, physRepositionnal,
// placeOnVandammePos, physFollowParent, physFallingRotated, ActionsWereSent, PlayWakeAnimation,
// PlayWalkingAction, PlayDeathAnimation, PlayDamageAnimation, PlayJumpAnimation,
// PlayLandAnimation, SetLedgeAnimations, SetFenceAnimations, PlayRollAnimation,
// PlayRollUpAnimation, SetHorizontalPipeAnimations, SetProneHorizontalPipeAnimations,
// StartActionRootMotion, CheckPipeTop, CheckLedgeGrab, ExecuteReceivedActions, UpdateLeftPart,
// FindGadgetOfClass, LandFrom, StandUp, GetHoistType, FindSHLStart, MoveAlongLadder,
// StartWakeRootMotion.
#ifndef VERSUS_GAME_PAWN_SPAWNS_H
#define VERSUS_GAME_PAWN_SPAWNS_H

#include "../../actor/pawn.h"

class AEmitter;
class ASDisk;
class ASFlag;
class ASGadTorche;
class ASGadTorcheLaser;
class ASGadget;
class ASGamePlayObject;
class ASGoggleBeam;
class ASWeapon;
class ASWeaponAttaque;
class ASWeaponDefenseDummy;
class FGeometricElement;

// SBase.SBasePawn, 0xb60 bytes
class ASBasePawn : public APawn {
public:
    virtual ~ASBasePawn();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL IsBlockedBy(const AActor *Other) const;
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void PreNetReceive(FActorStateRecord *Out);
    virtual void PostNetReceive(FActorStateRecord *Old);
    virtual void NotifyAnimEnd(INT Channel);
    virtual void TickSimulated(FLOAT DeltaTime);
    virtual void TickSpecial(FLOAT DeltaTime);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);
    virtual void setPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &NewFloorV);
    virtual void performPhysics(FLOAT DeltaTime);
    virtual void processLanded(const FVector &HitNormal, AActor *HitActor, FLOAT RemainingTime,
        INT Iterations);
    virtual void physFalling(FLOAT DeltaTime, INT Iterations);
    virtual void EndRootMotion();
    virtual void physWalking(FLOAT DeltaTime, INT Iterations);
    virtual void startNewPhysics(FLOAT DeltaTime, INT Iterations);
    virtual void Crouch(UBOOL bClientSimulation);
    virtual void UpdateMovementAnimation(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void MyDoJump();
    void CompressActions(INT &Low, INT &High, INT ActionA, INT ActionB, INT ActionC, INT ActionD,
        INT ActionE, INT ActionF, BYTE Extra);
    void UnCompressActions(INT Low, INT High, INT &ActionA, INT &ActionB, INT &ActionC,
        INT &ActionD, INT &ActionE, INT &ActionF, BYTE &Extra);
    void LookAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHoriAngle,
        FLOAT MaxHoriAngle, FLOAT MinVertAngle, FLOAT MaxVertAngle);
    void AimAt(INT Type, const FVector &ViewDir, const FVector &OriginalDir, FLOAT MinHoriAngle,
        FLOAT MaxHoriAngle, FLOAT MinVertAngle, FLOAT MaxVertAngle);
    void ResetWalkingChannels();
    void ResetLocomotionChannels();
    void AnimateHanging(FLOAT DeltaTime, FLOAT Horizontal, FLOAT Vertical);
    void AnimateAgainstWall(FLOAT DeltaTime);
    void AnimateClimbing(FLOAT DeltaTime);
    void AnimateGrabbed(FLOAT DeltaTime);
    void physWalkingSimulated(FLOAT DeltaTime, INT Iterations);
    FVector CheckForLedges(FVector AccelDir, FVector Delta, FVector GravDir, INT &bCheckedFall,
        AActor *&OldBase);
    void physVandamme(FLOAT DeltaTime, INT Iterations);
    void FindClimbables(FGeometricElement *&Current, FGeometricElement *&Next);
    void physLedge(FLOAT DeltaTime, INT Iterations);
    void physRootMotion(FLOAT DeltaTime);
    void ClientDistantMoveSmooth(const FVector &Delta);
    void ResetCollisionToDefault();
    BYTE UnCrouch(UBOOL bTest);
    void SetZipSpeed();
    BYTE UnZipSpeed(UBOOL bTest);
    BYTE SetColAfterPipe4(UBOOL bTest);
    void SetColForPipe4();
    INT ChooseDeathAnimation(const FVector &Direction);
    INT ChooseDeathDirection(INT Direction);
    INT CheckFence(FVector &Normal, AActor **Wall, const FVector &Position, FVector *HitLocation);
    void physOnVerticalPlane(FLOAT DeltaTime, INT Iterations);
    void physLinear(FLOAT DeltaTime, INT Iterations);
    void calcVelocity(const FVector &AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
        INT bFluid, INT bBrake);
    void physOnPipeH(FLOAT DeltaTime);
    void physOnPipe(FLOAT DeltaTime);
    void physReposition(FLOAT DeltaTime);
    void physRepositionnal(FLOAT DeltaTime);
    void placeOnVandammePos();
    UBOOL physFollowParent(FLOAT DeltaTime, INT Iterations, UBOOL bTest);
    void physOnLadder(FLOAT DeltaTime);
    void physFallingRotated(FLOAT DeltaTime, INT Iterations, FRotator DeltaRotation);
    void ActionsWereSent();
    void ExecuteAction(INT Action);
    void PlayWakeAnimation();
    void PlayWalkingAction(INT Action);
    void PlayDeathAnimation(INT Direction);
    void PlayDamageAnimation(INT Action);
    void PlayJumpAnimation(INT Action);
    void PlayLandAnimation(INT Action);
    void SetLedgeAnimations();
    void SetFenceAnimations();
    void PlayRollAnimation();
    void PlayRollUpAnimation();
    void PlayAnimWithBlend(INT Channel, FName Sequence, FLOAT BlendTime, FLOAT Rate);
    void SetHorizontalPipeAnimations();
    void SetProneHorizontalPipeAnimations();
    BYTE StartActionRootMotion(INT Action, FVector MoveAfter, FLOAT Yaw);
    BYTE CheckPipeTop(UBOOL bUnused, FLOAT Up, BYTE bCrouched);
    INT CheckLedgeGrab(BYTE Mode);
    void ExecuteReceivedActions(INT *Actions, INT NumActions);
    void UpdateLeftPart();
    ASGadget *FindGadgetOfClass(UClass *GadgetClass);
    UBOOL LandFrom(const FVector &HitNormal, AActor *HitActor, FLOAT RemainingTime, INT Iterations);
    void StandUp();
    void ReinitBecauseOfDivergences();
    INT GetHoistType(FGeometricElement *Ledge, FVector Start, FRotator Facing, UBOOL bThroughPawns);
    BYTE FindHoistClimbType(FGeometricElement *Ledge, FVector Start, FVector Direction,
        UBOOL bThroughPawns, UBOOL bQuickCheck);
    UBOOL FindSHLStart(FGeometricElement *Ledge, FVector &Start, FVector &Direction,
        UBOOL bThroughPawns);
    UBOOL CheckIfCanStartSHL(FVector &Start, FVector &Direction, FVector &Out1, FVector &Out2,
        UBOOL bThroughPawns);
    void MoveAlongLadder(FVector &Move, const FVector &OldLocation, FLOAT Hang, FLOAT DeltaTime);
    void StartWakeRootMotion();

    // Events: each calls the script function of its name.
    void eventSendZipPToServer();
    void eventRemoveBTWArmControl();
    void eventAnimateBTW();
    void eventNotifyQuickLaunch();
    void eventBeginStickySkin();
    void eventevStickyShockSfx(UBOOL bSpawn);
    void eventExecuteActionForGoggle(INT Action);
    void eventEvSetWeaponLoaded(INT num);
    void eventRestoreSkins();
    void eventBeginPhosphoSkin(FLOAT Time);
    void eventPlayFirstPersonDamage(INT TheAction);
    void eventSendActions();
    void eventSetEMF();
    void eventTestAndSetEMFVisible();

    // Functions that scripts call.
    void execAimAt(FFrame &Stack, void *const Result);
    void execCanSetColAfterPipe4(FFrame &Stack, void *const Result);
    void execCanUnCrouch(FFrame &Stack, void *const Result);
    void execCanUnZipSpeed(FFrame &Stack, void *const Result);
    void execCheckFence(FFrame &Stack, void *const Result);
    void execCheckIfCanStartSHL(FFrame &Stack, void *const Result);
    void execChooseDeathAnimation(FFrame &Stack, void *const Result);
    void execClientDistantMoveSmooth(FFrame &Stack, void *const Result);
    void execCompressActions(FFrame &Stack, void *const Result);
    void execDetectedByMarqueurSpy(FFrame &Stack, void *const Result);
    void execExecuteAction(FFrame &Stack, void *const Result);
    void execFindGadgetType(FFrame &Stack, void *const Result);
    void execFindHoistClimbType(FFrame &Stack, void *const Result);
    void execFinishReloadAnimation(FFrame &Stack, void *const Result);
    void execInitializeBasicActions(FFrame &Stack, void *const Result);
    void execLookAt(FFrame &Stack, void *const Result);
    void execMovePawn(FFrame &Stack, void *const Result);
    void execMyDoJump(FFrame &Stack, void *const Result);
    void execNativeExecuteReceivedActionForServer(FFrame &Stack, void *const Result);
    void execNativeTick(FFrame &Stack, void *const Result);
    void execReinitBecauseOfDivergences(FFrame &Stack, void *const Result);
    void execUnCompressActions(FFrame &Stack, void *const Result);

    FVector vGrabOffset;
    FVector vMoveAfterRM;
    FVector vSpeedAfterRM;
    FVector m_prevPos;
    USound *SoundStopSpeedPipe;
    FVector m_NormalArmsZone;
    FVector m_LedgeGrabArmsZone;
    FVector m_HandOverHandArmsZone;
    FVector m_NarrowLadderArmsZone;
    FVector m_PipeArmsZone;
    FVector m_ZipLineArmsZone;
    FVector m_FenceArmsZone;
    FVector m_NormalFeetZone;
    FVector m_CrouchedFeetZone;
    FVector m_CurrentArmsZone;
    FVector m_CurrentFeetZone;
    FVector m_geoNormal;
    FVector ZipP1;
    FVector ZipP2;
    FVector LastZipP;
    FVector NewZipP1;
    FVector NewZipP2;
    FVector vVandammePos;
    FVector vWallJumpDir;
    FVector vBackFeetNormal;
    FVector ReceivedVelocity;
    FVector ErrorDistance;
    FVector NormErrDist;
    FVector vDeltaMove;
    AActor *UsedObject;
    AActor *PreviousUsedObject;
    FRotator ReceivedRotation;
    FLOAT fSmoothTime;
    FLOAT fDistantTurnRate;
    UMaterial *MAT_SelfIlluminated;
    AEmitter *FlicFloc;
    ASBasePawn *m_InteractionTarget;
    ASBasePawn *m_AttackTarget;
    ASBasePawn *m_AttackedBy;
    ASBasePawn *m_PawnNoMoreGrabbed;
    ASBasePawn *m_PawnToTerminate;
    INT iLastWakeTime;
    FLOAT fPhysReposLinearSpeed;
    INT rRotAfterRM;
    INT SpecialYaw;
    FLOAT FootStepsVolume;
    FLOAT LocalFootStepsVolume;
    FLOAT Shock_FreezeDuration;
    FLOAT Shock_Duration[15];
    FLOAT Shock_AmplitudeCoeff;
    FLOAT Shock_SpeedCoeffWhenFreezeStop;
    FLOAT Shock_HeadShotHudSfxDuration;
    AActor *Shock_SfxActors[7];
    ASGamePlayObject *HandItem;
    ASFlag *CarriedFlag;
    TArrayNoInit<ASDisk *> Disks;
    FLOAT PhosphoSkinTime;
    INT iLastWalkTime;
    FLOAT ZCDecal[16];
    BYTE IK_Type;
    BYTE IK_Type_Previous;
    BYTE IK_Type_LastTick;
    BYTE IK_TypeBeforeDamage;
    BYTE StrkType;
    INT sAction;
    INT AllActions[6];
    INT iNbAction;
    INT iNbActionInTable;
    INT iNbActionForDistantClient;
    INT iNbActionsSent;
    FLOAT fTimeOfLastActionChange;
    FLOAT fRepTimeOfLastActionChange;
    FLOAT fOldTimeOfLastActionChange;
    FLOAT fBlendCoeffRunAnim;
    FLOAT fBlendCoeffWalkAnim;
    BYTE iNbAmmoToReload;
    FLOAT JumpZ_SHL;
    FLOAT JumpX_SHL;
    FLOAT LowLimitForSlowCrouchOnly;
    FLOAT HighLimitForFastCrouchOnly;
    FLOAT LowLimitForWalkOnly;
    FLOAT HighLimitForRunOnly;
    FName AWaitCrIn0;
    FName AWaitCrOut0;
    FName AWaitCr0;
    FName AWalkCrFd0;
    FName AJoggCrFd0;
    FName AWalkCrRt0;
    FName AWalkCrTurnRt0;
    FName AWaitCrIn2;
    FName AWaitCrOut2;
    FName AWaitCr2;
    FName AWalkCrFd2;
    FName AJoggCrFd2;
    FName AWalkCrRt2;
    FName AWalkCrTurnRt2;
    FName ADamageStChestBack0;
    FName ADamageStChestForward0;
    FName ADamageStChestLeft0;
    FName ADamageStChestRight0;
    FName ADamageStArmRight0;
    FName ADamageStArmLeft0;
    FName ADamageStLegLeft0;
    FName ADamageStLegRight0;
    FName ADamageStElectric0;
    FName ADamageStChestBack2;
    FName ADamageStChestForward2;
    FName ADamageStChestLeft2;
    FName ADamageStChestRight2;
    FName ADamageStArmRight2;
    FName ADamageStArmLeft2;
    FName ADamageStLegLeft2;
    FName ADamageStLegRight2;
    FName ADamageStElectric2;
    FName ADamageCrChestBack0;
    FName ADamageCrChestForward0;
    FName ADamageCrChestLeft0;
    FName ADamageCrChestRight0;
    FName ADamageCrArmRight0;
    FName ADamageCrArmLeft0;
    FName ADamageCrLegLeft0;
    FName ADamageCrLegRight0;
    FName ADamageCrElectric0;
    FName ADamageCrChestBack2;
    FName ADamageCrChestForward2;
    FName ADamageCrChestLeft2;
    FName ADamageCrChestRight2;
    FName ADamageCrArmRight2;
    FName ADamageCrArmLeft2;
    FName ADamageCrLegLeft2;
    FName ADamageCrLegRight2;
    FName ADamageCrElectric2;
    FName ADrawCrouch2H;
    FName AUnDrawCrouch2H;
    FName ADrawStand2H;
    FName AUnDrawStand2H;
    FName AWaitSt0;
    FName AWalkStFd0;
    FName AWalkStRt0;
    FName AWalkStTurnRt0;
    FName AWaitSt2;
    FName AWalkStFd2;
    FName AWalkStRt2;
    FName AWalkStLt2;
    FName AWalkStTurnRt2;
    FName AJumpForwardR;
    FName AJumpForwardL;
    FName AJumpStart;
    FName AFall;
    FName AFall2H;
    FName AFallFree;
    FName AFallQuiet;
    FName ALandHi;
    FName ALandLow;
    FName ALandQuiet;
    FName ALandHi2H;
    FName ALandLow2H;
    FName ALandQuiet2H;
    FName ARunStFd2;
    FName ARunStFd0;
    FName ADeathStForward;
    FName ADeathStBack;
    FName ADeathStLeft;
    FName ADeathStRight;
    FName ADeathStDown;
    FName ADeathCrForward;
    FName ADeathCrBack;
    FName ADeathCrLeft;
    FName ADeathCrRight;
    FName ADeathCrDown;
    FName ADeathStForward2H;
    FName ADeathStBack2H;
    FName ADeathStLeft2H;
    FName ADeathStRight2H;
    FName ADeathStDown2H;
    FName ADeathCrForward2H;
    FName ADeathCrBack2H;
    FName ADeathCrLeft2H;
    FName ADeathCrRight2H;
    FName ADeathCrDown2H;
    FName AWakeStForward;
    FName AWakeStBack;
    FName AWakeStLeft;
    FName AWakeStRight;
    FName AWakeStDown;
    FName AWakeCrForward;
    FName AWakeCrBack;
    FName AWakeCrLeft;
    FName AWakeCrRight;
    FName AWakeCrDown;
    FName AWakeStForward2H;
    FName AWakeStBack2H;
    FName AWakeStLeft2H;
    FName AWakeStRight2H;
    FName AWakeStDown2H;
    FName AWakeCrForward2H;
    FName AWakeCrBack2H;
    FName AWakeCrLeft2H;
    FName AWakeCrRight2H;
    FName AWakeCrDown2H;
    FLOAT DamageLookupTable[15];
    FLOAT DamageSnipeLookupTable[15];
    FLOAT Fell_MinHeightForDmg;
    FLOAT Fell_MaxHeightForDmg;
    FLOAT Fell_MaxHeightForBigLand;
    FLOAT FootDirtyness;
    FLOAT DecreaseFootDirtyness;
    FColor StepColor;
    FName RightAnim;
    FName ForwardAnim;
    FName RunAnim;
    FName TurnAnim;
    FName CopyForwardAnim;
    FName CopyRightAnim;
    FName CopyRunAnim;
    FName LeftAnim;
    FLOAT RunningSpeed;
    FLOAT GrabbingSpeed;
    FLOAT fWalkSpeedLimit;
    FLOAT fRunSpeedLimit;
    ASGoggleBeam *GoggleBeam;
    FLOAT m_NormalArmsRadius;
    FLOAT m_LedgeGrabArmsRadius;
    FLOAT m_HandOverHandArmsRadius;
    FLOAT m_NarrowLadderArmsRadius;
    FLOAT m_PipeArmsRadius;
    FLOAT m_ZipLineArmsRadius;
    FLOAT m_FenceArmsRadius;
    FLOAT m_NormalFeetRadius;
    FLOAT m_CrouchedFeetRadius;
    FLOAT m_CurrentArmsRadius;
    FLOAT m_CurrentFeetRadius;
    INT nJumpNumber;
    FLOAT fBlendTimeWithC0;
    INT ChannelForBlendWithC0;
    FLOAT fLastRootMotionTimeCalled;
    INT iYawPitchFromView;
    INT iDesiredYawPitch;
    INT iSavedDesiredYawPitch;
    INT iReceivedDesiredYawPitch;
    INT iSmoothDifYaw;
    INT iLockRootMotionType;
    FLOAT ZipHeight;
    FLOAT Pipe4Height;
    FLOAT Pipe4DecalCol;
    FLOAT fOldFrame;
    FLOAT InRainHeatIntensity;
    FLOAT HeatTransitionTime;
    ASWeapon *MyWeapon;
    ASGadget *MyGadget;
    ASGadget *PadUpGadget;
    ASGadget *SelectedGadget;
    AActor *CurrentRainVolume;
    INT iMyPitch;
    INT ClientSmoothFlags;
    FLOAT fTimeSpy;
    FLOAT TimeSpyBullet;
    FLOAT iTeamSpying;
    FLOAT fTimeOfFeetLedge;
    BYTE RootMotionAdditionnalPhysics;
    BYTE TypeLedge;
    BYTE ZoneConfig;
    BYTE ZoneConfigForClient;
    BYTE WeaponLoaded;
    BYTE DesiredGlassEffect;
    FLOAT SlopeGlassEffect;
    FLOAT BGlassEffect;
    FLOAT GlassEffectEnergyUsePerTick;
    FLOAT PerturbationDuration;
    FLOAT PerturbationStartTime;
    FLOAT PerturbationValue;
    FLOAT PerturbationDefaultValue;
    INT CeilingDustMinSpeed;
    BYTE PipHFire;
    BYTE BTW;
    BYTE OldBTW;
    BYTE SPawnType;
    FLOAT TimerLog;
    ASBasePawn *PoisonnedBy;
    BITFIELD bKeepLocalVandammePos : 1;
    BITFIELD bGasMask : 1;
    BITFIELD bPoisonned : 1;
    BITFIELD bStillGrabbed : 1;
    BITFIELD bNoReposAtEnd : 1;
    BITFIELD bInternalChangePhysics : 1;
    FLOAT fPoisonned_HealthLostPerSecond;
    FLOAT bHealthDecrease;
    BITFIELD bReadyForShortLadder : 1;
    BITFIELD bReadyForHoistClimb : 1;
    BITFIELD bCanBeGrabbed : 1;
    BITFIELD bForceSpied : 1;
    BITFIELD bQuickGadgetHasBegun : 1;
    BITFIELD replicateGadgets : 1;
    BITFIELD bStickyShocking : 1;
    BITFIELD bGogglesUp : 1;
    BITFIELD bUsingCamNetwork : 1;
    BITFIELD bCanBeTerminated : 1;
    BITFIELD bStickyShockedInTheHead : 1;
    BITFIELD bReverseRM : 1;
    BITFIELD bUseAdditionnalPhysicsForRepos : 1;
    BITFIELD bServerControlsRepos : 1;
    BITFIELD bLyingOnGround : 1;
    BITFIELD bNoRunAnimation : 1;
    BITFIELD bActionsSendByServerMove : 1;
    BITFIELD bActionsHasBeenSentByServerMove : 1;
    BITFIELD bActionsSendWithVelocity : 1;
    BITFIELD bIsRolling : 1;
    BITFIELD bIsZipSpeed : 1;
    BITFIELD bSleeping : 1;
    BITFIELD bIsPipe4Decal : 1;
    BITFIELD bIsLeftPart : 1;
    BITFIELD bIsStopped : 1;
    BITFIELD bCanStop : 1;
    BITFIELD bBeginSpecial12Anim : 1;
    BITFIELD bInvertNextLeftPart : 1;
    BITFIELD bControlArmForVandamme : 1;
    BITFIELD bWeaponTransit : 1;
    BITFIELD bNoInterpoleSimulatedRotation : 1;
    BITFIELD bDidWeTurnABone : 1;
    BITFIELD bSpyBulletOn : 1;
    BITFIELD bDetectedByHBS : 1;
    BITFIELD bBinocularsOn : 1;
    BITFIELD bWet : 1;
    BITFIELD bStickySkinned : 1;
    INT aGadgetType[4];
    INT aNbChargesGad0;
    INT aNbChargesGad1;
    INT aNbChargesGad2;
    INT aNbChargesGad3;
    INT aNbChargesGad_Mate_A0;
    INT aNbChargesGad_Mate_A1;
    INT aNbChargesGad_Mate_A2;
    INT aNbChargesGad_Mate_A3;
    INT aIDGad_Mate_A0;
    INT aIDGad_Mate_A1;
    INT aIDGad_Mate_A2;
    INT aIDGad_Mate_A3;
    ASBasePawn *aBackPackOwner_A;
    INT aNbChargesGad_Mate_B0;
    INT aNbChargesGad_Mate_B1;
    INT aNbChargesGad_Mate_B2;
    INT aNbChargesGad_Mate_B3;
    INT aIDGad_Mate_B0;
    INT aIDGad_Mate_B1;
    INT aIDGad_Mate_B2;
    INT aIDGad_Mate_B3;
    ASBasePawn *aBackPackOwner_B;
    BYTE FindReachableHoist(class FGeometricElement *Ledge, FVector Start, FVector Direction, UBOOL bThroughPawns);
    void eventHitBySpyBullet(INT Team);
    void eventSetDesiredGlassValue(BYTE DesiredValue, FLOAT Duration);
};

// SBase.SPAWNDEFENSE, 0xb80 bytes
class ASPAWNDEFENSE : public ASBasePawn {
public:
    virtual ~ASPAWNDEFENSE();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execMyCheckBob(FFrame &Stack, void *const Result);

    BITFIELD bDebug : 1;
    ASWeaponDefenseDummy *WeaponDummy;
    BITFIELD bLaserOn : 1;
    FLOAT CrouchingBob;
    FLOAT WalkingBob;
    ASGadTorche *Torche;
    ASGadTorcheLaser *TorcheLaser;
    FLOAT BaseCrouchEyeHeight;
};

// SBase.SPawnAttaque, 0xba4 bytes
class ASPawnAttaque : public ASBasePawn {
public:
    virtual ~ASPawnAttaque();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execComputeEnergyLevel(FFrame &Stack, void *const Result);
    void execTickNative(FFrame &Stack, void *const Result);

    ASWeaponAttaque *WeaponDummy;
    FLOAT EnergyRefill;
    FLOAT HealthRefill;
    FLOAT MinTimeHealthRefill;
    FLOAT NextBloodSplatTime;
    FLOAT BloodDropStartTime;
    FLOAT CurrentBloodDropPerSecond;
    FLOAT BloodDropPerSecond;
    FLOAT BloodDropDuration;
    FLOAT MinBloodDropPerSecond;
    FLOAT BloodDropDecreaseDuration;
    INT EnergyLevelMax;
    INT EnergyRefillAmount;
    FLOAT EnergyLevel;
    INT NbPointsRefillable;
    INT NbPointsRefilledPerSecond;
    BITFIELD bSwitchLaserWhenDraw : 1;
};

#endif
