// level_actor_upkeep.h -- what the level does for its actors between two frames
#ifndef CAMPAIGN_LEVEL_LEVEL_ACTOR_UPKEEP_H
#define CAMPAIGN_LEVEL_LEVEL_ACTOR_UPKEEP_H

#include "../actor/ocean_water_info.h"
#include "level.h"

// VIEW: part of ULevel, to be joined with level.h. The names are invented.
class ULevelUpkeep : public ULevel {
public:
    void UpdateSoftActors();        // 0x178ff0
    void FreeActorGeometry();       // 0x1790a0
    void FreeActorLights();         // 0x179140
};

// VIEW: part of AEOceanWaterInfo, to be joined with actor/ocean_water_info.h. The name is invented.
class AEOceanWaterInfoView : public AEOceanWaterInfo {
public:
    void UpdateWaves(INT Option1, INT Option2, INT Option3, INT Option4);   // 0xae390
};

#endif // CAMPAIGN_LEVEL_LEVEL_ACTOR_UPKEEP_H
