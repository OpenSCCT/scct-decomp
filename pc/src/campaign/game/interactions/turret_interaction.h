// turret_interaction.h -- AETurretInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_TURRET_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_TURRET_INTERACTION_H

#include "interact_object.h"

class AController;
class AETurretConsole;
class APawn;
class APlayerController;

// EchelonIngredient.ETurretInteraction: 0x2d0 bytes, 175 virtual functions
class AETurretInteraction : public AEInteractObject {
public:
    AETurretConsole *TurretConsole;
    BYTE MyActionType;

    virtual ~AETurretInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AETurretInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_TURRET_INTERACTION_H
