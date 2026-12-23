// versus_pawn_set_physics.cpp -- the change of movement mode of ASBasePawn
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_pawn_action_layout.h"
#include "versus_pawn_actions.h"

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
