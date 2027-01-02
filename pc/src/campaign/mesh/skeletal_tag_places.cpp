// skeletal_tag_places.cpp -- where the tags of a skeletal mesh are, and the shapes of its face
#include "skeletal_views.h"

// The shapes of the face of a mesh: 0x34 bytes. The names of the structure and its functions are invented.
struct FMorpher {
    BYTE unk_0[0x34];

    FMorpher();                                             // 0x1cd370
    void Add(void *Source, INT Index, INT *Data);           // 0x1cd010
};

// FindMeshBone: the number of the bone with this name, as USkeletalMesh::FindBone finds it. The name is invented.
static __forceinline INT FindMeshBone(USkeletalMesh *Mesh, FName BoneName)
{
    for (INT i = 0; i < Mesh->RefSkeleton.Num(); i++)
        if (BoneName == Mesh->RefSkeleton(i).Name)
            return i;
    return INDEX_NONE;
}

// USkeletalMesh::GetTagCoords: the place of the bone that a tag names, and how the tag lies there. The name is invented.
UBOOL USkeletalMesh::GetTagCoords(FName Tag, USkeletalMeshInstance *Instance, FCoords &BoneCoords, FCoords &Coords)
{
    INT Index = TagAliases.FindItemIndex(Tag);
    if (Index != INDEX_NONE) {
        INT Bone = FindMeshBone(this, TagNames(Index));
        if (Bone > INDEX_NONE && Instance->BoneCoords.Num() > Bone) {
            BoneCoords = Instance->BoneCoords(Bone);
            Coords = TagCoords(Index);
            Instance->ApplyTagAnim(Tag, Coords);
            return 1;
        }
    } else {
        INT Bone = FindMeshBone(this, Tag);
        if (Bone > INDEX_NONE && Instance->BoneCoords.Num() > Bone) {
            BoneCoords = Instance->BoneCoords(Bone);
            Coords = GMath.UnitCoords;
            return 1;
        }
    }
    return 0;
}

// USkeletalMesh::LoadMorpher: takes the shapes of the face from a set of animations, once. The name is invented.
UBOOL USkeletalMesh::LoadMorpher(UMeshAnimation *Source)
{
    if (Morpher)
        return 0;
    if (Source->NumMorphs <= 0)
        return 0;
    Morpher = new (L"MorpherAllocation") FMorpher;
    for (INT i = 0; i < Source->NumMorphs; i++)
        Morpher->Add(Source->Morphs[i].Source, 0, Source->Morphs[i].Data);
    return 1;
}
