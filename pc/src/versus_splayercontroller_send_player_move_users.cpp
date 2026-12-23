// versus_splayercontroller_send_player_move_users.cpp -- an ordinary caller of FVector::operator*
//
// Compiled without /GL beside versus_splayercontroller_send_player_move.cpp. The link then
// keeps a copy of the operator with its declared convention, as retail has at 0x40600.
// Never a unit.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_splayer_moves.h"

void ScaleElsewhere(FVector (FVector::*)(FLOAT) const);

void UseVectorScale(FVector *V, FLOAT Scale)
{
    V[0] = V[1] * Scale;
    ScaleElsewhere(&FVector::operator*);
}
