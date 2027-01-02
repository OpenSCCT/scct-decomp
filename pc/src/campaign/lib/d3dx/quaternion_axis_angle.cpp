// quaternion_axis_angle.cpp -- D3DX: the axis and the angle of a rotation (scalar path)

#include "math_types.h"

extern "C" double __cdecl acos(double x);
#pragma intrinsic(acos)

// c_D3DXQuaternionToAxisAngle: the axis and the angle of a rotation, where wanted (scalar path; the name follows
// the exported function that calls it through the table)
void __stdcall c_D3DXQuaternionToAxisAngle(const D3DXQUATERNION *rotation, D3DXVECTOR3 *axis, FLOAT *angle)
{
    if (axis) {
        axis->x = rotation->x;
        axis->y = rotation->y;
        axis->z = rotation->z;
    }
    if (angle)
        *angle = 2.0f * (FLOAT)acos(rotation->w);
}
