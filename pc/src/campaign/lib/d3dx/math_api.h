// math_api.h -- the public math functions of D3DX that its other functions call
#ifndef CAMPAIGN_LIB_D3DX_MATH_API_H
#define CAMPAIGN_LIB_D3DX_MATH_API_H

#include "math_types.h"

extern "C" {
D3DXMATRIX *__stdcall D3DXMatrixMultiply(D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXMATRIX *__stdcall D3DXMatrixTranspose(D3DXMATRIX *out, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall D3DXMatrixInverse(D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall D3DXMatrixRotationQuaternion(D3DXMATRIX *out, const D3DXQUATERNION *q);
D3DXQUATERNION *__stdcall D3DXQuaternionRotationYawPitchRoll(D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXQUATERNION *__stdcall D3DXQuaternionSlerp(D3DXQUATERNION *out, const D3DXQUATERNION *start,
                                               const D3DXQUATERNION *end, FLOAT t);
D3DXVECTOR3 *__stdcall D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector);
D3DXVECTOR3 *__stdcall D3DXVec3TransformCoord(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector,
                                               const D3DXMATRIX *matrix);
D3DXPLANE *__stdcall D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane);
}

// Whether two numbers are equal but for rounding. The name is invented.
int WithinEpsilon(float a, float b);

#endif // CAMPAIGN_LIB_D3DX_MATH_API_H
