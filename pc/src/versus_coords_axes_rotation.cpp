// versus_coords_axes_rotation.cpp -- FCoords::OrthoRotation: the rotation a set of axes stands for

#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT Square(FLOAT F) { return F * F; }

// FCoords::OrthoRotation: the pitch and yaw of the X axis, then the roll left between the other two
// axes and those of the unit coordinates turned by that pitch and yaw.
__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)(appAtan2(XAxis.Z, appSqrt((Square(XAxis.X)) + Square(XAxis.Y)))
                     * (32768.f / PI)),
               (INT)(appAtan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    FCoords S = GMath.UnitCoords / R;
    R.Roll = (INT)(appAtan2(ZAxis | S.YAxis, YAxis | S.YAxis) * (32768.f / PI));
    return R;
}

// Scaffolding for the link, not part of the unit.
void Driver_OrthoRotation(FRotator *Out, const FCoords *C)
{
    Out[0] = C[0].OrthoRotation();
    Out[1] = C[1].OrthoRotation();
}
