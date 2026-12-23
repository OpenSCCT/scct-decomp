// vector_size_users.cpp -- an ordinary caller of FVector::Size, compiled without /GL as
// link context
//
// Never a unit of its own.
#include "core_math.h"

FLOAT UseVectorSize(const FVector *Vector)
{
    return Vector->Size();
}
