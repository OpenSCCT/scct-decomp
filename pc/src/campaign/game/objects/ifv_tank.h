// ifv_tank.h -- AEIFVTank
#ifndef CAMPAIGN_GAME_OBJECTS_IFV_TANK_H
#define CAMPAIGN_GAME_OBJECTS_IFV_TANK_H

#include "base_turret.h"

class UStaticMesh;
class AActor;
class AEGameplayObject;
class AEVolumeTrigger;
class USound;

// Brings an angle into 0..65535; the name is invented.
inline INT WrapAngle(INT Angle)                                 // 0x359b10
{
    INT Result = Angle;
    if (Angle < 0)
        Result = Angle + ((DWORD)(-1 - Angle) / 65536 + 1) * 65536;
    if (Result >= 65536)
        Result -= (DWORD)Result / 65536 * 65536;
    return Result;
}

// EchelonIngredient.EIFVTank: 0x5b4 bytes, 197 virtual functions
class AEIFVTank : public AEBaseTurret {
public:
    FsPartInfo HatchInfo;
    FsPartInfo CannonInfo;
    AEVolumeTrigger *GrenadeDetector;
    AEGameplayObject *goHatch;
    AEGameplayObject *goCannon;
    FLOAT PatrolTurretRotTime;
    FLOAT PatrolGunRotTime;
    DWORD PatrolTurretMode : 1;
    DWORD PatrolGunMode : 1;
    FLOAT fGunIsReadyToFire;
    FLOAT PatrolTurretRotSide;
    FLOAT PatrolGunRotSide;
    INT GunMaxPitch;
    INT GunMinPitch;
    INT GunAimPitch;
    INT LastKnownTargetYaw;
    FLOAT LastKnownTargetTime;
    FLOAT TimerBoost;
    USound *RandomBoost;

    virtual ~AEIFVTank() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual void SelectLinked(TArray<AActor *> &LinkedActors);
    virtual void RefreshAllParts();
    virtual void CheckForErrors();
    virtual UBOOL SeePoint(FVector &Point, AActor *TargetActor);
    virtual AActor *GetFireStart(FVector &fireStart);
    virtual FVector GetSensorPosition();
    virtual FVector GetSensorDirection();
    virtual void SetSensorRotation(const FRotator &NewRotation);
    virtual void EnteredState(const eSensorState &newState);
    virtual void RotateIntoValidRange(FLOAT DeltaTime);
    virtual UBOOL IsWithinRotationRange(const FRotator &WantedRotation);
    virtual void AdjustTrajectory(FLOAT DeltaTime, FRotator WantedRotation, UBOOL PlayScan);
    virtual void ClampWantedRotPitch(INT &in_rot);
    virtual void CheckLineTrace(const FLOAT &deltaTime);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &sm, const FZoneBits *_zonebits);
    virtual UBOOL ProcessDetectMovement(AActor *newTarget, FLOAT &out_fDetectionValue);
    virtual UBOOL ProcessDetectHeat(AActor *newTarget, FLOAT &out_fDetectionValue);
    virtual void FireEffect(const FVector &bulletDir);
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    void DecideKnowLocation(FLOAT DeltaTime);
    void DecideYawRotation(FLOAT DeltaTime, FRotator &in_rot);
    void DecidePitchRotation(FLOAT DeltaTime, FRotator &in_rot);
    void ValidateAiming(FLOAT DeltaTime, FRotator &in_rotsrc, FRotator &in_rotdst);
    void UpdatePart(AEGameplayObject **part, const FsPartInfo &info, AEGameplayObject *partBase);

    DECLARE_LAZY_CLASS_IN(AEIFVTank, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_IFV_TANK_H
