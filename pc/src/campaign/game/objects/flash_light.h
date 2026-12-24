// flash_light.h -- AEFlashLight
#ifndef CAMPAIGN_GAME_OBJECTS_FLASH_LIGHT_H
#define CAMPAIGN_GAME_OBJECTS_FLASH_LIGHT_H

#include "gameplay_object.h"

class UStaticMesh;
class UClass;
class AActor;
class AEDynamicLight;
class AEmitter;
class UTexture;

// Echelon.EFlashLight: 0x40c bytes, 180 virtual functions
class AEFlashLight : public AEGameplayObject {
public:
    AEDynamicLight *Light;
    UTexture *lightSpotMaterial;
    AEmitter *ConeFlashlight;
    UClass *ConeFlashlightClass;  // class<Engine.Emitter>

    virtual ~AEFlashLight() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);
    virtual INT IsBlockedBy(const AActor *Other, DWORD TraceFlags) const;

    void ToggleLight(UBOOL bOn);
    UBOOL IsOn();

    // Functions that scripts call.
    void execToggleLight(FFrame &Stack, void *const Result);
    void execIsLightOn(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEFlashLight, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_FLASH_LIGHT_H
