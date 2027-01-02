// simd_vectors.h -- what the SSE routines of D3DX share: the compiler's vector classes and how a row is loaded
#ifndef CAMPAIGN_LIB_D3DX_SIMD_VECTORS_H
#define CAMPAIGN_LIB_D3DX_SIMD_VECTORS_H

#include <fvec.h>
#include "math_types.h"

// The sine and cosine of one angle in the two low elements. Written in assembly, outside this library
// object; the name is invented.
extern "C" __m128 __stdcall SimdSineCosine(__m128 angle);

// The sines and the cosines of four angles. Written in assembly, outside this library object; the name is
// invented.
extern "C" void __stdcall SimdSinesCosines(const __m128 *angles, __m128 *sines, __m128 *cosines);

// The sines of four angles, and the angle of a point from its y and its x. Written in assembly, outside this
// library object; the names are invented.
extern "C" __m128 __stdcall SimdSines(__m128 angles);
extern "C" __m128 __stdcall SimdArcTangent(const __m128 *y, const __m128 *x);

// LoadHalves: two floats into the low half, two into the high half. The name is invented.
__forceinline __m128 LoadHalves(const __m64 *low, const __m64 *high)
{
    __m128 v;
    return _mm_loadh_pi(_mm_loadl_pi(v, low), high);
}

// Splat: one element in all four places. The name is invented.
#define Splat(v, i) _mm_shuffle_ps(v, v, _MM_SHUFFLE(i, i, i, i))

// Row, AlignedRow: one row of the matrix parameter, from any address or from an aligned one
#define Row(i) LoadHalves((const __m64 *)&matrix->m[i][0], (const __m64 *)&matrix->m[i][2])
#define AlignedRow(i) (*(const __m128 *)matrix->m[i])

// CONSTANT: one of the aligned tables of four as a vector
#define CONSTANT(table) (*(const __m128 *)table)

// IsAligned: whether the matrix may be read with aligned loads. The name is invented.
#define IsAligned(matrix) (((UINT)(matrix) & 15) == 0)

#endif
