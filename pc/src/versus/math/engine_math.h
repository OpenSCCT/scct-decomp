// engine_math.h -- vectors, rotators and coordinate frames, with the operators the actor code uses
//
// Takes the place of unreal_math.h: include it before any header that includes that one.
#ifndef UNREAL_MATH_H
#define UNREAL_MATH_H

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// Retail's own functions are at 0x40a30 and 0x40ab0, hand-written x87 blocks. No evidence is
// recorded for these two names: neither the executable nor the script packages have them.
void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

__forceinline FVector FVector::TransformPointBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformPoint(Coords, *this, Temp);
    return Temp;
}

__forceinline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

template<class T> inline T Min(const T A, const T B) { return A <= B ? A : B; }
template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}
template<class T> inline T Square(const T A) { return A * A; }
template<class T> void Exchange(T &A, T &B)
{
    const T Temp = A;
    A = B;
    B = Temp;
}

#endif
