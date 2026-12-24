// sensor_methods.cpp -- AESensor: states of cameras and turrets
#include "../../script/script_frame.h"
#include "../../math/app_math.h"
#include "../ai/ai_manager.h"
#include "changed_actor_manager.h"
#include "../mission/echelon_level_info.h"
#include "gameplay_coll.h"
#include "sensor.h"

// AESensor::execEnteredState: script native. Tells the sensor that its state is another now.
void AESensor::execEnteredState(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(NewState);
    P_FINISH;
    EnteredState((eSensorState)NewState);
}

// AESensor::PostBeginPlay: overrides the function of AEGameplayObject. Turns the degrees of the map
// into the units of a rotator, makes the two parts of the sensor and asks for the actors that
// change.
void AESensor::PostBeginPlay()
{
    AEGameplayObject::PostBeginPlay();

    FRotator Neutral(0, 0, 0);
    if (NeutralRotation.PitchDegreeModifier)
        Neutral.Pitch = (INT)(65535.0f / (360.0f / NeutralRotation.PitchDegreeModifier));
    if (NeutralRotation.YawDegreeModifier)
        Neutral.Yaw = (INT)(65535.0f / (360.0f / NeutralRotation.YawDegreeModifier));
    if (NeutralRotation.RollDegreeModifier)
        Neutral.Roll = (INT)(65535.0f / (360.0f / NeutralRotation.RollDegreeModifier));
    InitialRotation = Rotation + Neutral;
    CurrentRotation = InitialRotation = InitialRotation.Normalized();
    SetSensorRotation(InitialRotation);
    if (PatrolSpeed)
        RealRotationSpeed = 65535 / PatrolSpeed;
    if (PatrolAngle)
        RealPatrolAngle = (INT)(65535.0f / (360.0f / PatrolAngle));
    ConeAngleRadian = appCos(DegreesToRadians(VisibilityConeAngle * 0.5f));
    VisionOffset *= DrawScale;

    HeadColl = CreateColl(SensorHeadMesh, this, HeadBone);
    if (HeadColl)
        HeadColl->SetDrawScale(DrawScale);
    BaseColl = CreateColl(SensorBaseMesh, this, BodyBone);
    if (BaseColl)
        BaseColl->SetDrawScale(DrawScale);

    AEchelonLevelInfo *Info = (AEchelonLevelInfo *)Level;
    if (Info && Info->LevelAIManager && Info->LevelAIManager->ChangedActorManager)
        Info->LevelAIManager->ChangedActorManager->Subscribe(this,
            (eScannedActorType)SensorDetectionType, SensorType == 0);
}
