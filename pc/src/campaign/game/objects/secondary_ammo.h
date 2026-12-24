// secondary_ammo.h -- AESecondaryAmmo
#ifndef CAMPAIGN_GAME_OBJECTS_SECONDARY_AMMO_H
#define CAMPAIGN_GAME_OBJECTS_SECONDARY_AMMO_H

#include "inventory_item.h"
#include "../event_names.h"

class AActor;
class AEMainGun;

enum eSecAmmoType {
    ESECT_HighVelocity,
    ESECT_LowVelocity,
};

// Echelon.ESecondaryAmmo: 0x430 bytes, 181 virtual functions
class AESecondaryAmmo : public AEInventoryItem {
public:
    AEMainGun *OwnerGun;
    BYTE eAmmoType;  // eSecAmmoType

    virtual ~AESecondaryAmmo() { ConditionalDestroy(); }

    // New virtual functions, with their slots.
    virtual UBOOL AmmoContact(const FVector &hitDirection, const FVector &hitNormal,
        UBOOL bInvalidShot, AActor *hit);  // 180

    // Events that the scripts define.
    void eventAmmoContact(FVector HitDirection, FVector HitNormal, AActor *Hit)
    {
        struct {
            FVector HitDirection;
            FVector HitNormal;
            AActor *Hit;
        } Parms;
        Parms.HitDirection = HitDirection;
        Parms.HitNormal = HitNormal;
        Parms.Hit = Hit;
        ProcessEvent(FindFunctionChecked(ECHELON_AmmoContact), &Parms);
    }

    DECLARE_LAZY_CLASS_IN(AESecondaryAmmo, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_SECONDARY_AMMO_H
