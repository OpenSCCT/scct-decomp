// laser_mic_volume.h -- AELaserMicVolume
#ifndef CAMPAIGN_GAME_OBJECTS_LASER_MIC_VOLUME_H
#define CAMPAIGN_GAME_OBJECTS_LASER_MIC_VOLUME_H

#include "echelon_volume.h"

class AActor;

// Echelon.ELaserMicVolume: 0x410 bytes, 168 virtual functions
class AELaserMicVolume : public AEVolume {
public:
    DWORD PatternTriggered : 1;
    DWORD Deactivated : 1;
    TArrayNoInit<AActor *> LinkedDynamicOccluders;

    virtual ~AELaserMicVolume() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AELaserMicVolume, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_LASER_MIC_VOLUME_H
