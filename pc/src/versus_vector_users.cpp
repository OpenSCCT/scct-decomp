// versus_vector_users.cpp -- an ordinary caller of FVector, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold the two functions to
// the ordinary member convention when everything else is generated at link time.

#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

FLOAT GetDistance(const FVector &A, const FVector &B)
{
    return (A - B).Size();
}
