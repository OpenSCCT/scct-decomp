// campaign_leaf_071480.cpp -- free function at VA 0x10971480: returns whether each coordinate of A
// differs from that of B by less than Tolerance. The function and parameter names are invented.

#include "unreal_math.h"

// Abs: the magnitude of a float (name invented)
inline FLOAT Abs(FLOAT Value)
{
    return Value >= 0.0f ? Value : -Value;
}

// Unk_10971480
int Unk_10971480(const FVector& A, const FVector& B, FLOAT Tolerance)
{
    if ( Abs(A.X - B.X) >= Tolerance )
    {
        return 0;
    }
    if ( Abs(A.Y - B.Y) >= Tolerance )
    {
        return 0;
    }
    if ( Abs(A.Z - B.Z) >= Tolerance )
    {
        return 0;
    }
    return 1;
}
