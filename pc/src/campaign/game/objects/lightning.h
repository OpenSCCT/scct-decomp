// lightning.h -- AELightning
#ifndef CAMPAIGN_GAME_OBJECTS_LIGHTNING_H
#define CAMPAIGN_GAME_OBJECTS_LIGHTNING_H

#include "../../particles/emitter.h"

class AActor;
class AELight;
class APlayerController;
class UERandomSoundEvent;
struct FWeatherState;

// Echelon.ELightning.MaskingInterval: 0xc bytes
struct FMaskingInterval {
    FLOAT StartTime;
    FLOAT EndTime;
    BYTE Intensity;  // ESoundMaskingIntensity
};

// Echelon.ELightning.MaskingArray: 0xc bytes
struct FMaskingArray {
    TArray<FMaskingInterval> MArray;
};

// Echelon.ELightning.LightningWeatherProp: 0x34 bytes
struct FLightningWeatherProp {
    FName lightningWeatherName;
    FRange interval;
    FLOAT startupTime;
    FRange flashDuration;
    FLOAT flashStartupTime;
    UERandomSoundEvent *oneShotSounds;
    FLOAT soundDelay;
    TArray<FMaskingArray> MaskingIntervals;
    INT SoundPlayed;
};

// Echelon.ELightning.LightningEdLight: 0x8 bytes
struct FLightningEdLight {
    AELight *ELight;
    BYTE initialType;
};

// Echelon.ELightning: 0x390 bytes, 172 virtual functions
class AELightning : public AEmitter {
public:
    TArrayNoInit<AELight *> ELights;
    DWORD SyncLightsWithFlash : 1;
    FLOAT nextRespawnTimer;
    FLOAT flashTime;
    FLOAT flashStartup;
    APlayerController *localPlayer;
    AActor *SoundPlayer;
    DWORD bUsePawn : 1;
    INT currentPropIdx;
    TArrayNoInit<FLightningWeatherProp> weatherPropArray;
    TArrayNoInit<FLightningEdLight> ed_ELights;

    virtual ~AELightning() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostLoad();
    virtual void PostBeginPlay();
    virtual void PostEditChange();
    virtual void PostScriptDestroyed();
    virtual void PreBuild();
    virtual void PostBuild();
    virtual void ApplyWeather(FWeatherState *_ws);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    // New virtual functions, with their slots.
    virtual void Respawn();  // 171
    virtual INT Flash(FLOAT _dt);  // 172

    void SwitchAttachedLights(UBOOL _On);
    FLightningWeatherProp *CurrentProp();
    FLightningWeatherProp *Prop(INT i);

    DECLARE_LAZY_CLASS_IN(AELightning, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_LIGHTNING_H
