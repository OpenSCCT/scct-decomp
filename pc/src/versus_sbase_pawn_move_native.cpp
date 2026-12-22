// versus_sbase_pawn_move_native.cpp -- the script native that moves an SBasePawn
#include "versus_sbase_pawn_moves.h"

// ASBasePawn::execMovePawn: script native that moves the pawn by a vector. When something stops
// the move more than 50 units short, the pawn is placed at the end of the move instead.
void ASBasePawn::execMovePawn(FFrame &Stack, void *const Result)
{
    FCheckResult Hit(1.f);
    P_GET_VECTOR(Delta);
    P_FINISH;

    FVector Destination = Location + Delta;
    XLevel->MoveActor(this, Delta, Rotation, Hit, 0, 0, 0, 0, 0);
    if (Hit.Time < 1.f && (Destination - Location).SizeSquared() > 2500.f)
        XLevel->FarMoveActor(this, Destination, 0, 0, 0);
}
