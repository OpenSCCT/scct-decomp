// array_transforms.cpp -- D3DX 9: many vectors by one matrix, in plain C++ (d3dxmath.obj)
//
// The names are those of the D3DX functions that these serve, with the
// c_ of the library's own scalar functions.

#include <float.h>
#include "../directx/d3d9_viewport.h"
#include "math_functions.h"
#include "math_api.h"

// WithinEpsilon: whether two numbers are equal but for rounding. The name is invented.
// The compiler has to see it here: it then knows which registers the call keeps.
int WithinEpsilon(float a, float b)
{
    float difference = a - b;
    return -FLT_EPSILON <= difference && difference <= FLT_EPSILON;
}

// c_D3DXVec3TransformArray: points by a matrix.
D3DXVECTOR4 *__stdcall c_D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXVECTOR4 *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXVECTOR4 result;

        result.x = in->x * matrix->m[0][0] + in->y * matrix->m[1][0] + in->z * matrix->m[2][0]
            + matrix->m[3][0];
        result.y = in->x * matrix->m[0][1] + in->y * matrix->m[1][1] + in->z * matrix->m[2][1]
            + matrix->m[3][1];
        result.z = in->x * matrix->m[0][2] + in->y * matrix->m[1][2] + in->z * matrix->m[2][2]
            + matrix->m[3][2];
        result.w = in->x * matrix->m[0][3] + in->y * matrix->m[1][3] + in->z * matrix->m[2][3]
            + matrix->m[3][3];
        *out = result;
        out = (D3DXVECTOR4 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR3 *)((const BYTE *)in + inStride);
    }
    return first;
}

// c_D3DXVec3TransformNormalArray: directions by a matrix.
D3DXVECTOR3 *__stdcall c_D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXVECTOR3 *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXVECTOR3 result;

        result.x = in->x * matrix->m[0][0] + in->y * matrix->m[1][0] + in->z * matrix->m[2][0];
        result.y = in->x * matrix->m[0][1] + in->y * matrix->m[1][1] + in->z * matrix->m[2][1];
        result.z = in->x * matrix->m[0][2] + in->y * matrix->m[1][2] + in->z * matrix->m[2][2];
        *out = result;
        out = (D3DXVECTOR3 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR3 *)((const BYTE *)in + inStride);
    }
    return first;
}

// c_D3DXVec4TransformArray: vectors by a matrix.
D3DXVECTOR4 *__stdcall c_D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXVECTOR4 *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXVECTOR4 result;

        result.x = in->x * matrix->m[0][0] + in->y * matrix->m[1][0] + in->z * matrix->m[2][0]
            + in->w * matrix->m[3][0];
        result.y = in->x * matrix->m[0][1] + in->y * matrix->m[1][1] + in->z * matrix->m[2][1]
            + in->w * matrix->m[3][1];
        result.z = in->x * matrix->m[0][2] + in->y * matrix->m[1][2] + in->z * matrix->m[2][2]
            + in->w * matrix->m[3][2];
        result.w = in->x * matrix->m[0][3] + in->y * matrix->m[1][3] + in->z * matrix->m[2][3]
            + in->w * matrix->m[3][3];
        *out = result;
        out = (D3DXVECTOR4 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR4 *)((const BYTE *)in + inStride);
    }
    return first;
}

// c_D3DXPlaneTransformArray: planes by a matrix.
D3DXPLANE *__stdcall c_D3DXPlaneTransformArray(
    D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXPLANE *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXPLANE result;
        const D3DXPLANE *plane = in;

        result.a = plane->a * matrix->m[0][0] + plane->b * matrix->m[1][0]
            + plane->c * matrix->m[2][0] + plane->d * matrix->m[3][0];
        result.b = plane->a * matrix->m[0][1] + plane->b * matrix->m[1][1]
            + plane->c * matrix->m[2][1] + plane->d * matrix->m[3][1];
        result.c = plane->a * matrix->m[0][2] + plane->b * matrix->m[1][2]
            + plane->c * matrix->m[2][2] + plane->d * matrix->m[3][2];
        result.d = plane->a * matrix->m[0][3] + plane->b * matrix->m[1][3]
            + plane->c * matrix->m[2][3] + plane->d * matrix->m[3][3];
        *out = result;
        out = (D3DXPLANE *)((BYTE *)out + outStride);
        in = (const D3DXPLANE *)((const BYTE *)in + inStride);
    }
    return first;
}

