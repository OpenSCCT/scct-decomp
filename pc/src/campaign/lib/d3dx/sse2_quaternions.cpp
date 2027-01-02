// sse2_quaternions.cpp -- D3DX 9: quaternion routines in the object for processors with SSE2

#include <math.h>
#include "simd_vectors.h"

#define SIMD(name) sse2_##name

#include "simd_quaternion_functions.h"

extern __declspec(selectany) __declspec(align(16)) const FLOAT SlerpOnes[4] = { 1.0f, 1.0f, 1.0f, 1.0f };

// Just below one: 1 - 2^-23
extern __declspec(selectany) __declspec(align(16)) const DWORD SlerpLimit[4] =
    { 0x3f7ffffe, 0x3f7ffffe, 0x3f7ffffe, 0x3f7ffffe };

extern __declspec(selectany) __declspec(align(16)) const DWORD SlerpSigns[4] =
    { 0x80000000, 0x80000000, 0x80000000, 0x80000000 };

// sse2_D3DXQuaternionSlerp: the rotation a part of the way between two others, along the shorter arc. Nothing
// refers to it: the name is that of the scalar function with the same calculation. Two rotations that are almost
// the same are mixed without the sines.
D3DXQUATERNION *__stdcall sse2_D3DXQuaternionSlerp(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t)
{
    __m128 cosine, sine, sign, angle, scale, weightA, weightB, x, y;

    cosine = _mm_set_ss(a->x * b->x + a->y * b->y + a->z * b->z + a->w * b->w);
    sign = _mm_cmplt_ss(cosine, _mm_setzero_ps());
    sign = _mm_and_ps(sign, CONSTANT(SlerpSigns));
    cosine = _mm_xor_ps(cosine, sign);
    weightB = _mm_set_ss(t);
    weightA = _mm_sub_ss(CONSTANT(SlerpOnes), weightB);
    if (_mm_comilt_ss(cosine, CONSTANT(SlerpLimit))) {
        sine = _mm_sqrt_ps(_mm_sub_ps(CONSTANT(SlerpOnes), Splat(_mm_mul_ss(cosine, cosine), 0)));
        angle = SimdArcTangent(&sine, &cosine);
        scale = _mm_rcp_ps(sine);
        scale = _mm_sub_ps(_mm_add_ps(scale, scale), _mm_mul_ps(_mm_mul_ps(scale, sine), scale));
        weightA = _mm_mul_ps(_mm_unpacklo_ps(weightA, weightB), Splat(angle, 0));
        weightA = _mm_mul_ps(SimdSines(weightA), scale);
        weightB = Splat(weightA, 1);
    }

    weightB = _mm_xor_ps(weightB, sign);
    y = _mm_loadh_pi(_mm_loadl_pi(y, (const __m64 *)&b->x), (const __m64 *)&b->z);
    x = _mm_loadh_pi(_mm_loadl_pi(x, (const __m64 *)&a->x), (const __m64 *)&a->z);
    y = _mm_mul_ps(y, Splat(weightB, 0));
    x = _mm_mul_ps(x, Splat(weightA, 0));
    _mm_storeu_ps(&out->x, _mm_add_ps(x, y));
    return out;
}
