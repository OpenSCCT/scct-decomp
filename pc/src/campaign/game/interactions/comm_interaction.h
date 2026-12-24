// comm_interaction.h -- AECommInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_COMM_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_COMM_INTERACTION_H

#include "interact_object.h"

class AController;
class AEPlayerController;
class APlayerController;

// EchelonIngredient.ECommInteraction: 0x2cc bytes, 175 virtual functions
class AECommInteraction : public AEInteractObject {
public:
    AEPlayerController *Communicator;

    virtual ~AECommInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AECommInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COMM_INTERACTION_H
