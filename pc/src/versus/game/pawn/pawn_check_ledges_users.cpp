// pawn_check_ledges_users.cpp -- an ordinary user of FVector * FLOAT, linked in as context
//
// Compiled without /GL, so the operator has a copy on the ordinary member convention, as retail's
// 0x40600 is. The link calls that copy where the check for ledges is nested deepest.
#include "pawn_walking_layout.h"

void UseVectorScale(FVector (FVector::*)(FLOAT) const);

void PassVectorScale()
{
    UseVectorScale(&FVector::operator*);
}
