// matrix_projections.cpp -- D3DX 9: cameras and projections (d3dxmath.obj)

#include "math_inline.h"
#include "sin_cos.h"

extern "C" {

// D3DXMatrixLookAtRH: the view from a point towards another, right-handed.
D3DXMATRIX *__stdcall D3DXMatrixLookAtRH(
    D3DXMATRIX *out, const D3DXVECTOR3 *eye, const D3DXVECTOR3 *at, const D3DXVECTOR3 *up)
{
    D3DXVECTOR3 x;
    D3DXVECTOR3 y;
    D3DXVECTOR3 z;

    D3DXVec3Subtract(&z, eye, at);
    D3DXVec3Normalize(&z, &z);
    D3DXVec3Cross(&x, up, &z);
    D3DXVec3Normalize(&x, &x);
    D3DXVec3Cross(&y, &z, &x);
    out->m[0][0] = x.x;
    out->m[1][0] = x.y;
    out->m[2][0] = x.z;
    out->m[3][0] = -D3DXVec3Dot(&x, eye);
    out->m[0][1] = y.x;
    out->m[1][1] = y.y;
    out->m[2][1] = y.z;
    out->m[3][1] = -D3DXVec3Dot(&y, eye);
    out->m[0][2] = z.x;
    out->m[1][2] = z.y;
    out->m[2][2] = z.z;
    out->m[3][2] = -D3DXVec3Dot(&z, eye);
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][3] = 1.0f;
    return out;
}

// D3DXMatrixLookAtLH: the view from a point towards another, left-handed.
D3DXMATRIX *__stdcall D3DXMatrixLookAtLH(
    D3DXMATRIX *out, const D3DXVECTOR3 *eye, const D3DXVECTOR3 *at, const D3DXVECTOR3 *up)
{
    D3DXVECTOR3 x;
    D3DXVECTOR3 y;
    D3DXVECTOR3 z;

    D3DXVec3Subtract(&z, at, eye);
    D3DXVec3Normalize(&z, &z);
    D3DXVec3Cross(&x, up, &z);
    D3DXVec3Normalize(&x, &x);
    D3DXVec3Cross(&y, &z, &x);
    out->m[0][0] = x.x;
    out->m[1][0] = x.y;
    out->m[2][0] = x.z;
    out->m[3][0] = -D3DXVec3Dot(&x, eye);
    out->m[0][1] = y.x;
    out->m[1][1] = y.y;
    out->m[2][1] = y.z;
    out->m[3][1] = -D3DXVec3Dot(&y, eye);
    out->m[0][2] = z.x;
    out->m[1][2] = z.y;
    out->m[2][2] = z.z;
    out->m[3][2] = -D3DXVec3Dot(&z, eye);
    out->m[0][3] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][3] = 0.0f;
    out->m[3][3] = 1.0f;
    return out;
}

// D3DXMatrixPerspectiveRH: a perspective view volume, right-handed.
D3DXMATRIX *__stdcall D3DXMatrixPerspectiveRH(
    D3DXMATRIX *out, FLOAT width, FLOAT height, FLOAT zNear, FLOAT zFar)
{
    out->m[0][0] = 2.0f * zNear / width;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 2.0f * zNear / height;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = zFar / (zNear - zFar);
    out->m[2][3] = -1.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = out->m[2][2] * zNear;
    out->m[3][3] = 0.0f;
    return out;
}

// D3DXMatrixPerspectiveLH: a perspective view volume, left-handed.
D3DXMATRIX *__stdcall D3DXMatrixPerspectiveLH(
    D3DXMATRIX *out, FLOAT width, FLOAT height, FLOAT zNear, FLOAT zFar)
{
    out->m[0][0] = 2.0f * zNear / width;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 2.0f * zNear / height;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = zFar / (zFar - zNear);
    out->m[2][3] = 1.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = -out->m[2][2] * zNear;
    out->m[3][3] = 0.0f;
    return out;
}

// D3DXMatrixPerspectiveFovRH: a perspective from an angle of view, right-handed.
D3DXMATRIX *__stdcall D3DXMatrixPerspectiveFovRH(
    D3DXMATRIX *out, FLOAT fieldOfView, FLOAT aspect, FLOAT zNear, FLOAT zFar)
{
    FLOAT sine;
    FLOAT cosine;

    SinCos(fieldOfView * 0.5f, &sine, &cosine);

    FLOAT yScale = cosine / sine;

    out->m[0][0] = yScale / aspect;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = yScale;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = zFar / (zNear - zFar);
    out->m[2][3] = -1.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = out->m[2][2] * zNear;
    out->m[3][3] = 0.0f;
    return out;
}

// D3DXMatrixPerspectiveFovLH: a perspective from an angle of view, left-handed.
D3DXMATRIX *__stdcall D3DXMatrixPerspectiveFovLH(
    D3DXMATRIX *out, FLOAT fieldOfView, FLOAT aspect, FLOAT zNear, FLOAT zFar)
{
    FLOAT sine;
    FLOAT cosine;

    SinCos(fieldOfView * 0.5f, &sine, &cosine);

    FLOAT yScale = cosine / sine;

    out->m[0][0] = yScale / aspect;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = yScale;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = zFar / (zFar - zNear);
    out->m[2][3] = 1.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = -out->m[2][2] * zNear;
    out->m[3][3] = 0.0f;
    return out;
}

