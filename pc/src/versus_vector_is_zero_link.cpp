// versus_vector_is_zero_link.cpp -- FVector::IsZero as link context, defined inside its class: its
// callers then expect it to use the scratch registers
#include "versus_build.h"
#include "unreal_types.h"

struct FVector {
    FLOAT X, Y, Z;

    __declspec(noinline) UBOOL IsZero() const { return X == 0.f && Y == 0.f && Z == 0.f; }
};

UBOOL KeepIsZero(FVector *V) { return V->IsZero(); }
