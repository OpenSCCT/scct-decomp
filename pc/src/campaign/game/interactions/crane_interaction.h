// crane_interaction.h -- AECraneInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_CRANE_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_CRANE_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AECommInteraction;
class AECraneController;
class APlayerController;

// EchelonIngredient.ECraneInteraction: 0x2f8 bytes, 175 virtual functions
class AECraneInteraction : public AEPopObjectInteraction {
public:
    AECraneController *MyController;
    AECommInteraction *PeerCommunication;

    virtual ~AECraneInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    DECLARE_LAZY_CLASS_IN(AECraneInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_CRANE_INTERACTION_H
