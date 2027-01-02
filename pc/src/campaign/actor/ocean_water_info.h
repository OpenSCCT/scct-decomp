// ocean_water_info.h -- AEOceanWaterInfo, the waves and the material of open water
#ifndef CAMPAIGN_ACTOR_OCEAN_WATER_INFO_H
#define CAMPAIGN_ACTOR_OCEAN_WATER_INFO_H

#include "level_infos.h"

class UOceanPatchSet;
class USCX_water_material;

// Engine.EOceanWaterInfo.WaterWaveInfo: 0x10 bytes
struct FWaterWaveInfo {
    FLOAT Height;
    FLOAT Length;
    FLOAT Angle;
    FLOAT Speed;
};

// Engine.EOceanWaterInfo: 0x348 bytes
class AEOceanWaterInfo : public AInfo {
public:
    INT PatchSizeX;
    INT PatchSizeY;
    INT PatchWidth;
    INT PatchHeight;
    UOceanPatchSet *m_patchSet;
    FLOAT WaterWidth;
    FLOAT WaterHeight;
    FLOAT WaveHeight;
    FLOAT WaveAngle;
    FLOAT WaveSpeed;
    FWaterWaveInfo WaveInfo[4];
    FVector vExtent;
    USCX_water_material *WaterMaterial;
    DWORD DistanceBlendingEnabled : 1;
    FLOAT DistanceBlendingStart;
    FLOAT DistanceBlendingEnd;
    FColor DistanceBlendingColor;
    TArrayNoInit<AZoneInfo *> ZoneList;

    DECLARE_LAZY_CLASS_IN(AEOceanWaterInfo, L"Engine")
};

#endif // CAMPAIGN_ACTOR_OCEAN_WATER_INFO_H
