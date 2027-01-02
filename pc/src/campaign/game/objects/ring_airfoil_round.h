// ring_airfoil_round.h -- AERingAirfoilRound
#ifndef CAMPAIGN_GAME_OBJECTS_RING_AIRFOIL_ROUND_H
#define CAMPAIGN_GAME_OBJECTS_RING_AIRFOIL_ROUND_H

#include "secondary_ammo.h"

class AActor;
class AEDetect;
class USound;

// EchelonIngredient.ERingAirfoilRound: 0x43c bytes, 181 virtual functions
class AERingAirfoilRound : public AESecondaryAmmo {
public:
    AEDetect *DetectionZone;
    USound *ImpactSound;
    DWORD ImpactPlayed : 1;

    virtual ~AERingAirfoilRound() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void NotifyBump(AActor *Other, INT Pill);

    DECLARE_LAZY_CLASS_IN(AERingAirfoilRound, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_RING_AIRFOIL_ROUND_H
