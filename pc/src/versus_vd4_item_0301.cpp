// Work item 0301: Versus RVA 0x7c470.
// FCoords::operator+(const FVector&): translate the origin, keep the axes.
// Built with VC7.0 /GL and linked /LTCG: `this` in ECX, the point in EDX and
// the hidden return pointer in EAX.

#include "versus_core_math.h"

// RVA 0x7c470
__declspec(noinline) FCoords FCoords::operator+(const FVector &Point) const
{
    FCoords Result(*this);
    Result.Origin += Point;
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Driver_7c470(const FCoords *C, const FVector *P, FCoords *Out) { *Out = *C + *P; }
