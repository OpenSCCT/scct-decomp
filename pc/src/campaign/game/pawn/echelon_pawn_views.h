// echelon_pawn_views.h -- AEPawn with the methods that its own header lacks
// VIEW: a copy of AEPawn with more methods, to be joined with echelon_pawn.h. It takes the include guard of that
// header, so that a source reads one of the two.
#ifndef CAMPAIGN_GAME_PAWN_ECHELON_PAWN_H
#define CAMPAIGN_GAME_PAWN_ECHELON_PAWN_H

#include "../../actor/pawns.h"
#include "../../actor/actor.h"
#include "../event_names.h"

class UWeather;
class UTexture;
class UClass;
class AEVolume;
class AActor;
class AController;
class AEDummyActor;
class AEFlashLight;
class AEGameplayObject;
class AEInventoryItem;
class AEMachinery;
class AEPawn;
class AESpeechDispatcher;
class AEWeapon;
class AEchelonGameInfo;
class AEmitter;
class ANavMeshActor;
class UEEmotion;
class UEInventory;
class USound;
class UStaticMesh;
class USkeletalMeshInstance;

enum ETransitionNotifyType {
    TRANN_None,
    TRANN_WeaponSelect,
    TRANN_WeaponAway,
    TRANN_ItemSelect,
};

enum eAccInfo {
    EACC_NoBlock_Detach,
    EACC_NoBlock_NoDetach,
    EACC_Block_Detach,
    EACC_Block_NoDetach,
};

enum eBodySfx {
    EBSFX_None,
    EBSFX_FireLeft,
    EBSFX_FireRight,
    EBSFX_FireOther,
};

enum ECTEModes {
    ECTEM_Normal,
    ECTEM_GCTE,
    ECTEM_ICTE,
    ECTEM_TCTE,
};

enum EBodyFallLevel {
    BF_None,
    BF_Quiet,
    BF_Medium,
    BF_Loud,
    BF_Speed,
};

enum EAIControllerState {
    EAIS_Default,
    EAIS_Dead,
    EAIS_Unconscious,
};

// Echelon.EPawn.SAnimPack: 0x10 bytes
struct FSAnimPack {
    FName m_Relax;
    FName m_Wait;
    FName m_Walk;
    FName m_Jog;
};

// Echelon.EPawn.SAnimBlend: 0x18 bytes
struct FSAnimBlend {
    FName m_forward;
    FName m_backward;
    FName m_forwardLeft;
    FName m_backwardLeft;
    FName m_forwardRight;
    FName m_backwardRight;
};

// Echelon.EPawn.AnimSet: 0xb0 bytes
struct FAnimSet {
    FName m_WaitStand;
    FName m_WaitCrouch;
    FName m_MoveStand;
    FName m_MoveCrouch;
    FLOAT m_fMoveStandSpeed;
    FLOAT m_fMoveCrouchSpeed;
    FName m_AimLeft;
    FName m_AimRight;
    FName m_StandTurnLeftA;
    FName m_StandTurnLeftB;
    FName m_StandTurnLeftC;
    FName m_StandTurnLeftD;
    FLOAT m_fStLWalkAnimStartPos;
    FVector m_vStLRootPos;
    FName m_StandTurnRightA;
    FName m_StandTurnRightB;
    FName m_StandTurnRightC;
    FName m_StandTurnRightD;
    FLOAT m_fStRWalkAnimStartPos;
    FVector m_vStRRootPos;
    FName m_TurnOnSpotLeftA;
    FName m_TurnOnSpotLeftB;
    FName m_TurnOnSpotLeftC;
    FName m_TurnOnSpotRightA;
    FName m_TurnOnSpotRightB;
    FName m_TurnOnSpotRightC;
    FName m_CrouchTurnLeftA;
    FName m_CrouchTurnLeftB;
    FName m_CrouchTurnLeftC;
    FLOAT m_fCrLWalkAnimStartPos;
    FVector m_vCrLRootPos;
    FName m_CrouchTurnRightA;
    FName m_CrouchTurnRightB;
    FName m_CrouchTurnRightC;
    FLOAT m_fCrRWalkAnimStartPos;
    FVector m_vCrRRootPos;
};

// Echelon.EPawn.stAccessoryInfo: 0x1c bytes
struct FstAccessoryInfo {
    UClass *AccClass;  // class<Echelon.EAccessory>
    AEGameplayObject *AccPickedGo;
    BYTE AccInfo;  // eAccInfo
    UStaticMesh *AccMesh;
    FName AccTag;
    INT AccDummy;
    AEGameplayObject *AccGo;
};

// Echelon.EPawn.STransitionInfo: 0x1c bytes
struct FSTransitionInfo {
    FName TransitionState;
    FName ATransition;
    FName ATransitionTarget;
    FLOAT TransitionTime;
    FLOAT TransitionTween;
    DWORD bRootMotionTransition : 1;
    DWORD bTransitionWithRotation : 1;
    DWORD bBackwards : 1;
    BYTE NotifyType;  // ETransitionNotifyType
};

// Echelon.EPawn.stBodySfx: 0x8 bytes
struct FstBodySfx {
    AEmitter *BodyEmitter;
    BYTE BodySfx;  // eBodySfx
};

// Echelon.EPawn.stPillInfo: 0x8 bytes
struct FstPillInfo {
    INT DmgMod;
    FName Bone;
};

// Echelon.EPawn.SampleBrightness4Bones: 0x8 bytes
struct FSampleBrightness4Bones {
    FName BoneName;
    FLOAT Brightness;
};

// Echelon.EPawn.SDefend: 0x20 bytes
struct FSDefend {
    DWORD bUseDefend : 1;
    AActor *StaticPoint;
    AActor *CenterPoint;
    FLOAT DefendRadius;
    FLOAT GiveUpRadius;
    TArray<AActor *> CheckPoints;
};

// Echelon.EPawn.StressInfo: 0x10 bytes
struct FStressInfo {
    FLOAT HFieldOfView;
    FLOAT VFieldOfView;
    FLOAT MaxVisionDistance;
    FLOAT UpgradeFactor;
};

