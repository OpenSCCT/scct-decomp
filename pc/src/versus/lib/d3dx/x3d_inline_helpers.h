#ifndef VERSUS_LIB_D3DX_X3D_INLINE_HELPERS_H
#define VERSUS_LIB_D3DX_X3D_INLINE_HELPERS_H

#include "math_types.h"

// Helpers of the D3DX 3DNow! math routines, under the names the DirectX 8.1 library d3dx8.lib gives
// them. The _inline ones do not reset the MMX state: a caller that is not in it yet brackets them
// with femms.
D3DXMATRIX *x3d_D3DXMatrixIdentity(D3DXMATRIX *out);
D3DXMATRIX *__stdcall x3d_D3DXMatrixInverse_inline(D3DXMATRIX *out, FLOAT *determinant,
    const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3TransformCoord_inline(D3DXVECTOR3 *out,
    const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall x3d_D3DXMatrixMultiply_inline(D3DXMATRIX *out, const D3DXMATRIX *left,
    const D3DXMATRIX *right);

#endif
