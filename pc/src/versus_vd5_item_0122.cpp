// Skeletal mesh animation linkups, active-channel lookups and sequence counts.
#include "versus_build.h"
#include "versus_mesh_animation_channels.h"
#include "versus_malloc.h"

typedef void *HMeshAnim;

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT Num() const { return ArrayNum; }
    INT __stdcall AddZeroed(INT ElementSize, INT n); // RVA 0x15400
    void Shrink(INT ElementSize)
    {
        if (ArrayMax != ArrayNum)
        {
            ArrayMax = ArrayNum;
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
};

template <class T> class TArray : public FArray
{
public:
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Num() const { return ArrayNum; }
    void Shrink(); // RVA 0xc0d50 for TArray<MeshAnimChannel>
};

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
// RVA 0xc0d50 (another function; defined for its ESI convention).
template <class T> void TArray<T>::Shrink()
{
    FArray::Shrink(sizeof(T));
}

#include "versus_skeletal_animation_linkups.inl"

// RVA 0xb5910 (another function; defined so the link gives it its EBX/EDI convention).
UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
{
    if (Channel > 256 || Channel < 0)
        return 0;
    if (Channels.Num() <= Channel)
    {
        do
            Channels.AddZeroed(sizeof(MeshAnimChannel), 1);
        while (Channels.Num() <= Channel);
        Channels.Shrink();
    }
    return 1;
}


// RVA 0xb6f00
INT USkeletalMeshInstance::GetAnimCount()
{
    ActualizeAnimLinkups();
    INT Count = 0;
    for (INT i = 0; i < AnimLinkups.Num(); i++)
        if (AnimLinkups(i).Anim)
            Count += AnimLinkups(i).Anim->AnimSeqs.Num();
    return Count;
}

// RVA 0xb6f40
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

// RVA 0xb6fa0
HMeshAnim USkeletalMeshInstance::GetAnimIndexed(INT InIndex)
{
    if (CurrentSkelAnim(0) && CurrentSkelAnim(0)->AnimSeqs.Num() > InIndex)
        return &CurrentSkelAnim(0)->AnimSeqs(InIndex);
    return 0;
}

// RVA 0xb7000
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
