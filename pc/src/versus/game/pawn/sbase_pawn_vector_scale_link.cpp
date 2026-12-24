// sbase_pawn_vector_scale_link.cpp -- the vector scaling ASBasePawn::FindHoistClimbType
// calls, linked in as context
#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#include "../../math/core_math.h"

#include "../objects/ledge_types.h"

// operator*
__declspec(noinline) inline FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

// Keeps the function in the object.
FVector (*GVectorScale)(FLOAT, const FVector &) = operator*;
