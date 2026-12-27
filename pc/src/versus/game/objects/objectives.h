// objectives.h -- the objectives of a mission and the objects that complete them
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// GetProgress.
#ifndef VERSUS_GAME_OBJECTS_OBJECTIVES_H
#define VERSUS_GAME_OBJECTS_OBJECTIVES_H

#include "game_play_objects.h"
#include "../../core/string_no_init.h"

class AController;
class ASFlagDropZone;
class ASObjective;

// SBase.SObjectiveTrigger, 0x3e8 bytes
class ASObjectiveTrigger : public ASGamePlayObject {
public:
    virtual ~ASObjectiveTrigger();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void Desactivate();
    virtual INT GetProgress();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventDoReset();
    void eventGotoState_Inactive();
    void eventTriggering(UBOOL Status);

    // Functions that scripts call.
    void execDesactivate(FFrame &Stack, void *const Result);
    void execGetTriggerTime(FFrame &Stack, void *const Result);
    void execIsActive(FFrame &Stack, void *const Result);

    FStringNoInit TriggerName;
    ASObjective *Objective;
    APlayerController *ControllerWhoTakesIt;
    FLOAT TriggerTime;
    INT CaptureTime;
    INT takenTime;
    BITFIELD bUntriggerEvent : 1;
    BITFIELD bActive : 1;
    BITFIELD bTriggering : 1;
    BITFIELD bLocked : 1;
    BITFIELD complete : 1;
};

// SBase.SBombTargetObjectiveTrigger, 0x3f4 bytes
class ASBombTargetObjectiveTrigger : public ASObjectiveTrigger {
public:
    virtual ~ASBombTargetObjectiveTrigger();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void Desactivate();
    virtual INT GetProgress();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execDesactivate(FFrame &Stack, void *const Result);

    UMaterial *AbsentSkin;
    INT i;
    BITFIELD bSkinState : 1;
    BITFIELD bLocalSkinState : 1;
};

// SBase.SComputerObjectiveTrigger, 0x41c bytes
class ASComputerObjectiveTrigger : public ASObjectiveTrigger {
public:
    virtual ~ASComputerObjectiveTrigger();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void Desactivate();
    virtual INT GetProgress();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execDesactivate(FFrame &Stack, void *const Result);

    FRotator UseRelativeRotation;
    FVector UseRelativeLocation;
    FLOAT DeltaCaptureTime;
    INT InteractionDistanceToCenter;
    INT DominationCaptureTime;
    UMaterial *SkinLocked;
    UMaterial *SkinTriggering;
    UMaterial *SkinHacked;
    BYTE SkinState;
    BYTE LocalSkinState;
};

// SBase.SDisk, 0x408 bytes
class ASDisk : public ASObjectiveTrigger {
public:
    virtual ~ASDisk();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);
    virtual void Desactivate();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execDesactivate(FFrame &Stack, void *const Result);

    INT ResetTime;
    BYTE Group;
    FVector InitialLocation;
    FRotator InitialRotation;
};

// SBase.SFlag, 0x430 bytes
class ASFlag : public ASObjectiveTrigger {
public:
    virtual ~ASFlag();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);
    virtual void Desactivate();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    UBOOL eventCheckDropZone(AActor *A);
    void eventLeaveCarrier();

    // Functions that scripts call.
    void execDesactivate(FFrame &Stack, void *const Result);

    AActor *DropZone[5];
    INT ResetTime;
    ASFlagDropZone *DefDropZone;
    FVector InitialLocation;
    FRotator InitialRotation;
    APawn *FlagCarrier;
    ASBasicGamePlayObject *Server;
    INT i;
    INT finalDropZone;
    BITFIELD bShouldLock : 1;
    BITFIELD FlagTaken : 1;
    BITFIELD bResetZeroValues : 1;
};

// SBase.SFlagDropZone, 0x3ec bytes
class ASFlagDropZone : public ASObjectiveTrigger {
public:
    virtual ~ASFlagDropZone();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASBasicGamePlayObject *Cover;
};

// SBase.SObjective, 0x35c bytes
class ASObjective : public AActor {
public:
    virtual ~ASObjective();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void Desactivate();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    void Reset();
    void ScheduleReset(INT Time);

    // Events: each calls the script function of its name.
    void eventEv_AddRemoveObjectiveOnClientHud(UBOOL Add);

    // Functions that scripts call.
    void execDesactivate(FFrame &Stack, void *const Result);
    void execNotifyTriggering(FFrame &Stack, void *const Result);
    void execReset(FFrame &Stack, void *const Result);
    void execScheduleReset(FFrame &Stack, void *const Result);

    TArrayNoInit<ASObjectiveTrigger *> Triggers;
    TArrayNoInit<AZoneInfo *> TriggersERVisibilityZones;
    ASObjective *ParentObjective;
    FStringNoInit ObjectiveName;
    FStringNoInit Description;
    FStringNoInit DescriptionDEF;
    FLOAT MinTriggerTime;
    FLOAT Alpha;
    FLOAT LocalRemainingTimeSeconds;
    INT RandomTriggers;
    INT RespawnTime;
    INT ActivationTime;
    INT RemainingTime;
    BITFIELD bScore : 1;
    BITFIELD bUntriggerEvent : 1;
    BITFIELD bShowStatusOnHud : 1;
    BITFIELD ObjectiveTaken : 1;
    BITFIELD activated : 1;
    BITFIELD bDelayedActivation : 1;
    FLOAT iSimulatedObjectiveIsBeingTookUntil;
    void eventNotifyTaken(AController *Scorer, ASObjectiveTrigger *Trigger);
};

// SBase.SMission, 0x388 bytes
class ASMission : public ASObjective {
public:
    virtual ~ASMission();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual void Desactivate();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventDoBroadcastLocalizedMessage(INT i);
    void eventUpdateObjectivesLeft();

    // Functions that scripts call.
    void execActivateDisks(FFrame &Stack, void *const Result);
    void execDesactivate(FFrame &Stack, void *const Result);
    void execNotifyChildTaken(FFrame &Stack, void *const Result);

    TArrayNoInit<ASObjective *> Objectives;
    FName AtResetEvent;
    BITFIELD bChained : 1;
    INT MinimumObjectives;
    INT RandomObjectives;
    BYTE GameMode;
    INT CurrentObjectiveIndex;
    INT ObjectivesLeft;
    INT TotalObjectivesLeft;
    void eventNotifyTaken(AController *Scorer, ASObjectiveTrigger *Trigger);
};

#endif
