// alarm_light.h -- AEAlarmLight
#ifndef CAMPAIGN_GAME_OBJECTS_ALARM_LIGHT_H
#define CAMPAIGN_GAME_OBJECTS_ALARM_LIGHT_H

#include "gameplay_object_light.h"

// EchelonIngredient.EAlarmLight: 0x44c bytes, 180 virtual functions
class AEAlarmLight : public AEGameplayObjectLight {
public:
    FLOAT fMinPercent;
    FLOAT fFadeTime;
    FLOAT fIncrementer;
    TArrayNoInit<BYTE> MinBrightness;
    TArrayNoInit<BYTE> MaxBrightness;
    DWORD bTickMe : 1;

    virtual ~AEAlarmLight() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    // Functions that scripts call.
    void execResetLights(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEAlarmLight, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_ALARM_LIGHT_H
