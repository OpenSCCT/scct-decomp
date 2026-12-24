// trap_interaction.h -- AETrapInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_TRAP_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_TRAP_INTERACTION_H

#include "interact_object.h"

class AController;
class AETrapMover;
class APawn;
class APlayerController;

enum eTrapActions {
    TACT_Open,
    TACT_Pick,
    TACT_Optic,
};

// EchelonIngredient.ETrapInteraction: 0x2d0 bytes, 175 virtual functions
class AETrapInteraction : public AEInteractObject {
public:
    AETrapMover *Trap;
    BYTE MyActionType;  // eTrapActions

    virtual ~AETrapInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AETrapInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_TRAP_INTERACTION_H
