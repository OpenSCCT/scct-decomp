// Work item 0154: Versus RVA 0x40910-0x40b91.
// Core math helpers for FRotator::operator+= and FVector transforms by FCoords.

#include "versus_core_math.h"

// RVA 0x40a30 and 0x40ab0 are UnMath.h's ASMTransformPoint and
// ASMTransformVector: their bodies are whole __asm blocks in the original
// (esi = vector, edx = coords, edi = result), so they are declared here and
// not reproduced in C.
void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

// RVA 0x40b20
FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

// RVA 0x40b60
FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// RVA 0x40910 is the out-of-line FRotator::operator+= (LTCG register call).
// Scaffolding for the link, not part of the unit.
#pragma inline_depth(0)
void Driver_40910(FRotator *A, const FRotator *B, FRotator *Out)
{
    *Out = (*A += *B);
}
