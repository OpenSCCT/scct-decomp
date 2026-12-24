// pawn_set_physics.cpp -- the change of movement mode of ASBasePawn

#include "pawn_action_layout.h"
#include "pawn_actions.h"

// ASBasePawn::setPhysics -- changes the movement mode and has the change sent with the next move.
void ASBasePawn::setPhysics(BYTE NewPhysics, AActor *NewFloor, const FVector &FloorNormal)
{
    if (Physics == NewPhysics) {
        if (Physics == PHYS_RootMotion)
            bActionsSendByServerMove = 1;
        return;
    }
    if (Physics == PHYS_Repositionnal && Role == ROLE_Authority)
        placeOnVandammePos();
    if (Physics != PHYS_Falling && NewPhysics == PHYS_Falling && Controller)
        ((ASPlayerController *)Controller)->fZMaxFalling = Location.Z;
    AActor::setPhysics(NewPhysics, NewFloor, FloorNormal);
    bActionsSendByServerMove = 1;
    bKeepLocalVandammePos = 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_SetPhysics(ASBasePawn *Pawn)
{
    Escape((void *)&GMath_Zero);
    Pawn->ASBasePawn::setPhysics(PHYS_None, 0, GMath_Zero);
}

// Never a unit of its own: game/pawn/pawn_place_on_reposition.cpp holds the unit.

// The link reads the functions below as context. Other sources record them.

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
