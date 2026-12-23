// coords_transform.h -- vectors and coordinate systems with their transforms expanded inline
//
// Retail emits ASMTransformPoint (0x40a30) and ASMTransformVector (0x40ab0) on their own and also
// expands them inside callers. Both are hand-written x87 blocks: every copy has this instruction
// order and loads its three pointers from stack slots.
#ifndef VERSUS_MATH_COORDS_TRANSFORM_H
#define VERSUS_MATH_COORDS_TRANSFORM_H

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

#include "asm_transform_vector.h"

__forceinline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

#endif
