// vector_array_destructor_users.cpp -- ordinary callers for the FVector array destructor
#include "../core/containers.h"

struct FVector;

// Scaffolding for the link, not part of the units.
void DestroyVectorArrays(FArray *Array, TArray<FVector> *Vectors)
{
    Array->~FArray();
    Vectors->~TArray();
}
void (*GDestroyVectorArrays)(FArray *, TArray<FVector> *) = &DestroyVectorArrays;
