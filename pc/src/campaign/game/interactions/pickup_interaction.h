// pickup_interaction.h -- AEPickupInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_PICKUP_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_PICKUP_INTERACTION_H

#include "interact_object.h"

class AController;
class APawn;
class APlayerController;

// Echelon.EPickupInteraction: 0x2cc bytes, 175 virtual functions
class AEPickupInteraction : public AEInteractObject {
public:
    FName PreviousItemClass;

    virtual ~AEPickupInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AEPickupInteraction, L"Echelon")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_PICKUP_INTERACTION_H
