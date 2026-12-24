// two_handed_weapon.h -- AETwoHandedWeapon
#ifndef CAMPAIGN_GAME_OBJECTS_TWO_HANDED_WEAPON_H
#define CAMPAIGN_GAME_OBJECTS_TWO_HANDED_WEAPON_H

#include "weapon.h"

// Echelon.ETwoHandedWeapon: 0x53c bytes, 191 virtual functions
class AETwoHandedWeapon : public AEWeapon {
public:

    virtual ~AETwoHandedWeapon() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AETwoHandedWeapon, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_TWO_HANDED_WEAPON_H
