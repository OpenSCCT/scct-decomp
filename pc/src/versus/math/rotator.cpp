// rotator.cpp -- FRotator: sums of angles; points and vectors in another coordinate system
//
// Core math helpers for FRotator::operator+= and FVector transforms by FCoords.

#include "../build.h"
#include "core_math.h"
#include "../../unreal_types.h"

// The body is the inline one of math/core_math.h.

// These are UnMath.h's ASMTransformPoint and ASMTransformVector: their bodies are whole __asm
// blocks in the original, so they are declared here and not reproduced in C.
void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

// FVector::TransformPointBy
FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

// FVector::TransformVectorBy
FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// Scaffolding for the link, not part of the units.
#pragma inline_depth(0)
void Driver_FRotator_Subtract(FRotator *A, FRotator *B, FRotator *Out)
{
    *Out = *A - *B;
}
#pragma inline_depth()

// This is the out-of-line FRotator::operator+=.
#pragma inline_depth(0)
void Driver_40910(FRotator *A, const FRotator *B, FRotator *Out)
{
    *Out = (*A += *B);
}
