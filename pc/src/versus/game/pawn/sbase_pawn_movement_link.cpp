// sbase_pawn_movement_link.cpp -- callees of ASBasePawn::UpdateMovementAnimation, as link
// context
//
// Never a unit of its own. The bodies follow the recorded units at 0x15400 to 0xc0340, and the link
// takes the register conventions of the calls from them.
#define VERSUS_ROTATOR_VECTOR_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "sbase_pawn_movement_layout.h"
#include "../../core/app_memzero.h"
#include "../../core/memory_allocator.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// FRotator::Vector (0x41330)
__declspec(noinline) inline FVector FRotator::Vector()
{
    return (GMath.UnitCoords / *this).XAxis;
}

// FVector::SafeNormal (0x50d30)
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FArray::AddZeroed (0x15400)
__declspec(noinline) INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT NewIndex = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + NewIndex * ElementSize, Count * ElementSize);
    return NewIndex;
}

inline void FArray::Shrink(INT ElementSize)
{
    if (ArrayMax != ArrayNum) {
        ArrayMax = ArrayNum;
        Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
}

// Gives an array of channels no more storage than it needs (0xc0d50).
template<> inline void TArray<MeshAnimChannel>::Shrink()
{
    FArray::Shrink(sizeof(MeshAnimChannel));
}

// USkeletalMeshInstance::ValidateAnimChannel (0xb5910)
UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
{
    if (Channel > 256 || Channel < 0)
        return 0;
    if (Channels.Num() <= Channel) {
        do {
            Channels.AddZeroed();
        } while (Channels.Num() <= Channel);
        Channels.Shrink();
    }
    return 1;
}

// USkeletalMeshInstance::SetBlendAlpha (0xc01f0)
__declspec(noinline) void USkeletalMeshInstance::SetBlendAlpha(INT Channel, FLOAT Alpha)
{
    if (IsValidChannel(Channel)) {
        MeshAnimChannel &C = Channels(Channel);
        C.CurrentAlpha = Clamp(Alpha, 0.0f, 1.0f);
    }
}

// USkeletalMeshInstance::GetActiveAnimRate (0xb6f40)
__declspec(noinline) FLOAT USkeletalMeshInstance::GetActiveAnimRate(INT Channel)
{
    if (ValidateAnimChannel(Channel)) {
        FLOAT Rate = AnimGetRate(GetAnimNamed(GetActiveSequence(Channel)));
        if (Rate != 0.0f)
            return Rate;
    }
    return 30.0f;
}

// USkeletalMeshInstance::SetAnimSequence (0xc0340)
__declspec(noinline) void USkeletalMeshInstance::SetAnimSequence(INT Channel, FName Sequence)
{
    if (IsValidChannel(Channel)) {
        MeshAnimChannel &C = Channels(Channel);
        C.AnimSequence = Sequence;
        HMeshAnim Anim = GetAnimNamed(Sequence);
        C.bNotifies = AnimGetNotifyCount(Anim) != 0;
        if (Anim)
            C.OrigRate = AnimGetRate(Anim) / AnimGetFrameCount(Anim);
        else
            C.OrigRate = 0.0f;
    }
}

// USkeletalMeshInstance::UpdateBlendAlpha (0xc02d0)
void USkeletalMeshInstance::UpdateBlendAlpha(INT Channel, FLOAT Target,
                                                                   FLOAT Rate)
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

// USkeletalMeshInstance::CopyAnimation (0xc0120)
__declspec(noinline) void USkeletalMeshInstance::CopyAnimation(INT SrcChannel, INT DestChannel)
{
    if (SrcChannel < 0 || SrcChannel >= Channels.Num() || DestChannel < 0)
        return;
    if (!ValidateAnimChannel(DestChannel))
        return;
    MeshAnimChannel &Src = Channels(SrcChannel);
    MeshAnimChannel &Dest = Channels(DestChannel);
    Dest.AnimSequence = Src.AnimSequence;
    Dest.MeshAnimIndex = Src.MeshAnimIndex;
    Dest.AnimRate = Src.AnimRate;
    Dest.OrigRate = Src.OrigRate;
    Dest.AnimFrame = Src.AnimFrame;
    Dest.CurrentAlpha = Src.CurrentAlpha;
    Dest.unk_14 = Src.unk_14;
    Dest.bNotifies = Src.bNotifies;
    Dest.unk_2c = Src.unk_2c;
    Dest.unk_30 = Src.unk_30;
    Dest.unk_18 = Src.unk_18;
    Dest.unk_1c = Src.unk_1c;
    Dest.unk_38 = Src.unk_38;
    Dest.unk_60 = Src.unk_60;
    Dest.unk_5c = Src.unk_5c;
}

// AActor::UnkFunc_109b04d0 (0xb04d0): fades a range of channels out.
__declspec(noinline) void AActor::UnkFunc_109b04d0(INT First, INT Last, FLOAT Step)
{
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    UBOOL bFaded = 1;
    for (INT i = First; i < Last; i++) {
        if (Instance->IsValidChannel(i) && Instance->Channels(i).CurrentAlpha > 0.0f) {
            MeshAnimChannel &Channel = Instance->Channels(i);
            bFaded = 0;
            if (Abs(Channel.CurrentAlpha) <= Step)
                Channel.CurrentAlpha = 0.0f;
            else
                Channel.CurrentAlpha = 0.0f > Channel.CurrentAlpha ? Channel.CurrentAlpha + Step
                                                                   : Channel.CurrentAlpha - Step;
        }
    }
    if (bFaded) {
        for (INT j = First; j < Last; j++) {
            if (Instance->IsValidChannel(j)) {
                MeshAnimChannel &Channel = Instance->Channels(j);
                Channel.AnimRate = Channel.OrigRate * 0.0f;
            }
            Instance->SetAnimFrame(j, 0.0f, 0);
        }
    }
}

// Scaffolding for the link: emits the copy of FRotator::Vector that the callers use.
FVector (FRotator::*GKeepRotatorVector)() = &FRotator::Vector;
