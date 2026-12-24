// app_math.h -- the engine's names for the rest of the C math library and for random numbers
//
// appSqrt, appSin and the like are in core_math.h. The names are those of the Versus executable's
// functions of the same content; appFrandRaw is invented.
#ifndef CAMPAIGN_MATH_APP_MATH_H
#define CAMPAIGN_MATH_APP_MATH_H

#include "../../unreal_types.h"

DOUBLE appFmod(DOUBLE Y, DOUBLE X);             // 0x3cab40
DOUBLE appAcos(DOUBLE Value);                   // 0x3cab70
DOUBLE appPow(DOUBLE A, DOUBLE B);              // 0x3cabd0
UBOOL appIsNan(DOUBLE Value);                   // 0x3cabe0
INT appRand();                                  // 0x3cac00
FLOAT appFrand();                               // 0x3cac40: 0..1, from the recorded sequence when there is one
FLOAT appFrandRaw();                            // 0x3cac70: 0..1, always from rand()
INT appFloor(FLOAT Value);                      // 0x3caca0
FLOAT appFractional(FLOAT Value);               // 0x3cacc0

template<class T> inline T Abs(const T A) { return A >= 0 ? A : -A; }

#endif // CAMPAIGN_MATH_APP_MATH_H
