// skeletal_bone_users.cpp -- an ordinary caller of USkeletalMeshInstance::GetBoneCoords,
// linked in as context
//
// Never a unit of its own. Compiled without /GL, so the link keeps the function on the calling
// convention its class declares, as in retail.
#include "../game/objects/actor_layout.h"

class USkeletalMeshInstance {
public:
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

void UseBoneCoords(USkeletalMeshInstance *Instance, FCoords *Coords)
{
    *Coords = Instance->GetBoneCoords(0, 1);
}