// c_D3DXVec2TransformArray: points by a matrix.
D3DXVECTOR4 *__stdcall c_D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXVECTOR4 *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXVECTOR4 result;

        result.x = in->x * matrix->m[0][0] + in->y * matrix->m[1][0] + matrix->m[3][0];
        result.y = in->x * matrix->m[0][1] + in->y * matrix->m[1][1] + matrix->m[3][1];
        result.z = in->x * matrix->m[0][2] + in->y * matrix->m[1][2] + matrix->m[3][2];
        result.w = in->x * matrix->m[0][3] + in->y * matrix->m[1][3] + matrix->m[3][3];
        *out = result;
        out = (D3DXVECTOR4 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR2 *)((const BYTE *)in + inStride);
    }
    return first;
}

// c_D3DXVec2TransformCoordArray: points by a matrix, divided by w.
D3DXVECTOR2 *__stdcall c_D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXVECTOR2 *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXVECTOR4 result;

        result.x = in->x * matrix->m[0][0] + in->y * matrix->m[1][0] + matrix->m[3][0];
        result.y = in->x * matrix->m[0][1] + in->y * matrix->m[1][1] + matrix->m[3][1];
        FLOAT w = in->x * matrix->m[0][3] + in->y * matrix->m[1][3] + matrix->m[3][3];
        *out = *(const D3DXVECTOR2 *)&result;
        if (!WithinEpsilon(w, 1.0f)) {
            FLOAT scale = 1.0f / w;

            out->x *= scale;
            out->y *= scale;
        }
        in = (const D3DXVECTOR2 *)((const BYTE *)in + inStride);
        out = (D3DXVECTOR2 *)((BYTE *)out + outStride);
    }
    return first;
}

// c_D3DXVec2TransformNormalArray: directions by a matrix.
D3DXVECTOR2 *__stdcall c_D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXVECTOR2 *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXVECTOR2 result;

        result.x = in->x * matrix->m[0][0] + in->y * matrix->m[1][0];
        result.y = in->x * matrix->m[0][1] + in->y * matrix->m[1][1];
        *out = result;
        out = (D3DXVECTOR2 *)((BYTE *)out + outStride);
        in = (const D3DXVECTOR2 *)((const BYTE *)in + inStride);
    }
    return first;
}

// c_D3DXVec3TransformCoordArray: points by a matrix, divided by w.
D3DXVECTOR3 *__stdcall c_D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride,
    const D3DXMATRIX *matrix, UINT count)
{
    D3DXVECTOR3 *first = out;

    for (UINT i = 0; i < count; i++) {
        D3DXVECTOR3 result;

        result.x = in->x * matrix->m[0][0] + in->y * matrix->m[1][0] + in->z * matrix->m[2][0]
            + matrix->m[3][0];
        result.y = in->x * matrix->m[0][1] + in->y * matrix->m[1][1] + in->z * matrix->m[2][1]
            + matrix->m[3][1];
        result.z = in->x * matrix->m[0][2] + in->y * matrix->m[1][2] + in->z * matrix->m[2][2]
            + matrix->m[3][2];
        FLOAT w = in->x * matrix->m[0][3] + in->y * matrix->m[1][3] + in->z * matrix->m[2][3]
            + matrix->m[3][3];
        *out = result;
        if (!WithinEpsilon(w, 1.0f)) {
            FLOAT scale = 1.0f / w;

            out->x *= scale;
            out->y *= scale;
            out->z *= scale;
        }
        in = (const D3DXVECTOR3 *)((const BYTE *)in + inStride);
        out = (D3DXVECTOR3 *)((BYTE *)out + outStride);
    }
    return first;
}

