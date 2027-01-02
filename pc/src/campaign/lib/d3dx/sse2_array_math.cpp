// sse2_array_math.cpp -- D3DX 9: the array transforms for processors with SSE2

#include "simd_matrix_elements.h"

#define SIMD(name) sse2_##name
#define LONGEST_SINGLE 10

// VIEW: part of the exported math functions, to be joined with math_api.h
extern "C" {
D3DXVECTOR4 *__stdcall D3DXVec2Transform(D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR2 *__stdcall D3DXVec2TransformCoord(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR2 *__stdcall D3DXVec2TransformNormal(D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix);
}

D3DXVECTOR4 *__stdcall SIMD(D3DXVec3Transform)(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall SIMD(D3DXVec3TransformCoord)(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall SIMD(D3DXVec3TransformNormal)(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall SIMD(D3DXVec4Transform)(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix);

#include "simd_array_functions.h"
