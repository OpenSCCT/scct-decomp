// versus_rotator_subtract.cpp -- the copy that the program keeps of FRotator::operator-, 0x408e0
//
// The body is the inline one of versus_core_math.h.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

// Scaffolding, not part of the unit: a caller that needs the copy.
#pragma inline_depth(0)
void Driver_FRotator_Subtract(FRotator *A, FRotator *B, FRotator *Out)
{
    *Out = *A - *B;
}
#pragma inline_depth()
