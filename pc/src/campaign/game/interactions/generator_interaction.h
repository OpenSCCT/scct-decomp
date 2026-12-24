// generator_interaction.h -- AEGeneratorInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_GENERATOR_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_GENERATOR_INTERACTION_H

#include "interact_object.h"

class AController;
class AEGenerator;
class APawn;
class APlayerController;

// EchelonIngredient.EGeneratorInteraction: 0x2d0 bytes, 175 virtual functions
class AEGeneratorInteraction : public AEInteractObject {
public:
    AEGenerator *MyGenerator;
    BYTE MyActionType;

    virtual ~AEGeneratorInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AEGeneratorInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_GENERATOR_INTERACTION_H
