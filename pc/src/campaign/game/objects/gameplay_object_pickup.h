// gameplay_object_pickup.h -- AEGameplayObjectPickup
#ifndef CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_PICKUP_H
#define CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_PICKUP_H

#include "gameplay_object.h"

// EchelonIngredient.EGameplayObjectPickup: 0x3fc bytes, 180 virtual functions
class AEGameplayObjectPickup : public AEGameplayObject {
public:

    virtual ~AEGameplayObjectPickup() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEGameplayObjectPickup, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_GAMEPLAY_OBJECT_PICKUP_H
