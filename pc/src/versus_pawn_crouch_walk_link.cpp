// versus_pawn_crouch_walk_link.cpp -- APawn::CanCrouchWalk, linked in as context for its callers
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#include "versus_actor_physics_layout.h"

// FAKEMATCH: the original is FVector::operator+ (0x405a0), which the link expands here while the
// callers of CanCrouchWalk call the ordinary copy. The helper and its name are invented.
inline FVector Offset(const FVector &A, const FVector &B)
{
    return FVector(A.X + B.X, A.Y + B.Y, A.Z + B.Z);
}

// 0x12cdd0
__declspec(noinline) UBOOL APawn::CanCrouchWalk(const FVector &StartLocation,
                                                const FVector &EndLocation)
{
    const FVector HeightOffset(0.f, 0.f, CrouchHeight - CollisionHeight);
    const FVector Start = Offset(StartLocation, HeightOffset);
    const FVector End = Offset(EndLocation, HeightOffset);
    if (!bCanCrouch)
        return 0;

    FCheckResult Hit(1.f);
    GetLevel()->SingleLineCheck(Hit, this, End, Start, 0x286, GMath_Zero);
    if (Hit.Actor)
        return 0;
    GetLevel()->SingleLineCheck(Hit, this, End, Start, 0x86,
                                FVector(CrouchRadius, CrouchRadius, CrouchHeight));
    if (Hit.Time == 1.f) {
        bWantsToCrouch = 1;
        bTryToUncrouch = 1;
        UncrouchTime = 0.5f;
        return 1;
    }
    return 0;
}
