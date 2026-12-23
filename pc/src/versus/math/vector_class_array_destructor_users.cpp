// vector_class_array_destructor_users.cpp -- ordinary callers for the FVector (declared as a class)
// array destructor
//
// Compiled without link-time code generation, as other retail objects that destroy these arrays
// are, so both destructors keep their ordinary convention.
#include "../core/containers.h"

struct FVector;

// Scaffolding for the link, not part of any unit.
void DestroyVectorArrays(FArray *Array, TArray<FVector> *Vectors)
{
    Array->~FArray();
    Vectors->~TArray();
}
void (*GDestroyVectorArrays)(FArray *, TArray<FVector> *) = &DestroyVectorArrays;
