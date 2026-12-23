// versus_flicfloc_emitter_users.cpp -- ordinary callers of the vector and frame functions
//
// Link context, compiled without /GL: retail keeps these functions in their ordinary convention,
// as they also have callers the link could not see through.
#define VERSUS_VECTOR_SCALE_BY_CALLED   // retail calls the copy out of line
#include "versus_flicfloc_emitter_types.h"

void UseVectorSums(FVector *Out, const FVector &A, const FVector &B, FLOAT Scale)
{
    Out[0] = A + B;
    Out[1] = A - B;
    Out[2] = Scale * A;
    Out[3] = A * Scale;
}

void UseVectorTransform(FVector *Out, const FVector &V, const FCoords &Coords)
{
    *Out = V.TransformVectorBy(Coords);
}

void UseFrameProduct(FCoords &A, const FCoords &B)
{
    A *= B;
}

void UseFrameByRotation(FCoords &A, const FRotator &Rotation)
{
    A = A / Rotation;
    A /= Rotation;
}

// Retail calls GetBoneCoords through its ordinary convention.
void UseBoneCoords(FCoords &Out, USkeletalMeshInstance *Instance, DWORD Bone)
{
    Out = Instance->GetBoneCoords(Bone, 1);
}
