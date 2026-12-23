// sbase_pawn_vector_add_link.cpp -- the vector addition ASBasePawn::GetHoistType calls,
// linked in as context
#define VERSUS_VECTOR_ADD_TO_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "../objects/ledge_types.h"

// FVector::operator+=
__declspec(noinline) FVector FVector::operator+=(const FVector &V)
{
    X += V.X;
    Y += V.Y;
    Z += V.Z;
    return *this;
}
