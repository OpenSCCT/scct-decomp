/* versus_d3dx_quaternion_rotations.cpp -- D3DX8 scalar quaternions made from angles
   (d3dxmath.obj) */

#include "versus_d3dx_sin_cos.h"

extern "C" D3DXVECTOR3 *__stdcall D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *v);

/* c_D3DXQuaternionRotationAxis */
D3DXQUATERNION *__stdcall c_D3DXQuaternionRotationAxis(
    D3DXQUATERNION *out, const D3DXVECTOR3 *axis, FLOAT angle)
{
    D3DXVECTOR3 v;
    FLOAT sine;

    D3DXVec3Normalize(&v, axis);
    SinCos(0.5f * angle, &sine, &out->w);
    out->x = v.x * sine;
    out->y = v.y * sine;
    out->z = v.z * sine;
    return out;
}

/* c_D3DXQuaternionRotationYawPitchRoll */
D3DXQUATERNION *__stdcall c_D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    FLOAT sinYaw, cosYaw, sinPitch, cosPitch, sinRoll, cosRoll;

    SinCos(0.5f * roll, &sinRoll, &cosRoll);
    SinCos(0.5f * pitch, &sinPitch, &cosPitch);
    SinCos(0.5f * yaw, &sinYaw, &cosYaw);

    out->x = cosYaw * sinPitch * cosRoll + sinYaw * cosPitch * sinRoll;
    out->y = sinYaw * cosPitch * cosRoll - cosYaw * sinPitch * sinRoll;
    out->z = cosYaw * cosPitch * sinRoll - sinYaw * sinPitch * cosRoll;
    out->w = cosYaw * cosPitch * cosRoll + sinYaw * sinPitch * sinRoll;
    return out;
}
