// key_pad_interaction_hanged.h -- AEKeyPadInteractionHanged
#ifndef CAMPAIGN_GAME_INTERACTIONS_KEY_PAD_INTERACTION_HANGED_H
#define CAMPAIGN_GAME_INTERACTIONS_KEY_PAD_INTERACTION_HANGED_H

#include "key_pad_interaction.h"

class AController;
class APawn;

// EchelonIngredient.EKeyPadInteractionHanged: 0x2f4 bytes, 175 virtual functions
class AEKeyPadInteractionHanged : public AEKeyPadInteraction {
public:

    virtual ~AEKeyPadInteractionHanged() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AEKeyPadInteractionHanged, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_KEY_PAD_INTERACTION_HANGED_H
