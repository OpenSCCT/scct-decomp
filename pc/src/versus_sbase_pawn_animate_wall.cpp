// versus_sbase_pawn_animate_wall.cpp -- the animation blend of a pawn with its back to a wall
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_sbase_pawn_animation.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// ASBasePawn::AnimateAgainstWall: blends between the sequences of a sidestep to the left and to the
// right. The name is invented.
void ASBasePawn::AnimateAgainstWall(FLOAT DeltaTime)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance)
        return;

    FLOAT BlendStep = DeltaTime / BlendChangeTime;
    if (BlendChangeTime == 20.0f)
        BlendStep = DeltaTime * 4.0f;
    UnkFunc_109b04d0(2, 4, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(6, 8, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(9, 10, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(11, 13, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(14, 14, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(4, 5, ZERO_ANIMATION_BLEND_TIME);
    Instance->SetAnimRate(5, 1.0f);
    Instance->SetAnimRate(8, 1.0f);
    Instance->UpdateBlendAlpha(10, 0.0f, BlendStep);
    Instance->UpdateBlendAlpha(13, 0.0f, BlendStep);

    FLOAT Frame = Instance->GetActiveFrame(5);
    if (RightAnim != Instance->GetActiveSequence(5)) {
        Instance->CopyAnimation(5, 10);
        Instance->SetAnimSequence(5, RightAnim);
    }
    if (LeftAnim != Instance->GetActiveSequence(8)) {
        Instance->CopyAnimation(8, 13);
        Instance->SetAnimSequence(8, LeftAnim);
    }

    FVector Direction = Rotation.Vector();
    FLOAT Side = Direction.Y * Velocity.X - Direction.X * Velocity.Y;
    FLOAT RightAlpha = 0.0f;
    FLOAT LeftAlpha = 0.0f;
    if (Side > 1.0f)
        LeftAlpha = 1.0f;
    else if (Side < -1.0f)
        RightAlpha = 1.0f;

    if (BlendChangeTime != 20.0f) {
        Instance->UpdateBlendAlpha(5, RightAlpha, BlendStep);
        Instance->UpdateBlendAlpha(8, LeftAlpha, BlendStep);
        if (LeftAlpha > 0.0f || RightAlpha > 0.0f) {
            Instance->SetAnimFrame(5, Frame, 0);
            Instance->SetAnimFrame(8, Frame, 0);
            Instance->SetAnimFrame(10, Frame, 0);
            Instance->SetAnimFrame(13, Frame, 0);
        }
        if (Instance->IsValidChannel(5)) {
            MeshAnimChannel &Channel = Instance->Channels(5);
            FLOAT Scale = appSqrt(Velocity.SizeSquared()) / fBlendCoeffWalkAnim;
            Channel.AnimRate = Scale * Channel.OrigRate;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_AnimateAgainstWall(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Pawn->AnimateAgainstWall(DeltaTime);
}
