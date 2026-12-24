// base_turret.h -- AEBaseTurret
#ifndef CAMPAIGN_GAME_OBJECTS_BASE_TURRET_H
#define CAMPAIGN_GAME_OBJECTS_BASE_TURRET_H

#include "sensor.h"

class AActor;
class AEMuzzleFlash;
class UMaterial;
class USound;
class UStaticMesh;

// EchelonIngredient.EBaseTurret: 0x534 bytes, 197 virtual functions
class AEBaseTurret : public AESensor {
public:
    DWORD ShootUponDetection : 1;
    FLOAT ShootDetectionDelay;
    FLOAT BulletsPerMinute;
    INT BulletDamage;
    AActor *FixedTarget;
    INT iFireModifierAngle;
    INT iTracerPerNbBullets;
    FLOAT fBulletElapsedTime;
    INT iFiredBullets;
    FLOAT fBurstOdds;
    FLOAT fBurstDelayRange;
    FLOAT fBurstDelay;
    AEMuzzleFlash *MuzzleFlash;
    FVector MuzzleOffset;
    UStaticMesh *MuzzleMesh;
    USound *SoundBurstStart;
    USound *SoundBurstEnd;

    virtual ~AEBaseTurret() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL ProcessDetectedPawn();
    virtual AActor *GetDefaultTarget();

    // New virtual functions, with their slots.
    virtual AActor *GetFireStart(FVector &fireStart);  // 193
    virtual void SpawnWallHit(const AActor *hitActor, const FVector &hitLocation,
        const FVector &hitNormal, const FVector &hitDir, UMaterial *material,
        UBOOL bSilent = 0);  // 194
    virtual void CheckLineTrace(const FLOAT &deltaTime);  // 195
    virtual void FireEffect(const FVector &bulletDir);  // 196

    DECLARE_LAZY_CLASS_IN(AEBaseTurret, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_BASE_TURRET_H
