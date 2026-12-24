// shoulder_charge_interaction.h -- AEShoulderChargeInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_SHOULDER_CHARGE_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_SHOULDER_CHARGE_INTERACTION_H

#include "charge_interaction.h"

class AController;

// EchelonIngredient.EShoulderChargeInteraction: 0x300 bytes, 175 virtual functions
class AEShoulderChargeInteraction : public AEChargeInteraction {
public:

    virtual ~AEShoulderChargeInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL IsAvailable();
    virtual void InitInteract(AController *instigator, BYTE actionIdx);
    virtual void PostInteract(AController *instigator);

    DECLARE_LAZY_CLASS_IN(AEShoulderChargeInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_SHOULDER_CHARGE_INTERACTION_H
