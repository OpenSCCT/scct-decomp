// coords_operators_2.cpp -- FCoords::operator+
//
// FCoords::operator+(const FVector&): translate the origin, keep the axes.

#include "core_math.h"

// FCoords::operator+
__declspec(noinline) FCoords FCoords::operator+(const FVector &Point) const
{
    FCoords Result(*this);
    Result.Origin += Point;
    return Result;
}

// Scaffolding for the link, not part of the units.
void Driver_7c470(const FCoords *C, const FVector *P, FCoords *Out) { *Out = *C + *P; }
