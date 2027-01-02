// simd_matrix_elements.h -- a matrix with each element spread over a whole vector, for the SSE routines of D3DX
#ifndef CAMPAIGN_LIB_D3DX_SIMD_MATRIX_ELEMENTS_H
#define CAMPAIGN_LIB_D3DX_SIMD_MATRIX_ELEMENTS_H

#include <fvec.h>
#include "math_types.h"

// The sixteen elements of a matrix, each one four times. The name is invented.
struct MatrixElements {
    F32vec4 _11, _12, _13, _14;
    F32vec4 _21, _22, _23, _24;
    F32vec4 _31, _32, _33, _34;
    F32vec4 _41, _42, _43, _44;

    MatrixElements(const D3DXMATRIX &matrix);
};

#endif