// Echelon.EPawn: 0x1618 bytes
class AEPawn : public APawn {
public:
    AEchelonGameInfo *eGame;
    UEInventory *FullInventory;
    AEGameplayObject *HandItem;
    AEFlashLight *Flashlight;
    AEInventoryItem *PendingItem;
    AEWeapon *CurrentWeapon;
    INT WeaponStance;
    INT WeaponHandedness;
    FVector TargetLocation;
    INT HavokPhantom;
    INT HavokRigidBody;
    FLOAT EPawn_PerfTimer;
    FLOAT StartSpasm;
    FLOAT m_LastSplashTime;
    AController *KnockedBy;
    BYTE BasicPhysics;  // EPhysics
    FStressInfo StressInfos[2];
    INT StressLevel;
    DWORD bHasHolster : 1;
    DWORD bNPCOnPlayer : 1;
    DWORD bPreUnconscious : 1;
    DWORD bIsInert : 1;
    DWORD bStrafeBack : 1;
    DWORD bIsStealth : 1;
    DWORD bIsSTW : 1;
    DWORD bIsCleanerDude : 1;
    DWORD bIsOtomo : 1;
    DWORD bIsShetland : 1;
    DWORD bIsMorgenholt : 1;
    DWORD bIsFriendly : 1;
    DWORD bKnockKills : 1;
    DWORD bNoGrabInteraction : 1;
    DWORD bNoCTE_OnMe : 1;
    DWORD bWasCrouched : 1;
    DWORD bInexperienced : 1;
    DWORD bWantsElec : 1;
    DWORD bIgnoreDamage : 1;
    DWORD BInspire : 1;
    DWORD bForcedRelaxPose : 1;
    DWORD m_topHanging : 1;
    DWORD m_topClimbing : 1;
    DWORD m_UseInertRot : 1;
    DWORD bLeftSideDoor : 1;
    DWORD bBlockedDoor : 1;
    DWORD bFacialAnimation : 1;
    DWORD bEyeAnimation : 1;
    DWORD bCloseEyes : 1;
    DWORD bBackward : 1;
    DWORD bGunUp : 1;
    DWORD bIsUsingStairs : 1;
    DWORD bResetToIdlePose : 1;
    DWORD m_bSetAnimPosition : 1;
    DWORD m_bCustomTweenTime : 1;
    DWORD m_bOverlayAnimActive : 1;
    DWORD m_bStopOverlayAnimationAtTargetRatio : 1;
    DWORD bDoNotSubscribeToChangedActorManager : 1;
    DWORD bDontPlayDamageAnim : 1;
    DWORD bPlayPreDeathAnim : 1;
    DWORD bAdditiveSet : 1;
    DWORD bIgnoreInitialPlayAnim : 1;
    DWORD bKeepNPCAlive : 1;
    DWORD bDoRealDamageToNPCs : 1;
    DWORD bDontPlayBarks : 1;
    DWORD bNoHearing : 1;
    DWORD bNoSeeing : 1;
    DWORD bIgnoreSearchRequest : 1;
    DWORD bNoVisualModifier : 1;
    DWORD bCannotStress : 1;
    DWORD bKilledByPlayer : 1;
    DWORD bKnockedByPlayer : 1;
    DWORD bLock : 1;
    DWORD bIsStunned : 1;
    DWORD bCanUseGasAnim : 1;
    DWORD CurrentFoot : 1;
    DWORD bCTEModeSwitch : 1;
    DWORD bInTransition : 1;
    DWORD wasRolled : 1;
    DWORD bUseThermalVision : 1;
    DWORD bNoMorePostSearchAttack : 1;
    DWORD bAmbientDamage : 1;
    DWORD m_BarkMouthOpen : 1;
    DWORD bNPCGrabbedHandled : 1;
    FLOAT fInertTime;
    FLOAT n1;
    FLOAT n2;
    FLOAT n3;
    FLOAT n4;
    FLOAT n5;
    FLOAT BAlphabreath;
    FLOAT BDelta;
    FLOAT BScared;
    FLOAT BHanged;
    FLOAT BMaxBreath;
    FLOAT BVel_timer;
    BYTE BVel_ind;
    FLOAT BVel[10];
    UEEmotion *Emotions;
    FLOAT ToRelaxTimeSt;
    FLOAT ToRelaxTimeCr;
    FLOAT RelaxTimer;
    FLOAT LastForceRelaxTimeStamp;
    FLOAT RotationSpeed;
    FLOAT InertSleep;
    INT numPulledOff;
    AEDummyActor *m_pDummy;
    FLOAT m_HeadNoiseTimer;
    FRotator m_HeadNoiseDir;
    FLOAT m_RightArmNoise;
    FLOAT m_RightArmNoiseTarget;
    FLOAT m_MainGunupNoiseTarget;
    FLOAT m_MainGunupNoise;
    FLOAT m_GunupNoiseTarget;
    FLOAT m_GunupNoise;
    FLOAT m_GrabColonelNoiseTarget;
    FLOAT m_GrabColonelNoise;
    FLOAT m_MirrorNoise;
    FLOAT m_MirrorNoiseTarget;
    FLOAT m_fDelayBetweenSeeEnemyMessages;
    FLOAT fStunnedTime;
    FLOAT fFragPercentageReaction;
    FLOAT fVisibilityDecreaseFactor;
    FLOAT fBulletDamage;
    FLOAT SearchAccuracy;
    FVector m_HoistOffset;
    FVector m_HoistCrOffset;
    FVector m_HoistFeetOffset;
    FVector m_HoistFeetCrOffset;
    FVector m_HoistWaistOffset;
    FVector m_HoistWaistCrOffset;
    FVector m_NLOutTopAnimOffset;
    FVector m_POutTopAnimOffset;
    BYTE m_currentHand;  // eClimbingHand
    FVector m_geoTopPoint;
    FVector m_geoBottomPoint;
    FVector m_geoNormal;
    FVector InertDest;
    FRotator InertRot;
    FLOAT TurnDegrees;
    FVector m_BedInOffset;
    FVector m_BedOutOffsetR;
    FVector m_BedOutOffsetL;
    FVector m_ChairInOffsetFront;
    FVector m_ChairInOffsetRight;
    FVector m_ChairInOffsetLeft;
    FVector m_ChairAnimOffsetFront;
    FVector m_ChairAnimOffsetRight;
    FVector m_ChairAnimOffsetLeft;
    FLOAT m_fAnimPosition;
    FLOAT m_fTweenTime;
    FLOAT NextBlinkTime;
    FLOAT NextEyeTime;
    INT NextEyeX;
    INT NextEyeY;
    INT EyeBoneIndex;
    FName EyeBoneName;
    FName UpperBodyBoneName;
    FName ToeRightBoneName;
    FName ToeLeftBoneName;
    FName HeadBoneName;
    FName NeckBoneName;
    FName RClavicleBoneName;
    FLOAT TargetRatio;
    FLOAT TargetMult;
    FLOAT m_fActualOverlayAnimRatio;
    FLOAT m_fTargetOverlayAnimRatio;
    FLOAT m_fOverlayAnimRatioSpeed;
    FLOAT m_fOverlayAnimGroundSpeed;
    FName m_OverlayAnimName;
    FName SpecialAnim;
    USound *m_BarkSound;
    FLOAT m_BarkMouthTimer;
    FLOAT m_BarkFixedTimeForCoop;
    TArrayNoInit<FstAccessoryInfo> Accessories;
    BYTE BarkBank;  // BarkClasses
    ANavMeshActor *PendingNavMesh;
    FName PendingSubNavMesh;
    UClass *BasicPatternClass;  // class<Echelon.EPattern>
    TArrayNoInit<UClass *> DynInitialInventory;  // class<Echelon.EInventoryItem>
    FLOAT TimeOfDeath;
    DWORD bNotAlteringPlayerIdentifiedStats : 1;
    DWORD bNotInStats : 1;
    DWORD bNotInStatsIfBodySeen : 1;
    DWORD bZeroStats : 1;
    AEPawn *PPartner;
    AEPawn *SPartner;
    FLOAT GunAccuracy;
    FLOAT MinGunAccuracy;
    FLOAT MaxGunAccuracy;
    DWORD bUseNonLethalWeapon : 1;
    DWORD bUseLethalWeapon : 1;
    FLOAT DyingGaspRadius;
    FLOAT KnockedGaspRadius;
    FLOAT ElectrocutedGaspRadius;
    FLOAT m_VisibilityConeAngle;
    FLOAT m_VisibilityMaxDistance;
    FLOAT m_VisibilityAngleVertical;
    DWORD bUseVisualModifier : 1;
    AEMachinery *Machinery;
    FSDefend DefendInfo;
    FLOAT m_fDamageAnimTimer;
    FAnimSet m_AnimSetA;
    FAnimSet m_AnimSetB;
    FAnimSet SpecialSetA;
    FAnimSet SpecialSetB;
    BYTE InitialAIState;  // EAIControllerState
    FVector RefVect;
    BYTE BaseMoveFlags;  // MoveFlags
    FLOAT IntuitionTime;
    AActor *KillerActor;
    AESpeechDispatcher *SpeechDispatcher;
    FLOAT VisAverageArray[10];
    INT CurrentVisIndex;
    INT CurrentYawDiff;
    USound *GearSoundFall;
    USound *GearBodyFall;
    USound *Sounds_Move;
    USound *Sounds_Barks;
    USound *Sounds_AttackMove;
    USound *Sounds_AttackGetDown;
    USound *Sounds_AttackStop;
    BYTE BodyFallType;  // EBodyFallLevel
    BYTE LastMaterial;  // ESurfaceType
    BYTE LastAction;  // ESoundAction
    USound *WalkieTalkie_Normal_Play;
    USound *WalkieTalkie_Normal_Stop;
    USound *WalkieTalkie_Dead_Play;
    USound *WalkieTalkie_Dead_Stop;
    INT YawTurnSpeed;
    INT TurnSpeed_Default;
    FLOAT MaxAimAngle_Default;
    FLOAT MaxLookAtAngle_Default;
    BYTE eCTEMode;  // ECTEModes
    FSAnimBlend ABlendMovement;
    FSAnimBlend ABlendMovementCrouch;
    FSAnimBlend ABlendFence;
    FSAnimBlend ABlendGrab;
    FSAnimBlend ABlendSniping;
    FSAnimBlend ABlendSnipingCrouch;
    FSAnimPack ABaseStAnim;
    FSAnimPack ABaseCrAnim;
    FSAnimPack AGCTEStAnims;
    FSAnimPack AGCTECrAnims;
    FSAnimPack AICTEStAnims;
    FSAnimPack AICTECrAnims;
    FSAnimPack ATCTEStAnims;
    FSAnimPack ATCTECrAnims;
    FName AFacialNeutral;
    FName AFacialAnger;
    FName AFacialSurprise;
    FName AFacialSmile;
    FName AFacialHate;
    FName AFacialFear;
    FName AFacialLaugh;
    FName AFacialScream;
    FName AFacialTired;
    FName AFacialStunned;
    FName AFacialPain;
    FName AFacialDead;
    FName AFacialSuffer;
    FName AFacialIntrigued;
    FName AStandUpF;
    FName AStandUpFGU;
    FName ASitDownF;
    FName AWaitSitT;
    FName AWaitSitS;
    FName ASitFront1R;
    FName ASitFront1L;
    FName ASitFront2;
    FName ASitFront3;
    FName ASitRight1R;
    FName ASitRight1L;
    FName ASitRight2;
    FName ASitRight3;
    FName ASitLeft1R;
    FName ASitLeft1L;
    FName ASitLeft2;
    FName ASitLeft3;
    FName ASittStFsBg;
    FName ASittStFsMd;
    FName AStandUpRightSide;
    FName AStandUpLeftSide;
    FName ASitWaitDesk;
    FName ABedLayDownR;
    FName ABedLayDownL;
    FName ABedGetUpL;
    FName ABedGetUpR;
    FName ABedGetUpQuickL;
    FName ABedGetUpQuickR;
    FName ABedWait;
    FName ABedScratch;
    FLOAT AWaitTweenTime;
    FName AWait;
    FName AWaitGD;
    FName AWaitGU;
    FName ARelax;
    FName AWaitIn;
    FName AWaitOut;
    FName AWaitCrouch;
    FName AWaitCrouchGD;
    FName AWaitCrouchGU;
    FName ARelaxCrouch;
    FName AWaitCrouchIn;
    FName AWalk;
    FName AWalkGD;
    FName AWalkGD_Light;
    FName AWalkGU;
    FName AWalkGU_Light;
    FName AWalkCrouch;
    FName AWalkCrouchGD;
    FName AWalkCrouchGD_Light;
    FName AWalkCrouchGU;
    FName AJogg;
    FName AJoggGD;
    FName AJoggGD_Light;
    FName AJoggGU;
    FName AJoggGU_Light;
    FName AJoggCrouch;
    FName AJoggCrouchGD;
    FName AJoggCrouchGU;
    FName AJoggNoGun;
    FName AJoggFast;
    FName AJoggFast_Light;
    FName AJoggStNmSl;
    FName AJoggStNmSl1_Light;
    FName AJgBgStNmSl;
    FName AJgBgStNmSl1_Light;
    FName AJgWtStNmFt;
    FName AJgWtStNmFt1_Light;
    FName AWalkStNmEd;
    FName AWalkStNmEd1_Light;
    FName AWkERStNmEd;
    FName AWkERStNmEd1_Light;
    FName AWkELStNmEd;
    FName AWkELStNmEd1_Light;
    FName AJoggStNmEd;
    FName AJoggStNmEd1_Light;
    FName AJgELStNmEd;
    FName AJgELStNmEd1_Light;
    FName AJgERStNmEd;
    FName AJgERStNmEd1_Light;
    FName AWalkStGDEd;
    FName AWalkStGDEd1_Light;
    FName AWkELStGDEd;
    FName AWkELStGDEd1_Light;
    FName AWkERStGDEd;
    FName AWkERStGDEd1_Light;
    FName AWalkStGURR;
    FName AWalkStGURR_Light;
    FName AWalkStNmRR;
    FName AWalkStNmRR_Light;
    FName ATrnWStNmRA;
    FName ATrnWStNmRB;
    FName ATrnWStNmRC;
    FName ATrnWStNmLA;
    FName ATrnWStNmLB;
    FName ATrnWStNmLC;
    FName ATrnWStNmLD;
    FName ATrnWStNmLD_Light;
    FName ATrnWStNmRD;
    FName ATrnWStNmRD_Light;
    FName ATrnWStNmRA_Light;
    FName ATrnWStNmRB_Light;
    FName ATrnWStNmRC_Light;
    FName ATrnWStNmLA_Light;
    FName ATrnWStNmLB_Light;
    FName ATrnWStNmLC_Light;
    FName ATrnWStGDLA;
    FName ATrnWStGDLB;
    FName ATrnWStGDLC;
    FName ATrnWStGDRA;
    FName ATrnWStGDRB;
    FName ATrnWStGDRC;
    FName ATrnWStGDLD;
    FName ATrnWStGDLD_Light;
    FName ATrnWStGDRD;
    FName ATrnWStGDRD_Light;
    FName ATrnWStGDLA_Light;
    FName ATrnWStGDLB_Light;
    FName ATrnWStGDLC_Light;
    FName ATrnWStGDRA_Light;
    FName ATrnWStGDRB_Light;
    FName ATrnWStGDRC_Light;
    FName ATrnOStGDLA;
    FName ATrnOStGDLB;
    FName ATrnOStGDLC;
    FName ATrnOStGDRA;
    FName ATrnOStGDRB;
    FName ATrnOStGDRC;
    FName ATrnOStGDLA_Light;
    FName ATrnOStGDLB_Light;
    FName ATrnOStGDLC_Light;
    FName ATrnOStGDRA_Light;
    FName ATrnOStGDRB_Light;
    FName ATrnOStGDRC_Light;
    FName ATrnOStNmLA;
    FName ATrnOStNmLB;
    FName ATrnOStNmLC;
    FName ATrnOStNmRA;
    FName ATrnOStNmRB;
    FName ATrnOStNmRC;
    FName ATrnOStNmLA_Light;
    FName ATrnOStNmLB_Light;
    FName ATrnOStNmLC_Light;
    FName ATrnOStNmRA_Light;
    FName ATrnOStNmRB_Light;
    FName ATrnOStNmRC_Light;
    FName AWkXLCrGDFd;
    FName AWkXRCrGDFd;
    FName AWkXLStGDFA;
    FName AWkXRStGDFA;
    FName AWkXLStGDFd;
    FName AWkXRStGDFd;
    FName AWkXLStGURR;
    FName AWkXRStGURR;
    FName AWkXLStNmRR;
    FName AWkXRStNmRR;
    FName AWalkStNmRS;
    FName AWalkStNmRS_Light;
    FName AWalkStGDFA;
    FName AWalkStGDFA_Light;
    FName AWalkStGDFB;
    FName AWalkStGDFB_Light;
    FName AWaitStressed;
    FName AWaitStressed_Light;
    FName AStopSt;
    FName AStopCr;
    FName ATurnRight;
    FName ATurnRightCrouch;
    FName ATurnRight180;
    FName ATurnRight180End;
    FName ATurnRightCr180;
    FName ATurnRightCr180End;
    FName AJumpForwardR;
    FName AJumpForwardL;
    FName AJumpStart;
    FName AFall;
    FName AFallQuiet;
    FName AFallFree;
    FName ALandHi;
    FName ALandLow;
    FName ALandQuiet;
    FName ALandAttack;
    FName APeekIn;
    FName APeekOut;
    FName APeekTran;
    FName APeekShoot;
    FName APeekThrow;
    FName ADamageHeadShotForward;
    FName ADamageHeadShotBack;
    FName ADamageChestForward;
    FName ADamageChestBack;
    FName ADamageChestLeft;
    FName ADamageChestRight;
    FName ADamageArmLeft;
    FName ADamageArmRight;
    FName ADamageLegLeft;
    FName ADamageLegRight;
    FName AHurtHandLeft;
    FName AHurtHandRight;
    FName AHurtFootLeft;
    FName AHurtFootRight;
    FName AHurtHead;
    FName ADeadHead;
    FName ADeadLegLeft;
    FName ADeadLegRight;
    FName ADeadArmLeft;
    FName ADeadArmRight;
    FName AStunBegin;
    FName AStunned;
    FName AStunEnd;
    FName ACough0;
    FName ACough1;
    FName ASearchBody;
    FName ASprayFire;
    FName APlaceWallMineBegin;
    FName APlaceWallMine;
    FName APlaceWallMineEnd;
    FName AReload;
    FName AReloadCrouch;
    FName ADoorOpenRt;
    FName ADoorOpenLt;
    FName ADoorTryOpenRt;
    FName ADoorTryOpenLt;
    FName ADoorOpenCautiousR;
    FName ADoorOpenCautiousL;
    FName ADoorOpenSlideR;
    FName ADoorOpenSlideL;
    FName ADoorOpenSlideFastR;
    FName ADoorOpenSlideFastL;
    FName ADoorOpenPeekR;
    FName ADoorOpenPeekL;
    FName ADoorOpenKick;
    FName ABackWait;
    FName ABackPeekR;
    FName ABackPeekL;
    FName ARetinalScanBegin;
    FName ARetinalScan;
    FName ARetinalScanEnd;
    FName AKeyPadPress;
    FName ANLUpRight;
    FName ANLUpLeft;
    FName ANLOutBottomRight;
    FName ANLOutBottomLeft;
    FName ANLTopUpLeft;
    FName ANLTopUpRight;
    FName ANLInTop;
    FName ANLTopDownRight;
    FName ANLInBottom;
    FName ANLWaitLeft;
    FName ANLWaitRight;
    FName ANLWaitTop;
    FName ANLSlideDown;
    FName ANLSlideDownBegin;
    FName ANLSlideDownEnd;
    FName ANLTopGetOutStart;
    FName ANLTopGetOutEndNm;
    FName ANLTopGetOutEndGunOut;
    FName ARappelWait;
    FName ASplitWait;
    FName ASplitWaitSm;
    FName AGrabStart;
    FName AGrabWait;
    FName AGrabSqeeze;
    FName AGrabRetinalStart;
    FName AGrabRetinalWait;
    FName AGrabRetinalEnd;
    FName AGrabReleaseKnock;
    FName ARecover;
    FName AReviveBody;
    FName ACheckDeadBody;
    FName AThrowGrenade;
    FName AAlarmInteract;
    FName ALightSwitchInteract;
    FName ALookForward;
    FName ALookLeft;
    FName ALookRight;
    FName ALookDownwards;
    FName ALookUpwards;
    FName ALookBackwards;
    FName ALookStGDFa;
    FName AReacStGDFd;
    FName AReacStGDFd_Light;
    FName AReacStNmZZ;
    FName AWhatStNmNt;
    FName ADiveStGDBF;
    FName ADivePrGDEF;
    FName ADivePrGURo;
    FName ADivePrGURd;
    FName ADivePrGDNt;
    FName ADivePrGUNt;
    FName ADivePrGUFr;
    FName ADiveStGDBF_Run;
    FName AReloCrGUNt;
    FName AReloStGUNt;
    FName AReloCrPkNt;
    FName AReloStPkNt;
    FName AConvStNmTA;
    FName AConvStNmTB;
    FName AFlarStGDBg;
    FName AFlarStGDBgRelax;
    FName AFlarStGDSh;
    FName AFlareArmUp;
    FName AFlareThrow;
    FName AShotCrGuNt;
    FName AShotStGuNt;
    FName AShotCrPkLt;
    FName AShotCrPkRt;
    FName AShotStPkRt;
    FName AShotStPkLt;
    FName AWaitCrPkFd;
    FName AWaitStPkFd;
    FName APeekCrGDFd;
    FName APeekStGDFd;
    FName APeekCrTrUp;
    FName APeekCrBgLt;
    FName APeekCrEdLt;
    FName APeekCrTrLt;
    FName APeekStBgLt;
    FName APeekStEdLt;
    FName APeekStTrLt;
    FName APeekCrBgRt;
    FName APeekCrEdRt;
    FName APeekCrTrRt;
    FName APeekStBgRt;
    FName APeekStEdRt;
    FName APeekStTrRt;
    FName AThroCrPkLt;
    FName AThroCrPkRt;
    FName AThroStPkLt;
    FName AThroStPkRt;
    FName AThroCrGUDn;
    FName AThroStGUDn;
    FName APeekCrTrLt_Light;
    FName APeekCrTrRt_Light;
    FName APeekCrTrUp_Light;
    FName APeekStTrLt_Light;
    FName APeekStTrRt_Light;
    FName ABackStAlBL_Light;
    FName ABackStAlBR_Light;
    FName ABackStAlRd;
    FName ABackStAlNt;
    FName ABackStAlNL;
    FName ABackStAlNL_Light;
    FName ABackStAlBL;
    FName ABackStAlNR;
    FName ABackStAlNR_Light;
    FName ABackStAlBR;
    FName ABackStAlGl;
    FName ABackStAlGr;
    FName ASignStGUFd;
    FName ASignStGULt;
    FName ASignStGURt;
    FName ASignStGUXX;
    FName ATurnToFront;
    FName ATurnToFront_Light;
    FName ATurnToBack;
    FName ATurnToBack_Light;
    FName AReacRnWt;
    FName AReacSpWt;
    FName ADrawFlashlightRelax;
    FName ADrawFlashlightDown;
    FName ADrawFlashlightGD;
    FName ADrawFlashlightGDDown;
    FName AReactStressedBack;
    FName AReactStressedFront;
    FName AReactStressedLeft;
    FName AReactStressedRight;
    FName AReactRight;
    FName AReactRight_Light;
    FName AReactLeft;
    FName AReactLeft_Light;
    FName AReactFront;
    FName AReactFast;
    FName AReactGrenade;
    FName AReactExplo;
    FName AReactExploB;
    FName AInertTrans;
    FName AHolsterGun;
    FName ARadioCall;
    FName AWalkStNmSw;
    FName AWalkStGDSw;
    FName AFlashlightAdd_GU;
    FName AFlashlightAdd_Nm;
    FName AFlashlightAdd_Pk;
    FName AFlashlightAdd_GUCr;
    FName AFlashlightAdd_PkCr;
    FName AFlashlightAdd_PkCrShootL;
    FName AFlashlightAdd_PkCrShootR;
    FName AFlashlightAdd_PkStShootL;
    FName AFlashlightAdd_PkStShootR;
    FName ASignFollow;
    FName ASignCome;
    FName AElectrocution;
    FName AElectrocutionStand;
    FName AElectrocutionLaid;
    FName AElectrocutionSit;
    FName AReacStNmCU;
    FName AJumpStDnBg;
    FName AJumpStDnBgH;
    FName AJumpStDnNt;
    FName AJumpStDnEd;
    FName WeaponBone;
    FName TwoHandAwayBone;
    FName FlareBlendBone;
    TArrayNoInit<FSTransitionInfo> TransitionQueue;
    TArrayNoInit<FSampleBrightness4Bones> PawnSampleBrightness;
    FColor RelevantAmbientColor;
    TArrayNoInit<AActor *> RelevantLights;
    INT InitialHealth;
    FstPillInfo PillLookupTable[18];
    FLOAT IdleTime;
    AEmitter *BreathEmitter;
    FLOAT RollSpeed;
    INT m_hLipSynchData;
    FstBodySfx BodyEffects[5];
    FLOAT EffectTimer;
    FLOAT AmbientDamagePerSeconds;
    FLOAT AmbientDamageFromFire;
    FLOAT ResidualAmbientDamage;
    INT rightFootDirtyness;
    INT leftFootDirtyness;
    INT currentDirtynessFactor;

