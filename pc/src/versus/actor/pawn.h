// pawn.h -- APawn, an actor that a controller moves
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetPlayerPawn, GetNetPriority, NotifyAnimEnd, CheckOwnerUpdated, TickSimulated, TickSpecial,
// PlayerControlled, SmoothHitWall, startNewPhysics, UpdateMovementAnimation, CanCrouchWalk,
// ReachedDesiredRotation.
#ifndef VERSUS_ACTOR_PAWN_H
#define VERSUS_ACTOR_PAWN_H

#include "actor.h"
#include "../core/string_no_init.h"

class AController;
class APlayerReplicationInfo;
class APlayerStart;
class AShadowProjector;
class UCanvas;

// Engine.Pawn, 0x4b0 bytes
class APawn : public AActor {
public:
    virtual ~APawn();
    virtual APawn *GetPlayerPawn() const;
    virtual UBOOL IsPlayerPawn();
    virtual FLOAT GetNetPriority(AActor *Sent, FLOAT Time, FLOAT Lag);
    virtual void PreNetReceive(FActorStateRecord *Out);
    virtual void PostNetReceive(FActorStateRecord *Old);
    virtual void MoveTo(const FVector &NewLocation);
    virtual UBOOL ShouldTrace(AActor *SourceActor, DWORD TraceFlags);
    virtual void NotifyBump(AActor *Other);
    virtual void SetBase(AActor *NewBase, const FVector &NewFloor, UBOOL bNotifyActor = 1);
    virtual void NotifyAnimEnd(INT Channel);
    virtual UBOOL CheckOwnerUpdated();
    virtual void TickSimulated(FLOAT DeltaTime);
    virtual void TickSpecial(FLOAT DeltaTime);
    virtual UBOOL PlayerControlled();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);
    virtual void performPhysics(FLOAT DeltaTime);
    virtual void processHitWall(FVector &HitNormal, AActor *HitActor);
    virtual void physFalling(FLOAT DeltaTime, INT Iterations);
    virtual FRotator FindSlopeRotation(const FVector &FloorNormal, FRotator &NewRotation);
    virtual void SmoothHitWall(FVector &HitNormal, AActor *HitActor);
    virtual void stepUp(const FVector &GravDir, const FVector &DesiredDir, FVector Delta,
        FCheckResult &Hit);
    virtual void physWalking(FLOAT DeltaTime, INT Iterations);
    virtual void startNewPhysics(FLOAT DeltaTime, INT Iterations);
    virtual void physicsRotation(FLOAT DeltaTime, const FVector &OldVelocity);
    virtual void Crouch(UBOOL bClientSimulation);
    virtual void VirtualSlot82(INT Arg);
    virtual void UpdateMovementAnimation(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL IsHumanControlled();
    UBOOL CacheNetRelevant(UBOOL bRelevant, APlayerController *RealViewer, AActor *Viewer);
    UBOOL IsLocallyControlled();
    void calcVelocity(FVector AccelDir, FLOAT DeltaTime, FLOAT MaxSpeed, FLOAT Friction,
        INT bFluid, INT bBrake);
    UBOOL CanCrouchWalk(const FVector &StartLocation, const FVector &EndLocation);
    void physFlying(FLOAT DeltaTime, INT Iterations);
    UBOOL ReachedDesiredRotation();

    // Events: each calls the script function of its name.
    void eventEndCrouch(FLOAT HeightAdjust);
    void eventFirstPersonRender(UCanvas *Canvas);
    void eventModifyVelocity(FLOAT DeltaTime, FVector OldVelocity);
    void eventSetAnimAction(FName NewAction);
    void eventStartCrouch(FLOAT HeightAdjust);
    void eventUpdateEyeHeight(FLOAT DeltaTime);

    // Functions that scripts call.
    void execForceCrouch(FFrame &Stack, void *const Result);

    FVector ConstantAcceleration;
    FVector Floor;
    FVector noise1spot;
    FVector noise2spot;
    FVector WalkBob;
    FVector TakeHitLocation;
    FVector TearOffMomentum;
    FVector OldAcceleration;
    FCompressedPosition PawnPosition;
    FVector vLocationBeforeRM;
    INT rRotBeforeRM;
    AController *Controller;
    FLOAT NetRelevancyTime;
    APlayerController *LastRealViewer;
    AActor *LastViewer;
    FLOAT DesiredSpeed;
    FLOAT MaxDesiredSpeed;
    FLOAT HearingThreshold;
    FLOAT Alertness;
    FLOAT SightRadius;
    FLOAT PeripheralVision;
    FLOAT SkillModifier;
    FLOAT AvgPhysicsTime;
    FLOAT MeleeRange;
    APlayerStart *Anchor;
    FLOAT UncrouchTime;
    FLOAT SPawnTime;
    FLOAT GroundSpeed;
    FLOAT AirSpeed;
    FLOAT LadderSpeed;
    FLOAT AccelRate;
    FLOAT JumpZ;
    FLOAT AirControl;
    FLOAT WalkingPct;
    FLOAT CrouchedPct;
    FLOAT GrabbingPct;
    FLOAT MaxFallSpeed;
    FLOAT BaseEyeHeight;
    FLOAT EyeHeight;
    FLOAT SplashTime;
    FLOAT CrouchHeight;
    FLOAT CrouchRadius;
    FLOAT OldZ;
    INT Health;
    FLOAT LastPainTime;
    FLOAT noise1time;
    APawn *noise1other;
    FLOAT noise1loudness;
    FLOAT noise2time;
    APawn *noise2other;
    FLOAT noise2loudness;
    FLOAT LastPainSound;
    FLOAT Bob;
    FLOAT LandBob;
    FLOAT AppliedBob;
    FLOAT bobtime;
    FLOAT SoundDampening;
    FLOAT DamageScaling;
    TArrayNoInit<INT> BoneMirrors;
    FStringNoInit MenuName;
    AShadowProjector *Shadow;
    UClass *BloodEffect;
    UClass *LowGoreBlood;
    APlayerReplicationInfo *PlayerReplicationInfo;
    APlayerStart *LastStartSpot;
    FLOAT LastStartTime;
    FLOAT OldRotYaw;
    FLOAT BaseMovementRate;
    FLOAT BlendChangeTime;
    FLOAT MovementBlendStartTime;
    FLOAT ForwardStrafeBias;
    FLOAT BackwardStrafeBias;
    FStringNoInit OwnerName;
    FName AnimAction;
    BYTE EMFChannel;
    BYTE FlashCount;
    BYTE Visibility;
    BYTE SelfIllumFactor;
    BYTE ReducedDamageType;
    BYTE HitDamageType;
    BYTE OldPhysics;
    BITFIELD initSlowReplication : 1;
    BITFIELD bJustLanded : 1;
    BITFIELD bIsWalking : 1;
    BITFIELD bWarping : 1;
    BITFIELD bWantsToCrouch : 1;
    BITFIELD bIsCrouched : 1;
    BITFIELD bTryToUncrouch : 1;
    BITFIELD bCanCrouch : 1;
    BITFIELD bCrawler : 1;
    BITFIELD bReducedSpeed : 1;
    BITFIELD bJumpCapable : 1;
    BITFIELD bCanJump : 1;
    BITFIELD bCanWalk : 1;
    BITFIELD bCanFly : 1;
    BITFIELD bCanStrafe : 1;
    BITFIELD bAvoidLedges : 1;
    BITFIELD bStopAtLedges : 1;
    BITFIELD bNoJumpAdjust : 1;
    BITFIELD bCountJumps : 1;
    BITFIELD bSimulateGravity : 1;
    BITFIELD bUpdateEyeheight : 1;
    BITFIELD bIgnoreForces : 1;
    BITFIELD bNoVelocityUpdate : 1;
    BITFIELD bCanWalkOffLedges : 1;
    BITFIELD bCanBeBaseForPawns : 1;
    BITFIELD bClientCollision : 1;
    BITFIELD bSimGravityDisabled : 1;
    BITFIELD bDirectHitWall : 1;
    BITFIELD bThumped : 1;
    BITFIELD bInvulnerableBody : 1;
    BITFIELD bAutoActivate : 1;
    BITFIELD bCanPickupInventory : 1;
    BITFIELD bUpdatingDisplay : 1;
    BITFIELD bAmbientCreature : 1;
    BITFIELD bLOSHearing : 1;
    BITFIELD bSameZoneHearing : 1;
    BITFIELD bAdjacentZoneHearing : 1;
    BITFIELD bMuffledHearing : 1;
    BITFIELD bAroundCornerHearing : 1;
    BITFIELD bDontPossess : 1;
    BITFIELD bAutoFire : 1;
    BITFIELD bRollToDesired : 1;
    BITFIELD bCachedRelevant : 1;
    BITFIELD bUseCompressedPosition : 1;
    BITFIELD bWeaponBob : 1;
    BITFIELD bSpecialCalcView : 1;
    BITFIELD bNoWeaponFiring : 1;
    BITFIELD bIsTyping : 1;
    BITFIELD bPhysicsAnimUpdate : 1;
    BITFIELD bWasCrouched : 1;
    BITFIELD bWasWalking : 1;
    BITFIELD bWasOnGround : 1;
    BITFIELD bInitializeAnimation : 1;
    BITFIELD bPlayedDeath : 1;
    BITFIELD bIgnoreOwnEchelonLights : 1;
};

#endif
