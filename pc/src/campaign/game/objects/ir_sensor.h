// ir_sensor.h -- AEIRSensor
#ifndef CAMPAIGN_GAME_OBJECTS_IR_SENSOR_H
#define CAMPAIGN_GAME_OBJECTS_IR_SENSOR_H

#include "gameplay_object.h"

class AEGameplayObject;
class AActor;
class AEPawn;
class AEVolumeTrigger;
class USound;
class UStaticMesh;

enum eIRVisualType {
    IRVT_Normal,
    IRVT_NightAndThermal,
};

enum eIRType {
    IRT_Emitter,
    IRT_Receiver,
};

enum eIRSensorState {
    IRSTATE_On,
    IRSTATE_Off,
};

// EchelonIngredient.EIRSensor: 0x438 bytes, 180 virtual functions
class AEIRSensor : public AEGameplayObject {
public:
    AEIRSensor *Receiver;
    BYTE SensorType;  // eIRType
    BYTE VisualType;  // eIRVisualType
    FLOAT ActiveTime;
    FLOAT InactiveTime;
    DWORD UnaffectedByAll : 1;
    TArrayNoInit<AEPawn *> UnaffectedPawns;
    FLOAT UnaffectedRadius;
    DWORD bPawnInside : 1;
    AEVolumeTrigger *DetectionVolume;
    BYTE eState;  // eIRSensorState
    AEGameplayObject *Laser;
    UStaticMesh *LaserMesh;
    USound *LaserSound;

    virtual ~AEIRSensor() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual void PostScriptDestroyed();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);
    virtual void CheckForErrors();

    void CreateLaserBeam();
    UBOOL IsUnaffected(AActor *actor);
    void AdjustScale(FVector end);
    void SetLaser(const UBOOL &b);

    // Functions that scripts call.
    void execAdjustScale(FFrame &Stack, void *const Result);
    void execSetLaser(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AEIRSensor, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_IR_SENSOR_H
