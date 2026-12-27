// smoke_grenade.h -- AESmokeGrenade
#ifndef CAMPAIGN_GAME_OBJECTS_SMOKE_GRENADE_H
#define CAMPAIGN_GAME_OBJECTS_SMOKE_GRENADE_H

#include "inventory_item.h"

class AActor;
class AEVolumeTrigger;
class AXSmokeCloud;

// EchelonIngredient.ESmokeGrenade: 0x43c bytes, 180 virtual functions
class AESmokeGrenade : public AEInventoryItem {
public:
    AXSmokeCloud *smoke;
    DWORD bUsedUp : 1;
    AEVolumeTrigger *DetectionVolume;
    FLOAT fRatio;
    FLOAT fSmokeRadius;

    virtual ~AESmokeGrenade() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep = 0,
        UBOOL bCheckLuminosity = 1, INT *NextStep = 0);

    UBOOL CheckProjectionPoint(AActor *actor, FVector &end, FVector &start);

    DECLARE_LAZY_CLASS_IN(AESmokeGrenade, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SMOKE_GRENADE_H
