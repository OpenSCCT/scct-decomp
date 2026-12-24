// ceiling_camera_methods.cpp -- AECeilingCamera: a camera that hangs from the ceiling on an arm
#include "../../mesh/skeletal_mesh.h"
#include "../../object/class.h"
#include "ceiling_camera.h"

// AECeilingCamera::SetSensorRotation: overrides the virtual function in slot 184. The arm turns
// sideways, the head follows the whole rotation.
void AECeilingCamera::SetSensorRotation(const FRotator &NewRotation)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    Instance->SetBoneDirection(ArmBone, FRotator(0, NewRotation.Yaw, 0), GDefaultVector, 1.0f, 1);
    Instance->SetBoneDirection(HeadBone, NewRotation, GDefaultVector, 1.0f, 1);
}
