// versus_splayercontroller_client_move_users.cpp -- ordinary users of two FVector operators
//
// Compiled without /GL beside versus_splayercontroller_client_move.cpp. The link then keeps
// 0x40570 and 0x405a0 with their declared conventions, as retail has them. Never a unit.
#include "versus_client_move_layout.h"

void ScaleElsewhere(FVector (*)(FLOAT, const FVector &));
void AddElsewhere(FVector (FVector::*)(const FVector &) const);

void UseVectorOperators()
{
    ScaleElsewhere(&operator*);
    AddElsewhere(&FVector::operator+);
}
