/* versus_d3dx_quaternion_exp.cpp -- D3DX8 scalar quaternion exponential (d3dxmath.obj) */

#include <float.h>
#include <math.h>
#include "d3dx_math_types.h"

/* WithinEpsilon: the same file defines it, so the compiler knows which registers a call keeps. */
int WithinEpsilon(float a, float b)
{
    float difference = a - b;
    return -FLT_EPSILON <= difference && difference <= FLT_EPSILON;
}

/* The library's inline helper around the x87 instruction that yields sine and cosine at once. The
   compiler has no intrinsic for it. */
static __forceinline void SinCos(FLOAT angle, FLOAT *sine, FLOAT *cosine)
{
    __asm {
        mov eax, sine
        mov edx, cosine
        fld angle
        fsincos
        fstp dword ptr [edx]
        fstp dword ptr [eax]
    }
}

/* c_D3DXQuaternionExp */
D3DXQUATERNION *__stdcall c_D3DXQuaternionExp(D3DXQUATERNION *out, const D3DXQUATERNION *q)
{
    FLOAT theta = sqrtf(q->x * q->x + q->y * q->y + q->z * q->z);
    FLOAT sine;
    SinCos(theta, &sine, &out->w);

    if (WithinEpsilon(sine, 0.0f)) {
        if (out != q) {
            out->x = q->x;
            out->y = q->y;
            out->z = q->z;
        }
    } else {
        FLOAT scale = sine / theta;
        out->x = scale * q->x;
        out->y = scale * q->y;
        out->z = scale * q->z;
    }
    return out;
}
