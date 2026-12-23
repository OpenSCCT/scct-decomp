#ifndef VERSUS_GAME_OBJECTS_OBJECTS_INTERACTION_TYPES_H
#define VERSUS_GAME_OBJECTS_OBJECTS_INTERACTION_TYPES_H

// SBase.SBasicGamePlayObject: 0x344 bytes, 78 virtual functions
class ASBasicGamePlayObject : public AActor {
public:
    virtual ~ASBasicGamePlayObject();

    BYTE    unk_2f8[0x10];
    FString unk_308;
    BYTE    unk_314[0x30];
};

// SBase.SGamePlayObject: 0x3c4 bytes, 78 virtual functions
class ASGamePlayObject : public ASBasicGamePlayObject {
public:
    virtual ~ASGamePlayObject();

    BYTE                   unk_344[0x14];
#ifdef VERSUS_LTCG_H
    TArrayNoInit<struct FSpawnInfo> SpawnableObjects;
    TArrayNoInit<struct FDamagedMesh> DamagedMeshes;
    TArrayNoInit<class ASTriggerLight *> ObjectLights;
#else
    TArray<struct FSpawnInfo> SpawnableObjects;
    TArray<struct FDamagedMesh> DamagedMeshes;
    TArray<class ASTriggerLight *> ObjectLights;
#endif
    BYTE                   unk_37c[0x4];
    TArray<BYTE>           unk_380;
#ifdef VERSUS_LTCG_H
    TArrayNoInit<class AActor *> DestroyOnEventFrom;
#else
    TArray<AActor *> DestroyOnEventFrom;
#endif
    BYTE                   unk_398[0x2c];
};

// SBase.SObjectiveTrigger: 0x3e8 bytes, 80 virtual functions
class ASObjectiveTrigger : public ASGamePlayObject {
public:
    virtual ~ASObjectiveTrigger();
    virtual void VirtualSlot78();
    virtual void VirtualSlot79();

    FString unk_3c4;
    BYTE    unk_3d0[0x18];
};

class UClass;
struct FFrame;

struct FMoverLockInfo {
    class AMover *MoverToLock;
    BYTE ActionBeforeLock;
};

// SBase.SInteractObject: 0x364 bytes, 80 virtual functions
class ASInteractObject : public AActor {
public:
    virtual ~ASInteractObject();
    virtual UBOOL CanUse(class ASPlayerController *Controller);
    virtual void VirtualSlot79();

    BYTE    unk_2f8[8];
    INT     Priority;
    FString unk_304;
    BYTE    unk_310[0x1c];
    BYTE    unk_32c[0x2c];
    BITFIELD bHasFocus : 1;
    BYTE    unk_35c[0x8];

    void execDoTouch(FFrame &Stack, void *const Result);
    void execTriggerEventServer(FFrame &Stack, void *const Result);
    void execUnTriggerEventServer(FFrame &Stack, void *const Result);
    void execSetPriority(FFrame &Stack, void *const Result);
};

// SBase.STriggerInteraction: 0x380 bytes, 80 virtual functions
class ASTriggerInteraction : public ASInteractObject {
public:
    virtual ~ASTriggerInteraction();

    static UClass PrivateStaticClass;
    class ASPlayerController *InstigatorTempo;
    BITFIELD bIsActive : 1, bHackable : 1, bMaintain : 1;
    class ASInterrupteur *OwnerInterrupteur;
    FLOAT MinTriggerTime, LocalRemainingTimeSeconds, Alpha;
    INT RemainingTime;
};

// SBase.SAlarm: 0x360 bytes, 78 virtual functions
class ASAlarm : public AActor {
public:
    virtual ~ASAlarm();

#ifdef VERSUS_LTCG_H
    // The legacy destructor receipts model the private calling convention of the two owning arrays.
    TArrayNoInit<FName> Events;
    TArrayNoInit<class ASObjectiveTrigger *> ObjectiveTriggersToLock;
    TArrayNoInit<struct FMoverLockInfo> MoversToLock;
#else
    TArray<FName> Events;
    TArray<class ASObjectiveTrigger *> ObjectiveTriggersToLock;
    TArray<FMoverLockInfo> MoversToLock;
#endif
    FString               AlarmName;
    FString               AlarmDescription;
    FString               AlarmDescriptionSpy;
    class ASBasicGamePlayObject *TriggerActor;
    INT StartTime, LastCurrentTime;
    FLOAT LastAlphaTime;
    INT Duration, i;
    BYTE MessagePriority;
    BITFIELD bAlarmOn : 1, bLocalAlarmOn : 1;
};

// SBase.SInteractionManager: 0x340 bytes, 78 virtual functions
class ASInteractionManager : public AActor {
public:
    virtual ~ASInteractionManager();

    void Unk_10abf400(INT Index, ASInteractObject *Item);
    void Unk_10abf4c0(ASInteractObject *Item);
    UBOOL Unk_10abee10();
    UBOOL Unk_10abeed0();
    bool HasUsableInteractions();

    void execHasUsableInteractions(struct FFrame &Stack, void *const Result);
    void execSelectFirstViewAbleItem(struct FFrame &Stack, void *const Result);
    void execSelectNextItem(struct FFrame &Stack, void *const Result);

    ASInteractObject *InteractionList[15];
    INT                InteractionCount;
    INT                CurrentInteractionIndex;
    DWORD              unk_33c;
};

#endif
