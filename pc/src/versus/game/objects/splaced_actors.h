// splaced_actors.h -- the small classes of SBase
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// MoveByRootMotion, SendEvent, UpdateEventQueue.
#ifndef VERSUS_GAME_OBJECTS_SPLACED_ACTORS_H
#define VERSUS_GAME_OBJECTS_SPLACED_ACTORS_H

#include "../../actor/placed_actors.h"
#include "../../actor/mover.h"
#include "../../actor/volume.h"
#include "../../core/string_no_init.h"

class ASBasicGamePlayObject;
class ASExtincteurEmitter;
class ASInterrupteur;
class ASLiftDoor;
class ASObjectiveTrigger;
class ASPlayerController;

// SBase.SDamageVolume, 0x38c bytes
class ASDamageVolume : public AVolume {
public:
    virtual ~ASDamageVolume();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT LastDamageTime;
    FLOAT Period;
    INT HitPoints;
    BYTE DamageType;
    UClass *DamagedClass;
    AActor *LastTouched;
    BITFIELD bActive : 1;
    BITFIELD bToggle : 1;
};

// SBase.SLift.DoorsAndSwitchesForOneKey
struct FDoorsAndSwitchesForOneKey {
    TArrayNoInit<AMover *> Doors;
    TArrayNoInit<ASInterrupteur *> Switches;
};

// SBase.SLift, 0x510 bytes
class ASLift : public AMover {
public:
    virtual ~ASLift();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    TArrayNoInit<ASLiftDoor *> LiftDoors;
    TArrayNoInit<FDoorsAndSwitchesForOneKey> DoorsAndSwitches;
    INT i;
    INT j;
    INT LastEncroachTime;
    INT DestinationKey;
};

// SBase.SLiftDoor, 0x4e8 bytes
class ASLiftDoor : public AMover {
public:
    virtual ~ASLiftDoor();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SMotionTrackingVision, 0x348 bytes
class ASMotionTrackingVision : public AMotionTrackingVision {
public:
    virtual ~ASMotionTrackingVision();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execDrawHUD(FFrame &Stack, void *const Result);
    void execGetActors(FFrame &Stack, void *const Result);

    USound *detectsound;
    FLOAT MaxWidth;
    FLOAT MaxHeight;
    FLOAT MinWidth;
    FLOAT MinHeight;
    FLOAT MinDetectedVelocity;
    FLOAT KeepLockTime;
    INT MaxDetectedDistance;
};

// SBase.SAmbientSoundTrigger, 0x300 bytes
class ASAmbientSoundTrigger : public ATriggers {
public:
    virtual ~ASAmbientSoundTrigger();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    USound *SavedAmbientSound;
    BITFIELD bInitialyOn : 1;
    BITFIELD bToggle : 1;
};

// SBase.SAlarm.MoverLockInfo
struct FMoverLockInfo {
    AMover *MoverToLock;
    BYTE ActionBeforeLock;
};

// SBase.SAlarm, 0x360 bytes
class ASAlarm : public AActor {
public:
    virtual ~ASAlarm();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventAlarmStateChange();

