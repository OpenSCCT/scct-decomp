// hand_cuffs_interaction.h -- AEHandCuffsInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_HAND_CUFFS_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_HAND_CUFFS_INTERACTION_H

#include "interact_object.h"

class AController;
class APlayerController;

// EchelonIngredient.EHandCuffsInteraction: 0x2c8 bytes, 175 virtual functions
class AEHandCuffsInteraction : public AEInteractObject {
public:

    virtual ~AEHandCuffsInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);

    DECLARE_LAZY_CLASS_IN(AEHandCuffsInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_HAND_CUFFS_INTERACTION_H
