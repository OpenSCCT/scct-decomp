// versus_sbase_attacker_weapon_link.cpp -- link context of ASWeaponAttaque: a script event it
// raises and the attachment to a bone. Not recorded.
#include "versus_sbase_attacker_weapon.h"

struct ASWeaponAttaque_eventEventServerSound_Parms {
    USound *MySound;
    BYTE    Slot;
    INT     Radius;
};

// ASWeaponAttaque::eventEventServerSound, 0x1b8390
__declspec(noinline) void ASWeaponAttaque::eventEventServerSound(USound *MySound, BYTE Slot,
                                                                 INT Radius)
{
    ASWeaponAttaque_eventEventServerSound_Parms Parms;
    Parms.MySound = MySound;
    Parms.Slot = Slot;
    Parms.Radius = Radius;
    ProcessEvent(FindFunctionChecked(NAME_EventServerSound, 0), &Parms, 0);
}

class USkeletalMeshInstance : public UObject {
public:
    INT FindBoneIndex(FName BoneName);
};
class UMesh : public UObject {
public:
    USkeletalMeshInstance *MeshGetInstance(const AActor *InOwner);
};
class USkeletalMesh : public UMesh {
public:
    static UClass PrivateStaticClass;
};

// The pointer at 0x10ccacbc to (0, 0, 1). The name is invented.
extern const FVector *GMath_UnitZ;

inline UBOOL IsOfClass(UObject *Object, UClass *SomeBase)
{
    for (UStruct *Super = Object->Class; Super; Super = Super->GetSuperStruct())
        if (Super == SomeBase)
            return 1;
    return 0;
}

// AActor::AttachToBone, 0x91840
UBOOL AActor::AttachToBone(AActor *Attachment, FName BoneName)
{
    if (Mesh && IsOfClass((UObject *)Mesh, &USkeletalMesh::PrivateStaticClass)) {
        if (Mesh->MeshGetInstance(this)->FindBoneIndex(BoneName) > -1 && Attachment
            && Attachment->IsValid()) {
            Attachment->AttachmentBone = BoneName;
            Attachment->SetBase(this, *GMath_UnitZ, 1);
            return 1;
        }
    }
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_AttachToBone(AActor *Actor, AActor *Attachment, FName BoneName)
{
    Escape(&GMath_UnitZ);
    Actor->AttachToBone(Attachment, BoneName);
}
void Driver_ServerSound(ASWeaponAttaque *Weapon, USound **Sounds, BYTE Slot, INT Radius)
{
    Weapon[0].eventEventServerSound(Sounds[0], Slot, Radius);
    Weapon[1].eventEventServerSound(Sounds[1], 1, 20);
}
