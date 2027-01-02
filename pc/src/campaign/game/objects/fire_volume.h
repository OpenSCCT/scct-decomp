// fire_volume.h -- AEFireVolume
#ifndef CAMPAIGN_GAME_OBJECTS_FIRE_VOLUME_H
#define CAMPAIGN_GAME_OBJECTS_FIRE_VOLUME_H

#include "echelon_volume.h"

class AEPawn;

// EchelonIngredient.EFireVolume.PawnInfo: 0x8 bytes
struct FPawnInfo {
    AEPawn *EPawn;
    DWORD bInFire : 1;
};

// EchelonIngredient.EFireVolume: 0x410 bytes, 168 virtual functions
class AEFireVolume : public AEVolume {
public:
    DWORD bNoCatchOnFire : 1;
    TArrayNoInit<FPawnInfo> PawnsInFire;

    virtual ~AEFireVolume() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEFireVolume, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_FIRE_VOLUME_H
