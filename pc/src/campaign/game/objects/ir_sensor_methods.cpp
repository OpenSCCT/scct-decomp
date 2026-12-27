// ir_sensor_methods.cpp -- AEIRSensor: the infrared beam
#include "../../object/class.h"
#include "../../script/script_frame.h"
#include "../../math/app_math.h"
#include "../../actor/level_infos.h"
#include "../../actor/volumes.h"
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../sound/audio_subsystem.h"
#include "../pawn/echelon_pawn.h"
#include "../player/echelon_player_controller.h"
#include "ir_sensor.h"
#include "volume_trigger.h"

// AEIRSensor::IsUnaffected: whether somebody may pass the beam.
UBOOL AEIRSensor::IsUnaffected(AActor *actor)
{
    if (!actor->bIsNPCPawn)
        return 0;
    if (UnaffectedByAll)
        return 1;
    for (INT i = 0; i < UnaffectedPawns.Num(); i++) {
        if (UnaffectedPawns(i) == actor)
            return 1;
    }
    return 0;
}

// AEIRSensor::CreateLaserBeam: makes the visible beam to the receiver and the volume that tells who
// comes near.
void AEIRSensor::CreateLaserBeam()
{
    if (SensorType != IRT_Emitter || Laser)
        return;
    Laser = Cast<AEGameplayObject>(XLevel->SpawnActor(AEGameplayObject::StaticClass(), NAME_None,
        Location,
        (Receiver->Location - Location).Rotation(), 0, 0, 0, this));
    Laser->SetCollision(0);
    Laser->SetStaticMesh(LaserMesh);
    Laser->bHidden = 1;
    Laser->bSideFadeEffect = 0;
    Laser->HeatIntensity = 1.0f;
    Laser->bForceOwnZoneVisibility = 0;
    AdjustScale(Receiver->Location);
    if (DetectionVolume)
        return;
    FVector Middle = Location + Receiver->Location;
    Middle *= 0.5f;
    DetectionVolume = Cast<AEVolumeTrigger>(XLevel->SpawnActor(AEVolumeTrigger::StaticClass(),
        NAME_None,
        Middle, Rotation, 0, 0, 0, this));
    FLOAT Reach = (Location - Receiver->Location).Size() * 0.6f;
    DetectionVolume->SetCollisionSize(Max(UnaffectedRadius, Reach), 60.0f, 0);
    DetectionVolume->RepeatTriggerTime = 0;
    DetectionVolume->bForwardTouchingEvent = 1;
}

// AEIRSensor::execAdjustScale: script native. Makes the beam reach to a place.
void AEIRSensor::execAdjustScale(FFrame &Stack, void *const Result)
{
    P_GET_VECTOR(End);
    P_FINISH;
    AdjustScale(End);
}

// AEIRSensor::execSetLaser: script native. Switches the beam.
void AEIRSensor::execSetLaser(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(B);
    P_FINISH;
    SetLaser(B);
}