    TArrayNoInit<FName> Events;
    TArrayNoInit<ASObjectiveTrigger *> ObjectiveTriggersToLock;
    TArrayNoInit<FMoverLockInfo> MoversToLock;
    FStringNoInit AlarmName;
    FStringNoInit AlarmDescription;
    FStringNoInit AlarmDescriptionSpy;
    ASBasicGamePlayObject *TriggerActor;
    INT StartTime;
    INT lastCurrentTime;
    FLOAT lastAlphaTime;
    INT Duration;
    INT i;
    BYTE MessagePriority;
    BITFIELD bAlarmOn : 1;
    BITFIELD bLocalAlarmOn : 1;
};

// SBase.SAnimatedMesh.AttachActor
struct FAttachActor {
    FName BoneName;
    AActor *ActorName;
};

// SBase.SAnimatedMesh, 0x32c bytes
class ASAnimatedMesh : public AActor {
public:
    virtual ~ASAnimatedMesh();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void performPhysics(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void MoveByRootMotion(FLOAT DeltaTime);

    FLOAT fLastRootMotionTimeCalled;
    INT iCurrentAnim;
    INT iLoopLeft;
    TArrayNoInit<FName> Animations;
    TArrayNoInit<INT> LoopStatus_0forInfinite;
    TArrayNoInit<FAttachActor> ActorsToAttach;
    BITFIELD bChainedAnims : 1;
    BITFIELD bAutoStart : 1;
    BITFIELD bShouldStop : 1;
    BITFIELD bShouldContinue : 1;
};

// SBase.SExtincteur, 0x304 bytes
class ASExtincteur : public AActor {
public:
    virtual ~ASExtincteur();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASExtincteurEmitter *Emitter;
    USound *sndImpact;
    BITFIELD used : 1;
};

// SBase.SGPOControl, 0x310 bytes
class ASGPOControl : public AActor {
public:
    virtual ~ASGPOControl();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FName PreviousState;
    FStringNoInit ZoneDescription;
    FLOAT CylinderWidth;
    FLOAT CylinderHeight;
};

// SBase.SGoggle, 0x33c bytes
class ASGoggle : public AActor {
public:
    virtual ~ASGoggle();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventSwitchMode(FLOAT i);

    ASPlayerController *SPC;
    ASMotionTrackingVision *MotionTrackingVision;
    FStringNoInit EMFOn;
    FStringNoInit EMFOff;
    FStringNoInit MTOn;
    FStringNoInit MTOff;
    INT CurrentMode;
    INT SaveMode;
    BITFIELD bTorcheOn : 1;
    BITFIELD bNoThermalAvailable : 1;
};

// SBase.SMagicEvent.SuperEvent
struct FSuperEvent {
    FName Event;
    FLOAT Delay;
    BYTE Type;
    BYTE ValidOn;
};

// SBase.SMagicEvent.EventGroup
struct FEventGroup {
    TArrayNoInit<FSuperEvent> EventGroup;
    INT Repeat;
    INT SequenceIndex;
    BITFIELD Sequence : 1;
};

// SBase.SMagicEvent.WaitingEvent
struct FWaitingEvent {
    FSuperEvent Event;
    AActor *Other;
    APawn *EventInstigator;
    FLOAT Time;
};

// SBase.SMagicEvent, 0x318 bytes
class ASMagicEvent : public AActor {
public:
    virtual ~ASMagicEvent();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void SendEvent(FSuperEvent &Item, AActor *Other, APawn *EventInstigator);
    void UpdateEventQueue();

    // Functions that scripts call.
    void execNativeTrigger(FFrame &Stack, void *const Result);

    TArrayNoInit<FEventGroup> Groups;
    TArrayNoInit<FWaitingEvent> EventQueue;
    AActor *StopActor;
    INT i;
    void UpdateTimer(FLOAT DeltaTime);                // name invented
};

// SBase.SNotifyNoise, 0x304 bytes
class ASNotifyNoise : public AActor {
public:
    virtual ~ASNotifyNoise();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FLOAT fIntensity;
    FLOAT fTimeRateInSec;
    BITFIELD bEnabled : 1;
};

// SBase.SRJ45Checker, 0x2fc bytes
class ASRJ45Checker : public AActor {
public:
    virtual ~ASRJ45Checker();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL isRJ45Plugged();

    // Functions that scripts call.
    void execTimerNative(FFrame &Stack, void *const Result);
    void execisRJ45Plugged(FFrame &Stack, void *const Result);

    INT PreviousState;
};

// SBase.SZoneTips, 0x330 bytes
class ASZoneTips : public AActor {
public:
    static void InternalConstructor(void *Mem);
    virtual ~ASZoneTips();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASPlayerController *TargetController;
    FStringNoInit sMessage_ATT[2];
    FStringNoInit sMessage_DEF[2];
    BITFIELD bShowOnlyWithIngameHelp : 1;
    BITFIELD bStayPermanently : 1;
};

#endif
