// versus_pawn_set_physics_link.cpp -- the function ASBasePawn::setPhysics calls, for its link
//
// Never a unit of its own: versus_pawn_place_on_reposition.cpp holds the unit.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_action_layout.h"
#include "versus_pawn_actions.h"

// ASBasePawn::placeOnVandammePos -- puts the pawn where its repositioning leads,
// facing the direction it asked for, and stops it.
void ASBasePawn::placeOnVandammePos()
{
    if (bNoReposAtEnd) {
        bNoReposAtEnd = 0;
        return;
    }
    FVector Way = vVandammePos - Location;
    if (bUseAdditionnalPhysicsForRepos)
        Way.Z = 0.f;
    FVector Delta;
    Delta = Way;
    FCheckResult Hit(1.f);
    FRotator NewRotation = Rotation;
    NewRotation.Yaw = (INT)(appAtan2(vWallJumpDir.Y, vWallJumpDir.X) * (65536.f / 6.283185307f));
    NewRotation.Roll = 0;
    NewRotation.Pitch = 0;
    bCollideWorld = 0;
    XLevel->MoveActor(this, Delta, NewRotation, Hit);
    bCollideWorld = 1;
    Acceleration = GMath_Zero;
    Velocity = GMath_Zero;
}
