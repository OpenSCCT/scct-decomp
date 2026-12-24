// math_inline.h -- the small D3DX 9 math functions that the compiler may expand in place
#ifndef CAMPAIGN_LIB_D3DX_MATH_INLINE_H
#define CAMPAIGN_LIB_D3DX_MATH_INLINE_H

#include "math_functions.h"

__forceinline FLOAT __stdcall D3DXVec2LengthSq(const D3DXVECTOR2 *v)
{
    return v->x * v->x + v->y * v->y;
}

__forceinline FLOAT __stdcall D3DXVec3LengthSq(const D3DXVECTOR3 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z;
}

__forceinline FLOAT __stdcall D3DXVec3Dot(const D3DXVECTOR3 *a, const D3DXVECTOR3 *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z;
}

__forceinline D3DXVECTOR3 *__stdcall D3DXVec3Cross(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b)
{
    D3DXVECTOR3 cross;
    cross.x = a->y * b->z - a->z * b->y;
    cross.y = a->z * b->x - a->x * b->z;
    cross.z = a->x * b->y - a->y * b->x;
    *out = cross;
    return out;
}

__forceinline D3DXVECTOR3 *__stdcall D3DXVec3Add(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b)
{
    out->x = a->x + b->x;
    out->y = a->y + b->y;
    out->z = a->z + b->z;
    return out;
}

__forceinline D3DXVECTOR3 *__stdcall D3DXVec3Scale(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *v, FLOAT s)
{
    out->x = v->x * s;
    out->y = v->y * s;
    out->z = v->z * s;
    return out;
}

__forceinline D3DXVECTOR3 *__stdcall D3DXVec3Subtract(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b)
{
    out->x = a->x - b->x;
    out->y = a->y - b->y;
    out->z = a->z - b->z;
    return out;
}

__forceinline D3DXVECTOR3 *__stdcall D3DXVec3Lerp(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, FLOAT s)
{
    out->x = a->x + s * (b->x - a->x);
    out->y = a->y + s * (b->y - a->y);
    out->z = a->z + s * (b->z - a->z);
    return out;
}

__forceinline FLOAT __stdcall D3DXVec4LengthSq(const D3DXVECTOR4 *v)
{
    return v->x * v->x + v->y * v->y + v->z * v->z + v->w * v->w;
}

__forceinline D3DXMATRIX *__stdcall D3DXMatrixIdentity(D3DXMATRIX *out)
{
    out->m[0][1] = out->m[0][2] = out->m[0][3] =
    out->m[1][0] = out->m[1][2] = out->m[1][3] =
    out->m[2][0] = out->m[2][1] = out->m[2][3] =
    out->m[3][0] = out->m[3][1] = out->m[3][2] = 0.0f;
    out->m[0][0] = out->m[1][1] = out->m[2][2] = out->m[3][3] = 1.0f;
    return out;
}

__forceinline FLOAT __stdcall D3DXQuaternionLengthSq(const D3DXQUATERNION *q)
{
    return q->x * q->x + q->y * q->y + q->z * q->z + q->w * q->w;
}

__forceinline FLOAT __stdcall D3DXQuaternionDot(const D3DXQUATERNION *a, const D3DXQUATERNION *b)
{
    return a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w;
}

__forceinline D3DXQUATERNION *__stdcall D3DXQuaternionConjugate(
    D3DXQUATERNION *out, const D3DXQUATERNION *q)
{
    out->x = -q->x;
    out->y = -q->y;
    out->z = -q->z;
    out->w = q->w;
    return out;
}

__forceinline FLOAT __stdcall D3DXPlaneDot(const D3DXPLANE *plane, const D3DXVECTOR4 *v)
{
    return plane->a * v->x + plane->b * v->y + plane->c * v->z + plane->d * v->w;
}

__forceinline FLOAT __stdcall D3DXPlaneDotCoord(const D3DXPLANE *plane, const D3DXVECTOR3 *v)
{
    return plane->a * v->x + plane->b * v->y + plane->c * v->z + plane->d;
}

__forceinline FLOAT __stdcall D3DXPlaneDotNormal(const D3DXPLANE *plane, const D3DXVECTOR3 *v)
{
    return plane->a * v->x + plane->b * v->y + plane->c * v->z;
}

__forceinline D3DXQUATERNION D3DXQUATERNION::operator*(const D3DXQUATERNION &q) const
{
    D3DXQUATERNION product;
    D3DXQuaternionMultiply(&product, this, &q);
    return product;
}

#endif
