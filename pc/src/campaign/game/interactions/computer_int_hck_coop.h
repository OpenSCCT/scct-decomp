// computer_int_hck_coop.h -- AEComputerIntHckCoop
#ifndef CAMPAIGN_GAME_INTERACTIONS_COMPUTER_INT_HCK_COOP_H
#define CAMPAIGN_GAME_INTERACTIONS_COMPUTER_INT_HCK_COOP_H

#include "computer_interaction.h"

class AController;
class APawn;

// EchelonIngredient.EComputerIntHckCoop: 0x2d4 bytes, 175 virtual functions
class AEComputerIntHckCoop : public AEComputerInteraction {
public:

    virtual ~AEComputerIntHckCoop() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void Interact(AController *instigator);
    virtual void PostInteract(AController *instigator);
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AEComputerIntHckCoop, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_COMPUTER_INT_HCK_COOP_H