    virtual ~AEPawn() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();  // 8: 0x27e0a0
    virtual void NoiseMotion(FLOAT DeltaSeconds);  // 28: 0x2852d0
    virtual void PlayOwnedSound(USound *Sound, BYTE Slot);  // 30: 0x284f50
    virtual void HavokListenerContactAdded(hkContactPointAddedEvent &event);  // 39: 0x287110
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);  // 44: 0x289dd0
    virtual void VirtualSlot66(INT);  // 66: 0x281d50
    virtual void VirtualSlot67(INT, INT);  // 67: 0x281da0
    virtual void VirtualSlot75();  // 75: 0x28a960
    virtual void VirtualSlot77(const FVector &OldLocation, const FCoords &NewCoords);  // 77: 0x27d520
    virtual void PostBeginPlay();  // 81: 0x28ad80
    virtual void PlayAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT TweenTime, INT Option4, INT Option5,
        INT Option6, INT Option7);  // 103: 0x27bd10
    virtual void VirtualSlot115(INT);  // 115: 0x27bc20
    virtual FLOAT GetActorLuminosity(UBOOL bCalculateAllPointsNow = 0);  // 122: 0x27f170
    virtual UBOOL CheckVisibilityCone(FVector &Point);  // 123: 0x27f4b0
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);  // 124: 0x2880b0
    virtual UBOOL SeePoint(FVector &Point, AActor *TargetActor);  // 125: 0x27f6e0
    virtual void SetActorLightInformation(TArray<AActor *> &ActorLights,
        FColor &AmbientColor);  // 126: 0x28b450
    virtual void AIEventCallBack(const FEAIEvent &pAEAIEvent);  // 127: 0x27bc60
    virtual UBOOL CollectTextures(TArray<UTexture *> &tex,
        const FZoneBits *_zonebits = 0);  // 142: 0x2811e0
    virtual void ApplyDamageImpulse(BYTE DamageType, INT PillIndex, const FVector &Impulse,
        const FVector &Center, UBOOL HighImpact = 0, UBOOL SemiHighImpact = 0);  // 145: 0x282420
    virtual void ApplyWeather(FWeatherState *_ws);  // 148: 0x281680
    virtual void TouchRain(UWeather *poWeather = 0);  // 150: 0x27d110
    virtual void UnTouchRain(UWeather *poWeather = 0);  // 151: 0x27d120
    virtual void VirtualSlot158();  // 158: 0x28c510
    virtual void VirtualSlot168(INT, INT);  // 168: 0x27f320
    virtual void SendPostAttackPatternEvent();  // 177: 0x28c4d0
    virtual void VirtualSlot179(INT, INT, INT, INT, INT, INT, INT, INT, INT);  // 179: 0x27d570
    virtual void VirtualSlot181(INT, INT, INT, INT, INT, INT, INT, INT, INT);  // 181: 0x2830a0
    virtual void VirtualSlot182(INT, INT, INT, INT, INT, INT, INT);  // 182: 0x27f7c0
    virtual void VirtualSlot183();  // 183: 0x27bce0
    virtual void VirtualSlot185(INT, INT, INT, INT, INT);  // 185: 0x27bd20

    // New virtual functions, with their slots.
    virtual void ChooseDeath(INT PillTag, const FVector &Momentum, EDamageType DamageType);  // 190: 0x28c4e0
    virtual BYTE IsFading();  // 191: 0x284ee0
    virtual FLOAT GetMoveSpeed(INT MoveFlag);  // 192: 0x27bd30
    virtual void GetEyeInfo(FVector &EyeLocation, FVector &EyeDirection,
        FCoords *pEyeCoords = 0);  // 193: 0x287eb0
    virtual UBOOL CheckNearVision(FVector &Point, INT EnemyIndex);  // 194: 0x28c4f0
    virtual FLOAT GetPointLuminosity(FVector &Point);  // 195: 0x27bc30
    virtual void SampleBrightness();  // 196: 0x27f0d0
    virtual void CollectPoints(TArray<FVector> &Points);  // 197: 0x287cf0
    virtual void VirtualSlot198(INT);  // 198: 0x287b20
    virtual void SetFacial(FName FacialName, FLOAT Strength, FLOAT Time, BYTE bFirstPair);  // 199: 0x284060
    virtual void VirtualSlot200(INT);  // 200: 0x27ba70
    virtual void VirtualSlot201(INT);  // 201: 0x27ef90
    virtual void VirtualSlot202();  // 202: 0x27bbc0
    virtual void ApplyHavokImpulse(INT havokIndex, const FVector &Impulse);  // 203: 0x27e600
    virtual void VirtualSlot204();  // 204: 0x28c500
    virtual void RemoveMesh();  // 205: 0x27d780
    virtual void RestoreMesh();  // 206: 0x27d860
    virtual void GetFeetLocation(FVector &Feet);  // 207: 0x27d820

    void execHavokReturnSkeletalActorToAnimationSystem(FFrame &Stack, void *const Result);
    void execGetPelvinSpineOrigin(FFrame &Stack, void *const Result);
    void execChooseDeath(FFrame &Stack, void *const Result);
    void execReachedDestination(FFrame &Stack, void *const Result);
    void execExitRootMotion(FFrame &Stack, void *const Result);
    void execPlayAnimOnly(FFrame &Stack, void *const Result);
    void execLoopAnimOnly(FFrame &Stack, void *const Result);
    void execBlendAnimOverCurrent(FFrame &Stack, void *const Result);
    void execPlayBlend(FFrame &Stack, void *const Result);
    void execPlayMove(FFrame &Stack, void *const Result);
    void execPlayWait(FFrame &Stack, void *const Result);
    void execSetFacial(FFrame &Stack, void *const Result);
    void execIsAnimPastFrame(FFrame &Stack, void *const Result);
    void execIsAnimTweening(FFrame &Stack, void *const Result);
    void execCopyAnimation(FFrame &Stack, void *const Result);
    void execFromHavokToAnim(FFrame &Stack, void *const Result);
    void execGetNumDummyAttachs(FFrame &Stack, void *const Result);
    void execGetAnchorForLocation(FFrame &Stack, void *const Result);
    void execArePointsConnected(FFrame &Stack, void *const Result);
    void execLookAt(FFrame &Stack, void *const Result);
    void execAimAt(FFrame &Stack, void *const Result);
    void execRecoil(FFrame &Stack, void *const Result);
    void execRollPawn(FFrame &Stack, void *const Result);
    void execStartLipSynch(FFrame &Stack, void *const Result);
    void execSetTweenTarget(FFrame &Stack, void *const Result);
    void execGetMoveSpeed(FFrame &Stack, void *const Result);
    void execRotateTowardsRotator(FFrame &Stack, void *const Result);
    void execGetBlendParams(FFrame &Stack, void *const Result);
    void execResetToIdlePose(FFrame &Stack, void *const Result);
    void execForceRelax(FFrame &Stack, void *const Result);
    void execResetRelax(FFrame &Stack, void *const Result);
    void execApplyHavokImpulse(FFrame &Stack, void *const Result);
    void execApplyHavokSpasm(FFrame &Stack, void *const Result);
    void execManageEffect(FFrame &Stack, void *const Result);
    void execAttenuateEffect(FFrame &Stack, void *const Result);
    void execToggleLight(FFrame &Stack, void *const Result);
    void execShowFlashlight(FFrame &Stack, void *const Result);
    void execDropItem(FFrame &Stack, void *const Result);
    void execDropAttachedItems(FFrame &Stack, void *const Result);
    void execFadeAll(FFrame &Stack, void *const Result);
    void execSetNumFeetIKFloorNormal(FFrame &Stack, void *const Result);
    void execTagAnim(FFrame &Stack, void *const Result);
    void execClearTagAnim(FFrame &Stack, void *const Result);
    void execSpawnSplash(FFrame &Stack, void *const Result);
    void execGetAttachedItems(FFrame &Stack, void *const Result);
    void execGetDummyAttachedItems(FFrame &Stack, void *const Result);
    void execStartMouthMotion(FFrame &Stack, void *const Result);
    void execStopMouthMotion(FFrame &Stack, void *const Result);
    void execIsDisableFeetIKFlag(FFrame &Stack, void *const Result);
    void execIsFading(FFrame &Stack, void *const Result);
    void execDropDummyAttachItems(FFrame &Stack, void *const Result);
    void execIsBodyEffected(FFrame &Stack, void *const Result);
    void execBreathReset(FFrame &Stack, void *const Result);
    void execSetRunningState(FFrame &Stack, void *const Result);
    void execGetRotationVector(FFrame &Stack, void *const Result);
    void execDestroyHavokShape(FFrame &Stack, void *const Result);
    void execCreateHavokShape(FFrame &Stack, void *const Result);
    void execEyeBlink(FFrame &Stack, void *const Result);
    void execGetAnchor(FFrame &Stack, void *const Result);
    void execIsPawnTalking(FFrame &Stack, void *const Result);
    void execPlayLanding(FFrame &Stack, void *const Result);
    void execAddExtraLinkTest(FFrame &Stack, void *const Result);
    void execResetRootBone(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x27c450
    void GetAnimSet(INT MoveFlag, FAnimSet &Set);
    // 0x27c290; names without a script native of the same name are invented
    void UpdateLastAction();
    // 0x27d130
    void StartOverlayAnim(FName AnimName, FLOAT GroundSpeed, FLOAT Ratio, FLOAT TargetRatio, FLOAT
        RatioSpeed, FLOAT Position, bool bStopAtTarget);
    // 0x27dbd0
    void RemoveMeshOfNPC();
    // 0x27dc30
    void RestoreMeshOfNPC();
    // 0x27fac0
    UBOOL InterpolateYaw(const FRotator &Current, const FRotator &Target, FRotator &NewRotation, INT
        turnSpeed, FLOAT Damping);
    // 0x27fd00
    void FadeOutBlendChannels(UBOOL bUpper);
    // 0x282f50
    UBOOL HasRootAnimation();
    // 0x283b70
    void FadeChannel(INT Channel, FLOAT Alpha, FLOAT Time);
    // 0x284b40
    bool AreFeetApart();
    // 0x284b80
    bool CanRelax();
    // 0x285270
    UBOOL HasNoFlag2000();
    // 0x27c220
    void SpawnSplashEmitter(UClass *EmitterClass, const FVector &Location, FVector &Normal);
    // 0x27e210
    void LookAt(eLookAtType Type, const FVector &viewDir, const FVector &originalDir, FLOAT
        minHoriAngle, FLOAT maxHoriAngle, FLOAT minVertAngle, FLOAT maxVertAngle);
    // 0x27e2e0
    void AimAt(eAimAtType Type, const FVector &viewDir, const FVector &originalDir, FLOAT
        minHoriAngle, FLOAT maxHoriAngle, FLOAT minVertAngle, FLOAT maxVertAngle);
    // 0x27e680
    void Recoil(const FVector &aimDir, FLOAT RecoilStrength, FLOAT RecoilAngle, FLOAT Alpha, FLOAT
        FadeIn, FLOAT FadeOut);
    // 0x27f9a0
    UBOOL RotateTowardsRotator(const FRotator &Target, INT turnSpeed, FLOAT Damping);
    // 0x280220
    void ResetRelax(FLOAT in_time);
    // 0x280340
    void StartLipSynch(USound *_hSound, INT Channel);
    // 0x2808f0
    ANavigationPoint *GetAnchorForLocation(FVector oLocation);
    // 0x280d30
    INT GetSurfaceUnderFoot(UMaterial **Material, AActor **Actor, FVector *Location, FVector
        *Normal);
    // 0x281950
    void DropAttachedItems(UBOOL bUnknown);
    // 0x27f030
    FLOAT PlayZoneSound(BYTE Slot, INT Unknown1, INT Unknown2);
    // 0x283fc0
    void BlendHead(FLOAT Alpha1, FLOAT Time1, FLOAT Alpha2, FLOAT Time2);
    // 0x2849a0
    void UpdateWaiting(FName Waiting, UBOOL bRelax);
    // 0x2836e0
    void FadeAll(FLOAT in_alpha, FLOAT in_time);
    // 0x283a30
    void LoopAnimOnly(const FName &Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bBackward, UBOOL
        bContinueAtFrame, UBOOL bSkipTweenTarget);
    UBOOL IsBodyEffected();
    // 0x283c30
    void PlayBlend(const FSAnimBlend &anims, FRotator lookDir, FVector moveDir, const FLOAT
        &minForwardRatio, const FLOAT &TweenTime, UBOOL noloop);
    // 0x284290
    void PlayMove(const FSAnimBlend &anims, FRotator lookDir, FVector moveDir, const FLOAT
        &TweenTime, UBOOL FBNeg, UBOOL LRNeg, UBOOL FFNeg, FLOAT Rate);
    // 0x284760
    void ResetToIdlePose(FLOAT in_framepct, FLOAT in_tween, UBOOL in_snapExtraChannel);
    // 0x284a50
    void ForceRelax(FLOAT inalpha, FLOAT InTime);
    // 0x287070
    void GetPelvinSpineOrigin(FVector &pelvis, FVector &spine);
    // 0x287370
    void UpdateBodyEffect(INT Index);
    // 0x287520
    void AttenuateEffect(FLOAT attChances, INT nbSfxToAttenuate);
    // 0x287640
    void ShowFlashlight(UBOOL bShow);
    // 0x288870
    void PlayWait(FLOAT turnSpeed, FLOAT waitTween, UBOOL in_snapanims);
    // 0x28ac70
    void ToggleLight(UBOOL bOn);
    // 0x28b680
    void PlayAnimOnly(const FName &Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bBackward, UBOOL
        bContinueAtFrame, UBOOL bNoResetAction, UBOOL bNoFade);
    // 0x28b810
    void BlendAnimOverCurrent(const FName &Sequence, FLOAT BlendStrength, FName BoneName, FLOAT
        Rate, FLOAT TweenTime, INT Channel, UBOOL bBackward, FLOAT BlendTime, UBOOL in_loop, FLOAT
        in_pauseatframe);

    // Methods without an entry in echelon_pawn.h. Their names are invented.
    void RollWhileCarried(const FRotator &Current, INT WantedRoll, FRotator &NewRotation);      // 0x27ba80
    void GetDefaultGoalLocation(FVector &Place);                                                // 0x27bc90
    UBOOL IsInAttack();                                                                         // 183: 0x27bce0
    void StopMoveChannels(USkeletalMeshInstance *Instance);                                     // 0x27bda0
    void LeaveStaticBlend(USkeletalMeshInstance *Instance, FLOAT TweenTime, bool bRestart);      // 0x27be40
    void HoldFootDown(USkeletalMeshInstance *Instance, bool bCrouch);                           // 0x27bf40
    void ResetAnimSet(FAnimSet &Set);                                                           // 0x27d010
    INT GetEffectSide(FLOAT Side);                                                              // 0x27d190
    FName GetEffectBone(const eBodySfx &BodySfx, INT Index);                                        // 0x27d1d0
    void StopSpeech(BYTE Type);                                                                 // 0x27f0a0
    UBOOL IsRelaxDelayOver(FLOAT Delay);                                                        // 0x2802a0
    void BreathReset();                                                                         // 0x280740
    ANavigationPoint *GetAnchor();                                                              // 0x280840
    void UpdateHavokDriven(FLOAT DeltaTime);                                                      // 0x2802d0
    void DropAttachedItem(AActor *Item);                                                        // 0x281c30
    void DropDummyAttachItems();                                                                // 0x281c80
    void FadeOutBlends();                                                                       // 0x282080
    void SetRootLocked(UBOOL bLocked);                                                          // 0x283a00
    UBOOL IsWeaponAimedAt(const FVector &Target, UBOOL bSkip);                                  // 0x27f370
    UBOOL IsWatchedByPlayer(UBOOL bAnyDistance, UBOOL bCheckView);                              // 0x27fdb0
    UBOOL HandleStimulus(AActor *Cause, FVector Place, AActor *Target, UBOOL bAttackOnly, UBOOL bHurt);   // 182
    // Who stands on what. The names are invented.
    AActor *TraceUnderFoot(const INT &Foot, FVector &HitLocation, FVector &HitNormal, UMaterial **Material,
                           UPrimitive **Primitive);                                             // 0x280ad0
    INT GetGroundKind();                                                                        // 0x280f30
    void SelectAnimSets(INT MoveFlag);                                                          // 0x281300
    void RollPawn(INT Wanted);                                                                  // 0x27ea70
    void EyeBlink();                                                                            // 0x2803b0
    void UpdateRelaxPose(USkeletalMeshInstance *Instance);                                      // 0x27ff90
    FVector GetEdgeDirection();                                                                 // 0x27ec00
    void AddGoal(BYTE GoalType, AActor *Target, FName Tag, FName Anim, AActor *Focus, ANavMeshActor *NavMesh,
                 FName SubNavMesh, BITFIELD bWake, BYTE WaitFlag);                              // 181: 0x2830a0
    void StartOwnedSound(USound *Sound, INT Channel);                                           // 30: 0x284f50
    void UpdateSplash();                                                                        // 0x284fa0
    void SpecialTick(FLOAT DeltaTime);                                                          // 75: 0x28a960
    // 0x283370
    void ExitRootMotion(FName Sequence);
    // 0x2845b0
    void BlendIntoWalk(USkeletalMeshInstance *Instance, bool bKeepBlend, bool bCrouched);
    // 0x2848e0
    void StartWalk(USkeletalMeshInstance *Instance, bool bCrouched);
    // 0x28afb0
    UBOOL FindHandedAnim(FName &Sequence);
    // 0x28b600
    void MatchHandedness(FName &Sequence);
    // 0x288e40
    void PlayMovement();
    void GetWeaponPlace(INT &Handedness, UBOOL &bUseHandIK, FVector &Place, FRotator &Turn, FVector &HandPlace,
        FRotator &HandTurn, FName &Bone, FVector &BonePlace, FRotator &BoneTurn);               // 179: 0x27d570

    // Events that the scripts define.
    void eventSpecialTick(FLOAT DeltaTime)
    {
        struct {
            FLOAT DeltaTime;
        } Parms;
        Parms.DeltaTime = DeltaTime;
        ProcessEvent(FindFunctionChecked(ECHELON_SpecialTick), &Parms);
    }
    void eventUpdateAnimationSet(BYTE NewMoveFlags, UBOOL bForceUpdate)
    {
        struct {
            BYTE NewMoveFlags;
            UBOOL bForceUpdate;
        } Parms;
        Parms.NewMoveFlags = NewMoveFlags;
        Parms.bForceUpdate = bForceUpdate;
        ProcessEvent(FindFunctionChecked(ECHELON_UpdateAnimationSet), &Parms);
    }
    void eventPlayWaitingBlend(FVector ForwardDirection, FVector FocusDirection, FLOAT YawDiff, FLOAT TweenTime)
    {
        struct {
            FVector ForwardDirection;
            FVector FocusDirection;
            FLOAT YawDiff;
            FLOAT TweenTime;
        } Parms;
        Parms.ForwardDirection = ForwardDirection;
        Parms.FocusDirection = FocusDirection;
        Parms.YawDiff = YawDiff;
        Parms.TweenTime = TweenTime;
        ProcessEvent(FindFunctionChecked(ECHELON_PlayWaitingBlend), &Parms);
    }
    void eventSetVolumeZone(UBOOL bEntering, AEVolume *Volume)
    {
        struct {
            UBOOL bEntering;
            AEVolume *Volume;
        } Parms;
        Parms.bEntering = bEntering;
        Parms.Volume = Volume;
        ProcessEvent(FindFunctionChecked(ECHELON_SetVolumeZone), &Parms);
    }
    UBOOL eventPlayAnimNoMovement(FName Sequence, FLOAT Rate, FLOAT TweenTime, UBOOL bBackward)
    {
        struct {
            FName Sequence;
            FLOAT Rate;
            FLOAT TweenTime;
            UBOOL bBackward;
            UBOOL ReturnValue;
        } Parms;
        Parms.Sequence = Sequence;
        Parms.Rate = Rate;
        Parms.TweenTime = TweenTime;
        Parms.bBackward = bBackward;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_PlayAnimNoMovement), &Parms);
        return Parms.ReturnValue;
    }
    void eventUpdatePeekingAnimationSet(INT bIsRight, UBOOL bCrouch, UBOOL bBTW)
    {
        struct {
            INT bIsRight;
            UBOOL bCrouch;
            UBOOL bBTW;
        } Parms;
        Parms.bIsRight = bIsRight;
        Parms.bCrouch = bCrouch;
        Parms.bBTW = bBTW;
        ProcessEvent(FindFunctionChecked(ECHELON_UpdatePeekingAnimationSet), &Parms);
    }
    UBOOL eventIsExtraWaiting(INT F)
    {
        struct {
            INT F;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        Parms.F = F;
        ProcessEvent(FindFunctionChecked(ECHELON_IsExtraWaiting), &Parms);
        return Parms.ReturnValue;
    }
    void eventCheckForTransition(BYTE NewMoveFlags)
    {
        struct {
            BYTE NewMoveFlags;
        } Parms;
        Parms.NewMoveFlags = NewMoveFlags;
        ProcessEvent(FindFunctionChecked(ECHELON_CheckForTransition), &Parms);
    }
    BYTE eventUpdateMoveFlagState(BYTE NewMoveFlags, UBOOL _bForceAware)
    {
        struct {
            BYTE NewMoveFlags;
            UBOOL _bForceAware;
            BYTE ReturnValue;
        } Parms;
        Parms.NewMoveFlags = NewMoveFlags;
        Parms._bForceAware = _bForceAware;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_UpdateMoveFlagState), &Parms);
        return Parms.ReturnValue;
    }
    void eventGetRandomWaitAnim(FName &ReturnName)
    {
        struct {
            FName ReturnName;
        } Parms;
        Parms.ReturnName = ReturnName;
        ProcessEvent(FindFunctionChecked(ECHELON_GetRandomWaitAnim), &Parms);
        ReturnName = Parms.ReturnName;
    }
    void eventSetDammageAnims(UBOOL bShortAnim)
    {
        struct {
            UBOOL bShortAnim;
        } Parms;
        Parms.bShortAnim = bShortAnim;
        ProcessEvent(FindFunctionChecked(ECHELON_SetDammageAnims), &Parms);
    }
    void eventAddAmbientDamage(INT Ambient, INT Fire)
    {
        struct {
            INT Ambient;
            INT Fire;
        } Parms;
        Parms.Ambient = Ambient;
        Parms.Fire = Fire;
        ProcessEvent(FindFunctionChecked(ECHELON_AddAmbientDamage), &Parms);
    }
    void eventPreCarrySetup(UBOOL reverse)
    {
        struct {
            UBOOL reverse;
        } Parms;
        Parms.reverse = reverse;
        ProcessEvent(FindFunctionChecked(ECHELON_PreCarrySetup), &Parms);
    }
    void eventTransition_ItemSelect(AEInventoryItem *NewItem)
    {
        struct {
            AEInventoryItem *NewItem;
        } Parms;
        Parms.NewItem = NewItem;
        ProcessEvent(FindFunctionChecked(ECHELON_Transition_ItemSelect), &Parms);
    }
    FLOAT eventGetAnimBlendAlpha(INT Channel)
    {
        struct {
            INT Channel;
            FLOAT ReturnValue;
        } Parms;
        Parms.Channel = Channel;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetAnimBlendAlpha), &Parms);
        return Parms.ReturnValue;
    }
    FName eventGetAnimName(INT Channel)
    {
        struct {
            INT Channel;
            FName ReturnValue;
        } Parms;
        Parms.Channel = Channel;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetAnimName), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventIsJumpingForward()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsJumpingForward), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventShouldPlaySpecialWait()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_ShouldPlaySpecialWait), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventIsReloading()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsReloading), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventCheckForSettingOffFeetIK()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_CheckForSettingOffFeetIK), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventRotateTowardsPosition(FVector Target, INT turnSpeed)
    {
        struct {
            FVector Target;
            INT turnSpeed;
            UBOOL ReturnValue;
        } Parms;
        Parms.Target = Target;
        Parms.turnSpeed = turnSpeed;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_RotateTowardsPosition), &Parms);
        return Parms.ReturnValue;
    }
    void eventAttachWeaponToHand(UBOOL bAttachAwayBone)
    {
        struct {
            UBOOL bAttachAwayBone;
        } Parms;
        Parms.bAttachAwayBone = bAttachAwayBone;
        ProcessEvent(FindFunctionChecked(ECHELON_AttachWeaponToHand), &Parms);
    }
    void eventPlayCommBarks(INT iType)
    {
        struct {
            INT iType;
        } Parms;
        Parms.iType = iType;
        ProcessEvent(FindFunctionChecked(ECHELON_PlayCommBarks), &Parms);
    }
    UBOOL eventIsWaiting()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsWaiting), &Parms);
        return Parms.ReturnValue;
    }
    void eventSelectWeapon(UBOOL bSelectOneHanded)
    {
        struct {
            UBOOL bSelectOneHanded;
        } Parms;
        Parms.bSelectOneHanded = bSelectOneHanded;
        ProcessEvent(FindFunctionChecked(ECHELON_SelectWeapon), &Parms);
    }
    void eventGenerateAINoise(USound *Snd, BYTE iAction, BYTE iSurface, FLOAT speed)
    {
        struct {
            USound *Snd;
            BYTE iAction;
            BYTE iSurface;
            FLOAT speed;
        } Parms;
        Parms.Snd = Snd;
        Parms.iAction = iAction;
        Parms.iSurface = iSurface;
        Parms.speed = speed;
        ProcessEvent(FindFunctionChecked(ECHELON_GenerateAINoise), &Parms);
    }
    void eventAI_AttachNotify()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_AI_AttachNotify), 0);
    }
    void eventTransition_WeaponAway()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_Transition_WeaponAway), 0);
    }
    void eventTransition_WeaponSelect()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_Transition_WeaponSelect), 0);
    }
    UBOOL eventIsHurt()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsHurt), &Parms);
        return Parms.ReturnValue;
    }
    void eventSwitchAnims()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_SwitchAnims), 0);
    }
    UBOOL eventICanBark()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_ICanBark), &Parms);
        return Parms.ReturnValue;
    }
    INT eventGetWeaponHandedNess()
    {
        struct {
            INT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_GetWeaponHandedNess), &Parms);
        return Parms.ReturnValue;
    }
    void eventTagFR()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_TagFR), 0);
    }
    void eventTagFLR()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_TagFLR), 0);
    }
    void eventTagFL()
    {
        ProcessEvent(FindFunctionChecked(ECHELON_TagFL), 0);
    }
    FVector eventGetSplashPos()
    {
        struct {
            FVector ReturnValue;
        } Parms;
        Parms.ReturnValue = FVector(0, 0, 0);
        ProcessEvent(FindFunctionChecked(ECHELON_GetSplashPos), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventCanSplash()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_CanSplash), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventIsTransitionQueueEmpty()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ECHELON_IsTransitionQueueEmpty), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AEPawn, L"Echelon")
};

extern UBOOL GRemoveUnusedMeshes;  // 0x112327e4, the name is invented

#endif // CAMPAIGN_GAME_PAWN_ECHELON_PAWN_H
