// one_handed_weapon.h -- AEOneHandedWeapon
#ifndef CAMPAIGN_GAME_OBJECTS_ONE_HANDED_WEAPON_H
#define CAMPAIGN_GAME_OBJECTS_ONE_HANDED_WEAPON_H

#include "weapon.h"

// Echelon.EOneHandedWeapon: 0x53c bytes, 191 virtual functions
class AEOneHandedWeapon : public AEWeapon {
public:

    virtual ~AEOneHandedWeapon() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();

    DECLARE_LAZY_CLASS_IN(AEOneHandedWeapon, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_ONE_HANDED_WEAPON_H
