// simd_fast_table.h -- the SSE routines of D3DX that its function tables name
#ifndef CAMPAIGN_LIB_D3DX_SIMD_FAST_TABLE_H
#define CAMPAIGN_LIB_D3DX_SIMD_FAST_TABLE_H

#include "fast_table.h"

// The names follow those of the table entries. Routines that stand in both tables carry the prefix sse.

D3DXVECTOR4 *__stdcall sse_D3DXVec4Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall sse_D3DXVec2Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall sse_D3DXVec3Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall sse_D3DXMatrixMultiply(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXMATRIX *__stdcall sse_D3DXMatrixMultiplyTranspose(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXVECTOR2 *__stdcall sse_D3DXVec2TransformNormal(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall sse_D3DXVec3TransformNormal(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR2 *__stdcall sse_D3DXVec2TransformCoord(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall sse_D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall sse_D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector);
D3DXVECTOR4 *__stdcall sse_D3DXVec4Normalize(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector);
D3DXPLANE *__stdcall sse_D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane);
D3DXVECTOR4 *__stdcall sse_D3DXVec4Cross(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c);
D3DXQUATERNION *__stdcall sse_D3DXQuaternionNormalize(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXQUATERNION *__stdcall sse_D3DXQuaternionMultiply(
    D3DXQUATERNION *out, const D3DXQUATERNION *left, const D3DXQUATERNION *right);
D3DXQUATERNION *__stdcall sse_D3DXQuaternionRotationMatrix(D3DXQUATERNION *out, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall sse_D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXVECTOR3 *__stdcall sse_D3DXPlaneIntersectLine(
    D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end);
D3DXMATRIX *__stdcall sse_D3DXMatrixInverse(D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall sse_D3DXVec3Hermite(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *t2, FLOAT t);
D3DXVECTOR3 *__stdcall sse_D3DXVec3CatmullRom(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *p3, FLOAT t);
D3DXVECTOR3 *__stdcall sse_D3DXVec3BaryCentric(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f, FLOAT g);
D3DXVECTOR4 *__stdcall sse_D3DXVec4Hermite(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *t2, FLOAT t);
D3DXVECTOR4 *__stdcall sse_D3DXVec4CatmullRom(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *p3, FLOAT t);
D3DXVECTOR4 *__stdcall sse_D3DXVec4BaryCentric(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f, FLOAT g);
D3DXVECTOR2 *__stdcall sse_D3DXVec2Hermite(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *t2, FLOAT t);
D3DXVECTOR2 *__stdcall sse_D3DXVec2CatmullRom(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *p3, FLOAT t);
D3DXVECTOR2 *__stdcall sse_D3DXVec2BaryCentric(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f, FLOAT g);
FLOAT __stdcall sse_D3DXMatrixfDeterminant(const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall sse_D3DXMatrixShadow(D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane);
D3DXPLANE *__stdcall sse_D3DXPlaneFromPoints(
    D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c);
D3DXMATRIX *__stdcall sse_D3DXMatrixReflect(D3DXMATRIX *out, const D3DXPLANE *plane);
FLOAT *__stdcall sse_D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count);
void __stdcall sse_SkinVertices(
    const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const D3DXVECTOR3 *in, D3DXVECTOR3 *out,
    UINT count, UINT stride, const D3DXVECTOR3 **inNormals, D3DXVECTOR3 **outNormals,
    UINT normalCount, UINT headerSize, const FLOAT *weights, BOOL copyFirst);
D3DXVECTOR4 *__stdcall sse_D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR2 *__stdcall sse_D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR2 *__stdcall sse_D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR4 *__stdcall sse_D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR3 *__stdcall sse_D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR3 *__stdcall sse_D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR4 *__stdcall sse_D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXQUATERNION *__stdcall sse_D3DXQuaternionInverse(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);

D3DXVECTOR4 *__stdcall sse2_D3DXVec4Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall sse2_D3DXVec3Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall sse2_D3DXMatrixMultiply(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXMATRIX *__stdcall sse2_D3DXMatrixMultiplyTranspose(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXVECTOR3 *__stdcall sse2_D3DXVec3TransformNormal(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall sse2_D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall sse2_D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector);
D3DXPLANE *__stdcall sse2_D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane);
D3DXVECTOR4 *__stdcall sse2_D3DXVec4Cross(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c);
D3DXQUATERNION *__stdcall sse2_D3DXQuaternionRotationMatrix(D3DXQUATERNION *out, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall sse2_D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXMATRIX *__stdcall sse2_D3DXMatrixInverse(D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
FLOAT __stdcall sse2_D3DXMatrixfDeterminant(const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall sse2_D3DXMatrixShadow(
    D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane);
D3DXPLANE *__stdcall sse2_D3DXPlaneFromPoints(
    D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c);
D3DXMATRIX *__stdcall sse2_D3DXMatrixReflect(D3DXMATRIX *out, const D3DXPLANE *plane);
FLOAT *__stdcall sse2_D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count);
D3DXVECTOR4 *__stdcall sse2_D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR2 *__stdcall sse2_D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR2 *__stdcall sse2_D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR4 *__stdcall sse2_D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR3 *__stdcall sse2_D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR3 *__stdcall sse2_D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR4 *__stdcall sse2_D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);

#endif
