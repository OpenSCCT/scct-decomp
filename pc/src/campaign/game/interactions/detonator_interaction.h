// detonator_interaction.h -- AEDetonatorInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_DETONATOR_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_DETONATOR_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AEDetonator;
class APawn;
class APlayerController;

// EchelonIngredient.EDetonatorInteraction: 0x2f4 bytes, 175 virtual functions
class AEDetonatorInteraction : public AEPopObjectInteraction {
public:
    AEDetonator *Detonator;

    virtual ~AEDetonatorInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AEDetonatorInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_DETONATOR_INTERACTION_H
