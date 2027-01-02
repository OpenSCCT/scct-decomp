// skeletal_child_bones.cpp -- the bones that hang below another bone, and the keys that they do not need
#include "skeletal_views.h"

// FAKEMATCH: retail calls TArray<INT>::FindItem (0xd7480) below and knows that it leaves the number alone. This build would put
// the body of core/containers.h in line. It is repeated here for the pragma to keep it out.
#pragma auto_inline(off)
template<> UBOOL TArray<INT>::FindItem(const INT &Item, INT &Index) const
{
    for (Index = 0; Index < ArrayNum; Index++)
        if (((INT *)Data)[Index] == Item)
            return 1;
    return 0;
}
#pragma auto_inline(on)

// USkeletalMesh::GetChildBones: the bones below a bone, at any depth. The name is invented.
void USkeletalMesh::GetChildBones(INT BoneIndex, TArray<INT> &Children)
{
    if (BoneIndex < 0)
        return;
    INT NumBones = RefSkeleton.Num();
    if (BoneIndex < NumBones) {
        for (INT i = 1; i < NumBones; i++) {
            INT Parent = RefSkeleton(i).ParentIndex;
            INT Index;
            if (Parent == BoneIndex) {
                Index = Children.AddZeroed();
                Children(Index) = i;
            } else if (Children.FindItem(Parent, Index)) {
                Index = Children.AddZeroed();
                Children(Index) = i;
            }
        }
    }
}

// USkeletalMeshInstance::FreeUpperBodyTracks: gives back the keys that the animations of the legs hold for the bones of
// the upper body. The name is invented.
void USkeletalMeshInstance::FreeUpperBodyTracks()
{
    if (Owner && Owner->bIsPawn && GetMesh()) {
        USkeletalMesh *SkinMesh = (USkeletalMesh *)GetMesh();
        TArray<INT> Bones;
        INT Index = 0;
        SkinMesh->GetChildBones(SkinMesh->AimBone3, Bones);
        for (INT i = 0; i < AnimSets.Num(); i++) {
            UMeshAnimation *Anim = AnimSets(i);
            if (Anim) {
                for (INT j = 0; j < Anim->Movements.Num(); j++) {
                    if (!Anim->Sequences(j).BlendMode) {
                        FMotionChunk &Movement = Anim->Movements(j);
                        for (INT k = 0; k < Movement.AnimTracks.Num(); k++) {
                            if (Bones.FindItem(k, Index))
                                Index = Movement.AnimTracks(k).Release();
                        }
                    }
                }
            }
        }
    }
}
