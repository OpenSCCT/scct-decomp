// random_fractions.cpp -- the fraction of a number, and a random sequence that can be repeated
#include "../math/app_math.h"

extern INT GSRandSeed;                      // 0x11252924
extern FLOAT GSRandTemp;                    // 0x111c8c70: 1, the sign and the exponent of every random number

// appFractional (0x3cacc0): what a number lies above the largest whole number below it. The name is that of Versus.
FLOAT appFractional(FLOAT Value)
{
    return Value - appFloor(Value);
}

// appSRand (0x3cb040): the next number of the sequence, from 0 to 1. The name is that of Versus.
FLOAT appSRand()
{
    GSRandSeed = GSRandSeed * 196314165 + 907633515;
    FLOAT Result;
    *(INT *)&Result = (*(INT *)&GSRandTemp & 0xff800000) | (GSRandSeed & 0x007fffff);
    return appFractional(Result);
}
