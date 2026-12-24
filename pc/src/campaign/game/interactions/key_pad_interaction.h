// key_pad_interaction.h -- AEKeyPadInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_KEY_PAD_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_KEY_PAD_INTERACTION_H

#include "pop_object_interaction.h"

class AController;
class AEKeyPad;
class APawn;
class APlayerController;

// EchelonIngredient.EKeyPadInteraction: 0x2f4 bytes, 175 virtual functions
class AEKeyPadInteraction : public AEPopObjectInteraction {
public:
    AEKeyPad *MyKeyPad;

    virtual ~AEKeyPadInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void GetDescription(TArray<FstInteractionInfo> &actions, APlayerController *epc = 0);
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);
    virtual UBOOL KeyEvent(const FString &key, EInputAction action, FLOAT delta, INT iKey,
        UBOOL bAuto);

    INT GetValidKey();
    INT FindButtonAtCursorPos();

    DECLARE_LAZY_CLASS_IN(AEKeyPadInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_KEY_PAD_INTERACTION_H
