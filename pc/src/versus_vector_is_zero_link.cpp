// versus_vector_is_zero_link.cpp -- FVector::IsZero as link context, defined inside its class: its
// callers then expect it to use the scratch registers
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

UBOOL KeepIsZero(FVector *V) { return V->IsZero(); }
