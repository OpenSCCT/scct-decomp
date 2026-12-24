// interact_object.h -- AEInteractObject
#ifndef CAMPAIGN_GAME_INTERACTIONS_INTERACT_OBJECT_H
#define CAMPAIGN_GAME_INTERACTIONS_INTERACT_OBJECT_H

#include "../../actor/actor.h"
#include "../../object/object_enums.h"
#include "../../engine/event_names.h"

class UPrimitive;
class AActor;
class AController;
class APawn;
class APlayerController;

// Engine.EInteractObject.stInteractionInfo: 0x10 bytes
struct FstInteractionInfo {
    FString actionDesc;
    BYTE actionByte;
};

// Engine.EInteractObject: 0x2c8 bytes, 175 virtual functions
class AEInteractObject : public AActor {
public:
    INT iPriority;
    APlayerController *InteractionPlayerController;
    DWORD bLock : 1;
    DWORD bExclusive : 1;
    DWORD bSlave : 1;
    DWORD bDisplayOnly : 1;
    DWORD bCoopInteract : 1;
    BYTE ExclusiveMask;
    INT InteractionID;

    AEInteractObject();
    virtual ~AEInteractObject() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UPrimitive *ShouldBeTraceBy(AActor *SourceActor, DWORD TraceFlags, UBOOL &bProjHit);
    virtual INT IsBlockedBy(const AActor *Other, DWORD TraceFlags) const;
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();

    // New virtual functions, with their slots.
    virtual UBOOL IsAvailable();  // 166
    virtual void GetDescription(TArray<FstInteractionInfo> &actions,
        APlayerController *epc = 0);  // 167
    virtual void InitInteract(AController *instigator, BYTE actionIdx);  // 168
    virtual void SetActionIdx(BYTE actionIdx) {}  // 169
    virtual void Interact(AController *instigator);  // 170
    virtual void PostInteract(AController *instigator);  // 171
    virtual void SetInteractLocation(APawn *interactPawn) {}  // 172
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto) { return false; }  // 173
    virtual UBOOL IsLocked() { return false; }  // 174

    void AddAction(TArray<FstInteractionInfo> &actions, const FString &str,
        const BYTE &byte = -1) const;
    void SetPriority(const INT &newPriority);
    void ResetPlayerInteraction(APawn *player);

    // Functions that scripts call.
    void execCPPKeyEvent(FFrame &Stack, void *const Result);
    void execCPPInteract(FFrame &Stack, void *const Result);
    void execCPPPostInteract(FFrame &Stack, void *const Result);
    void execCPPSetInteractLocation(FFrame &Stack, void *const Result);
    void execSetPriority(FFrame &Stack, void *const Result);
    void execResetPlayerInteraction(FFrame &Stack, void *const Result);
    void execCPPIsAvailable(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    void eventInitInteract(AController *Instigator)
    {
        struct {
            AController *Instigator;
        } Parms;
        Parms.Instigator = Instigator;
        ProcessEvent(FindFunctionChecked(ENGINE_InitInteract), &Parms);
    }
    void eventActorGotoState(AActor *A, FName State, FName Label)
    {
        struct {
            AActor *A;
            FName State;
            FName Label;
        } Parms;
        Parms.A = A;
        Parms.State = State;
        Parms.Label = Label;
        ProcessEvent(FindFunctionChecked(ENGINE_ActorGotoState), &Parms);
    }
    UBOOL eventActorIsInState(AActor *A, FName State)
    {
        struct {
            AActor *A;
            FName State;
            UBOOL ReturnValue;
        } Parms;
        Parms.A = A;
        Parms.State = State;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_ActorIsInState), &Parms);
        return Parms.ReturnValue;
    }
    void eventAdjustPawnPosition(APawn *InteractPawn, FVector &MovePos)
    {
        struct {
            APawn *InteractPawn;
            FVector MovePos;
        } Parms;
        Parms.InteractPawn = InteractPawn;
        Parms.MovePos = MovePos;
        ProcessEvent(FindFunctionChecked(ENGINE_AdjustPawnPosition), &Parms);
        MovePos = Parms.MovePos;
    }
    FString eventGetDescription()
    {
        struct {
            FString ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_GetDescription), &Parms);
        return Parms.ReturnValue;
    }
    UBOOL eventCanUseOpenDoorType(BYTE openType)
    {
        struct {
            BYTE openType;
            UBOOL ReturnValue;
        } Parms;
        Parms.openType = openType;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_CanUseOpenDoorType), &Parms);
        return Parms.ReturnValue;
    }
    void eventCallEndEvent()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_CallEndEvent), 0);
    }
    void eventFailedCoopTimedInteraction()
    {
        ProcessEvent(FindFunctionChecked(ENGINE_FailedCoopTimedInteraction), 0);
    }
    void eventLockOwner(UBOOL bLocked)
    {
        struct {
            UBOOL bLocked;
        } Parms;
        Parms.bLocked = bLocked;
        ProcessEvent(FindFunctionChecked(ENGINE_LockOwner), &Parms);
    }
    UBOOL eventIsAvailable()
    {
        struct {
            UBOOL ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(ENGINE_IsAvailable), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AEInteractObject, L"Engine")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_INTERACT_OBJECT_H
