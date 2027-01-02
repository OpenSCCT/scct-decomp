// skeletal_instance_queries.cpp -- what the code asks an instance of a skeletal mesh about its bones and channels
#include "skeletal_views.h"

// USkeletalMeshInstance::IsFixedBone: whether the bone is one of six that the mesh names. The name is invented.
UBOOL USkeletalMeshInstance::IsFixedBone(INT BoneIndex)
{
    USkeletalMesh *SkelMesh = (USkeletalMesh *)GetMesh();
    if (BoneIndex == SkelMesh->LegBone3 || BoneIndex == SkelMesh->LegBone4 || BoneIndex == SkelMesh->LegBone1
        || BoneIndex == SkelMesh->LegBone2 || BoneIndex == SkelMesh->LegBone5 || BoneIndex == SkelMesh->LegBone6)
        return 1;
    return 0;
}

// USkeletalMeshInstance::ApplyPivotTo: a place moved by a pivot. The object is not used. The name is invented.
FCoords USkeletalMeshInstance::ApplyPivotTo(const FCoords &Coords, const FCoords &Pivot)
{
    return Coords.ApplyPivot(Pivot);
}

// USkeletalMeshInstance::ApplyPivotInverseTo: the way back. The object is not used. The name is invented.
FCoords USkeletalMeshInstance::ApplyPivotInverseTo(const FCoords &Coords, const FCoords &Pivot)
{
    return Coords.PivotInverse(Pivot);
}

// USkeletalMeshInstance::GetChannelFlag8: bit 8 of the flags of a channel. The name is invented.
UBOOL USkeletalMeshInstance::GetChannelFlag8(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).unk_28_8;
    return 0;
}

// USkeletalMeshInstance::IsAnimPaused: whether a channel stands still. The name is invented.
UBOOL USkeletalMeshInstance::IsAnimPaused(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).bPaused;
    return 0;
}

// USkeletalMeshInstance::GetStartFrame: the frame that a channel starts with, -1 when there is none. The name is
// invented.
FLOAT USkeletalMeshInstance::GetStartFrame(INT Channel)
{
    if (Channels.Num() > Channel && Channel >= 0)
        return Channels(Channel).StartFrame;
    return -1.f;
}
