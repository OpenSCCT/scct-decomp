// sprinkler.h -- AESprinkler
#ifndef CAMPAIGN_GAME_OBJECTS_SPRINKLER_H
#define CAMPAIGN_GAME_OBJECTS_SPRINKLER_H

#include "gameplay_object.h"

class UClass;
class AActor;
class AEScalingActor;
class AEmitter;
class USound;
class UStaticMesh;
class UWeather;

enum eSprinklerState {
    SPRST_Dormant,
    SPRST_Activated,
    SPRST_Dead,
};

// EchelonIngredient.ESprinkler: 0x478 bytes, 182 virtual functions
class AESprinkler : public AEGameplayObject {
public:
    UWeather *Weather;
    AESprinkler *LinkedSprinkler;
    AActor *LiquidPuddle;
    FLOAT ActivateLinkedDelay;
    FLOAT SfxKillDelay;
    FLOAT WaterBigScaleIn;
    FLOAT WaterBigScaleOut;
    FLOAT WaterSmallScaleIn;
    FLOAT WaterSmallScaleOut;
    FLOAT TotalDuration;
    TArrayNoInit<AActor *> affectedMovers;
    FLOAT attenuationOuterRadius;
    FLOAT attenuationThreshold;
    FLOAT attenuationTransitTime;
    BYTE eState;  // eSprinklerState
    AESprinkler *caller;
    AEScalingActor *WaterSmall;
    AEScalingActor *WaterBig;
    UStaticMesh *WaterMeshSmall;
    UStaticMesh *WaterMeshBig;
    AEmitter *WaterSfx;
    UClass *WaterSfxClass;  // class<Engine.Emitter>
    FVector sfxLocalOffset;
    USound *StartWater;
    USound *StopWater;
    FLOAT AlarmTimer;
    DWORD PlayAlarm : 1;

    virtual ~AESprinkler() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostEditChange();
    virtual void PostEditLoad();
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual void CheckForErrors();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL IsRainingActor() { return true; }
    virtual UBOOL IsRainingOn(AActor *other);
    virtual UBOOL IsRainingOn(FVector &_loc);
    virtual void GetRainAttenuation(AActor *other, FLOAT *_attenuate, FLOAT *_transit = 0);
    virtual EValidToActorReturn ValidToActor(AActor *actor, INT currentStep,
        UBOOL bCheckLuminosity, INT *NextStep);
    virtual void LinkedChangedActor(TArray<AActor *> &LinkedChangedActor,
        UBOOL bRemovingFromList = 0);
    virtual void ProcessDamage(INT Damage, const EDamageType &DamageType,
        const FVector &HitLocation, const FVector &HitNormal);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    // New virtual functions, with their slots.
    virtual void UpdateAttenuation();  // 180
    virtual void UpdateMovers();  // 181

    void CheckTouching(UBOOL bAdding, AActor *other);
    void Activate(AESprinkler *linker);
    void Deactivate();

    // Functions that scripts call.
    void execCheckTouching(FFrame &Stack, void *const Result);
    void execActivate(FFrame &Stack, void *const Result);
    void execDeactivate(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AESprinkler, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SPRINKLER_H
