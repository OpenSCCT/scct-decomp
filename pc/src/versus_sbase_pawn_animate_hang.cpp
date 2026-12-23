// versus_sbase_pawn_animate_hang.cpp -- the animation blend of a pawn that hangs from its hands
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_sbase_pawn_animation.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, fabs)

inline FLOAT appFabs(FLOAT Value) { return (FLOAT)fabs(Value); }

// The weights of the straight and of the diagonal sequence for a direction of movement. The name
// is invented.
__forceinline void GetDirectionWeights(FLOAT X, FLOAT Y, FLOAT &Straight, FLOAT &Diagonal)
{
    if (X + Y < 1.9999f) {
        FLOAT Rest = 2.0f - X - Y;
        FLOAT Slope = (Y - X) / Rest;
        // FAKEMATCH: the original divides by Rest twice without one reciprocal for both; what kept
        // the two divisors apart there is not known, and this second name for Rest does it here.
        FLOAT SideRest = Rest;
        FLOAT Side = X - 1.0f;
        Diagonal = 1.0f - appFabs(Side / SideRest);
        FLOAT Up = Y - 1.0f;
        FLOAT Less = Slope - 1.0f;
        FLOAT More = Slope + 1.0f;
        Straight = 1.0f - appSqrt((Up * Up + Side * Side) / (More * More + Less * Less));
    } else {
        Straight = 1.0f;
        Diagonal = 0.0f;
    }
}

// ASBasePawn::AnimateHanging: blends the four sequences of a pawn that hangs by the direction it
// moves in. The name is invented.
void ASBasePawn::AnimateHanging(FLOAT DeltaTime, FLOAT Horizontal, FLOAT Vertical)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance)
        return;

    Instance->SetAnimRate(5, 1.0f);
    Instance->SetAnimRate(8, 1.0f);
    Instance->SetAnimRate(10, 1.0f);
    Instance->SetAnimRate(13, 1.0f);
    FLOAT BlendStep = bWeaponTransit ? DeltaTime * (1.0f / 0.2f) : DeltaTime * (1.0f / 0.7f);
    UnkFunc_109b04d0(2, 4, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(6, 8, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(9, 10, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(11, 13, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(14, 14, ZERO_ANIMATION_BLEND_TIME);
    UnkFunc_109b04d0(4, 5, ZERO_ANIMATION_BLEND_TIME);

    if (RunAnim != Instance->GetActiveSequence(5)) {
        Instance->SetAnimSequence(5, RunAnim);
        Instance->UpdateBlendAlpha(5, 0.0f, 10.0f);
    }
    if (RightAnim != Instance->GetActiveSequence(8)) {
        Instance->SetAnimSequence(8, RightAnim);
        Instance->UpdateBlendAlpha(8, 0.0f, 10.0f);
    }
    if (ForwardAnim != Instance->GetActiveSequence(10)) {
        Instance->SetAnimSequence(10, ForwardAnim);
        Instance->UpdateBlendAlpha(10, 0.0f, 10.0f);
    }
    if (LeftAnim != Instance->GetActiveSequence(13)) {
        Instance->SetAnimSequence(13, LeftAnim);
        Instance->UpdateBlendAlpha(13, 0.0f, 10.0f);
    }

    FLOAT Frame = Instance->GetActiveFrame(5);
    Instance->SetAnimFrame(8, Frame, 0);
    Instance->SetAnimFrame(10, Frame, 0);
    Instance->SetAnimFrame(13, Frame, 0);

    FLOAT Straight;
    FLOAT Diagonal;
    if (-Horizontal <= Vertical) {
        GetDirectionWeights(Horizontal, Vertical, Straight, Diagonal);
        Instance->UpdateBlendAlpha(10, Straight, BlendStep);
        Instance->UpdateBlendAlpha(13, 0.0f, BlendStep);
    } else {
        FLOAT Mirrored = Horizontal;
        Horizontal = -Vertical;
        Vertical = -Mirrored;
        GetDirectionWeights(Horizontal, Vertical, Straight, Diagonal);
        Instance->UpdateBlendAlpha(13, Straight, BlendStep);
        Instance->UpdateBlendAlpha(10, 0.0f, BlendStep);
    }
    Instance->UpdateBlendAlpha(5, 1.0f, BlendStep);
    Instance->UpdateBlendAlpha(8, Diagonal, BlendStep);
}

// Scaffolding for the link, not part of the unit.
void Driver_AnimateHanging(ASBasePawn *Pawn, FLOAT DeltaTime, FLOAT Horizontal, FLOAT Vertical)
{
    Pawn->AnimateHanging(DeltaTime, Horizontal, Vertical);
}
