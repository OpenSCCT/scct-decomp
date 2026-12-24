// door_interaction.h -- AEDoorInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_DOOR_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_DOOR_INTERACTION_H

#include "interact_object.h"

class AController;
class AEBaseDoor;
class APawn;
class APlayerController;

enum eDoorActions {
    DACT_Open,
    DACT_OpenSlide,
    DACT_Stealth,
    DACT_Bash,
    DACT_Break,
    DACT_Close,
    DACT_CloseSlide,
    DACT_Pick,
    DACT_Optic,
};

// EchelonIngredient.EDoorInteraction: 0x2dc bytes, 175 virtual functions
class AEDoorInteraction : public AEInteractObject {
public:
    AEBaseDoor *MyDoor;
    AController *MyOpener;
    BYTE MyActionType;  // eDoorActions
    DWORD bLeftSide : 1;
    DWORD bStealthForceClose : 1;
    DWORD OccFading : 1;
    FLOAT TargetParam;

    virtual ~AEDoorInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual void SetActionIdx(BYTE actionIdx);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);
    virtual UBOOL IsLocked();

    FVector GetEndLocation(APawn *interactPawn) const;

    DECLARE_LAZY_CLASS_IN(AEDoorInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_DOOR_INTERACTION_H
