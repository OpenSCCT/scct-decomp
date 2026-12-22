// versus_coords_divided_link.cpp -- the body of FCoords::operator/ for the link
//
// Link context, not a unit: versus_coords_rotate_users.cpp holds it to its ordinary convention.
#include "versus_sbase_pawn_moves.h"

// FCoords::operator/ (recorded elsewhere): the link sees that it keeps no address of its result, so
// what its callers compute from the result outlives their next calls.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    return FCoords(*this) /= R;
}

