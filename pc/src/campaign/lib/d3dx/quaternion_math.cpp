// quaternion_math.cpp -- D3DX: quaternions from angles and from a matrix

#include <math.h>
#include "math_api.h"
#include "sin_cos.h"

// c_D3DXQuaternionRotationMatrix: the rotation of a matrix (scalar path; the name is that of the same D3DX function in Versus)
D3DXQUATERNION *__stdcall c_D3DXQuaternionRotationMatrix(
    D3DXQUATERNION *out, const D3DXMATRIX *m)
{
    FLOAT trace = m->m[0][0] + m->m[1][1] + m->m[2][2];
    if (trace > 0.0f) {
        FLOAT root = 0.5f * static_cast<FLOAT>(sqrt(trace + 1.0f));
        out->w = root;
        FLOAT scale = 0.25f / root;
        out->x = (m->m[1][2] - m->m[2][1]) * scale;
        out->y = (m->m[2][0] - m->m[0][2]) * scale;
        out->z = (m->m[0][1] - m->m[1][0]) * scale;
    } else {
        int next[3] = { 1, 2, 0 };
        FLOAT diag[3] = {
            m->m[0][0] - m->m[1][1] - m->m[2][2],
            m->m[1][1] - m->m[0][0] - m->m[2][2],
            m->m[2][2] - (m->m[0][0] + m->m[1][1])
        };
        int i = (diag[0] >= diag[1]) ? 0 : 1;
        i = diag[i] >= diag[2] ? i : 2;
        int j = next[i], k = next[j];
        FLOAT root = 0.5f * static_cast<FLOAT>(sqrt(diag[i] + 1.0f));
        FLOAT *values = *out;
        values[i] = root;
        FLOAT scale = 0.25f / root;
        values[j] = (m->m[i][j] + m->m[j][i]) * scale;
        values[k] = (m->m[i][k] + m->m[k][i]) * scale;
        out->w = (m->m[j][k] - m->m[k][j]) * scale;
    }
    return out;
}

// c_D3DXQuaternionRotationAxis: a rotation about an axis (scalar path; the name is that of the same D3DX function in Versus)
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

// c_D3DXQuaternionRotationYawPitchRoll: a rotation from three angles (scalar path; the name is that of the same D3DX function in Versus)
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
