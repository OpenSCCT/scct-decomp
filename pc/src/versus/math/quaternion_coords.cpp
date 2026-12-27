// quaternion_coords.cpp -- between a rotation as a quaternion and as three axes
#include "core_math.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FLOAT appInvSqrt(FLOAT F)
{
    FLOAT R = 1.0f;
    R /= appSqrt(F);
    return R;
}

FQuat::FQuat(const FCoords &C)
{
    FQuat &CQ = *this;
    FLOAT Trace = C.XAxis.X + C.YAxis.Y + C.ZAxis.Z + 1.0f;
    if (Trace > 0.0f)
    {
        FLOAT S = appInvSqrt(Trace) * 0.5f;
        CQ.W = 0.25f / S;
        CQ.X = (C.ZAxis.Y - C.YAxis.Z) * S;
        CQ.Y = (C.XAxis.Z - C.ZAxis.X) * S;
        CQ.Z = (C.YAxis.X - C.XAxis.Y) * S;
    }
    else if (C.XAxis.X > C.YAxis.Y && C.XAxis.X > C.ZAxis.Z)
    {
        FLOAT S = appInvSqrt(C.XAxis.X + 1.0f - C.YAxis.Y - C.ZAxis.Z) * 0.5f;
        CQ.X = 0.5f * S;
        CQ.Y = (C.YAxis.X + C.XAxis.Y) * S;
        CQ.Z = (C.ZAxis.X + C.XAxis.Z) * S;
        CQ.W = (C.ZAxis.Y + C.YAxis.Z) * S;
    }
    else if (C.YAxis.Y > C.ZAxis.Z)
    {
        FLOAT S = appInvSqrt(C.YAxis.Y + 1.0f - C.XAxis.X - C.ZAxis.Z) * 0.5f;
        CQ.X = (C.YAxis.X + C.XAxis.Y) * S;
        CQ.Y = 0.5f * S;
        CQ.Z = (C.ZAxis.Y + C.YAxis.Z) * S;
        CQ.W = (C.ZAxis.X + C.XAxis.Z) * S;
    }
    else
    {
        FLOAT S = appInvSqrt(C.ZAxis.Z + 1.0f - C.XAxis.X - C.YAxis.Y) * 0.5f;
        CQ.X = (C.ZAxis.X + C.XAxis.Z) * S;
        CQ.Y = (C.ZAxis.Y + C.YAxis.Z) * S;
        CQ.Z = 0.5f * S;
        CQ.W = (C.YAxis.X + C.XAxis.Y) * S;
    }
}

FCoords::FCoords(const FQuat &CQ)
{
    FCoords &Coords = *this;
    FLOAT wx, wy, wz, xx, yy, yz, xy, xz, zz, x2, y2, z2;
    x2 = CQ.X + CQ.X; y2 = CQ.Y + CQ.Y; z2 = CQ.Z + CQ.Z;
    xx = CQ.X * x2;   xy = CQ.X * y2;   xz = CQ.X * z2;
    yy = CQ.Y * y2;   yz = CQ.Y * z2;   zz = CQ.Z * z2;
    wx = CQ.W * x2;   wy = CQ.W * y2;   wz = CQ.W * z2;
    Coords.Origin.X = 0.0f;
    Coords.Origin.Y = 0.0f;
    Coords.Origin.Z = 0.0f;
    Coords.XAxis.X = 1.0f - (yy + zz);
    Coords.XAxis.Y = xy - wz;
    Coords.XAxis.Z = xz + wy;
    Coords.YAxis.X = xy + wz;
    Coords.YAxis.Y = 1.0f - (xx + zz);
    Coords.YAxis.Z = yz - wx;
    Coords.ZAxis.X = xz - wy;
    Coords.ZAxis.Y = yz + wx;
    Coords.ZAxis.Z = 1.0f - (xx + yy);
}

// Scaffolding for the link, not part of the units.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

void Driver_QuaternionCoords(FQuat *Quat, FCoords *Coords)
{
    new (Quat) FQuat(*Coords);
    new (Coords) FCoords(*Quat);
}
