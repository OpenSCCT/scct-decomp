// emergency_light.h -- AEEmergencyLight
#ifndef CAMPAIGN_GAME_OBJECTS_EMERGENCY_LIGHT_H
#define CAMPAIGN_GAME_OBJECTS_EMERGENCY_LIGHT_H

#include "gameplay_object_light.h"

// EchelonIngredient.EEmergencyLight.stDefaultLightSetting: 0x8 bytes
struct FstDefaultLightSetting {
    BYTE DefaultSpecularBrightness;
    BYTE DefaultLightSpecularHue;
    BYTE DefaultLightBrightness;
    BYTE DefaultLightHue;
    BYTE DefaultLightSaturation;
    BYTE __Pad0;
    BYTE __Pad1;
    BYTE __Pad2;
};

// EchelonIngredient.EEmergencyLight: 0x444 bytes, 180 virtual functions
class AEEmergencyLight : public AEGameplayObjectLight {
public:
    FstDefaultLightSetting EmergencyLightSetting;
    DWORD bEmergencyMode : 1;
    FLOAT fBrightnessMult;
    FLOAT fSpecularMult;
    TArrayNoInit<FstDefaultLightSetting> InitialSettings;

    virtual ~AEEmergencyLight() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();
    virtual void PreBeginPlay();
    virtual void PostBeginPlay();
    virtual void PostPropEditChange(FName ChangedProp);

    void EmergencyLighting(const UBOOL &bOn);

    // Functions that scripts call.
    void execEmergencyLighting(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEEmergencyLight, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_EMERGENCY_LIGHT_H
