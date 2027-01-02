// ragdoll_release.cpp -- how an actor gets up again when its ragdoll ends

#include "ragdoll_actor_views.h"

#include "../actor/pawns.h"
#include "../level/check_result.h"

// TryStandingPlace: puts a pawn a little above a place when its cylinder fits there, standing or crouched, and lets it
// down to the floor. The name is invented.
UBOOL TryStandingPlace(APawn *Pawn, const FVector &Place, const FVector &Extent, const FVector &Lift, UBOOL bCrouch,
                       const FRotator &NewRotation)
{
    FCheckResult Hit(1.0f);
    if (Pawn->FastPointCheck(Place + Lift, Extent, Pawn->bIsPlayerPawn ? ETT_AsPlayer : ETT_AsNPC, 1)) {
        Pawn->GetLevel()->FarMoveActor(Pawn, Place + Lift, 0, 1, 0);
        Pawn->bIsCrouched = bCrouch;
        Pawn->bWantsToCrouch = bCrouch;
        Pawn->PrePivot.Z = bCrouch ? Pawn->StandHeight - Pawn->CrouchHeight : 0.0f;
        Pawn->SetCollisionSize(Pawn->CollisionRadius, bCrouch ? Pawn->CrouchHeight : Pawn->StandHeight, 0);
        Pawn->GetLevel()->MoveActor(Pawn, -Lift, NewRotation, Hit, 0, 0, 0, 0);
        return 1;
    }
    return 0;
}
