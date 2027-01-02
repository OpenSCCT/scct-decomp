// amd_vectors.h -- D3DX: what the SSE array routine for AMD processors uses
#ifndef CAMPAIGN_LIB_D3DX_AMD_VECTORS_H
#define CAMPAIGN_LIB_D3DX_AMD_VECTORS_H

#include <xmmintrin.h>
#include "math_types.h"

inline __m128 operator*(const __m128 &a, const __m128 &b)
{
    return _mm_mul_ps(a, b);
}

inline __m128 operator+(const __m128 &a, const __m128 &b)
{
    return _mm_add_ps(a, b);
}

// AmdMatrixElements: each element of a matrix in all four places of a vector. The name is invented. The routines
// for other processors have a class of their own, MatrixElements.
struct AmdMatrixElements {
    __m128 _11, _12, _13, _14;
    __m128 _21, _22, _23, _24;
    __m128 _31, _32, _33, _34;
    __m128 _41, _42, _43, _44;

    AmdMatrixElements(const D3DXMATRIX &matrix);
};

#endif
