// vector_is_zero_link.cpp -- FVector::IsZero as link context, defined inside its class: its
// callers then expect it to use the scratch registers
#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

UBOOL KeepIsZero(FVector *V) { return V->IsZero(); }
