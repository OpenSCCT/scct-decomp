// versus_sbase_shotgun_muzzle.cpp -- where the shots of a guard's shotgun start
#include "versus_sbase_defense_layout.h"

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *InOwner);
};

class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UMeshInstance : public UObject {
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    INT FindAnimIndex(FName Name);
    FCoords GetBoneCoords(DWORD Bone, UBOOL bRequireMesh);
};

// Whether the class of an object is SomeBase or made from it, read from the chain of classes.
inline UBOOL IsMadeFrom(const UObject *Object, UClass *SomeBase)
{
    for (UStruct *C = Object->GetClass(); C; C = C->GetSuperStruct())
        if (C == SomeBase)
            return 1;
    return 0;
}

inline USkeletalMesh *CastSkeletalMesh(UMesh *Mesh)
{
    return Mesh && IsMadeFrom(Mesh, USkeletalMesh::StaticClass()) ? (USkeletalMesh *)Mesh : 0;
}

// ASWeaponDefense_Shotgun::GetMuzzleLocation: the muzzle bone of the weapon while the laser of the
// guard is on, his eyes otherwise. Descriptive name.
FVector ASWeaponDefense_Shotgun::GetMuzzleLocation()
{
    if (CastSkeletalMesh(Mesh) && ((ASPAWNDEFENSE *)Instigator)->bLaserOn > 0) {
        Mesh->MeshGetInstance(this);
        INT Bone = ((USkeletalMeshInstance *)MeshInstance)->FindAnimIndex(NAME_FX);
        return ((USkeletalMeshInstance *)MeshInstance)->GetBoneCoords(Bone < 0 ? 0 : Bone, 1).Origin;
    }
    return Instigator->Location + Instigator->EyeHeight * *GMath_UnitZ + Instigator->WalkBob;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ShotgunMuzzle(ASWeaponDefense_Shotgun *Weapon, ASWeaponDefense_Shotgun *Other)
{
    FVector A = Weapon->GetMuzzleLocation();
    FVector B = Other->GetMuzzleLocation();
    Escape(&A);
    Escape(&B);
}
