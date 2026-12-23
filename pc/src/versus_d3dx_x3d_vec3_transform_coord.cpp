// versus_d3dx_x3d_vec3_transform_coord.cpp -- D3DX point transform for processors with 3DNow!

#include "d3dx_math_cpu_implementations.h"
#include "versus_d3dx_x3d_inline_helpers.h"

// x3d_D3DXVec3TransformCoord
D3DXVECTOR3 *__stdcall x3d_D3DXVec3TransformCoord(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector,
    const D3DXMATRIX *matrix)
{
    return x3d_D3DXVec3TransformCoord_inline(out, vector, matrix);
}
