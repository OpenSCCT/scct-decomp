// flash_grenade.h -- AEFlashGrenade
#ifndef CAMPAIGN_GAME_OBJECTS_FLASH_GRENADE_H
#define CAMPAIGN_GAME_OBJECTS_FLASH_GRENADE_H

#include "inventory_item.h"

class AActor;

// EchelonIngredient.EFlashGrenade: 0x438 bytes, 180 virtual functions
class AEFlashGrenade : public AEInventoryItem {
public:
    FLOAT FlashMinRadius;
    FLOAT FlashMinAngle;
    FLOAT FlashMinTime;
    FLOAT FlashMaxTime;

    virtual ~AEFlashGrenade() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void ExplosionEffect(AActor *actor, const FLOAT &fDistance, const FVector &incomingDir);

    DECLARE_LAZY_CLASS_IN(AEFlashGrenade, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_FLASH_GRENADE_H
