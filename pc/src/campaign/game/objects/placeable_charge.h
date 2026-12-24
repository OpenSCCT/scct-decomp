// placeable_charge.h -- AEPlaceableCharge
#ifndef CAMPAIGN_GAME_OBJECTS_PLACEABLE_CHARGE_H
#define CAMPAIGN_GAME_OBJECTS_PLACEABLE_CHARGE_H

#include "gameplay_object.h"

class AEPlayerController;

// EchelonIngredient.EPlaceableCharge: 0x400 bytes, 180 virtual functions
class AEPlaceableCharge : public AEGameplayObject {
public:
    AEPlayerController *EPC;

    virtual ~AEPlaceableCharge() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();

    void CalculatePosition();

    // Functions that scripts call.
    void execCalculatePosition(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEPlaceableCharge, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_PLACEABLE_CHARGE_H
