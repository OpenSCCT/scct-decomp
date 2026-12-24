// telemetric_device.h -- AETelemetricDevice
#ifndef CAMPAIGN_GAME_OBJECTS_TELEMETRIC_DEVICE_H
#define CAMPAIGN_GAME_OBJECTS_TELEMETRIC_DEVICE_H

#include "gameplay_object.h"

class UStaticMesh;

// EchelonIngredient.ETelemetricDevice: 0x400 bytes, 180 virtual functions
class AETelemetricDevice : public AEGameplayObject {
public:
    UStaticMesh *FemaleTelemetricMesh;

    virtual ~AETelemetricDevice() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AETelemetricDevice, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_TELEMETRIC_DEVICE_H
