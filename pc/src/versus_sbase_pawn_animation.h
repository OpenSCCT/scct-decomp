// versus_sbase_pawn_animation.h -- the animation channels of a pawn's skeletal mesh instance
#ifndef VERSUS_SBASE_PAWN_ANIMATION_H
#define VERSUS_SBASE_PAWN_ANIMATION_H

#include "versus_sbase_mission_types.h"

#define ZERO_ANIMATION_BLEND_TIME 10000.0f      // name invented

typedef void *HMeshAnim;

// X held between Min and Max.
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

// One animation channel. The members named by offset are only copied by the code here.
struct MeshAnimChannel {
    BYTE  unk_0[0x4];
    INT   MeshAnimIndex;
    FName AnimSequence;
    FLOAT AnimRate;
    FLOAT AnimFrame;
    INT   unk_14;
    INT   unk_18;
    INT   unk_1c;
    FLOAT OrigRate;
    BYTE  unk_24[0x2c - 0x24];
    INT   unk_2c;
    INT   unk_30;
    UBOOL bNotifies;
    INT   unk_38;
    BYTE  unk_3c[0x48 - 0x3c];
    UBOOL unk_48;
    BYTE  unk_4c[0x50 - 0x4c];
    FLOAT CurrentAlpha;
    BYTE  unk_54[0x5c - 0x54];
    INT   unk_5c;
    INT   unk_60;
    BYTE  unk_64[0x74 - 0x64];
    BYTE  unk_74;
    BYTE  unk_75[0x90 - 0x75];
};

class UMesh : public UObject {
public:
    UMeshInstance *MeshGetInstance(const AActor *Owner);
};

class UMeshInstance : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void VirtualSlot39();
    virtual void VirtualSlot40();
    virtual HMeshAnim GetAnimNamed(FName Name);
    virtual void VirtualSlot42();
    virtual void VirtualSlot43();
    virtual void VirtualSlot44();
    virtual FLOAT AnimGetFrameCount(HMeshAnim Anim);
    virtual FLOAT AnimGetRate(HMeshAnim Anim);
    virtual INT AnimGetNotifyCount(HMeshAnim Anim);
    virtual void VirtualSlot48();
    virtual void VirtualSlot49();
    virtual void VirtualSlot50();
    virtual void VirtualSlot51();
    virtual void VirtualSlot52();
    virtual void VirtualSlot53();
    virtual void VirtualSlot54();
    virtual void VirtualSlot55();
    virtual void VirtualSlot56();
    virtual void VirtualSlot57();
    virtual void VirtualSlot58();
    virtual void VirtualSlot59();
    virtual void VirtualSlot60();
    virtual void VirtualSlot61();
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag);
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    UBOOL IsValidChannel(INT Channel) { return Channel >= 0 && Channel < Channels.Num(); }

    FName GetActiveSequence(INT Channel)
    {
        if (!IsValidChannel(Channel))
            return NAME_None;
        return Channels(Channel).AnimSequence;
    }
    FLOAT GetActiveFrame(INT Channel)
    {
        if (!IsValidChannel(Channel))
            return 0.0f;
        return Channels(Channel).AnimFrame;
    }
    void UpdateBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate);
    // FAKEMATCH: the original calls UpdateBlendAlpha here as well. The link of the whole program
    // expanded some of its calls and kept others; this twin stands for the expanded ones.
    void StepBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate);
    UBOOL ValidateAnimChannel(INT Channel);
    void SetBlendAlpha(INT Channel, FLOAT Alpha);
    void SetAnimSequence(INT Channel, FName Sequence);
    void CopyAnimation(INT SrcChannel, INT DestChannel);
    void SetAnimRate(INT Channel, FLOAT Rate);
    FLOAT GetActiveAnimRate(INT Channel);

    BYTE                    unk_28[0x100 - 0x28];
    TArray<MeshAnimChannel> Channels;
};

// USkeletalMeshInstance::StepBlendAlpha: moves the weight of a channel towards a target.
inline void USkeletalMeshInstance::StepBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate)
{
    if (IsValidChannel(Channel)) {
        MeshAnimChannel &C = Channels(Channel);
        if (Abs(C.CurrentAlpha - Target) <= Rate)
            C.CurrentAlpha = Target;
        else if (Target > C.CurrentAlpha)
            C.CurrentAlpha += Rate;
        else
            C.CurrentAlpha -= Rate;
    }
}

// USkeletalMeshInstance::SetAnimRate: plays a channel at a multiple of its own rate.
inline void USkeletalMeshInstance::SetAnimRate(INT Channel, FLOAT Rate)
{
    if (IsValidChannel(Channel)) {
        MeshAnimChannel &C = Channels(Channel);
        C.AnimRate = Rate * C.OrigRate;
    }
}

#endif // VERSUS_SBASE_PAWN_ANIMATION_H
