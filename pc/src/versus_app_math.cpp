// versus_app_math.cpp -- the engine's names for functions of the C math library
//
// With the parentheses around the whole result the compiler calls the library's acos and returns.
// Without them it jumps there.
#include "versus_build.h"
#include "unreal_types.h"

extern "C" double __cdecl acos(double Value);
extern "C" double __cdecl sin(double Value);
extern "C" double __cdecl sqrt(double Value);
#pragma intrinsic(acos, sin, sqrt)

// appSqrt
FLOAT appSqrt(FLOAT Value)
{
    return ((FLOAT)sqrt(Value));
}

// appAcos
FLOAT appAcos(FLOAT Value)
{
    return ((FLOAT)acos(Value));
}

// appSin
FLOAT appSin(FLOAT Value)
{
    return ((FLOAT)sin(Value));
}
