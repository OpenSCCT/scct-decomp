// app_math.cpp -- the C library's math functions under the engine's names, each expanded in place as x87 code
#include "core_math.h"
#include <math.h>

#pragma intrinsic(atan, atan2, cos, exp, log, sin, sqrt, tan)

// appExp: e to the power of Value
DOUBLE appExp(DOUBLE Value)
{
    return exp(Value);
}

// appLoge: the natural logarithm
DOUBLE appLoge(DOUBLE Value)
{
    return log(Value);
}

// appSin: the sine of an angle in radians
DOUBLE appSin(DOUBLE Value)
{
    return sin(Value);
}

// appCos: the cosine of an angle in radians
DOUBLE appCos(DOUBLE Value)
{
    return cos(Value);
}

// appAsin: the angle with the sine Value
DOUBLE appAsin(DOUBLE Value)
{
    return asin(Value);
}

// appTan: the tangent of an angle in radians
DOUBLE appTan(DOUBLE Value)
{
    return tan(Value);
}

// appAtan: the angle with the tangent Value
DOUBLE appAtan(DOUBLE Value)
{
    return atan(Value);
}

// appAtan2: the angle of the direction (X, Y)
DOUBLE appAtan2(DOUBLE Y, DOUBLE X)
{
    return atan2(Y, X);
}

// appSqrt: the square root
DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}
