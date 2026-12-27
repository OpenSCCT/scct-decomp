// flare.h -- AEFlare
#ifndef CAMPAIGN_GAME_OBJECTS_FLARE_H
#define CAMPAIGN_GAME_OBJECTS_FLARE_H

#include "inventory_item.h"

class AActor;
class AEFlareLight;
class AEmitter;

// EchelonIngredient.EFlare: 0x438 bytes, 181 virtual functions
class AEFlare : public AEInventoryItem {
public:
    FLOAT Lifetime;
    DWORD BurnedUp : 1;
    AEmitter *FlareEffect;
    AEFlareLight *FlareLight;

    virtual ~AEFlare() { ConditionalDestroy(); }

    // New virtual functions, with their slots. The base class has one more argument, so this one replaces nothing.
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0, INT *NextStep = 0);  // 180

    DECLARE_LAZY_CLASS_IN(AEFlare, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_FLARE_H
