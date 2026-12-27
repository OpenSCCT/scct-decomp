// mover.h -- the actors that move along keys
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// PostEditMove, physMover.
#ifndef VERSUS_ACTOR_MOVER_H
#define VERSUS_ACTOR_MOVER_H

#include "actor.h"

class AAntiPortalActor;
class APlayerStart;

// Engine.Mover.SpecialBehavior
struct FSpecialBehavior {
    AActor *EventFromActor;
    FName InitialState;
    FLOAT DelayTime;
    FLOAT DelayTimeLastKey;
    FLOAT MoveTime;
    FLOAT StayOpenTime;
    BYTE MoverEncroachType;
};

// Engine.Mover, 0x4e8 bytes
class AMover : public AActor {
public:
    virtual ~AMover();
    virtual void PostLoad();
    virtual void PostEditChange();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void PostEditMove();
    virtual void PreRaytrace();
    virtual void PostRaytrace();
    virtual void Spawned();
    virtual void PreNetReceive(FActorStateRecord *Out);
    virtual void PostNetReceive(FActorStateRecord *Old);
    virtual UBOOL ShouldTrace(AActor *SourceActor, DWORD TraceFlags);
    virtual void performPhysics(FLOAT DeltaTime);
    virtual void SetWorldRaytraceKey();
    virtual void SetBrushRaytraceKey();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void physMover(FLOAT DeltaTime);

    // Events: each calls the script function of its name.
    void eventKeyFrameReached();

    FVector SimOldPos;
    FVector SimInterpolate;
    FVector RealPosition;
    FVector KeyPos[8];
    FVector BasePos;
    FVector OldPos;
    FVector OldPrePivot;
    FVector SavedPos;
    FRotator KeyRot[8];
    FRotator BaseRot;
    FRotator OldRot;
    FRotator SavedRot;
    FLOAT fLastTimeMoverMoves;
    BYTE MoverEncroachType;
    TArrayNoInit<FSpecialBehavior> SpecialBehaviors;
    FLOAT OriginalDelayTime;
    FLOAT OriginalDelayTimeLastKey;
    FLOAT OriginalMoveTime;
    FLOAT OriginalStayOpenTime;
    FLOAT MoveTime;
    FLOAT StayOpenTime;
    FLOAT OtherTime;
    INT EncroachDamage;
    AActor *SavedTrigger;
    FLOAT DamageThreshold;
    INT numTriggerEvents;
    AMover *Leader;
    AMover *Follower;
    FLOAT DelayTime;
    FLOAT DelayTimeLastKey;
    USound *OpeningSound;
    USound *OpenedSound;
    USound *ClosingSound;
    USound *ClosedSound;
    USound *MoveAmbientSound;
    USound *LoopSound;
    FLOAT PhysAlpha;
    FLOAT PhysRate;
    APlayerStart *myMarker;
    INT ClientUpdate;
    TArrayNoInit<AAntiPortalActor *> AntiPortals;
    FName AntiPortalTag;
    FName CurrentState;
    FName PlayerBumpEvent;
    FName BumpEvent;
    FName ReturnGroup;
    FName OpeningEvent;
    FName OpenedEvent;
    FName ClosingEvent;
    FName ClosedEvent;
    FName LoopEvent;
    BYTE OriginalMoverEncroachType;
    BYTE MoverGlideType;
    BYTE BumpType;
    BYTE KeyNum;
    BYTE PrevKeyNum;
    BYTE NumKeys;
    BYTE WorldRaytraceKey;
    BYTE BrushRaytraceKey;
    BITFIELD bShouldLock : 1;
    BITFIELD bAllowLock : 1;
    BITFIELD bTriggerOnceOnly : 1;
    BITFIELD bSlave : 1;
    BITFIELD bUseTriggered : 1;
    BITFIELD bDamageTriggered : 1;
    BITFIELD bDynamicLightMover : 1;
    BITFIELD bUseShortestRotation : 1;
    BITFIELD bIsLeader : 1;
    BITFIELD bOpening : 1;
    BITFIELD bDelaying : 1;
    BITFIELD bClientPause : 1;
    BITFIELD bClosed : 1;
    BITFIELD bPlayerOnly : 1;
    BITFIELD bAutoDoor : 1;
    BITFIELD bNoAIRelevance : 1;
};

// Engine.MoverRotating, 0x500 bytes
class AMoverRotating : public AMover {
public:
    virtual ~AMoverRotating();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void PostNetReceive(FActorStateRecord *Old);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    INT SimOldRotPitch;
    INT SimOldRotYaw;
    INT SimOldRotRoll;
    FRotator RealRotation;
};

#endif
