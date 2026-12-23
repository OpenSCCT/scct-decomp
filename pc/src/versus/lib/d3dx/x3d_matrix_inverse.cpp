// x3d_matrix_inverse.cpp -- D3DX 3DNow! matrix inverse

#include "math_cpu_implementations.h"
#include "x3d_inline_helpers.h"

// x3d_D3DXMatrixInverse
D3DXMATRIX *__stdcall x3d_D3DXMatrixInverse(D3DXMATRIX *out, FLOAT *determinant,
    const D3DXMATRIX *matrix)
{
    __asm femms
    x3d_D3DXMatrixInverse_inline(out, determinant, matrix);
    __asm femms
    return out;
}
