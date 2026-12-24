// pawns.h -- APawn, a body that a controller moves
#ifndef CAMPAIGN_ACTOR_PAWNS_H
#define CAMPAIGN_ACTOR_PAWNS_H

#include "actor.h"
#include "../engine/event_names.h"

class UClass;
class ANavMeshActor;
class AActor;
class AController;
class AEAIZone;
class ANavigationPoint;
class APawn;
class AZoneInfo;
class UMaterial;
class UMesh;
class UMeshAnimation;
class UPrimitive;
class FRenderInterface;

// Engine.Pawn.sAction: 0x8 bytes
struct FsAction {
    AActor *ObjectRef;
    DWORD Unbreakable : 1;
};

// Engine.Pawn.SPatternTrigger: 0x8 bytes
struct FSPatternTrigger {
    FName PatternID;
    FName JumpLabel;
};

// Engine.Pawn.MeshBoneDirector: 0x9c bytes
struct FMeshBoneDirector {
    BYTE Bone;
    BYTE IsTransFadingIn;
    BYTE IsTurnFadingIn;
    INT Flags;
    FName BoneName;
    FRotator Turn;
    FVector Trans;
    FLOAT TurnAlpha;
    FLOAT TransAlpha;
    FLOAT TurnFadeIn;
    FLOAT TransFadeIn;
    FLOAT TurnFadeOut;
    FLOAT TransFadeOut;
    FCoords SavedCoords;
    FCoords Trafo;
};

extern UBOOL GPawnZoneChanged;          // 0x111b206c, set when a pawn enters another zone; name invented

