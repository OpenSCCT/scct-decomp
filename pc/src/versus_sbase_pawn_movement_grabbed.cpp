// versus_sbase_pawn_movement_grabbed.cpp -- the animation blend of a pawn that another one holds
#include "versus_sbase_pawn_movement_layout.h"

extern "C" double __cdecl fabs(double);
#pragma intrinsic(fabs)

// guess: the comparison takes its second vector by value. Retail adds the products of
// Right | Heading below in the order this gives.
inline UBOOL operator==(const FVector &A, const FVector B)
{
    return A.X == B.X && A.Y == B.Y && A.Z == B.Z;
}

// ASBasePawn::AnimateGrabbed: blends the steps of a pawn that is dragged along by the direction it
// is dragged in, in time with the pawn that holds it. The name is invented.
void ASBasePawn::AnimateGrabbed(FLOAT DeltaTime)
{
    Mesh->MeshGetInstance(this);
    USkeletalMeshInstance *Instance = Cast<USkeletalMeshInstance>(MeshInstance);
    if (!Instance)
        return;

    USkeletalMeshInstance *Leader;
    if (m_AttackedBy)
        Leader = Cast<USkeletalMeshInstance>(m_AttackedBy->MeshInstance);
    else
        Leader = Instance;
    FLOAT Frame = Leader->GetActiveFrame(5);

    if (ForwardAnim != Instance->GetActiveSequence(5)) {
        UnkFunc_109b04d0(1, 15, ZERO_ANIMATION_BLEND_TIME);
        Instance->SetAnimSequence(5, ForwardAnim);
        Instance->SetAnimSequence(6, ForwardAnim);
    }
    if (RightAnim != Instance->GetActiveSequence(8)) {
        Instance->SetAnimSequence(9, LeftAnim);
        Instance->SetAnimSequence(8, RightAnim);
    }

    FLOAT BlendStep = DeltaTime / BlendChangeTime;
    FVector Still(0.0f, 0.0f, 0.0f);
    if (!(Velocity == Still)
        && Instance->GetActiveSequence(0) != NAME_GrbdStAlBg0) {
        FVector Forward = Rotation.Vector();
        Forward.Z = 0.0f;
        Forward = Forward.SafeNormal();
        FVector Heading = Velocity.SafeNormal();
        FVector Right = Forward ^ GMath_UnitZ;
        Right = Right.SafeNormal();
        FLOAT Turn = Right | Heading;
        FLOAT ForwardSpeed = Forward | Velocity;
        FLOAT RightSpeed = Right | Velocity;
        FLOAT SideAlpha;
        if (fabs(RightSpeed) > 1.0)
            SideAlpha = 1.0f / ((FLOAT)fabs(ForwardSpeed / RightSpeed) + 1.0f);
        else
            SideAlpha = 0.0f;

        if (ForwardSpeed >= 0.0f) {
            Instance->UpdateBlendAlpha(5, 1.0f, BlendStep);
            Instance->UpdateBlendAlpha(6, 0.0f, BlendStep);
        } else {
            Instance->UpdateBlendAlpha(5, 0.0f, BlendStep);
            Instance->UpdateBlendAlpha(6, 1.0f, BlendStep);
        }
        if (Turn >= 0.0f) {
            Instance->UpdateBlendAlpha(9, SideAlpha, BlendStep);
            Instance->UpdateBlendAlpha(8, 0.0f, BlendStep);
            Instance->SetAnimRate(9, 1.0f);
            Instance->SetAnimRate(8, 1.0f);
        } else {
            Instance->UpdateBlendAlpha(2, 0.0f, BlendStep);
            Instance->UpdateBlendAlpha(8, SideAlpha, BlendStep);
            Instance->SetAnimRate(2, 1.0f);
            Instance->SetAnimRate(8, 1.0f);
        }
        Instance->SetAnimFrame(5, Frame, 0);
        Instance->SetAnimFrame(6, Frame, 0);
        Instance->SetAnimFrame(0, Leader->GetActiveFrame(0), 0);
    } else {
        Instance->UpdateBlendAlpha(1, 0.0f, BlendStep);
        Instance->UpdateBlendAlpha(2, 0.0f, BlendStep);
        Instance->UpdateBlendAlpha(3, 0.0f, BlendStep);
        Instance->UpdateBlendAlpha(5, 0.0f, BlendStep);
        Instance->UpdateBlendAlpha(6, 0.0f, BlendStep);
        Instance->UpdateBlendAlpha(9, 0.0f, BlendStep);
        Instance->UpdateBlendAlpha(8, 0.0f, BlendStep);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_AnimateGrabbed(ASBasePawn *Pawn, FLOAT DeltaTime)
{
    Pawn->AnimateGrabbed(DeltaTime);
}
