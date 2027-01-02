// skeletal_animation_links.cpp -- how an instance of a skeletal mesh finds the bones of its animations
#include "skeletal_views.h"

// LinkAnimBones: finds the bone of the animations for each bone of the mesh. Returns how many were found. The name is
// invented.
INT LinkAnimBones(USkeletalMesh *Mesh, UMeshAnimation *Anim, TSArray<INT> &BoneMap)
{
    INT Found = 0;
    BoneMap.Empty();
    BoneMap.Add(Mesh->RefSkeleton.Num());
    for (INT i = 0; i < Mesh->RefSkeleton.Num(); i++) {
        BoneMap(i) = INDEX_NONE;
        for (INT j = 0; j < Anim->Bones.Num(); j++) {
            if (Mesh->RefSkeleton(i).Name == Anim->Bones(j).Name) {
                BoneMap(i) = j;
                Found++;
                break;
            }
        }
    }
    return Found;
}

// USkeletalMeshInstance::UpdateAnimLinks: links the sets of animations that are new or that belong to another mesh. The
// name is invented.
void USkeletalMeshInstance::UpdateAnimLinks()
{
    while (AnimLinks.Num() <= AnimSets.Num())
        AnimLinks.AddZeroed();
    for (INT i = 0; i < AnimSets.Num(); i++) {
        if (AnimSets(i) && (AnimLinks(i).Mesh != (USkeletalMesh *)Mesh || AnimLinks(i).Animation != AnimSets(i))) {
            LinkAnimBones((USkeletalMesh *)Mesh, AnimSets(i), AnimLinks(i).BoneMap);
            AnimLinks(i).Mesh = (USkeletalMesh *)Mesh;
            AnimLinks(i).Animation = AnimSets(i);
        }
    }
}

// USkeletalMeshInstance::GetAnimCount: the number of animations of all sets
INT USkeletalMeshInstance::GetAnimCount()
{
    if (AnimSets.Num() == 0 && ((USkeletalMesh *)GetMesh())->Animation)
        LinkSkelAnim(((USkeletalMesh *)GetMesh())->Animation);
    INT Count = 0;
    for (INT i = 0; i < AnimSets.Num(); i++)
        Count += AnimSets(i)->Sequences.Num();
    return Count;
}

// USkeletalMeshInstance::ClearTagAnim: ends what the script added to a tag
void USkeletalMeshInstance::ClearTagAnim(FName Tag)
{
    for (INT i = 0; i < TagAnims.Num(); i++) {
        if (TagAnims(i).Tag == Tag) {
            TagAnims.Remove(i);
            return;
        }
    }
}

// USkeletalMeshInstance::GetBonePlaces: where each bone is and which bone it hangs on. The name is invented.
void USkeletalMeshInstance::GetBonePlaces(TArray<FVector> &Places, TArray<INT> &Parents)
{
    USkeletalMesh *SkelMesh = (USkeletalMesh *)GetMesh();
    Places.ArrayNum = 0;
    Places.Add(MeshCoords.Num());
    Parents.ArrayNum = 0;
    Parents.Add(MeshCoords.Num());
    for (INT i = 0; i < MeshCoords.Num(); i++) {
        Parents(i) = SkelMesh->RefSkeleton(i).ParentIndex;
        Places(i) = MeshCoords(i).Origin;
    }
}
