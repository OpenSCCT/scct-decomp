// skeletal_channels.cpp -- copies, speeds up and blends the animation channels of a skeletal mesh
// instance
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "animation_channel.h"

typedef void *HMeshAnim;

template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}
inline FLOAT Abs(FLOAT A) { return A >= 0.f ? A : -A; }

extern void InitChannels_c0d50();

class USkeletalMeshInstance {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12(); virtual void V13(); virtual void V14(); virtual void V15();
    virtual void V16(); virtual void V17(); virtual void V18(); virtual void V19();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V30(); virtual void V31();
    virtual void V32(); virtual void V33(); virtual void V34(); virtual void V35();
    virtual void V36(); virtual void V37(); virtual void V38(); virtual void V39();
    virtual void V40();
    virtual HMeshAnim GetAnimNamed(FName Name);                   /* 41, +0xa4 */
    virtual void V42(); virtual void V43(); virtual void V44();
    virtual FLOAT AnimGetFrameCount(HMeshAnim Anim);              /* 45, +0xb4 */
    virtual FLOAT AnimGetRate(HMeshAnim Anim);                    /* 46, +0xb8 */
    virtual INT AnimGetNotifyCount(HMeshAnim Anim);               /* 47, +0xbc */
    virtual void V48(); virtual void V49();
    virtual void V50(); virtual void V51(); virtual void V52(); virtual void V53();
    virtual void V54(); virtual void V55(); virtual void V56(); virtual void V57();
    virtual void V58(); virtual void V59(); virtual void V60(); virtual void V61();
    virtual void SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag); /* 62, +0xf8 */

    __declspec(noinline) UBOOL ValidateAnimChannel(INT Channel);
    __declspec(noinline) void CopyAnimation(INT SrcChannel, INT DestChannel);
    __declspec(noinline) void SetAnimRate(INT Channel, FLOAT Rate);
    __declspec(noinline) void SetBlendAlpha(INT Channel, FLOAT Alpha);
    __declspec(noinline) void UpdateBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate);
    void SetAnimSequence(INT Channel, FName Sequence);

    MeshAnimChannel &Chan(INT i) { return ((MeshAnimChannel *)Channels.Data)[i]; }

    unsigned char unk_4[0xfc];
    FArray Channels;
};

UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
{
    if (Channel > 256 || Channel < 0)
        return 0;
    if (Channels.Num() <= Channel) {
        do {
            Channels.AddZeroed(sizeof(MeshAnimChannel), 1);
        } while (Channels.Num() <= Channel);
        InitChannels_c0d50();
    }
    return 1;
}

void USkeletalMeshInstance::CopyAnimation(INT SrcChannel, INT DestChannel)
{
    if (SrcChannel < 0 || SrcChannel >= Channels.Num() || DestChannel < 0)
        return;
    if (!ValidateAnimChannel(DestChannel))
        return;
    MeshAnimChannel &Src = Chan(SrcChannel);
    MeshAnimChannel &Dst = Chan(DestChannel);
    Dst.AnimSequence = Src.AnimSequence;
    Dst.MeshAnimIndex = Src.MeshAnimIndex;
    Dst.AnimRate = Src.AnimRate;
    Dst.OrigRate = Src.OrigRate;
    Dst.AnimFrame = Src.AnimFrame;
    Dst.CurrentAlpha = Src.CurrentAlpha;
    Dst.AnimLast = Src.AnimLast;
    Dst.bNotifies = Src.bNotifies;
    Dst.bAnimFinished = Src.bAnimFinished;
    Dst.bAnimLoop = Src.bAnimLoop;
    Dst.TweenRate = Src.TweenRate;
    Dst.RateAfterTween = Src.RateAfterTween;
    Dst.bBlending = Src.bBlending;
    Dst.BlendTarget = Src.BlendTarget;
    Dst.BlendTimeLeft = Src.BlendTimeLeft;
}

void USkeletalMeshInstance::SetAnimRate(INT Channel, FLOAT Rate)
{
    if (Channel >= 0 && Channel < Channels.Num())
    {
        MeshAnimChannel &C = Chan(Channel);
        C.AnimRate = Rate * C.OrigRate;
    }
}

void USkeletalMeshInstance::SetBlendAlpha(INT Channel, FLOAT Alpha)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        MeshAnimChannel &C = Chan(Channel);
        C.CurrentAlpha = Clamp(Alpha, 0.f, 1.f);
    }
}

void USkeletalMeshInstance::SetAnimFrame(INT Channel, FLOAT Frame, INT UnitFlag)
{
    if (Channel >= 0 && Channel < Channels.Num()) {
        MeshAnimChannel &C = Chan(Channel);
        if (UnitFlag == 0) {
            C.AnimFrame = Frame;
            return;
        }
        FLOAT Count = AnimGetFrameCount(GetAnimNamed(C.AnimSequence));
        C.AnimFrame = Count >= 1.f ? Frame / (Count - 1.f) : Frame;
    }
}

#include "skeletal_channel_alpha.inl"

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_c0120(USkeletalMeshInstance *M, INT A, INT B) { M->CopyAnimation(5, 10); M->CopyAnimation(8, 13); M->CopyAnimation(6, 11); }
void Driver_c01c0(USkeletalMeshInstance *M, INT A, FLOAT B) { M->SetAnimRate(A, B); }
void Driver_c01f0(USkeletalMeshInstance *M, INT A, FLOAT B) { M->SetBlendAlpha(A, B); }
void Driver_c0250() { USkeletalMeshInstance Obj; Escape(&Obj); }
void Driver_c02d0(USkeletalMeshInstance *M, INT A, FLOAT B, FLOAT C) { M->UpdateBlendAlpha(A, B, C); }
void Driver_c0340(USkeletalMeshInstance *M, INT A, FName B) { M->SetAnimSequence(A, B); }
