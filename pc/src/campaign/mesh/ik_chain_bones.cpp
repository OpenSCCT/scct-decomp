// ik_chain_bones.cpp -- FIKBoneChain: the bones of a chain that reaches for a place. The names of the functions are invented.
#include "skeletal_views.h"

// FIKBoneChain::GetBone: one of the bones by its place in the chain
FIKBone *FIKBoneChain::GetBone(INT Index)
{
    if (Index >= 0 && Index < Bones.Num())
        return &Bones(Index);
    return 0;
}

// FIKBoneChain::FindBone: one of the bones by its index in the mesh
FIKBone *FIKBoneChain::FindBone(INT BoneIndex)
{
    for (INT i = 0; i < Bones.Num(); i++)
        if (Bones(i).BoneIndex == BoneIndex)
            return &Bones(i);
    return 0;
}
