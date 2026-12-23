// versus_vector_size_link.cpp -- FVector::Size as link context, defined inside its class: its
// callers then expect it to use the scratch registers
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)

FLOAT KeepSize(FVector *V) { return V->Size(); }
