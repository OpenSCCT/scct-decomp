// sensor.h -- AESensor
#ifndef CAMPAIGN_GAME_OBJECTS_SENSOR_H
#define CAMPAIGN_GAME_OBJECTS_SENSOR_H

#include "gameplay_object.h"
#include "../ingredient_event_names.h"

class AActor;
class AEGameplayColl;
class AEPawn;
class UMaterial;
class USound;
class UStaticMesh;

enum eSensorState {
    STATE_Idle,
    STATE_Patrol,
    STATE_Alert,
    STATE_Malfunctioning,
    STATE_Deactivated,
    STATE_Destructed,
    STATE_WarmUp,
};

// EchelonIngredient.ESensor.stDPInfo: 0x8 bytes
struct FstDPInfo {
    AActor *Actor;
    BYTE ChangeType;  // AIEventType
};

// EchelonIngredient.ESensor.DegRot: 0xc bytes
struct FDegRot {
    INT PitchDegreeModifier;
    INT YawDegreeModifier;
    INT RollDegreeModifier;
};

// EchelonIngredient.ESensor: 0x4e8 bytes, 193 virtual functions
class AESensor : public AEGameplayObject {
public:
    FDegRot NeutralRotation;
    DWORD bFixedPosition : 1;
    INT PatrolAngle;
    INT PatrolSpeed;
    INT RotationVelocity;
    INT PatrolAngleStartAngle;
    FVector VisionOffset;
    FLOAT VisibilityConeAngle;
    FLOAT VisibilityMaxDistance;
    BYTE SensorType;  // eDetectionType
    FLOAT SensorThreshold;
    BYTE SensorDetectionType;  // eScannedActorType
    FLOAT AlarmDetectionDelay;
    DWORD FollowUponDetection : 1;
    AEPawn *NPCMaster;
    FLOAT CameraShakeTime;
    AEGameplayColl *HeadColl;
    AEGameplayColl *BaseColl;
    UStaticMesh *SensorHeadMesh;
    UStaticMesh *SensorBaseMesh;
    BYTE eState;  // eSensorState
    FRotator InitialRotation;
    FRotator PrevRotation;
    INT RealPatrolAngleStartAngle;
    INT RealRotationSpeed;
    INT RealPatrolAngle;
    FLOAT ConeAngleRadian;
    AActor *Target;
    TArrayNoInit<AActor *> ValidTargets;
    FLOAT fDetectionElapsedTime;
    DWORD bDesperateFire : 1;
    FLOAT fGrower;
    FName HeadBone;
    FName BodyBone;
    FName ArmBone;
    FRotator CurrentRotation;
    TArrayNoInit<FstDPInfo> DetectedActors;
    USound *Sound_Rot_Loop;
    USound *Sound_Rot_End;
    USound *SoundAlert;
    USound *SoundZoom;
    USound *SoundReverse;
    USound *SoundDisable;
    DWORD bRotationSoundPlaying : 1;
    UMaterial *BulletMaterial;

    virtual ~AESensor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual UBOOL CheckVisibilityCone(FVector &Point);
    virtual UBOOL SeePoint(FVector &Point, AActor *TargetActor);
    virtual void AIEventCallBack(const FEAIEvent &pAEAIEvent);
    virtual void CheckForErrors();
    virtual void NoiseMotion(FLOAT DeltaSeconds);
    virtual UBOOL CollectStaticMeshes(TArray<UStaticMesh *> &, const FZoneBits *_zonebits);

    // New virtual functions, with their slots.
    virtual UBOOL ProcessDetectMovement(AActor *newTarget, FLOAT &out_fDetectionValue);  // 180
    virtual UBOOL ProcessDetectHeat(AActor *newTarget, FLOAT &out_fDetectionValue);  // 181
    virtual FVector GetSensorPosition();  // 182
    virtual FVector GetSensorDirection();  // 183
    virtual void SetSensorRotation(const FRotator &NewRotation);  // 184
    virtual UBOOL ProcessDetectedPawn();  // 185
    virtual void EnteredState(const eSensorState &newState);  // 186
    virtual AActor *GetDefaultTarget();  // 187
    virtual void TargetNotVisible();  // 188
    virtual UBOOL IsWithinRotationRange(const FRotator &WantedRotation);  // 189
    virtual void RotateIntoValidRange(FLOAT DeltaTime);  // 190
    virtual void AdjustTrajectory(FLOAT DeltaTime, FRotator WantedRotation, UBOOL PlayScan);  // 191
    virtual void ClampWantedRotPitch(INT &in_rot);  // 192

    void ProcessAndOrderTargets(AActor *newTarget);
    void RemoveTarget(AActor *newTarget);

    // Functions that scripts call.
    void execEnteredState(FFrame &Stack, void *const Result);

    // Events that the scripts define.
    FLOAT eventGetHeightFactor()
    {
        struct {
            FLOAT ReturnValue;
        } Parms;
        Parms.ReturnValue = 0;
        ProcessEvent(FindFunctionChecked(INGREDIENT_GetHeightFactor), &Parms);
        return Parms.ReturnValue;
    }

    DECLARE_LAZY_CLASS_IN(AESensor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_SENSOR_H
