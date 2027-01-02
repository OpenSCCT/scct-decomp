// skin_bone_use.cpp -- which bones a section of a skin uses most, and the tags of a mesh
#include "skeletal_views.h"
#include "../core/app_memory.h"
#include "../core/sort.h"

// A bone with the number of the corners that follow it. The names are invented.
struct FBoneUse {
    INT Bone;
    INT Count;
};

// CompareBoneUse: puts the bone with more corners first. The name is invented.
INT CompareBoneUse(const void *A, const void *B)
{
    if (((const FBoneUse *)A)->Count > ((const FBoneUse *)B)->Count)
        return -1;
    return ((const FBoneUse *)A)->Count < ((const FBoneUse *)B)->Count;
}

// USkeletalMesh::SetTag: a new tag, or other values for one that the mesh has. Returns whether both names are given. The
// name is invented.
UBOOL USkeletalMesh::SetTag(FName Alias, FName BoneName, const FCoords &Coords)
{
    if (Alias == NAME_None || BoneName == NAME_None)
        return 0;
    INT OldNum = TagAliases.Num();
    INT Index = TagAliases.AddUniqueItem(Alias);
    if (OldNum == TagAliases.Num()) {
        if (TagCoords.Num() == TagAliases.Num() && TagNames.Num() == TagAliases.Num()) {
            TagNames(Index) = BoneName;
            TagCoords(Index) = Coords;
        }
    } else {
        TagNames.AddItem(BoneName);
        TagCoords.AddItem(Coords);
    }
    return 1;
}

// USkeletalMesh::ClearTags: the name is invented.
void USkeletalMesh::ClearTags()
{
    TagAliases.Empty();
    TagNames.Empty();
    TagCoords.Empty();
}

// USkeletalMesh::BuildBonePalette: the twenty bones with the most corners get the first places of the device, all others
// share the first one. The name is invented.
void USkeletalMesh::BuildBonePalette(INT SectionIndex)
{
    FSkinSection &Section = Sections(SectionIndex);
    FBoneUse Uses[100];
    INT NumUses = 0;
    INT LastVertex = INDEX_NONE;
    INT FirstWedge = Section.unk_4;
    INT NumWedges = Section.Stream.Vertices.Num();
    appMemset(Uses, 0, sizeof(Uses));
    Section.BonePalette.Empty();
    for (INT i = 0; i < NumWedges; i++) {
        INT Vertex = Wedges(FirstWedge + i).VertexIndex;
        if (LastVertex == Vertex)
            continue;
        LastVertex = Vertex;
        FBoneWeights &Weights = VertexWeights(Vertex);
        for (INT j = 0; j < 4; j++) {
            if (Weights.Weights[j] <= 0.f)
                break;
            bool bFound = false;
            for (INT k = 0; k < NumUses && k < 100; k++)
                if (Uses[k].Bone == Weights.Bones[j]) {
                    bFound = true;
                    Uses[k].Count++;
                }
            if (!bFound) {
                Uses[NumUses].Bone = Weights.Bones[j];
                Uses[NumUses].Count++;
                NumUses++;
            }
        }
    }
    appQsort(Uses, NumUses, sizeof(FBoneUse), CompareBoneUse);
    for (INT i = 0; i < NumUses; i++) {
        if (i >= 20)
            Section.BonePalette.Set(Uses[i].Bone, 0);
        else
            Section.BonePalette.Set(Uses[i].Bone, i);
    }
}
