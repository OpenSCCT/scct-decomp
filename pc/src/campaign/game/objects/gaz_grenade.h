// gaz_grenade.h -- AEGazGrenade
#ifndef CAMPAIGN_GAME_OBJECTS_GAZ_GRENADE_H
#define CAMPAIGN_GAME_OBJECTS_GAZ_GRENADE_H

#include "secondary_ammo.h"

class AEDetect;
class AXGazParticle;

// EchelonIngredient.EGazGrenade: 0x43c bytes, 181 virtual functions
class AEGazGrenade : public AESecondaryAmmo {
public:
    AXGazParticle *Gaz;
    DWORD bUsedUp : 1;
    AEDetect *DetectionZone;

    virtual ~AEGazGrenade() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEGazGrenade, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_GAZ_GRENADE_H
