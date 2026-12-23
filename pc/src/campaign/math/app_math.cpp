// app_math.cpp -- functions at file offsets 0x3cab10 to 0x3cabc0.

#include "../../unreal_math.h"

// The other one-argument math wrappers of the core The compiler expands each C function as an x87
// intrinsic.

extern "C" double exp(double);
extern "C" double log(double);
extern "C" double sin(double);
extern "C" double cos(double);
extern "C" double asin(double);
extern "C" double tan(double);
extern "C" double atan(double);
#pragma intrinsic(exp, log, sin, cos, asin, tan, atan)

// appExp
DOUBLE appExp(DOUBLE Value)
{
    return exp(Value);
}

// appLoge
DOUBLE appLoge(DOUBLE Value)
{
    return log(Value);
}

// appSin
DOUBLE appSin(DOUBLE Value)
{
    return sin(Value);
}

// appCos
DOUBLE appCos(DOUBLE Value)
{
    return cos(Value);
}

// appAsin
DOUBLE appAsin(DOUBLE Value)
{
    return asin(Value);
}

// appTan
DOUBLE appTan(DOUBLE Value)
{
    return tan(Value);
}

// appAtan
DOUBLE appAtan(DOUBLE Value)
{
    return atan(Value);
}

// appSqrt and appAtan2 The compiler expands sqrt and atan2 as x87 intrinsics.

extern "C" double sqrt(double);
extern "C" double atan2(double, double);
#pragma intrinsic(sqrt, atan2)

// appSqrt
DOUBLE appSqrt(DOUBLE Value)
{
    return sqrt(Value);
}

// appAtan2
DOUBLE appAtan2(DOUBLE Y, DOUBLE X)
{
    return atan2(Y, X);
}
