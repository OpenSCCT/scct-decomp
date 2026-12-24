// coords_scale.cpp -- FCoords: a coordinate system scaled and sheared, and the way back
#include "core_math.h"

// FSheerSnap: holds a sheer rate at zero and at one half while it is near them. The name is that of the Versus function.
static __forceinline FLOAT FSheerSnap(FLOAT Value)
{
    if (Value < -0.65f) {
        return Value + 0.15f;
    }
    if (Value > 0.65f) {
        return Value - 0.15f;
    }
    if (Value < -0.55f) {
        return -0.5f;
    }
    if (Value > 0.55f) {
        return 0.5f;
    }
    if (Value < -0.05f) {
        return Value + 0.05f;
    }
    if (Value > 0.05f) {
        return Value - 0.05f;
    }
    return 0.0f;
}

// FCoords::operator/=: undoes operator*=: the scale first, then the sheer. The name follows the other operators.
FCoords &FCoords::operator/=(const FScale &Scale)
{
    XAxis /= Scale.Scale;
    YAxis /= Scale.Scale;
    ZAxis /= Scale.Scale;
    Origin *= Scale.Scale;

    FCoords Sheared = GMath.UnitCoords;
    FLOAT Sheer = FSheerSnap(Scale.SheerRate);
    switch (Scale.SheerAxis) {
    case SHEER_XY: Sheared.XAxis.Y = -Sheer; break;
    case SHEER_XZ: Sheared.XAxis.Z = -Sheer; break;
    case SHEER_YX: Sheared.YAxis.X = -Sheer; break;
    case SHEER_YZ: Sheared.YAxis.Z = -Sheer; break;
    case SHEER_ZX: Sheared.ZAxis.X = -Sheer; break;
    case SHEER_ZY: Sheared.ZAxis.Y = -Sheer; break;
    default: break;
    }
    *this *= Sheared;
    return *this;
}

// FCoords::operator*=: shears the axes, then scales them and divides the origin. The name is that of the Versus function.
FCoords &FCoords::operator*=(const FScale &Scale)
{
    FLOAT Sheer = FSheerSnap(Scale.SheerRate);
    FCoords Sheared = GMath.UnitCoords;
    switch (Scale.SheerAxis) {
    case SHEER_XY: Sheared.XAxis.Y = Sheer; break;
    case SHEER_XZ: Sheared.XAxis.Z = Sheer; break;
    case SHEER_YX: Sheared.YAxis.X = Sheer; break;
    case SHEER_YZ: Sheared.YAxis.Z = Sheer; break;
    case SHEER_ZX: Sheared.ZAxis.X = Sheer; break;
    case SHEER_ZY: Sheared.ZAxis.Y = Sheer; break;
    default: break;
    }
    *this *= Sheared;

    XAxis *= Scale.Scale;
    YAxis *= Scale.Scale;
    ZAxis *= Scale.Scale;
    Origin /= Scale.Scale;
    return *this;
}
