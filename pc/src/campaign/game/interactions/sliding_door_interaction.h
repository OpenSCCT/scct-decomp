// sliding_door_interaction.h -- AESlidingDoorInteraction
#ifndef CAMPAIGN_GAME_INTERACTIONS_SLIDING_DOOR_INTERACTION_H
#define CAMPAIGN_GAME_INTERACTIONS_SLIDING_DOOR_INTERACTION_H

#include "door_interaction.h"

class APawn;

// EchelonIngredient.ESlidingDoorInteraction: 0x2dc bytes, 175 virtual functions
class AESlidingDoorInteraction : public AEDoorInteraction {
public:

    virtual ~AESlidingDoorInteraction() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL IsAvailable();
    virtual void SetInteractLocation(APawn *interactPawn);

    DECLARE_LAZY_CLASS_IN(AESlidingDoorInteraction, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_SLIDING_DOOR_INTERACTION_H
