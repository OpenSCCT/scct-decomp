// net_receive_math.h -- vectors, rotators and coordinate systems of the network update code
//
// Takes the place of unreal_math.h: include it before any header that includes that one.
#ifndef UNREAL_MATH_H
#define UNREAL_MATH_H

#include "../build.h"
#include "../../unreal_types.h"
#include "core_math.h"

template<class T> inline void Exchange(T &A, T &B)
{
    T Temp = A;
    A = B;
    B = Temp;
}

#endif
