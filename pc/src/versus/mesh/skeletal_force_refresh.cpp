// skeletal_force_refresh.cpp -- brings the bones up to date through GetFrame before somebody asks
// for one

#include "skeletal_animation_instance.h"

void USkeletalMeshInstance::ForceBoneRefresh()
{
    AActor *owner = GetActor();
    if (owner) {
        INT unusedVertexCount;
        GetFrame(owner, 0, 0, 0, unusedVertexCount, GetFrame_Bones);
    }
}
