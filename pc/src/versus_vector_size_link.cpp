// versus_vector_size_link.cpp -- FVector::Size as link context, defined inside its class: its
// callers then expect it to use the scratch registers
#define VERSUS_VECTOR_SIZE_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(sqrt)

__declspec(noinline) inline FLOAT FVector::Size() const { return (FLOAT)sqrt(X * X + Y * Y + Z * Z); }

FLOAT KeepSize(FVector *V) { return V->Size(); }
