// versus_primitive_line_check_link.cpp -- FVector::SafeNormal for the link of UPrimitive::LineCheck
#include "versus_core_math.h"


extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// 0x50d30
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
