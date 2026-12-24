// mobile_turret_methods.cpp -- AEMobileTurret: a turret that runs to and fro on a rail
#include "../../engine/engine.h"
#include "../../level/level.h"
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "../../sound/audio_subsystem.h"
#include "mobile_turret.h"

// AEMobileTurret::PostBeginPlay: overrides the virtual function in slot 81. The time of a move is
// given in full turns.
void AEMobileTurret::PostBeginPlay()
{
    AEBaseTurret::PostBeginPlay();
    InitialLocation = Location;
    fRailMoveTime *= (FLOAT)(1.0f / (2.0f * PI));
}

// AEMobileTurret::SetSensorRotation: overrides the virtual function in slot 184. The arm turns
// sideways, the head follows the whole rotation.
void AEMobileTurret::SetSensorRotation(const FRotator &NewRotation)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->SetBoneDirection(ArmBone, FRotator(0, NewRotation.Yaw, 0), GDefaultVector, 1.0f, 1);
    Instance->SetBoneDirection(HeadBone, NewRotation, GDefaultVector, 1.0f, 1);
}
