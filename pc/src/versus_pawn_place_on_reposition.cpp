// versus_pawn_place_on_reposition.cpp -- puts a pawn at the end of its reposition move

// FAKEMATCH: the original has one FVector. This source needs the compiler's own copy constructor.
#define PAWN_VECTOR_PLAIN_COPY
// FAKEMATCH: the original reads the const FVector &GMath_Zero. The pointer forces a second load.
#define PAWN_ZERO_THROUGH_POINTER
#include "versus_pawn_physics_layout.h"

// ASBasePawn::placeOnVandammePos. The name follows the member it moves the pawn to.
void ASBasePawn::placeOnVandammePos()
{
    if (bNoReposAtEnd) {
        bNoReposAtEnd = 0;
        return;
    }
    FVector Delta = vVandammePos - Location;
    if (bUseAdditionnalPhysicsForRepos)
        Delta.Z = 0.f;
    FVector Move = Delta;
    FCheckResult Hit(1.f);
    FRotator NewRotation = Rotation;
    NewRotation.Yaw = (INT)(appAtan2(vWallJumpDir.Y, vWallJumpDir.X)
                             * (65535.f / (2.f * 3.1415927f)));
    NewRotation.Roll = 0;
    NewRotation.Pitch = 0;
    bCollideWorld = 0;
    XLevel->MoveActor(this, Move, NewRotation, Hit);
    bCollideWorld = 1;
    Acceleration = GMath_Zero;
    Velocity = GMath_Zero;
}

// Scaffolding for the link, not part of the unit. Another object holds the pointer's address.
void Escape(void *);

void Driver_PlaceOnVandammePos(ASBasePawn *Pawn)
{
    Escape(&GMath_ZeroPtr);
    Pawn->placeOnVandammePos();
}
