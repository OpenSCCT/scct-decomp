// occlusion_zone.h -- AEOcclusionZone
#ifndef CAMPAIGN_GAME_MISSION_OCCLUSION_ZONE_H
#define CAMPAIGN_GAME_MISSION_OCCLUSION_ZONE_H

#include "../../actor/actor.h"

class AEZoneInfo;

// Echelon.EOcclusionZone: 0x2c0 bytes. Its zones share one sound occlusion.
class AEOcclusionZone : public AActor {
public:
    TArrayNoInit<AEZoneInfo *> IncludedZones;  // 0x2b4

    DECLARE_LAZY_CLASS_IN(AEOcclusionZone, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_OCCLUSION_ZONE_H
