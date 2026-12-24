// quaternion_exp.cpp -- D3DX: the exponential of a quaternion

#include <float.h>
#include <math.h>
#include "math_api.h"
#include "sin_cos.h"

// WithinEpsilon: whether two numbers are equal but for rounding. The name is invented.
// The compiler has to see it here: it then knows which registers the call keeps.
int WithinEpsilon(float a, float b)
{
    float difference = a - b;
    return -FLT_EPSILON <= difference && difference <= FLT_EPSILON;
}

// c_D3DXQuaternionExp: the exponential of a rotation (scalar path; the name is that of the same D3DX function in Versus)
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
