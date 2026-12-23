// mesh_instance_materials.cpp -- which material a mesh instance draws a section with
#include "../build.h"
#include "../object/object_unmerged.h"
#include "../core/containers.h"
#include "../level/primitive.h"

class UMaterial;

class AActor : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void GetOptimizedRepList();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void Tick();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void PreRaytrace();
    virtual void PostRaytrace();
    virtual void VirtualSlot34();
    virtual void PreNetReceive();
    virtual void PostNetReceive();
    virtual void VirtualSlot37();
    virtual UMaterial *GetSkin(INT Index);                  // slot 38, vtable offset +0x98

    BYTE unk_28[0x240 - 0x28];
    TArray<UMaterial *> Skins;
};

// The mesh that a mesh instance shows, as far as this file reads it.
class ULodMesh : public UPrimitive {
public:
    BYTE unk_50[0x68 - 0x50];
    TArray<UMaterial *> Materials;
};

class UMeshInstance : public UPrimitive {
public:
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual ULodMesh *GetMesh();                            // slot 32, vtable offset +0x80

    TArray<UMaterial *> &GetMaterials() { return GetMesh()->Materials; }
};

class ULodMeshInstance : public UMeshInstance {
public:
    UMaterial *GetMaterial(INT Index, AActor *Owner);
};

class USkeletalMeshInstance : public ULodMeshInstance {
public:
    UMaterial *GetMaterial(INT Index, AActor *Owner);
};

// ULodMeshInstance::GetMaterial -- the owner's skin for the index, then the mesh's own material.
// The mesh's material 0 is used only when the owner has no skins at all.
UMaterial *ULodMeshInstance::GetMaterial(INT Index, AActor *Owner)
{
    if (Owner && Owner->GetSkin(Index))
        return Owner->GetSkin(Index);
    if (Index && GetMaterials().Num() > Index)
        return GetMaterials()(Index);
    if (Owner && Owner->Skins.Num())
        return Owner->Skins(0);
    if (Index >= 0 && GetMaterials().Num() > Index)
        return GetMaterials()(Index);
    if (Index >= GetMaterials().Num() && GetMaterials().Num() > 0)
        return GetMaterials()(0);
    return 0;
}

// USkeletalMeshInstance::GetMaterial -- as above, without the exception for material 0
UMaterial *USkeletalMeshInstance::GetMaterial(INT Index, AActor *Owner)
{
    if (Owner && Owner->GetSkin(Index))
        return Owner->GetSkin(Index);
    if (GetMaterials().Num() > Index)
        return GetMaterials()(Index);
    if (Owner && Owner->Skins.Num())
        return Owner->Skins(0);
    if (Index >= GetMaterials().Num() && GetMaterials().Num() > 0)
        return GetMaterials()(0);
    return 0;
}
