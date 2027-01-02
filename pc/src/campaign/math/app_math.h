// app_math.h -- the engine's names for the rest of the C math library and for random numbers
//
// appSqrt, appSin and the like are in core_math.h. The names are those of the Versus executable's
// functions of the same content; appFrandRaw is invented.
#ifndef CAMPAIGN_MATH_APP_MATH_H
#define CAMPAIGN_MATH_APP_MATH_H

#include "core_math.h"

DOUBLE appFmod(DOUBLE Y, DOUBLE X);             // 0x3cab40
DOUBLE appAcos(DOUBLE Value);                   // 0x3cab70
DOUBLE appPow(DOUBLE A, DOUBLE B);              // 0x3cabd0
UBOOL appIsNan(DOUBLE Value);                   // 0x3cabe0
INT appRand();                                  // 0x3cac00
FLOAT appFrand();                               // 0x3cac40: 0..1, from the recorded sequence when there is one
FLOAT appFrandRaw();                            // 0x3cac70: 0..1, always from rand()
INT appCeil(FLOAT Value);                       // 0x3caca0
FLOAT appFractional(FLOAT Value);               // 0x3cacc0
FLOAT DegreesToRadians(FLOAT Degrees);          // 0x3f8470; the name is invented
FLOAT RadiansToDegrees(FLOAT Radians);          // 0x3f8480; the name is invented
FLOAT AngleOfCosine(FLOAT Cosine);              // 0xd22c0: 0..PI, also for a value out of range; the name is invented

// appFloor: the largest whole number that is not above Value, as long as Value is no whole number itself. The original is
// written in assembly: the same three instructions stand at 18 places in 12 functions, while a cast calls _ftol2.
inline INT appFloor(FLOAT Value)
{
    static const FLOAT Half = 0.5f;
    INT Result;
    __asm {
        fld     Value
        fsub    Half
        fistp   Result
    }
    return Result;
}

#endif // CAMPAIGN_MATH_APP_MATH_H
