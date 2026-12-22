// versus_skeletal_pose_users.cpp -- ordinary callers, compiled without /GL as link context
//
// Never a unit of its own. Retail reaches these functions from objects outside the link-time
// code generation too, so they keep the ordinary conventions there.
#include "versus_skeletal_pose_types.h"

void UseSkeletalPose(USkeletalMeshInstance *Instance, FCoords *Coords, DWORD Bone, UBOOL bForce)
{
    Coords[0].Origin = Instance->GetBoneCoords(Bone, bForce).Origin;
    Coords[1].Origin = Coords[2].Origin.TransformPointBy(Coords[3]);
    FCoords Copy(Coords[4]);
    Coords[5] = Copy;
}
