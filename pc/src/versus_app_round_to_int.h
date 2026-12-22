// versus_app_round_to_int.h -- rounding to the nearest integer in the x87 rounding mode
//
// The compiler never emits frndint itself, so the original wrote these four instructions in
// assembly. The name is invented.
#ifndef VERSUS_APP_ROUND_TO_INT_H
#define VERSUS_APP_ROUND_TO_INT_H

inline void RoundToInt(INT *Result, FLOAT Value)
{
    __asm {
        fld Value
        mov edx, Result
        frndint
        fistp dword ptr [edx]
    }
}

#endif // VERSUS_APP_ROUND_TO_INT_H
