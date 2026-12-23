// pawn_vector_normalize.h -- FVector::Normalize for the native pawn movement code
//
// The body is that of the recorded unit at 0x4f7a0. Retail calls it out of line from the pawn
// movement functions, whose loads around the calls show a function the compiler had the body of.
#ifndef VERSUS_GAME_PAWN_PAWN_VECTOR_NORMALIZE_H
#define VERSUS_GAME_PAWN_PAWN_VECTOR_NORMALIZE_H

#include "pawn_physics_layout.h"

__declspec(noinline) inline UBOOL FVector::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return 1;
    }
    return 0;
}

#endif // VERSUS_PAWN_VECTOR_NORMALIZE_H
