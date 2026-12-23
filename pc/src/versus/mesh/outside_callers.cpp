// outside_callers.cpp -- ordinary callers of functions that are built with link-time code generation
//
// Link context, never a unit. These callers are compiled without /GL, as other objects of the game
// are. The functions they use keep the ordinary calling conventions.
#include "../core/containers.h"
#include "skeletal_pose_types.h"

void UseSkeletalPose(USkeletalMeshInstance *Instance, FCoords *Coords, DWORD Bone, UBOOL bForce)
{
    Coords[0].Origin = Instance->GetBoneCoords(Bone, bForce).Origin;
    Coords[1].Origin = Coords[2].Origin.TransformPointBy(Coords[3]);
    FCoords Copy(Coords[4]);
    Coords[5] = Copy;
}

class FRawIndexBuffer {
public:
    ~FRawIndexBuffer();
};

void DestroyLodArrays(FArray *Array, TArray<int> *Integers, TArray<FVector> *Vectors)
{
    Array->~FArray();
    Integers->~TArray();
    Vectors->~TArray();
}
void (*GLodDestroyArrays)(FArray *, TArray<int> *, TArray<FVector> *) = &DestroyLodArrays;

void Driver_ArrayUsers(FArray *Array, TArray<INT> *Integers, FRawIndexBuffer *Indices)
{
    Array->FArray::~FArray();
    Integers->TArray<INT>::~TArray();
    Indices->FRawIndexBuffer::~FRawIndexBuffer();
}
