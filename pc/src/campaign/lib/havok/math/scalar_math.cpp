// scalar_math.cpp -- random numbers and the arc tangent
//
// The names in this file are invented.
#include "../hk_math.h"

#define HK_PI 3.14159265f

extern unsigned int hkRandomSeed; // 0x111cf4a0

// hkRandom: a number from 0 up to 1.
hkReal hkRandom()
{
    hkRandomSeed = (hkRandomSeed * 1103515245 + 12345) & 0x7fffffff;
    return hkRandomSeed * (1.0f / 2147483648.0f);
}

// The angle of a slope up to 1.
static inline hkReal arcTangent(hkReal slope)
{
    hkReal square = slope * slope;
    return slope - square * 0.121079f - square * slope * 0.0935228169f;
}

// hkAtan2: the angle of a direction, close to the one of the C library.
hkReal hkAtan2(hkReal y, hkReal x)
{
    hkReal sizeY = hkMath::fabs(y);
    hkReal sizeX = hkMath::fabs(x);
    hkReal angle;
    if (sizeY <= sizeX) {
        angle = arcTangent(sizeY / (sizeX + 1.1920929e-7f));
    } else {
        angle = HK_PI / 2.0f - arcTangent(sizeX / (sizeY + 1.1920929e-7f));
    }
    if (x < 0.0f) {
        angle = HK_PI - angle;
    }
    if (y < 0.0f) {
        angle = -angle;
    }
    return angle;
}