// Engine.Pawn: 0x6d8 bytes
class APawn : public AActor {
public:
    AController *Controller;
    DWORD bWantsToCrouch : 1;
    DWORD bIsCrouched : 1;
    DWORD bIsProne : 1;
    DWORD bIsStuck : 1;
    DWORD bIsDog : 1;
    DWORD bBodyArmor : 1;
    DWORD m_bHelmetOn : 1;
    DWORD bInvisible : 1;
    DWORD bProjHit : 1;
    DWORD bCanCrouch : 1;
    DWORD bCanJump : 1;
    DWORD bCanWalk : 1;
    DWORD bCanFallWalk : 1;
    DWORD bIgnorePawnsCollision : 1;
    DWORD ApplyPhysicVolumeDamage : 1;
    DWORD RDActive : 1;
    DWORD bRemoveJesusPose : 1;
    FLOAT DesiredSpeed;
    FLOAT MaxDesiredSpeed;
    FVector m_prevPos;
    FRotator m_prevRot;
    FLOAT AvgPhysicsTime;
    FLOAT MeleeRange;
    ANavigationPoint *Anchor;
    FLOAT GroundSpeed;
    FLOAT AirSpeed;
    FLOAT AccelRate;
    FLOAT JumpZ;
    FLOAT AirControl;
    FLOAT WalkingPct;
    FLOAT MaxFallSpeed;
    FLOAT MovementRatio;
    FLOAT SoundWalkingRatio;
    FLOAT BaseEyeHeight;
    FLOAT EyeHeight;
    FVector Floor;
    FLOAT CrouchHeight;
    FLOAT CrouchRadius;
    FLOAT StandHeight;
    FLOAT StandRadius;
    FLOAT ProneHeight;
    FLOAT ProneRadius;
    FLOAT OldZ;
    UClass *ControllerClass;  // class<Engine.AIController>
    BYTE OldPhysics;  // EPhysics
    INT OldRotYaw;
    FVector OldAcceleration;
    FLOAT LinearSpeed;
    FLOAT AngularSpeed;
    FVector m_locationStart;
    FVector m_locationEnd;
    FRotator m_orientationStart;
    FRotator m_orientationEnd;
    DWORD m_validFence : 1;
    DWORD NONoisewhenCrouched : 1;
    TArrayNoInit<AZoneInfo *> ExtraReachableZones;
    TArrayNoInit<INT> ReachableZones;
    FVector m_TraceHitLocation[3];
    FVector m_TraceHitNormal[3];
    UMaterial *m_TraceHitMaterial[3];
    AActor *m_TraceHitActor[3];
    UPrimitive *m_TraceHitPrimitive[3];
    FLOAT m_TraceLastTick[3];
    INT Health;
    DWORD m_bIgnoreGas : 1;
    DWORD bDisableAI : 1;
    DWORD bGhost : 1;
    AEAIZone *CurrentEAIZone;
    DWORD bCanTriggerAlarmWithoutPanel : 1;
    DWORD bCanUseFlashlight : 1;
    DWORD bUseNightVision : 1;
    BYTE GroupID;
    BYTE InitialGroupID;
    FsDefaultBehavior Default;
    FsDefaultBehavior PostSearch;
    FsDefaultBehavior PostAttack;
    DWORD bNewBehaviorAsBeenApplied : 1;
    FSPatternTrigger PreSearchT;
    FSPatternTrigger PostSearchT;
    FSPatternTrigger PreAttackT;
    FSPatternTrigger PostAttackT;
    TArrayNoInit<FsAction> PreSearchA;
    TArrayNoInit<FsAction> PostSearchA;
    TArrayNoInit<FsAction> PreAttackA;
    TArrayNoInit<FsAction> PostAttackA;
    DWORD bCanUseRetinalScanner : 1;
    DWORD bCanUseKeyPad : 1;
    DWORD bCanClimbLadders : 1;
    DWORD bCanOpenDoors : 1;
    TArrayNoInit<APawn *> NPCEnemies;
    BYTE BackupPhysics;  // EPhysics
    UMesh *BackupMesh;
    TArrayNoInit<FMeshBoneDirector> BackUpWD;
    TArrayNoInit<UMeshAnimation *> BackUpMA;
    DWORD bLOSHearing : 1;
    DWORD bSameZoneHearing : 1;
    DWORD bAdjacentZoneHearing : 1;
    DWORD bMuffledHearing : 1;
    DWORD bAroundCornerHearing : 1;
    FLOAT HearingThreshold;
    FLOAT TeammateHearingBoost;
    FVector m_NormalArmsZone;
    FLOAT m_NormalArmsRadius;
    FVector m_CrouchedArmsZone;
    FLOAT m_CrouchedArmsRadius;
    FVector m_LedgeGrabArmsZone;
    FLOAT m_LedgeGrabArmsRadius;
    FVector m_HandOverHandArmsZone;
    FLOAT m_HandOverHandArmsRadius;
    FVector m_NarrowLadderArmsZone;
    FLOAT m_NarrowLadderArmsRadius;
    FVector m_PipeArmsZone;
    FLOAT m_PipeArmsRadius;
    FVector m_ZipLineArmsZone;
    FLOAT m_ZipLineArmsRadius;
    FVector m_FenceArmsZone;
    FLOAT m_FenceArmsRadius;
    FVector m_NormalFeetZone;
    FLOAT m_NormalFeetRadius;
    FVector m_CrouchedFeetZone;
    FLOAT m_CrouchedFeetRadius;
    FVector m_CurrentArmsZone;
    FLOAT m_CurrentArmsRadius;
    FVector m_CurrentFeetZone;
    FLOAT m_CurrentFeetRadius;
    DWORD m_LegdeInFeet : 1;
    DWORD m_LegdePushing : 1;
    FLOAT mUseTargetRightHand;
    FVector mTargetRightHand;
    FLOAT mUseTargetLeftHand;
    FVector mTargetLeftHand;
    DWORD mUseHumanIK : 1;
    DWORD mUse2DIK : 1;
    DWORD mFeetIkInited : 1;
    FLOAT mFootIKGlobalWeight;
    FLOAT mFootIKGlobalWeightFadeTo;
    FLOAT mFootIKGlobalWeightFadeToInTime;
    FLOAT mFootIKGlobalWeightFadeToCurTime;
    FLOAT mFootIKGlobalWeightFadeToFrom;
    FLOAT mWriteWorldLeftAnkle;
    FLOAT mWriteWorldRightAnkle;
    FLOAT mWriteWorldLeftToe;
    FLOAT mWriteWorldRightToe;
    FLOAT mWriteSpaceBaseDeltaLeftAnkle;
    FLOAT mWriteSpaceBaseDeltaRightAnkle;
    FLOAT mWriteSpaceBaseDeltaLeftToe;
    FLOAT mWriteSpaceBaseDeltaRightToe;
    DWORD mLeftFootOnGround : 1;
    DWORD mRightFootOnGround : 1;
    FLOAT mLeftFootFadeOutBeginAtGround;
    FLOAT mRightFootFadeOutBeginAtGround;
    FLOAT mLeftFootTimedFadeOut;
    FLOAT mRightFootTimedFadeOut;
    FLOAT mLastLeftHipToAnkleLength;
    FLOAT mLastRightHipToAnkleLength;
    FLOAT mLastLeftAnkleAnimToIkLength;
    FLOAT mLastRightAnkleAnimToIkLength;
    FLOAT mTurntIKGlobalWeight;
    FLOAT mLockHead;
    FLOAT mLockUpperChest;
    FLOAT mHipsRealOrientation;
    FLOAT mHipsRotationDelayAngle;
    FLOAT mLeftHipRotationDelayAngle;
    FLOAT mRightHipRotationDelayAngle;
    FLOAT mHipsFadeCoef;
    FLOAT mLeftHipFadeCoef;
    FLOAT mRightHipFadeCoef;
    FLOAT mCrouchToStandFade;
    BYTE iStopWalkSlowFlag;
    FLOAT fVeloAtStop;
    INT LeftArmChainIKID;
    INT RightArmChainIKID;
    INT LeftLegChainIKID;
    INT RightLegChainIKID;
    DWORD mbFeetIKActive : 1;
    DWORD mbHandIKActive : 1;
    DWORD mbSnapLeftHand : 1;
    DWORD mbSnapRightHand : 1;
    DWORD mbSkipHipAdj : 1;
    BYTE useang;
    FLOAT angvelofactor;
    FLOAT angfadeinbase;
    FLOAT angfadeoutbase;
    BYTE usedis;
    FLOAT disvelofactor;
    FLOAT disfadeinbase;
    FLOAT disfadeoutbase;

