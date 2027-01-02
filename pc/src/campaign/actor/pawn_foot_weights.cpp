// pawn_foot_weights.cpp -- APawn: how strongly the feet follow the ground, and the fade of that weight
#include "pawn_foot_views.h"

// Forgets the animation that an actor is attached to. The name is invented.
void __stdcall ClearAttachmentAnimation(AActor *Actor)
{
    if (Actor) {
        Actor->AttachmentAnimation = -1;
        Actor->AttachmentAnimationChannel = 0;
    }
}

// APawn::StopFootFade: keeps the weight of the feet as it is now. The name is invented.
void APawnFeet::StopFootFade()
{
    mFootIKGlobalWeightFadeToFrom = mFootIKGlobalWeightFadeTo = mFootIKGlobalWeight;
    mFootIKGlobalWeightFadeToInTime = 0.0f;
    mFootIKGlobalWeightFadeToCurTime = 0.0f;
}

// APawn::IsFootFadeDone: whether the weight of the feet stays as it is. The name is invented.
UBOOL APawnFeet::IsFootFadeDone()
{
    return mFootIKGlobalWeightFadeToCurTime <= 0.000001f;
}

// APawn::UpdateFootFade: brings the weight of the feet nearer to where it fades to. The name is invented.
void APawnFeet::UpdateFootFade(FLOAT DeltaTime)
{
    if (!IsFootFadeDone()) {
        FLOAT TimeLeft = mFootIKGlobalWeightFadeToCurTime - DeltaTime;
        mFootIKGlobalWeightFadeToCurTime = TimeLeft;
        if (TimeLeft <= 0.0f) {
            mFootIKGlobalWeight = mTurntIKGlobalWeight = mFootIKGlobalWeightFadeTo;
            StopFootFade();
            if (mFootIKGlobalWeight < 0.0001f)
                ResetHumanIKVars(1);
        } else if (mFootIKGlobalWeightFadeToInTime <= 0.0f) {
            StopFootFade();
        } else {
            mFootIKGlobalWeight = mTurntIKGlobalWeight = mFootIKGlobalWeightFadeTo
                + (mFootIKGlobalWeightFadeToFrom - mFootIKGlobalWeightFadeTo)
                    * (TimeLeft / mFootIKGlobalWeightFadeToInTime);
        }
    }
}

// APawn::ValidateFeetIK: fades both feet to the ground or away from it. The name is that of the native.
void APawnFeet::ValidateFeetIK(UBOOL bOnGround)
{
    if (bOnGround) {
        if (LeftLegChainIKID >= 0)
            BlendIKAnimDiffTo(LeftLegChainIKID, 1.0f, 0.1f, 0);
        if (RightLegChainIKID >= 0)
            BlendIKAnimDiffTo(RightLegChainIKID, 1.0f, 0.1f, 0);
    } else {
        if (LeftLegChainIKID >= 0)
            BlendIKAnimDiffTo(LeftLegChainIKID, 0.0f, 0.2f, 0);
        if (RightLegChainIKID >= 0)
            BlendIKAnimDiffTo(RightLegChainIKID, 0.0f, 0.2f, 0);
    }
}
