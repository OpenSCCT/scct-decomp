// versus_uniaudio_start_math.h -- vectors and rotators of the function that starts a sound
//
// Takes the place of unreal_math.h: include it before any header that includes that one.
#ifndef UNREAL_MATH_H
#define UNREAL_MATH_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_math.h"

// X limited to the range Min..Max
template<class T> inline T Clamp(const T X, const T Min, const T Max)
{
    return X < Min ? Min : X < Max ? X : Max;
}

#endif
