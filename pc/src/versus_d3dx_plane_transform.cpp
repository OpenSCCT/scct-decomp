/* versus_d3dx_plane_transform.cpp -- D3DX8 scalar plane transform (d3dxmath.obj) */

#include "d3dx_math_types.h"

/* c_D3DXPlaneTransform */
D3DXPLANE *__stdcall c_D3DXPlaneTransform(
    D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix)
{
    const FLOAT *coefficients = &plane->a;
    D3DXPLANE result;

    result.a = coefficients[0] * matrix->m[0][0] + coefficients[1] * matrix->m[1][0]
             + coefficients[2] * matrix->m[2][0] + coefficients[3] * matrix->m[3][0];
    result.b = coefficients[0] * matrix->m[0][1] + coefficients[1] * matrix->m[1][1]
             + coefficients[2] * matrix->m[2][1] + coefficients[3] * matrix->m[3][1];
    result.c = coefficients[0] * matrix->m[0][2] + coefficients[1] * matrix->m[1][2]
             + coefficients[2] * matrix->m[2][2] + coefficients[3] * matrix->m[3][2];
    result.d = coefficients[0] * matrix->m[0][3] + coefficients[1] * matrix->m[1][3]
             + coefficients[2] * matrix->m[2][3] + coefficients[3] * matrix->m[3][3];
    *out = result;
    return out;
}
