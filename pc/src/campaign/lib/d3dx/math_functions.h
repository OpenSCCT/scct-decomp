// math_functions.h -- the D3DX 9 math functions
#ifndef CAMPAIGN_LIB_D3DX_MATH_FUNCTIONS_H
#define CAMPAIGN_LIB_D3DX_MATH_FUNCTIONS_H

#include "fast_table.h"

// Functions that call the entry of the same name in g_D3DXFastTable. The names of the last two are
// invented.
extern "C" {
D3DXVECTOR4 *__stdcall D3DXVec2Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall D3DXVec3Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall D3DXVec4Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall D3DXMatrixMultiply(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXMATRIX *__stdcall D3DXMatrixMultiplyTranspose(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXVECTOR2 *__stdcall D3DXVec2TransformNormal(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall D3DXVec3TransformNormal(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector);
D3DXVECTOR4 *__stdcall D3DXVec4Normalize(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector);
D3DXVECTOR2 *__stdcall D3DXVec2TransformCoord(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
FLOAT __stdcall D3DXMatrixfDeterminant(const D3DXMATRIX *matrix);
D3DXPLANE *__stdcall D3DXPlaneFromPointNormal(
    D3DXPLANE *out, const D3DXVECTOR3 *point, const D3DXVECTOR3 *normal);
D3DXPLANE *__stdcall D3DXPlaneFromPoints(
    D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c);
D3DXVECTOR3 *__stdcall D3DXVec3Project(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world);
D3DXVECTOR3 *__stdcall D3DXVec3Unproject(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world);
D3DXVECTOR4 *__stdcall D3DXVec4Cross(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c);
D3DXVECTOR2 *__stdcall D3DXVec2Hermite(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *t2, FLOAT t);
D3DXMATRIX *__stdcall D3DXMatrixInverse(
    D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall D3DXQuaternionMultiply(
    D3DXQUATERNION *out, const D3DXQUATERNION *left, const D3DXQUATERNION *right);
D3DXQUATERNION *__stdcall D3DXQuaternionNormalize(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXPLANE *__stdcall D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane);
D3DXVECTOR3 *__stdcall D3DXPlaneIntersectLine(
    D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end);
void __stdcall D3DXQuaternionToAxisAngle(
    const D3DXQUATERNION *rotation, D3DXVECTOR3 *axis, FLOAT *angle);
D3DXQUATERNION *__stdcall D3DXQuaternionRotationMatrix(
    D3DXQUATERNION *out, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXMATRIX *__stdcall D3DXMatrixTranslation(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
D3DXMATRIX *__stdcall D3DXMatrixShadow(
    D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane);
D3DXMATRIX *__stdcall D3DXMatrixReflect(D3DXMATRIX *out, const D3DXPLANE *plane);
D3DXQUATERNION *__stdcall D3DXQuaternionRotationAxis(
    D3DXQUATERNION *out, const D3DXVECTOR3 *axis, FLOAT angle);
D3DXMATRIX *__stdcall D3DXMatrixRotationX(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall D3DXMatrixRotationY(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall D3DXMatrixRotationZ(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall D3DXMatrixScaling(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
D3DXPLANE *__stdcall D3DXPlaneTransform(
    D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall D3DXQuaternionSlerp(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t);
D3DXQUATERNION *__stdcall D3DXQuaternionBaryCentric(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    FLOAT f, FLOAT g);
D3DXMATRIX *__stdcall D3DXMatrixTranspose(D3DXMATRIX *out, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall D3DXMatrixRotationQuaternion(D3DXMATRIX *out, const D3DXQUATERNION *rotation);
D3DXMATRIX *__stdcall D3DXMatrixTransformation(
    D3DXMATRIX *out, const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation);
D3DXMATRIX *__stdcall D3DXMatrixRotationYawPitchRoll(
    D3DXMATRIX *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXMATRIX *__stdcall D3DXMatrixAffineTransformation(
    D3DXMATRIX *out, FLOAT scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION
    *rotation, const D3DXVECTOR3 *translation);
D3DXMATRIX *__stdcall D3DXMatrixRotationAxis(D3DXMATRIX *out, const D3DXVECTOR3 *axis, FLOAT angle);
D3DXQUATERNION *__stdcall D3DXQuaternionSquad(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    const D3DXQUATERNION *d, FLOAT t);
D3DXQUATERNION *__stdcall D3DXQuaternionInverse(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
void __stdcall D3DXQuaternionSquadSetup(
    D3DXQUATERNION *outA, D3DXQUATERNION *outB, D3DXQUATERNION *outC, const D3DXQUATERNION *q0,
    const D3DXQUATERNION *q1, const D3DXQUATERNION *q2, const D3DXQUATERNION *q3);
D3DXVECTOR2 *__stdcall D3DXVec2Normalize(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector);
D3DXVECTOR2 *__stdcall D3DXVec2CatmullRom(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *p3, FLOAT t);
D3DXVECTOR2 *__stdcall D3DXVec2BaryCentric(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f,
    FLOAT g);
D3DXVECTOR3 *__stdcall D3DXVec3Hermite(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *t2, FLOAT t);
D3DXVECTOR3 *__stdcall D3DXVec3CatmullRom(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *p3, FLOAT t);
D3DXVECTOR3 *__stdcall D3DXVec3BaryCentric(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f,
    FLOAT g);
D3DXVECTOR4 *__stdcall D3DXVec4Hermite(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *t2, FLOAT t);
D3DXVECTOR4 *__stdcall D3DXVec4CatmullRom(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *p3, FLOAT t);
D3DXVECTOR4 *__stdcall D3DXVec4BaryCentric(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f,
    FLOAT g);
D3DXQUATERNION *__stdcall D3DXQuaternionLn(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXQUATERNION *__stdcall D3DXQuaternionExp(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXFLOAT16 *__stdcall D3DXFloat32To16Array(D3DXFLOAT16 *out, const FLOAT *in, UINT count);
FLOAT *__stdcall D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count);
D3DXVECTOR4 *__stdcall D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR2 *__stdcall D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR2 *__stdcall D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR4 *__stdcall D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR3 *__stdcall D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR3 *__stdcall D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR4 *__stdcall D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR3 *__stdcall D3DXVec3ProjectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count);
D3DXVECTOR3 *__stdcall D3DXVec3UnprojectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count);
D3DXPLANE *__stdcall D3DXPlaneTransformArray(
    D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
void __stdcall D3DXSkinVertices(
    const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const BYTE *in, BYTE *out, UINT count,
    UINT stride, const BYTE **normalsIn, BYTE **normalsOut, UINT normalCount, UINT restOffset,
    const FLOAT *weights, BOOL restFirst);
void __stdcall D3DXTessellatePatch(
    const D3DXVECTOR3 *normals, const D3DXVECTOR2 *points, UINT count, FLOAT *out, const FLOAT *a,
    const FLOAT *b, const FLOAT *c, UINT size);
}

// The scalar routines behind them.
D3DXVECTOR4 *__stdcall c_D3DXVec2Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall c_D3DXVec3Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR4 *__stdcall c_D3DXVec4Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall c_D3DXMatrixMultiply(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXMATRIX *__stdcall c_D3DXMatrixMultiplyTranspose(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
D3DXVECTOR2 *__stdcall c_D3DXVec2TransformNormal(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall c_D3DXVec3TransformNormal(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall c_D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector);
D3DXVECTOR4 *__stdcall c_D3DXVec4Normalize(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector);
D3DXVECTOR2 *__stdcall c_D3DXVec2TransformCoord(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
D3DXVECTOR3 *__stdcall c_D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
FLOAT __stdcall c_D3DXMatrixfDeterminant(const D3DXMATRIX *matrix);
D3DXPLANE *__stdcall c_D3DXPlaneFromPointNormal(
    D3DXPLANE *out, const D3DXVECTOR3 *point, const D3DXVECTOR3 *normal);
D3DXPLANE *__stdcall c_D3DXPlaneFromPoints(
    D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c);
D3DXVECTOR3 *__stdcall c_D3DXVec3Project(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world);
D3DXVECTOR3 *__stdcall c_D3DXVec3Unproject(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world);
D3DXVECTOR4 *__stdcall c_D3DXVec4Cross(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c);
D3DXVECTOR2 *__stdcall c_D3DXVec2Hermite(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *t2, FLOAT t);
D3DXMATRIX *__stdcall c_D3DXMatrixInverse(
    D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall c_D3DXQuaternionMultiply(
    D3DXQUATERNION *out, const D3DXQUATERNION *left, const D3DXQUATERNION *right);
D3DXQUATERNION *__stdcall c_D3DXQuaternionNormalize(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXPLANE *__stdcall c_D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane);
D3DXVECTOR3 *__stdcall c_D3DXPlaneIntersectLine(
    D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end);
void __stdcall c_D3DXQuaternionToAxisAngle(
    const D3DXQUATERNION *rotation, D3DXVECTOR3 *axis, FLOAT *angle);
D3DXQUATERNION *__stdcall c_D3DXQuaternionRotationMatrix(
    D3DXQUATERNION *out, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall c_D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXMATRIX *__stdcall c_D3DXMatrixTranslation(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
D3DXMATRIX *__stdcall c_D3DXMatrixShadow(
    D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane);
D3DXMATRIX *__stdcall c_D3DXMatrixReflect(D3DXMATRIX *out, const D3DXPLANE *plane);
D3DXQUATERNION *__stdcall c_D3DXQuaternionRotationAxis(
    D3DXQUATERNION *out, const D3DXVECTOR3 *axis, FLOAT angle);
D3DXMATRIX *__stdcall c_D3DXMatrixRotationX(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall c_D3DXMatrixRotationY(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall c_D3DXMatrixRotationZ(D3DXMATRIX *out, FLOAT angle);
D3DXMATRIX *__stdcall c_D3DXMatrixScaling(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
D3DXPLANE *__stdcall c_D3DXPlaneTransform(
    D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix);
D3DXQUATERNION *__stdcall c_D3DXQuaternionSlerp(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t);
D3DXQUATERNION *__stdcall c_D3DXQuaternionBaryCentric(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    FLOAT f, FLOAT g);
D3DXMATRIX *__stdcall c_D3DXMatrixTranspose(D3DXMATRIX *out, const D3DXMATRIX *matrix);
D3DXMATRIX *__stdcall c_D3DXMatrixRotationQuaternion(
    D3DXMATRIX *out, const D3DXQUATERNION *rotation);
D3DXMATRIX *__stdcall c_D3DXMatrixTransformation(
    D3DXMATRIX *out, const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation);
D3DXMATRIX *__stdcall c_D3DXMatrixRotationYawPitchRoll(
    D3DXMATRIX *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
D3DXMATRIX *__stdcall c_D3DXMatrixAffineTransformation(
    D3DXMATRIX *out, FLOAT scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION
    *rotation, const D3DXVECTOR3 *translation);
D3DXMATRIX *__stdcall c_D3DXMatrixRotationAxis(
    D3DXMATRIX *out, const D3DXVECTOR3 *axis, FLOAT angle);
D3DXQUATERNION *__stdcall c_D3DXQuaternionSquad(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    const D3DXQUATERNION *d, FLOAT t);
D3DXQUATERNION *__stdcall c_D3DXQuaternionInverse(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
void __stdcall c_D3DXQuaternionSquadSetup(
    D3DXQUATERNION *outA, D3DXQUATERNION *outB, D3DXQUATERNION *outC, const D3DXQUATERNION *q0,
    const D3DXQUATERNION *q1, const D3DXQUATERNION *q2, const D3DXQUATERNION *q3);
D3DXVECTOR2 *__stdcall c_D3DXVec2Normalize(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector);
D3DXVECTOR2 *__stdcall c_D3DXVec2CatmullRom(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *p3, FLOAT t);
D3DXVECTOR2 *__stdcall c_D3DXVec2BaryCentric(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f,
    FLOAT g);
D3DXVECTOR3 *__stdcall c_D3DXVec3Hermite(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *t2, FLOAT t);
D3DXVECTOR3 *__stdcall c_D3DXVec3CatmullRom(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *p3, FLOAT t);
D3DXVECTOR3 *__stdcall c_D3DXVec3BaryCentric(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f,
    FLOAT g);
D3DXVECTOR4 *__stdcall c_D3DXVec4Hermite(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *t2, FLOAT t);
D3DXVECTOR4 *__stdcall c_D3DXVec4CatmullRom(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *p3, FLOAT t);
D3DXVECTOR4 *__stdcall c_D3DXVec4BaryCentric(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f,
    FLOAT g);
D3DXQUATERNION *__stdcall c_D3DXQuaternionLn(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXQUATERNION *__stdcall c_D3DXQuaternionExp(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
D3DXFLOAT16 *__stdcall c_D3DXFloat32To16Array(D3DXFLOAT16 *out, const FLOAT *in, UINT count);
FLOAT *__stdcall c_D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count);
D3DXVECTOR4 *__stdcall c_D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR2 *__stdcall c_D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR2 *__stdcall c_D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR4 *__stdcall c_D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR3 *__stdcall c_D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR3 *__stdcall c_D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR4 *__stdcall c_D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count);
D3DXVECTOR3 *__stdcall c_D3DXVec3ProjectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count);
D3DXVECTOR3 *__stdcall c_D3DXVec3UnprojectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count);
D3DXPLANE *__stdcall c_D3DXPlaneTransformArray(
    D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count);
void __stdcall c_D3DXSkinVertices(
    const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const BYTE *in, BYTE *out, UINT count,
    UINT stride, const BYTE **normalsIn, BYTE **normalsOut, UINT normalCount, UINT restOffset,
    const FLOAT *weights, BOOL restFirst);
void __stdcall c_D3DXTessellatePatch(
    const D3DXVECTOR3 *normals, const D3DXVECTOR2 *points, UINT count, FLOAT *out, const FLOAT *a,
    const FLOAT *b, const FLOAT *c, UINT size);

#include "math_inline.h"

#endif
