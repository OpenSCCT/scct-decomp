// versus_vector_is_zero.cpp -- the copy that the program keeps of FVector::IsZero, 0x407a0
//
// The body is the inline one of versus_core_math.h.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

// Scaffolding, not part of the unit: a caller that needs the copy.
#pragma inline_depth(0)
UBOOL Driver_IsZero(const FVector *V) { return V->IsZero(); }
#pragma inline_depth()
