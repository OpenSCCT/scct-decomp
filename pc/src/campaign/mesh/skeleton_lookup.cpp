// skeleton_lookup.cpp -- the bones, materials and animations of a skeletal mesh, found by name or by number
#include "../materials/material.h"
#include "skeletal_mesh.h"

// USkeletalMesh::GetReferenceCoords: the place of a bone relative to its parent, without a turn. The name is invented.
FCoords USkeletalMesh::GetReferenceCoords(INT BoneIndex)
{
    const FVector &Position = RefSkeleton(BoneIndex).Position;
    FCoords Coords;
    Coords.Origin = Position;
    Coords.XAxis.X = 1.f;
    Coords.XAxis.Y = 0.f;
    Coords.XAxis.Z = 0.f;
    Coords.YAxis.X = 0.f;
    Coords.YAxis.Y = 1.f;
    Coords.YAxis.Z = 0.f;
    Coords.ZAxis.X = 0.f;
    Coords.ZAxis.Y = 0.f;
    Coords.ZAxis.Z = 1.f;
    return Coords;
}

// USkeletalMesh::CollectStreamedTextures: asks each material for its streamed textures. The name is the one of the material's function.
void USkeletalMesh::CollectStreamedTextures(TArray<UTexture *> &Textures)
{
    for (INT i = 0; i < Materials.Num(); i++)
        if (Materials(i))
            Materials(i)->CollectStreamedTextures(Textures);
}

// USkeletalMesh::GetBoneName: the name of a bone. The name of the function is invented.
FName USkeletalMesh::GetBoneName(INT BoneIndex)
{
    return RefSkeleton(BoneIndex).Name;
}

// USkeletalMesh::FindBone: the number of the bone with a name, or INDEX_NONE. The name of the function is invented.
INT USkeletalMesh::FindBone(FName BoneName)
{
    for (INT i = 0; i < RefSkeleton.Num(); i++)
        if (RefSkeleton(i).Name == BoneName)
            return i;
    return INDEX_NONE;
}

// UMeshAnimation::GetAnimSequence: the animation with a name. The name of the function is invented.
FAnimSequence *UMeshAnimation::GetAnimSequence(FName Name)
{
    for (INT i = 0; i < Sequences.Num(); i++)
        if (Name == Sequences(i).Name)
            return &Sequences(i);
    return 0;
}

// UMeshAnimation::GetMovement: the keys of the animation with a name. The name of the function is invented.
FMotionChunk *UMeshAnimation::GetMovement(FName Name)
{
    for (INT i = 0; i < Sequences.Num(); i++)
        if (Name == Sequences(i).Name)
            return &Movements(i);
    return 0;
}