    virtual ~APawn() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags,
        UBOOL &bProjHit);  // 62: 0x8e010
    virtual void NotifyBump(AActor *Other, INT Pill);  // 64: 0x194670
    virtual void SetBase(AActor *NewBase, FVector NewFloor = FVector(0, 0, 1),
        INT bNotifyActor = 1);  // 65: 0x930f0
    virtual void VirtualSlot68(INT);  // 68: 0xb0920
    virtual UBOOL CheckOwnerUpdated();  // 73: 0x178850
    virtual void VirtualSlot76();  // 76: 0x178450
    virtual void SetZone(UBOOL bTest, UBOOL bForceRefresh);  // 78: 0x1971a0
    virtual void SetPhysics(BYTE newPhysics, AActor *NewFloor = 0,
        FVector NewFloorNormal = FVector(0, 0, 1), UBOOL SimulateWalking = 1);  // 82: 0x18afc0
    virtual void performPhysics(FLOAT DeltaSeconds);  // 83: 0x192de0
    virtual void processHitWall(FVector HitNormal, AActor *HitActor);  // 85: 0x191ff0
    virtual void processLanded(FVector HitNormal, AActor *HitActor, FLOAT remainingTime,
        INT Iterations);  // 86: 0x1925c0
    virtual void physFalling(FLOAT DeltaTime, INT Iterations);  // 87: 0x18d150
    virtual void physRootMotion(FLOAT DeltaTime);  // 88: 0x192300
    virtual void HitWallWhileSliding(FVector HitNormal, AActor *HitActor);  // 91: 0x18f870
    virtual void StepUp(FVector GravDir, FVector DesiredDir, FVector Delta, FCheckResult &Hit);  // 92: 0x18c3e0
    virtual void VirtualSlot94();  // 94: 0x1896b0
    virtual void RemoveSubNavMeshReferences(ANavMeshActor *NavMeshActor,
        FName SubNavMeshID);  // 98: 0x95430

    // New virtual functions, with their slots.
    virtual void VirtualSlot166(INT, INT, INT, INT, INT);  // 166: 0xb3920
    virtual void VirtualSlot167(INT);  // 167: 0xb38c0
    virtual void VirtualSlot168(INT, INT);  // 168: 0x953d0
    virtual void SetBasicPatternClass(UClass *BasePatternClass);  // 169: 0x953e0
    virtual UClass *GetBasicPatternClass();  // 170: 0x953f0
    virtual void SwitchInventory(INT Index1, INT Index2);  // 171: 0x95400
    virtual void AddInventory(UClass *EInventoryItemClass);  // 172: 0x95410
    virtual void DelInventory(INT Index);  // 173: 0x95420
    virtual TArray<UClass *> GetInventory();  // 174: 0x954c0
    virtual UBOOL IsReallyDisable();  // 175: 0x95440
    virtual void SetStress(UBOOL bCheckIfDisable = 1);  // 176: 0x95450
    virtual void SendPostAttackPatternEvent();  // 177: 0x95460
    virtual void VirtualSlot178();  // 178: 0x95470
    virtual void VirtualSlot179(INT, INT, INT, INT, INT, INT, INT, INT, INT);  // 179: 0x95480
    virtual void physWalking(FLOAT DeltaTime, INT Iterations);  // 180: 0x18fb40, the name is that of Versus
    virtual void VirtualSlot181(INT, INT, INT, INT, INT, INT, INT, INT, INT);  // 181: 0x1820a0
    virtual void VirtualSlot182(INT, INT, INT, INT, INT, INT, INT);  // 182: 0x1820b0
    virtual void VirtualSlot183();  // 183: 0x1820c0
    virtual void DisableAIToggled(UBOOL bDisable);  // 184: 0x954a0
    virtual void VirtualSlot185(INT, INT, INT, INT, INT);  // 185: 0x1820d0
    virtual void DrawDebugInfo(FRenderInterface *RI);  // 186: 0x1820e0
    virtual void physicsRotation(FLOAT DeltaTime, FVector OldVelocity);  // 187: 0x18b200
    virtual void VirtualSlot188();  // 188: 0xb55d0
    virtual void PutHelmet();  // 189: 0x954b0

    void execSetStepDamping(FFrame &Stack, void *const Result);
    void execCheckFence(FFrame &Stack, void *const Result);
    void execCrouch(FFrame &Stack, void *const Result);
    void execUnCrouch(FFrame &Stack, void *const Result);
    void execUnProne(FFrame &Stack, void *const Result);
    void execMirrorAnim(FFrame &Stack, void *const Result);
    void execAddBoneToChain(FFrame &Stack, void *const Result);
    void execActivateBoneChain(FFrame &Stack, void *const Result);
    void execSetBoneChainTarget(FFrame &Stack, void *const Result);
    void execCalculateIKValues(FFrame &Stack, void *const Result);
    void execSetIKWalkZValues(FFrame &Stack, void *const Result);
    void execSetIKCompFlag(FFrame &Stack, void *const Result);
    void execGetIKCompFlag(FFrame &Stack, void *const Result);
    void execSetIKFullExtensionDelta(FFrame &Stack, void *const Result);
    void execValidateFeetIK(FFrame &Stack, void *const Result);
    void execBlendIKTo(FFrame &Stack, void *const Result);
    void execBlendIKAnimDiffTo(FFrame &Stack, void *const Result);
    void execCastFeetRay(FFrame &Stack, void *const Result);
    void execResetHumanIKVars(FFrame &Stack, void *const Result);
    void execAddDeltaToHumanik(FFrame &Stack, void *const Result);
    void execFadeHumanik(FFrame &Stack, void *const Result);
    void execGetBoneChainBlendVal(FFrame &Stack, void *const Result);
    void execGetStepDamping(FFrame &Stack, void *const Result);
    void execIsCrouch(FFrame &Stack, void *const Result);
    void execProne(FFrame &Stack, void *const Result);
    void execIsMirrorAnim(FFrame &Stack, void *const Result);
    void execCreateBoneChain(FFrame &Stack, void *const Result);
    void execIsFadeHumanikDone(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0xb1920
    UBOOL ReachedDestination(FVector Direction, AActor *GoalActor, UBOOL bUnknown);
    void ClearPaths();                                                      // 0x1c4bd0
    UBOOL pointReachable(FVector aPoint, INT bKnowVisible, INT bExtra);     // 0xb0f00
    // The names of the next two are those of Versus.
    FVector SuggestJumpVelocity(FVector Dest, FLOAT XYSpeed, FLOAT BaseZ);  // 0xb1cd0
    UBOOL PickWallAdjust(FVector WallHitNormal);                            // 0xb46f0
    FLOAT findPathToward(AActor *Goal, FVector Dest, FLOAT (*NodeEval)(ANavigationPoint *), UBOOL bClearPaths,
        INT bExtra);                                                        // 0x1c5790
    UBOOL IsAnchorValid();                                                  // 0x1c5130, the name is invented
    INT GetMoveFlags();                                                     // 0xb0500, the name is invented
    UBOOL IsPlayerPawn() const;                                             // 0xb0430
    // How the pawn moves by itself. The names of the first two are those of Versus, the others are invented.
    UBOOL IsCrouch();                                                       // 0x18a540
    void Crouch(INT Option);                                                // 0xb11c0
    void startNewPhysics(FLOAT DeltaTime, INT Iterations);                  // 0x18f930
    void physFlying(FLOAT DeltaTime, INT Iterations);                       // 0x18ef10
    void calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction, INT bFluid, INT bBrake,
                      INT Option7);                                         // 0x18be50
    FVector GetFallVelocity(FVector OldVelocity, FVector Accel, FLOAT TimeTick);  // 0x18d0a0, name invented
    void physLinear(FLOAT DeltaTime);                                       // 0x1885d0
    void physFence(FLOAT DeltaTime);                                        // 0x187920
    void physPawnTrailer(FLOAT DeltaTime);                                  // 0x185570
    void FindFloorAfterMove(FCheckResult &Hit, UBOOL bWalking, const FVector &Move);  // 0x188340
    void UnCrouch(INT Option);                                              // 0xb12f0
    void SetMoveTimer(FLOAT Distance);                                      // 0xb0440, the name is invented
    UBOOL MoveToward(const FVector &Destination, AActor *GoalActor);        // 0xb34b0, the name is invented
    void MirrorAnim(UBOOL bMirror, UBOOL bMirrorLegOnly);
    UBOOL IsMirrorAnim();
    FLOAT GetStepDamping();

    void SetBoneChainTarget(INT Chain, const FVector &WorldPosDelta, const FVector &WorldPos, const FVector &Normal);
    void CalculateIKValues(INT CompFlag, FLOAT BlendToAlpha, FLOAT BlendToTime);
    UBOOL CheckFence(FVector *Normal, AActor **Wall, const FVector &Pos, const FRotator &Rot);
    AActor *CastFeetRay(FVector *HitLocation, FVector *HitNormal, const FVector &ToePos, UMaterial **OutMaterial,
        UPrimitive **OutPrimitive, INT RayID);
    void ResetHumanIKVars(BYTE BeginEnd);
    void AddDeltaToHumanik(const FVector &Delta);
    void FadeHumanik(FLOAT FadeTo, FLOAT FadeTime);
    void SetIKCompFlag(INT BoneChainID, INT CompFlag);                      // 0x17ea60
    INT GetIKCompFlag(INT BoneChainID);                                     // 0x17eb00
    void ActivateBoneChain(INT BoneChainID, UBOOL bActivate, FLOAT Time);   // 0x17ec10
    // The names of the next four are invented after the natives beside them.
    void GetIKWalkZValues(INT BoneChainID, FLOAT *LowZVal, FLOAT *CollisionZDelta);  // 0x17ef00
    UBOOL IsBoneChainSettled(INT BoneChainID);                              // 0x17efb0
    void GetBoneChainTarget(INT BoneChainID, FVector &WorldPosDelta, FVector &WorldPos, FVector &Normal);  // 0x17f2a0
    FLOAT GetBoneChainAnimDiffBlendVal(INT BoneChainID);                    // 0x17f600
    void BlendIKTo(INT BoneChainID, FLOAT Value, FLOAT Time, UBOOL bForceReset);
    void BlendIKAnimDiffTo(INT BoneChainID, FLOAT Value, FLOAT Time, UBOOL bForceReset);

    // Events that the scripts define.
    void eventPreBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PreBeginPlay), 0);
    }
    void eventSetHumanIK(UBOOL in_state)
    {
        struct {
            UBOOL in_state;
        } Parms;
        Parms.in_state = in_state;
        ProcessEvent(FindFunctionChecked(ENGINE_SetHumanIK), &Parms);
    }
    void eventEndCrouch(FLOAT HeightAdjust)
    {
        struct {
            FLOAT HeightAdjust;
        } Parms;
        Parms.HeightAdjust = HeightAdjust;
        ProcessEvent(FindFunctionChecked(ENGINE_EndCrouch), &Parms);
    }
    void eventStartCrouch(FLOAT HeightAdjust)
    {
        struct {
            FLOAT HeightAdjust;
        } Parms;
        Parms.HeightAdjust = HeightAdjust;
        ProcessEvent(FindFunctionChecked(ENGINE_StartCrouch), &Parms);
    }
    void eventForce2DIK(UBOOL in_state)
    {
        struct {
            UBOOL in_state;
        } Parms;
        Parms.in_state = in_state;
        ProcessEvent(FindFunctionChecked(ENGINE_Force2DIK), &Parms);
    }
    UBOOL eventEncroachingOn(AActor *Other)
    {
        struct {
            AActor *Other;
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        if (IsProbing(NAME_EncroachingOn)) {
            Parms.Other = Other;
            ProcessEvent(FindFunctionChecked(ENGINE_EncroachingOn), &Parms);
        }
        return Parms.ReturnValue;
    }
    FLOAT eventGetHealthPCT()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_GetHealthPCT), &Parms);
        return Parms.ReturnValue;
    }
    void eventSetHandIK(UBOOL in_activate, FLOAT in_fade)
    {
        struct {
            UBOOL in_activate;
            FLOAT in_fade;
        } Parms;
        Parms.in_activate = in_activate;
        Parms.in_fade = in_fade;
        ProcessEvent(FindFunctionChecked(ENGINE_SetHandIK), &Parms);
    }
    void eventBaseChange()
    {
        if (IsProbing(NAME_BaseChange)) {
            ProcessEvent(FindFunctionChecked(ENGINE_BaseChange), 0);
        }
    }
    void eventDestroyed()
    {
        if (IsProbing(NAME_Destroyed)) {
            ProcessEvent(FindFunctionChecked(ENGINE_Destroyed), 0);
        }
    }
    void eventPostBeginPlay()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_PostBeginPlay), 0);
    }
    void eventFalling()
    {
        if (IsProbing(NAME_Falling)) {
            ProcessEvent(FindFunctionChecked(ENGINE_Falling), 0);
        }
    }

    DECLARE_LAZY_CLASS_IN(APawn, L"Engine")
};

#endif // CAMPAIGN_ACTOR_PAWNS_H