// D3DXMatrixPerspectiveOffCenterRH: a perspective that need not be centred, right-handed.
D3DXMATRIX *__stdcall D3DXMatrixPerspectiveOffCenterRH(
    D3DXMATRIX *out, FLOAT left, FLOAT right, FLOAT bottom, FLOAT top, FLOAT zNear,
    FLOAT zFar)
{
    FLOAT xScale = 1.0f / (right - left);
    FLOAT yScale = 1.0f / (top - bottom);

    out->m[0][0] = xScale * zNear * 2.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = yScale * zNear * 2.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = (left + right) * xScale;
    out->m[2][1] = (bottom + top) * yScale;
    out->m[2][2] = zFar / (zNear - zFar);
    out->m[2][3] = -1.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = out->m[2][2] * zNear;
    out->m[3][3] = 0.0f;
    return out;
}

// D3DXMatrixPerspectiveOffCenterLH: a perspective that need not be centred, left-handed.
D3DXMATRIX *__stdcall D3DXMatrixPerspectiveOffCenterLH(
    D3DXMATRIX *out, FLOAT left, FLOAT right, FLOAT bottom, FLOAT top, FLOAT zNear,
    FLOAT zFar)
{
    FLOAT xScale = 1.0f / (right - left);
    FLOAT yScale = 1.0f / (top - bottom);

    out->m[0][0] = xScale * zNear * 2.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = yScale * zNear * 2.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = -(left + right) * xScale;
    out->m[2][1] = -(bottom + top) * yScale;
    out->m[2][2] = zFar / (zFar - zNear);
    out->m[2][3] = 1.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = -out->m[2][2] * zNear;
    out->m[3][3] = 0.0f;
    return out;
}

// D3DXMatrixOrthoRH: a parallel projection, right-handed.
D3DXMATRIX *__stdcall D3DXMatrixOrthoRH(
    D3DXMATRIX *out, FLOAT width, FLOAT height, FLOAT zNear, FLOAT zFar)
{
    out->m[0][0] = 2.0f / width;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 2.0f / height;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f / (zNear - zFar);
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = out->m[2][2] * zNear;
    out->m[3][3] = 1.0f;
    return out;
}

// D3DXMatrixOrthoLH: a parallel projection, left-handed.
D3DXMATRIX *__stdcall D3DXMatrixOrthoLH(
    D3DXMATRIX *out, FLOAT width, FLOAT height, FLOAT zNear, FLOAT zFar)
{
    out->m[0][0] = 2.0f / width;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = 2.0f / height;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f / (zFar - zNear);
    out->m[2][3] = 0.0f;
    out->m[3][0] = 0.0f;
    out->m[3][1] = 0.0f;
    out->m[3][2] = -out->m[2][2] * zNear;
    out->m[3][3] = 1.0f;
    return out;
}

// D3DXMatrixOrthoOffCenterRH: a parallel projection that need not be centred, right-handed.
D3DXMATRIX *__stdcall D3DXMatrixOrthoOffCenterRH(
    D3DXMATRIX *out, FLOAT left, FLOAT right, FLOAT bottom, FLOAT top, FLOAT zNear,
    FLOAT zFar)
{
    FLOAT xScale = 1.0f / (right - left);
    FLOAT yScale = 1.0f / (top - bottom);

    out->m[0][0] = xScale * 2.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = yScale * 2.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f / (zNear - zFar);
    out->m[2][3] = 0.0f;
    out->m[3][0] = -(left + right) * xScale;
    out->m[3][1] = -(bottom + top) * yScale;
    out->m[3][2] = out->m[2][2] * zNear;
    out->m[3][3] = 1.0f;
    return out;
}

// D3DXMatrixOrthoOffCenterLH: a parallel projection that need not be centred, left-handed.
D3DXMATRIX *__stdcall D3DXMatrixOrthoOffCenterLH(
    D3DXMATRIX *out, FLOAT left, FLOAT right, FLOAT bottom, FLOAT top, FLOAT zNear,
    FLOAT zFar)
{
    FLOAT xScale = 1.0f / (right - left);
    FLOAT yScale = 1.0f / (top - bottom);

    out->m[0][0] = xScale * 2.0f;
    out->m[0][1] = 0.0f;
    out->m[0][2] = 0.0f;
    out->m[0][3] = 0.0f;
    out->m[1][0] = 0.0f;
    out->m[1][1] = yScale * 2.0f;
    out->m[1][2] = 0.0f;
    out->m[1][3] = 0.0f;
    out->m[2][0] = 0.0f;
    out->m[2][1] = 0.0f;
    out->m[2][2] = 1.0f / (zFar - zNear);
    out->m[2][3] = 0.0f;
    out->m[3][0] = -(left + right) * xScale;
    out->m[3][1] = -(bottom + top) * yScale;
    out->m[3][2] = -out->m[2][2] * zNear;
    out->m[3][3] = 1.0f;
    return out;
}

} // extern "C"
