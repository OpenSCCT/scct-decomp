// skeletal_root_motion.cpp -- how far the root bone has carried a skeletal mesh instance
#include "skeletal_mesh.h"

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Result;
    ASMTransformVector(Coords, *this, Result);
    return Result;
}

FVector USkeletalMeshInstance::GetRootLocation()
{
    if (bRootDirty) {
        AActor *Owner = GetActor();
        if (Owner) {
            INT VertexCount;
            GetFrame(Owner, 0, 0, 0, VertexCount, GetFrame_RootMotion);
        }
    }
    return RootLocation;
}

FRotator USkeletalMeshInstance::GetRootRotation()
{
    if (bRootDirty) {
        AActor *Owner = GetActor();
        if (Owner) {
            INT VertexCount;
            GetFrame(Owner, 0, 0, 0, VertexCount, GetFrame_RootMotion);
        }
    }
    return RootRotation;
}

// How far the root has moved since the last call. A sequence that runs backwards turns the way.
FVector USkeletalMeshInstance::ConsumeDelta()
{
    FVector Delta = RootLocation - OldRootLocation;
    if (Channels(0).bAnimBackwards) {
        INT Yaw = unk_1f0.OrthoRotation().Yaw;
        FRotator Turn;
        Turn.Pitch = 0;
        Turn.Yaw = Yaw - unk_2b0.OrthoRotation().Yaw;
        Turn.Roll = 0;
        FCoords Coords = GMath.UnitCoords * Turn;
        Coords = GMath.UnitCoords * Coords;
        Coords.Origin = GMath_Zero;
        Delta = Delta.TransformVectorBy(Coords);
    }
    OldRootLocation = RootLocation;
    return Delta;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);

void Driver_RootMotion(USkeletalMeshInstance *Instance, FVector *Vectors, FRotator *Turns)
{
    Escape(&GMath);
    Escape((void *)&GMath_Zero);
    Vectors[0] = Instance->GetRootLocation();
    Vectors[1] = Instance->GetRootLocation();
    Turns[0] = Instance->GetRootRotation();
    Turns[1] = Instance->GetRootRotation();
}

void Driver_ConsumeDelta(USkeletalMeshInstance *Instance, FVector *Out)
{
    *Out = Instance->ConsumeDelta();
}
