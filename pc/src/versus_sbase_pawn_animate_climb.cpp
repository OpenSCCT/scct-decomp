// versus_sbase_pawn_animate_climb.cpp -- the animation of a pawn that climbs up or down
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_pawn_animation.h"

#define INSTANT_BLEND_STEP 100000.0f        // name invented

// ASBasePawn::AnimateClimbing: plays the climbing sequence forwards on one channel and backwards on
// another. The pawn may stop only where a hand has reached a hold. The name is invented.
void ASBasePawn::AnimateClimbing(FLOAT DeltaTime)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance)
        return;

    UnkFunc_109b04d0(2, 4, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(7, 14, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(4, 5, ZERO_ANIMATION_BLEND_TIME);
    Instance->SetAnimRate(5, 1.0f);
    FLOAT Frame = Instance->GetActiveFrame(5);
    if (ForwardAnim != Instance->GetActiveSequence(5))
        Instance->SetAnimSequence(5, ForwardAnim);
    if (ForwardAnim != Instance->GetActiveSequence(6))
        Instance->SetAnimSequence(6, ForwardAnim);

    if (Velocity.Z == 0.0f) {
        Instance->UpdateBlendAlpha(5, 0.0f, INSTANT_BLEND_STEP);
        Instance->UpdateBlendAlpha(6, 0.0f, INSTANT_BLEND_STEP);
        Instance->SetAnimRate(5, 0.0f);
        fOldFrame = -1.0f;
        bIsStopped = 1;
        bCanStop = 1;
        return;
    }

    if (bIsStopped) {
        if (bIsLeftPart)
            Frame = Instance->GetActiveAnimRate(5) * DeltaTime
                / Instance->AnimGetFrameCount(Instance->GetAnimNamed(ForwardAnim)) + 0.5f;
        else
            Frame = Instance->GetActiveAnimRate(5) * DeltaTime
                / Instance->AnimGetFrameCount(Instance->GetAnimNamed(ForwardAnim));
    }
    bIsStopped = 0;
    if (Velocity.Z > 0.0f) {
        Instance->UpdateBlendAlpha(5, 1.0f, INSTANT_BLEND_STEP);
        Instance->UpdateBlendAlpha(6, 0.0f, INSTANT_BLEND_STEP);
    } else {
        Instance->UpdateBlendAlpha(5, 0.0f, INSTANT_BLEND_STEP);
        Instance->UpdateBlendAlpha(6, 1.0f, INSTANT_BLEND_STEP);
    }
    Instance->SetAnimFrame(5, Frame, 0);
    Instance->SetAnimFrame(6, Frame, 0);

    if (fOldFrame < 0.45f && Frame > 0.45f)
        bCanStop = 1;
    if ((fOldFrame > 0.5f && Frame < 0.5f) || Frame > 0.95f)
        bCanStop = 1;
    if ((fOldFrame < 0.25 || fOldFrame > 0.75) && Frame > 0.25 && Frame < 0.75) {
        Instance->Channels(0).unk_74 = 0;
        bIsLeftPart = 1;
    }
    if (fOldFrame > 0.25 && fOldFrame < 0.75 && (Frame < 0.25 || Frame > 0.75)) {
        Instance->Channels(0).unk_74 = 1;
        bIsLeftPart = 0;
    }
    fOldFrame = Frame;
}

// Scaffolding for the link, not part of the unit.
void Driver_AnimateClimbing(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Pawn->AnimateClimbing(DeltaTime);
}
