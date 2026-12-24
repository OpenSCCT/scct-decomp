// app_round.h -- the nearest whole number
#ifndef CAMPAIGN_MATH_APP_ROUND_H
#define CAMPAIGN_MATH_APP_ROUND_H

#include "../../unreal_types.h"

// appRound: the nearest whole number to Value. The original is written in assembly like appFloor (app_math.h): a cast
// calls _ftol2. The name comes from Versus.
inline INT appRound(FLOAT Value)
{
    INT Result;
    __asm {
        fld     Value
        fistp   Result
    }
    return Result;
}

#endif // CAMPAIGN_MATH_APP_ROUND_H
