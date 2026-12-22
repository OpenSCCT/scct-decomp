// versus_sbase_vector_link.cpp -- Core vector operators that retail also holds out of line, linked
// in as context for the interactions with a teammate. Never a unit of its own.
#define VERSUS_VECTOR_CALLS
#define VERSUS_ROTATOR_VECTOR_CALLED
#include "versus_sbase_defense_layout.h"
#pragma intrinsic(sqrt)

// FVector::operator- (0x405d0)
inline FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

// FVector::Size (0x40750)
inline FLOAT FVector::Size() const
{
    return (FLOAT)sqrt(X * X + Y * Y + Z * Z);
}

// FVector::Normalize (0x4f7a0)
inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

// Their addresses are taken, as in the program, so that they keep the ordinary convention.
void Escape(void *);
void Driver_VectorOperators()
{
    FVector (FVector::*Minus)(const FVector &) const = &FVector::operator-;
    FLOAT (FVector::*Length)() const = &FVector::Size;
    UBOOL (FVector::*Unit)() = &FVector::Normalize;
    Escape(&Minus);
    Escape(&Length);
    Escape(&Unit);
}
