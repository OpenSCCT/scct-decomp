// skeletal_mesh_instance_get_anim_named.cpp -- the sequences a skeletal mesh instance can play, by
// number and by name

#include "../build.h"
#include "mesh_animation_channels.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_shrink.h"

typedef void *HMeshAnim;

// 0x2c bytes.
struct FMeshAnimSeq
{
    FName Name;
    TArray<FName> Groups;
    INT StartFrame;
    INT NumFrames;
    FLOAT Rate;
    TArray<INT> Notifys;
    INT unk_28;
};

class UMeshAnimation
{
public:
    char unk_0[0x44];
    TArray<FMeshAnimSeq> AnimSeqs; // 0x44
};

class UMeshAnimation;
class UMesh;
class USkeletalMesh
{
public:
    char unk_0[0x1dc];
    UMeshAnimation *DefaultAnim; // 0x1dc
    UMesh *DefaultRefMesh;        // 0x1e0
};

// 0x18 bytes.
struct MeshAnimLinkup
{
    UMeshAnimation *Anim;
    UMesh *RefMesh;
    BYTE unk_08[4];
    TArray<INT> BoneLinks;
};

#define SLOT(n) virtual void VirtualSlot##n();

class USkeletalMeshInstance
{
public:
    SLOT(0) SLOT(1) SLOT(2) SLOT(3) SLOT(4) SLOT(5) SLOT(6) SLOT(7)
    SLOT(8) SLOT(9) SLOT(10) SLOT(11) SLOT(12) SLOT(13) SLOT(14) SLOT(15)
    SLOT(16) SLOT(17) SLOT(18) SLOT(19) SLOT(20) SLOT(21) SLOT(22) SLOT(23)
    SLOT(24) SLOT(25) SLOT(26) SLOT(27) SLOT(28) SLOT(29) SLOT(30) SLOT(31)
    virtual USkeletalMesh *GetMesh();                    // slot 32 (0x80)
    SLOT(33) SLOT(34) SLOT(35) SLOT(36) SLOT(37) SLOT(38)
    virtual INT GetAnimCount();                          // slot 39 (0x9c)
    virtual HMeshAnim GetAnimIndexed(INT InIndex);       // slot 40 (0xa0)
    virtual HMeshAnim GetAnimNamed(FName InName);        // slot 41 (0xa4)
    SLOT(42) SLOT(43) SLOT(44) SLOT(45)
    virtual FLOAT AnimGetRate(HMeshAnim InAnim);         // slot 46 (0xb8)
    SLOT(47) SLOT(48) SLOT(49) SLOT(50) SLOT(51) SLOT(52) SLOT(53) SLOT(54)
    SLOT(55) SLOT(56) SLOT(57) SLOT(58) SLOT(59) SLOT(60) SLOT(61) SLOT(62)
    SLOT(63) SLOT(64) SLOT(65) SLOT(66) SLOT(67) SLOT(68) SLOT(69) SLOT(70)
    SLOT(71)
    virtual void LinkupsChanged();                       // slot 72 (0x120)
    SLOT(73) SLOT(74)
    virtual UMeshAnimation *CurrentSkelAnim(INT Slot);   // slot 75 (0x12c)

    char unk_4[0xa4];
    TArray<MeshAnimLinkup> AnimLinkups;   // 0xa8
    char unk_b4[0x4c];
    TArray<MeshAnimChannel> Channels;     // 0x100

    USkeletalMeshInstance() {}

    UBOOL SetAnimLinkup(UMeshAnimation *Anim, UMesh *RefMesh);
    void ActualizeAnimLinkups();
    UBOOL ValidateAnimChannel(INT Channel);
    FName GetActiveAnimSequence(INT Channel)
    {
        FName Result;
        Result.Index = (Channel >= 0 && Channel < Channels.Num()) ? Channels(Channel).AnimSequence.Index : 0;
        return Result;
    }
    FLOAT GetActiveAnimRate(INT Channel);
};

// Out-of-line helpers in retail.
#pragma auto_inline(off)
template <class T> void TArray<T>::Shrink()
{
    FArray::Shrink(sizeof(T));
}

#include "skeletal_animation_linkups.inl"

// Defined here for the link only.
UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
{
    if (Channel > 256 || Channel < 0)
        return 0;
    if (Channels.Num() <= Channel)
    {
        do
            Channels.FArray::AddZeroed(sizeof(MeshAnimChannel), 1);
        while (Channels.Num() <= Channel);
        Channels.Shrink();
    }
    return 1;
}

INT USkeletalMeshInstance::GetAnimCount()
{
    ActualizeAnimLinkups();
    INT Count = 0;
    for (INT i = 0; i < AnimLinkups.Num(); i++)
        if (AnimLinkups(i).Anim)
            Count += AnimLinkups(i).Anim->AnimSeqs.Num();
    return Count;
}

FLOAT USkeletalMeshInstance::GetActiveAnimRate(INT Channel)
{
    if (ValidateAnimChannel(Channel))
    {
        FLOAT Rate = AnimGetRate(GetAnimNamed(GetActiveAnimSequence(Channel)));
        if (Rate != 0.0f)
            return Rate;
    }
    return 30.0f;
}

HMeshAnim USkeletalMeshInstance::GetAnimIndexed(INT InIndex)
{
    if (CurrentSkelAnim(0) && CurrentSkelAnim(0)->AnimSeqs.Num() > InIndex)
        return &CurrentSkelAnim(0)->AnimSeqs(InIndex);
    return 0;
}

HMeshAnim USkeletalMeshInstance::GetAnimNamed(FName InName)
{
    ActualizeAnimLinkups();
    for (INT i = 0; i < AnimLinkups.Num(); i++)
    {
        UMeshAnimation *Anim = AnimLinkups(i).Anim;
        if (Anim)
            for (INT a = 0; a < Anim->AnimSeqs.Num(); a++)
                if (InName == Anim->AnimSeqs(a).Name)
                    return &AnimLinkups(i).Anim->AnimSeqs(a);
    }
    return 0;
}

#pragma auto_inline(on)

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
FLOAT Driver_b6f40(void *Mem, INT Channel, INT Other)
{
    USkeletalMeshInstance *M = new (Mem) USkeletalMeshInstance;
    Escape(M);
    M->ValidateAnimChannel(Other);
    return M->GetActiveAnimRate(Channel);
}
