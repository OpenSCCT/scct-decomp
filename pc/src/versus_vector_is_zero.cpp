// versus_vector_is_zero.cpp -- FVector::IsZero
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

// FVector::IsZero
UBOOL FVector::IsZero() const
{
    return X == 0.0f && Y == 0.0f && Z == 0.0f;
}
