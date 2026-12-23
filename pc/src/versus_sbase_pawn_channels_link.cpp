// versus_sbase_pawn_channels_link.cpp -- functions that make and read animation channels, as link
// context for the animation of ASBasePawn
//
// Never a unit of its own: retail has these at 0xc0d50, 0xb5910, 0xc01f0 and 0xb6f40, and passes
// their arguments in registers.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_pawn_animation.h"

// Gives an array of channels no more storage than it needs.
template<> __declspec(noinline) void TArray<MeshAnimChannel>::Shrink()
{
    FArray::Shrink(sizeof(MeshAnimChannel));
}

// USkeletalMeshInstance::ValidateAnimChannel: makes room for a channel. False when it cannot exist.
__declspec(noinline) UBOOL USkeletalMeshInstance::ValidateAnimChannel(INT Channel)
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

// USkeletalMeshInstance::SetBlendAlpha: gives a channel its weight at once.
__declspec(noinline) void USkeletalMeshInstance::SetBlendAlpha(INT Channel, FLOAT Alpha)
{
    if (IsValidChannel(Channel)) {
        MeshAnimChannel &C = Channels(Channel);
        C.CurrentAlpha = Clamp(Alpha, 0.0f, 1.0f);
    }
}

// USkeletalMeshInstance::GetActiveAnimRate: the rate of the sequence a channel plays.
__declspec(noinline) FLOAT USkeletalMeshInstance::GetActiveAnimRate(INT Channel)
{
    if (ValidateAnimChannel(Channel)) {
        FLOAT Rate = AnimGetRate(GetAnimNamed(GetActiveSequence(Channel)));
        if (Rate != 0.0f)
            return Rate;
    }
    return 30.0f;
}
