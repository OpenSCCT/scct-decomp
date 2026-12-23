// quat_coords.h -- the coordinate system of a quaternion (0xc31a0)
//
// An inline function that the compiler left out of line: its callers take its register convention
// from the body, yet assume that it spares no scratch register. The body follows the recorded
// unit in mesh/skeletal_archives_quat_constructor.cpp.
#ifndef VERSUS_MATH_QUAT_COORDS_H
#define VERSUS_MATH_QUAT_COORDS_H

#include "../mesh/skeletal_pose_types.h"

inline FCoords::FCoords(const FQuat &Quat)
{
    FLOAT wx, wy, wz, xx, yy, yz, xy, xz, zz, x2, y2, z2;
    x2 = Quat.X + Quat.X; y2 = Quat.Y + Quat.Y; z2 = Quat.Z + Quat.Z;
    xx = Quat.X * x2; xy = Quat.X * y2; xz = Quat.X * z2;
    yy = Quat.Y * y2; yz = Quat.Y * z2; zz = Quat.Z * z2;
    wx = Quat.W * x2; wy = Quat.W * y2; wz = Quat.W * z2;
    Origin.X = 0.0f;
    Origin.Y = 0.0f;
    Origin.Z = 0.0f;
    XAxis.X = 1.0f - (yy + zz);
    XAxis.Y = xy - wz;
    XAxis.Z = xz + wy;
    YAxis.X = xy + wz;
    YAxis.Y = 1.0f - (xx + zz);
    YAxis.Z = yz - wx;
    ZAxis.X = xz - wy;
    ZAxis.Y = yz + wx;
    ZAxis.Z = 1.0f - (xx + yy);
}

#endif
