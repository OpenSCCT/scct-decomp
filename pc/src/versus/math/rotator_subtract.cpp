// rotator_subtract.cpp -- the copy that the program keeps of FRotator::operator-, 0x408e0
//
// The body is the inline one of math/core_math.h.
#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

// Scaffolding for the link, not part of the units.
#pragma inline_depth(0)
void Driver_FRotator_Subtract(FRotator *A, FRotator *B, FRotator *Out)
{
    *Out = *A - *B;
}
#pragma inline_depth()
