// versus_sbase_pawn_users.cpp -- an ordinary caller of two pawn functions, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold the functions to the
// ordinary member convention when everything else is generated at link time.
#include "versus_sbase_ledge_types.h"

UBOOL UsePawn(ASBasePawn *Pawn, FGeometricElement *Ledge, FVector *V)
{
    return Pawn->CheckIfCanStartSHL(V[0], V[1], V[2], V[3], 0)
        || Pawn->FindHoistClimbType(Ledge, V[0], V[1], 0, 0);
}
