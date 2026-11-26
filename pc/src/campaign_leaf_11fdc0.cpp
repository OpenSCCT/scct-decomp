// campaign_leaf_11fdc0.cpp -- free function at VA 0x10a1fdc0: returns A plus Alpha times B less A
// (the linear interpolation of two vectors). The function and parameter names are invented.

#include "unreal_math.h"

// Unk_10a1fdc0
FVector Unk_10a1fdc0(const FVector& A, const FVector& B, FLOAT Alpha)
{
    FVector Result = A + ( B - A ) * Alpha;

    return Result;
}
