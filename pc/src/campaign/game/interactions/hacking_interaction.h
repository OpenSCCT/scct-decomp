// hacking_interaction.h -- AEHackingInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_HACKING_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_HACKING_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AEHackingGameplay;

// EchelonIngredient.EHackingInteraction: 0x2f4 bytes, 177 virtual functions
class AEHackingInteraction : public AEPopObjectInteraction {
public:
    AEHackingGameplay *HackingGameplay;

    virtual ~AEHackingInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    // New virtual functions, with their slots.
    virtual INT FindBoxIPAtCursorPos();  // 175
    virtual INT FindScannedIPAtCursorPos();  // 176

    DECLARE_LAZY_CLASS_IN(AEHackingInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_HACKING_INTERACTION_H
