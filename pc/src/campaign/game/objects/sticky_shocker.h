// sticky_shocker.h -- AEStickyShocker
#ifndef CAMPAIGN_GAME_OBJECTS_STICKY_SHOCKER_H
#define CAMPAIGN_GAME_OBJECTS_STICKY_SHOCKER_H

#include "secondary_ammo.h"

class AActor;
class USound;

// EchelonIngredient.EStickyShocker: 0x438 bytes, 181 virtual functions
class AEStickyShocker : public AESecondaryAmmo {
public:
    USound *ElectrocuteSound;
    FLOAT fWaterPlanZ;

    virtual ~AEStickyShocker() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual UBOOL AmmoContact(const FVector &hitDirection, const FVector &hitNormal,
        UBOOL bInvalidShot, AActor *hit);

    DECLARE_LAZY_CLASS_IN(AEStickyShocker, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_STICKY_SHOCKER_H
