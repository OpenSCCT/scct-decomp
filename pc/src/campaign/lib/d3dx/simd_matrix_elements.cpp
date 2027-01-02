// simd_matrix_elements.cpp -- D3DX: how the SSE array routines spread a matrix

#include "simd_matrix_elements.h"

// MatrixElements: reads the matrix down its columns. The name is invented.
MatrixElements::MatrixElements(const D3DXMATRIX &matrix)
{
    _11 = _mm_set_ps1(matrix.m[0][0]);
    _21 = _mm_set_ps1(matrix.m[1][0]);
    _31 = _mm_set_ps1(matrix.m[2][0]);
    _41 = _mm_set_ps1(matrix.m[3][0]);
    _12 = _mm_set_ps1(matrix.m[0][1]);
    _22 = _mm_set_ps1(matrix.m[1][1]);
    _32 = _mm_set_ps1(matrix.m[2][1]);
    _42 = _mm_set_ps1(matrix.m[3][1]);
    _13 = _mm_set_ps1(matrix.m[0][2]);
    _23 = _mm_set_ps1(matrix.m[1][2]);
    _33 = _mm_set_ps1(matrix.m[2][2]);
    _43 = _mm_set_ps1(matrix.m[3][2]);
    _14 = _mm_set_ps1(matrix.m[0][3]);
    _24 = _mm_set_ps1(matrix.m[1][3]);
    _34 = _mm_set_ps1(matrix.m[2][3]);
    _44 = _mm_set_ps1(matrix.m[3][3]);
}
