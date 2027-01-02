// amd_vectors.cpp -- D3DX: how the SSE array routine for AMD processors spreads a matrix

#include "amd_vectors.h"

// AmdMatrixElements: reads the matrix along its rows. The name is invented.
AmdMatrixElements::AmdMatrixElements(const D3DXMATRIX &matrix)
{
    _11 = _mm_set_ps1(matrix.m[0][0]);
    _12 = _mm_set_ps1(matrix.m[0][1]);
    _13 = _mm_set_ps1(matrix.m[0][2]);
    _14 = _mm_set_ps1(matrix.m[0][3]);
    _21 = _mm_set_ps1(matrix.m[1][0]);
    _22 = _mm_set_ps1(matrix.m[1][1]);
    _23 = _mm_set_ps1(matrix.m[1][2]);
    _24 = _mm_set_ps1(matrix.m[1][3]);
    _31 = _mm_set_ps1(matrix.m[2][0]);
    _32 = _mm_set_ps1(matrix.m[2][1]);
    _33 = _mm_set_ps1(matrix.m[2][2]);
    _34 = _mm_set_ps1(matrix.m[2][3]);
    _41 = _mm_set_ps1(matrix.m[3][0]);
    _42 = _mm_set_ps1(matrix.m[3][1]);
    _43 = _mm_set_ps1(matrix.m[3][2]);
    _44 = _mm_set_ps1(matrix.m[3][3]);
}

// UseVectorOperators: scaffolding. It only makes the compiler write the two operators, which the array routine
// uses in the game.
__m128 UseVectorOperators(const __m128 &a, const __m128 &b, const __m128 &c)
{
    return a * b + c;
}
