// coords_divided_link.cpp -- the body of FCoords::operator/ for the link
//
// Link context, not a unit: math/coords_rotate_users.cpp holds it to its ordinary convention.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "../game/pawn/sbase_pawn_moves.h"

// FCoords::operator/ (recorded elsewhere): the link sees that it keeps no address of its result, so
// what its callers compute from the result outlives their next calls.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    return FCoords(*this) /= R;
}

