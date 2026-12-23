// skeletal_bone_users.cpp -- ordinary callers of functions that are built with link-time code generation
//
// Link context, never a unit. These callers are compiled without /GL, as other objects of the game are,
// so the functions they use keep the ordinary calling conventions.
#include "../game/objects/actor_layout.h"
#include "../level/primitive_construction.h"

class USkeletalMeshInstance {
public:
    FCoords GetBoneCoords(DWORD BoneIndex, UBOOL bForce);
};

void UseBoneCoords(USkeletalMeshInstance *Instance, FCoords *Coords)
{
    *Coords = Instance->GetBoneCoords(0, 1);
}

void DestroyVectors(TArray<FVector> *Vectors) { Vectors->~TArray(); }
