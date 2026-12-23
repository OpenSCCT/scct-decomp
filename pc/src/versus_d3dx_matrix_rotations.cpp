/* versus_d3dx_matrix_rotations.cpp -- D3DX8 scalar rotations about an axis (d3dxmath.obj) */

#include "versus_d3dx_sin_cos.h"

/* c_D3DXMatrixRotationX */
D3DXMATRIX *__stdcall c_D3DXMatrixRotationX(D3DXMATRIX *out, FLOAT angle)
{
    FLOAT sine, cosine;
    SinCos(angle, &sine, &cosine);

    out->m[0][0] = 1.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = cosine;
    out->m[1][2] = sine;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = -sine;
    out->m[2][2] = cosine;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    return out;
}

/* c_D3DXMatrixRotationY */
D3DXMATRIX *__stdcall c_D3DXMatrixRotationY(D3DXMATRIX *out, FLOAT angle)
{
    FLOAT sine, cosine;
    SinCos(angle, &sine, &cosine);

    out->m[0][0] = cosine;
    out->m[0][1] = 0.0f;
    out->m[0][2] = -sine;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 1.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = sine;
    out->m[2][1] = 0.0f;
    out->m[2][2] = cosine;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    return out;
}

/* c_D3DXMatrixRotationZ */
D3DXMATRIX *__stdcall c_D3DXMatrixRotationZ(D3DXMATRIX *out, FLOAT angle)
{
    FLOAT sine, cosine;
    SinCos(angle, &sine, &cosine);

    out->m[0][0] = cosine;
    out->m[0][1] = sine;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = -sine;
    out->m[1][1] = cosine;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f;
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = 0.0f;
    out->m[3][3] = 1.0f;
    return out;
}
