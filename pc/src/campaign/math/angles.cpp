// angles.cpp -- angles in other units and from other values
#include "app_math.h"

// AngleOfCosine: the arc cosine of a value that rounding may have moved out of the range. The name is invented.
FLOAT AngleOfCosine(FLOAT Cosine)
{
    if (Cosine < -1.f)
        Cosine = -1.f;
    else if (!(Cosine < 1.f))
        return 0.f;
    return appAcos(Cosine);
}

// DegreesToRadians: an angle in the other unit. The name is invented.
FLOAT DegreesToRadians(FLOAT Degrees)
{
    return Degrees * 0.017453f;
}

// RadiansToDegrees: the way back. The name is invented.
FLOAT RadiansToDegrees(FLOAT Radians)
{
    return Radians * 57.29578f;
}
