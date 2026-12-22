// versus_skeletal_bone_lines.cpp -- the bones of a posed mesh as origins and directions
#include "versus_skeletal_pose_types.h"

// GetBoneLines (descriptive name): one origin and one direction towards the parent per bone.
// The root bone is left out unless it is the only one. Returns the number of bones written.
INT USkeletalMeshInstance::GetBoneLines(AActor *Owner, INT Unused, TArray<FVector> &Out)
{
    USkeletalMesh *Mesh = (USkeletalMesh *)GetMesh();
    if (Mesh->LODModels.Num()) {
        INT Count = 0;
        GetFrame(Owner, 0, 0, 0, Count, GetFrame_Positions);
        INT NumBones = Min(Mesh->RefSkeleton.Num(), CachedCoords.Num());
        INT First = 0;
        if (NumBones > 1) {
            NumBones--;
            First = 1;
        }
        Out.Empty(NumBones * 2);
        Out.Add(NumBones * 2);
        for (INT i = 0; i < NumBones; i++) {
            Out(i * 2) = CachedCoords(First + i).Origin;
            INT Parent = Mesh->RefSkeleton(First + i).ParentIndex;
            if (Parent != First + i) {
                Out(i * 2 + 1) = CachedCoords(Parent).Origin - CachedCoords(First + i).Origin;
                Out(i * 2 + 1).Normalize();
            } else {
                Out(i * 2 + 1) = GMath_UnitX;
            }
        }
        return NumBones;
    }
    Out.Empty();
    return 0;
}


// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_BoneLines(USkeletalMeshInstance *Instance, AActor *Owner, FLevelSceneNode *Node,
                      TArray<FVector> &Lines)
{
    Escape(&GMath);
    Escape(&GMalloc);
    Escape((void *)&GMath_UnitX);
    Instance->GetBoneLines(Owner, 0, Lines);
    Instance->GetBoneLines(Owner, 1, Lines);
}
