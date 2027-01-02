// x3d_fast_table.h -- the 3DNow! routines of D3DX, and the SSE routines for AMD processors, that its table names
#ifndef CAMPAIGN_LIB_D3DX_X3D_FAST_TABLE_H
#define CAMPAIGN_LIB_D3DX_X3D_FAST_TABLE_H

#include "fast_table.h"

// Most names are those of the same routines in Versus. The names with AMDSSE follow the table entries.
D3DXVECTOR4 *__stdcall x3d_D3DXVec2Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall x3d_D3DXVec3Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall x3d_D3DXVec4Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall x3d_D3DXMatrixMultiply(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXVECTOR2 *__stdcall x3d_D3DXVec2TransformNormal(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3TransformNormal(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector);
D3DXVECTOR4 *__stdcall x3d_D3DXVec4Normalize(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector);
D3DXVECTOR2 *__stdcall x3d_D3DXVec2TransformCoord(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
FLOAT __stdcall x3d_D3DXMatrixfDeterminant(const D3DXMATRIX *matrix);
D3DXPLANE *__stdcall x3d_D3DXPlaneFromPointNormal(
    D3DXPLANE *out, const D3DXVECTOR3 *point, const D3DXVECTOR3 *normal);
D3DXPLANE *__stdcall x3d_D3DXPlaneFromPoints(
    D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Project(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX *projection,
    const D3DXMATRIX *view, const D3DXMATRIX *world);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Unproject(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX *projection,
    const D3DXMATRIX *view, const D3DXMATRIX *world);
D3DXVECTOR4 *__stdcall x3d_D3DXVec4Cross(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c);
D3DXVECTOR2 *__stdcall x3d_D3DXVec2Hermite(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *t2, FLOAT t);
D3DXMATRIX *__stdcall x3d_D3DXMatrixInverse(D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionMultiply(
    D3DXQUATERNION *out, const D3DXQUATERNION *left, const D3DXQUATERNION *right);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionNormalize(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXPLANE *__stdcall x3d_D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane);
D3DXVECTOR3 *__stdcall x3d_D3DXPlaneIntersectLine(
    D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end);
void __stdcall x3d_D3DXQuaternionToAxisAngle(const D3DXQUATERNION *rotation, D3DXVECTOR3 *axis, FLOAT *angle);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationMatrix(D3DXQUATERNION *out, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXMATRIX *__stdcall x3d_D3DXMatrixTranslation(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
D3DXMATRIX *__stdcall x3d_D3DXMatrixShadow(D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane);
D3DXMATRIX *__stdcall x3d_D3DXMatrixReflect(D3DXMATRIX *out, const D3DXPLANE *plane);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationAxis(
    D3DXQUATERNION *out, const D3DXVECTOR3 *axis, FLOAT angle);
D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationX(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationY(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationZ(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall x3d_D3DXMatrixScaling(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
D3DXPLANE *__stdcall x3d_D3DXPlaneTransform(D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionSlerp(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionBaryCentric(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c, FLOAT f,
    FLOAT g);
D3DXMATRIX *__stdcall x3d_D3DXMatrixTranspose(D3DXMATRIX *out, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationQuaternion(D3DXMATRIX *out, const D3DXQUATERNION *rotation);
D3DXMATRIX *__stdcall x3d_D3DXMatrixTransformation(
    D3DXMATRIX *out, const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation);
D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationYawPitchRoll(D3DXMATRIX *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXMATRIX *__stdcall x3d_D3DXMatrixAffineTransformation(
    D3DXMATRIX *out, FLOAT scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation);
D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationAxis(D3DXMATRIX *out, const D3DXVECTOR3 *axis, FLOAT angle);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionSquad(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    const D3DXQUATERNION *d, FLOAT t);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionInverse(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXVECTOR4 *__stdcall x3d_D3DXVec4BaryCentric(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f, FLOAT g);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3BaryCentric(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f, FLOAT g);
D3DXVECTOR2 *__stdcall x3d_D3DXVec2BaryCentric(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f, FLOAT g);
D3DXVECTOR2 *__stdcall x3d_D3DXVec2Normalize(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector);
D3DXVECTOR4 *__stdcall x3d_D3DXVec4Hermite(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *t2, FLOAT t);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Hermite(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *t2, FLOAT t);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionLn(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionExp(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXVECTOR4 *__stdcall x3d_D3DXVec4CatmullRom(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *p3, FLOAT t);
D3DXVECTOR2 *__stdcall x3d_D3DXVec2CatmullRom(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *p3, FLOAT t);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3CatmullRom(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *p3, FLOAT t);
D3DXMATRIX *__stdcall x3d_D3DXMatrixMultiplyTranspose(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
void __stdcall x3d_D3DXQuaternionSquadSetup(
    D3DXQUATERNION *outA, D3DXQUATERNION *outB, D3DXQUATERNION *outC, const D3DXQUATERNION *q0,
    const D3DXQUATERNION *q1, const D3DXQUATERNION *q2, const D3DXQUATERNION *q3);
FLOAT *__stdcall AMDX3D_D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count);
D3DXFLOAT16 *__stdcall AMDX3D_D3DXFloat32To16Array(D3DXFLOAT16 *out, const FLOAT *in, UINT count);
D3DXVECTOR3 *__stdcall x3d_D3DXVec3Unproject_K7(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX *projection,
    const D3DXMATRIX *view, const D3DXMATRIX *world);
D3DXMATRIX *__stdcall x3d_D3DXMatrixInverse_K7(D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall x3d_D3DXMatrixRotationQuaternion_K7(D3DXMATRIX *out, const D3DXQUATERNION *rotation);
D3DXMATRIX *__stdcall x3d_D3DXMatrixTransformation_K7(
    D3DXMATRIX *out, const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation);
D3DXQUATERNION *__stdcall x3d_D3DXQuaternionRotationMatrix_K7(D3DXQUATERNION *out, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall AMDSSE_D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR3 *__stdcall AMDSSE_D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR3 *__stdcall AMDSSE_D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR4 *__stdcall AMDSSE_D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR2 *__stdcall AMDSSE_D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR2 *__stdcall AMDSSE_D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXVECTOR4 *__stdcall AMDSSE_D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
D3DXPLANE *__stdcall AMDSSE_D3DXPlaneTransformArray(
    D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);

#endif
