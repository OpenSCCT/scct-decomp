// pick_lock_interaction.h -- AEPickLockInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_PICK_LOCK_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_PICK_LOCK_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AEDualLock;
class AEHandCuffs;
class AEPickLockSystem;
class AESwingingDoor;
class AETrapMover;
class APawn;

// EchelonIngredient.EPickLockInteraction: 0x308 bytes, 175 virtual functions
class AEPickLockInteraction : public AEPopObjectInteraction {
public:
    AESwingingDoor *PickedDoor;
    AETrapMover *PickedTrap;
    AEHandCuffs *PickedCuffs;
    AEDualLock *PickedDualLock;
    AEPickLockSystem *PLS;
    DWORD bHasBeenInitInteracted : 1;

    virtual ~AEPickLockInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    // Functions that scripts call.
    void execshittyInterInitInteract(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEPickLockInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_PICK_LOCK_INTERACTION_H
