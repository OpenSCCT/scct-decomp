// matrix_rotations.cpp -- D3DX: rotations about one axis

#include "sin_cos.h"

// c_D3DXMatrixRotationX: a rotation about the x axis (scalar path; the name is that of the same D3DX function in Versus)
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

// c_D3DXMatrixRotationY: a rotation about the y axis (scalar path; the name is that of the same D3DX function in Versus)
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

// c_D3DXMatrixRotationZ: a rotation about the z axis (scalar path; the name is that of the same D3DX function in Versus)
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
