// versus_vector_size_users.cpp -- an ordinary caller of FVector::Size, compiled without /GL as
// link context
//
// Never a unit of its own. Retail calls the out-of-line copy (0x40750) from objects outside the
// link-time code generation too, so it keeps the ordinary convention.
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"


FLOAT UseVectorSize(const FVector *Vector)
{
    return Vector->Size();
}
