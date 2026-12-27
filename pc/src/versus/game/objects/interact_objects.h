// interact_objects.h -- what a player can use, and the manager that offers it
// Member names, types and offsets are those of the script packages. So are the class sizes.
// No text of the game, its scripts or its editor has these names, and a unit that uses one has to
// record it as invented:
// MarkAimedMine.
#ifndef VERSUS_GAME_OBJECTS_INTERACT_OBJECTS_H
#define VERSUS_GAME_OBJECTS_INTERACT_OBJECTS_H

#include "../../actor/actor.h"
#include "../../core/string_no_init.h"

class ASBasePawn;
class ASInterrupteur;
class ASObjectiveTrigger;
class ASPlayerController;

// SBase.SInteractObject, 0x364 bytes
class ASInteractObject : public AActor {
public:
    virtual ~ASInteractObject();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);
    virtual void UpdateCollisionRadius();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventChangePresenceDetected(UBOOL _b);
    void eventSetFocus(UBOOL Activate);

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);
    void execDoTouch(FFrame &Stack, void *const Result);
    void execPostInteract(FFrame &Stack, void *const Result);
    void execSetPriority(FFrame &Stack, void *const Result);
    void execTriggerEventServer(FFrame &Stack, void *const Result);
    void execUnTriggerEventServer(FFrame &Stack, void *const Result);

    FLOAT ItRadius;
    FLOAT ItHeight;
    INT iPriority;
    FStringNoInit Description;
    FVector vRelativePositionForInteraction;
    FRotator rRotationForInteraction;
    BITFIELD bInUse : 1;
    BITFIELD bUsable : 1;
    BITFIELD bInteractInFront : 1;
    BITFIELD bInteractInFrontWithCollisions : 1;
    BYTE UsableBy;
    FLOAT MaxDistToInteract[10];
    BITFIELD bHasFocus : 1;
    BITFIELD bPresenceDetected : 1;
    INT iReusableTime;
    INT iLastUsedTime;
};

// SBase.SAmmoStockInteraction, 0x364 bytes
class ASAmmoStockInteraction : public ASInteractObject {
public:
    virtual ~ASAmmoStockInteraction();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SBombTargetInteraction, 0x374 bytes
class ASBombTargetInteraction : public ASInteractObject {
public:
    virtual ~ASBombTargetInteraction();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FStringNoInit DescriptionRemove;
    BITFIELD bRemove : 1;
};

// SBase.SComputerInteraction, 0x374 bytes
class ASComputerInteraction : public ASInteractObject {
public:
    virtual ~ASComputerInteraction();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);

    ASObjectiveTrigger *ObjectiveTrigger;
    FStringNoInit AccessDenied;
};

// SBase.SFlagDropZoneInteraction, 0x368 bytes
class ASFlagDropZoneInteraction : public ASInteractObject {
public:
    virtual ~ASFlagDropZoneInteraction();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);

    AActor *MyOwner;
};

// SBase.SMateInteraction, 0x368 bytes
class ASMateInteraction : public ASInteractObject {
public:
    virtual ~ASMateInteraction();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventReplicateMate(ASBasePawn *TheMate);

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);

    ASBasePawn *Mate;
};

// SBase.SBackPackInteraction, 0x36c bytes
class ASBackPackInteraction : public ASMateInteraction {
public:
    virtual ~ASBackPackInteraction();
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    USound *sUseSound;
};

// SBase.SHealMateInteraction, 0x374 bytes
class ASHealMateInteraction : public ASMateInteraction {
public:
    virtual ~ASHealMateInteraction();
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    FVector m_NormalArmsZone;
};

// SBase.SRemoveSpyBulletInteraction, 0x368 bytes
class ASRemoveSpyBulletInteraction : public ASMateInteraction {
public:
    virtual ~ASRemoveSpyBulletInteraction();
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SMineProxInteraction, 0x364 bytes
class ASMineProxInteraction : public ASInteractObject {
public:
    virtual ~ASMineProxInteraction();
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SStickyCamInteraction, 0x364 bytes
class ASStickyCamInteraction : public ASMineProxInteraction {
public:
    virtual ~ASStickyCamInteraction();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

// SBase.SPickupInteraction, 0x368 bytes
class ASPickupInteraction : public ASInteractObject {
public:
    virtual ~ASPickupInteraction();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);

    BITFIELD bCanPickup : 1;
};

// SBase.SShareObjectInteraction, 0x380 bytes
class ASShareObjectInteraction : public ASInteractObject {
public:
    virtual ~ASShareObjectInteraction();
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);

    FStringNoInit tReceived;
    FStringNoInit tGave;
    ASBasePawn *aActorToInteractWith;
};

// SBase.STriggerInteraction, 0x380 bytes
class ASTriggerInteraction : public ASInteractObject {
public:
    virtual ~ASTriggerInteraction();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL CanUse(ASPlayerController *TheController);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCanUse(FFrame &Stack, void *const Result);
    void execHandleEventInfo(FFrame &Stack, void *const Result);

    ASPlayerController *InstigatorTempo;
    BITFIELD bIsActive : 1;
    BITFIELD bHackable : 1;
    BITFIELD bMaintain : 1;
    ASInterrupteur *OwnerInterrupteur;
    FLOAT MinTriggerTime;
    FLOAT LocalRemainingTimeSeconds;
    FLOAT Alpha;
    INT RemainingTime;
};

// SBase.SInteractionManager, 0x340 bytes
class ASInteractionManager : public AActor {
public:
    virtual ~ASInteractionManager();
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
        UPackageMap *Map, UActorChannel *Channel);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
        const FVector &SrcLocation);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    bool HasUsableInteractions();
    UBOOL SelectFirstViewAbleItem();
    UBOOL SelectNextItem();
    void AddObjectAtIndex(ASInteractObject *Object, INT i);
    void AddInteractionObj(ASInteractObject *Object);
    void RemoveObject(ASInteractObject *Object);
    void MarkAimedMine();

    // Events: each calls the script function of its name.
    void eventEv_AddObjetOnClient(ASInteractObject *Obj, INT i);
    void eventEv_RemoveInteractionObjOnClient(ASInteractObject *Object);

    // Functions that scripts call.
    void execAddInteractionObj(FFrame &Stack, void *const Result);
    void execAddObjectAtIndex(FFrame &Stack, void *const Result);
    void execCalc(FFrame &Stack, void *const Result);
    void execCheckPriority(FFrame &Stack, void *const Result);
    void execGetCurrentInteraction(FFrame &Stack, void *const Result);
    void execGetCurrentSubInteraction(FFrame &Stack, void *const Result);
    void execGetNbInteractions(FFrame &Stack, void *const Result);
    void execHasUsableInteractions(FFrame &Stack, void *const Result);
    void execRemoveInteractionObj(FFrame &Stack, void *const Result);
    void execRemoveObject(FFrame &Stack, void *const Result);
    void execSelectFirstViewAbleItem(FFrame &Stack, void *const Result);
    void execSelectNextItem(FFrame &Stack, void *const Result);
    void execSelectPreviousItem(FFrame &Stack, void *const Result);

    ASInteractObject *Interactions[15];
    INT NbObjects;
    INT SelectedInteractions;
    INT SelectedSubInteractions;
};

#endif
