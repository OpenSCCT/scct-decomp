// app_floor.h -- rounding down to a whole number
#ifndef VERSUS_MATH_APP_FLOOR_H
#define VERSUS_MATH_APP_FLOOR_H

#include "../../unreal_types.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);

inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

#endif // VERSUS_MATH_APP_FLOOR_H
