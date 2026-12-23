// vector_operators.cpp -- FVector::operator^, operator*, FVector::operator+ and more
//
// FVector operators (Unreal Engine 2 UnMath.h).

#define VERSUS_SCALE_VECTOR_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_CROSS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_DIVIDE_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_PLUS_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_SUBTRACT_CALLED   // retail calls the copy out of line
#define VERSUS_VECTOR_TIMES_CALLED   // retail calls the copy out of line
#include "core_math.h"

// operator^: cross product.
__declspec(noinline) FVector operator^(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}

// operator*
FVector operator*(FLOAT Scale, const FVector &V)
{
    return FVector(V.X * Scale, V.Y * Scale, V.Z * Scale);
}

// FVector::operator+
FVector FVector::operator+(const FVector &V) const
{
    return FVector(X + V.X, Y + V.Y, Z + V.Z);
}

// FVector::operator-
FVector FVector::operator-(const FVector &V) const
{
    return FVector(X - V.X, Y - V.Y, Z - V.Z);
}

// FVector::operator*
FVector FVector::operator*(FLOAT Scale) const
{
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FVector::operator/
__declspec(noinline) FVector FVector::operator/(FLOAT Scale) const
{
    FLOAT RScale = 1.f / Scale;
    return FVector(X * RScale, Y * RScale, Z * RScale);
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_40540(FVector *R, const FVector *A, const FVector *B) { *R = *A ^ *B; Escape(R); }
void Driver_40630(FVector *R, const FVector *A, FLOAT S) { *R = *A / S; Escape(R); }
