// versus_vector_is_zero_link.cpp -- FVector::IsZero as link context, defined inside its class: its
// callers then expect it to use the scratch registers
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

__declspec(noinline) inline UBOOL FVector::IsZero() const { return X == 0.f && Y == 0.f && Z == 0.f; }

UBOOL KeepIsZero(FVector *V) { return V->IsZero(); }
