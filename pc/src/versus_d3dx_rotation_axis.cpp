/* versus_d3dx_rotation_axis.cpp -- D3DX8 scalar rotation matrix about any axis (d3dxmath.obj) */

#include "versus_d3dx_sin_cos.h"

extern "C" D3DXVECTOR3 *__stdcall D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *v);

/* c_D3DXMatrixRotationAxis */
D3DXMATRIX *__stdcall c_D3DXMatrixRotationAxis(
    D3DXMATRIX *out, const D3DXVECTOR3 *axis, FLOAT angle)
{
    FLOAT sine, cosine;
    SinCos(angle, &sine, &cosine);
    FLOAT versine = 1.0f - cosine;

    D3DXVECTOR3 v = *axis;
    D3DXVec3Normalize(&v, &v);

    FLOAT xy = v.x * v.y * versine;
    FLOAT yz = v.y * v.z * versine;
    FLOAT xz = v.z * v.x * versine;

    out->m[0][0] = v.x * v.x * versine + cosine;
    out->m[0][1] = xy + v.z * sine;
    out->m[0][2] = xz - v.y * sine;
    out->m[0][3] = 0.0f;
    out->m[1][0] = xy - v.z * sine;
    out->m[1][1] = v.y * v.y * versine + cosine;
    out->m[1][2] = yz + v.x * sine;
    out->m[1][3] = 0.0f;
    out->m[2][0] = xz + v.y * sine;
    out->m[2][1] = yz - v.x * sine;
    out->m[2][2] = v.z * v.z * versine + cosine;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    return out;
}
