// skeletal_material.cpp -- which material an instance of a skeletal mesh is drawn with
#include "skeletal_views.h"
#include "../actor/actor.h"

// GetMeshMaterials: the materials of the mesh. The name is invented.
inline TArray<UMaterial *> &GetMeshMaterials(USkeletalMeshInstance *Instance)
{
    return ((ULodMesh *)Instance->GetMesh())->Materials;
}

// USkeletalMeshInstance::GetMaterial: the owner's skin with this index, or else the material of the mesh
UMaterial *USkeletalMeshInstance::GetMaterial(INT Index, AActor *Owner)
{
    return (Owner && Owner->GetSkin(Index)) ? Owner->GetSkin(Index)
           : (Index < GetMeshMaterials(this).Num()) ? GetMeshMaterials(this)(Index) : 0;
}
