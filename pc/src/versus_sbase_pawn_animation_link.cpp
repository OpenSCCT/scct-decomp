// versus_sbase_pawn_animation_link.cpp -- channel functions of the skeletal mesh instance, as link
// context for the animation blends of ASBasePawn
//
// Never a unit of its own: retail has these at 0xc0340 and 0xc02d0, and passes their arguments
// in registers.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_pawn_animation.h"

// USkeletalMeshInstance::SetAnimSequence: gives a channel a sequence and the rate that goes with it.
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

// USkeletalMeshInstance::UpdateBlendAlpha: moves the weight of a channel towards a target.
__declspec(noinline) void USkeletalMeshInstance::UpdateBlendAlpha(INT Channel, FLOAT Target, FLOAT Rate)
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
