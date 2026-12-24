// fast_table.h -- the table that leads the D3DX math functions to the routines for this processor
#ifndef CAMPAIGN_LIB_D3DX_FAST_TABLE_H
#define CAMPAIGN_LIB_D3DX_FAST_TABLE_H

#include "math_types.h"
#include "../directx/d3d9_viewport.h"

typedef unsigned int UINT;
typedef int BOOL;

// D3DXFASTTABLE: one entry for each function. Entries 0 to 56 are those of the D3DX 8 table, in its
// order. The names of the last two are invented.
struct D3DXFASTTABLE {
    D3DXVECTOR4 *(__stdcall *Vec2Transform)(
        D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
    D3DXVECTOR4 *(__stdcall *Vec3Transform)(
        D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
    D3DXVECTOR4 *(__stdcall *Vec4Transform)(
        D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix);
    D3DXMATRIX *(__stdcall *MatrixMultiply)(
        D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
    D3DXMATRIX *(__stdcall *MatrixMultiplyTranspose)(
        D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right);
    D3DXVECTOR2 *(__stdcall *Vec2TransformNormal)(
        D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix);
    D3DXVECTOR3 *(__stdcall *Vec3TransformNormal)(
        D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix);
    D3DXVECTOR3 *(__stdcall *Vec3Normalize)(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector);
    D3DXVECTOR4 *(__stdcall *Vec4Normalize)(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector);
    D3DXVECTOR2 *(__stdcall *Vec2TransformCoord)(
        D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix);
    D3DXVECTOR3 *(__stdcall *Vec3TransformCoord)(
        D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix);
    FLOAT (__stdcall *MatrixfDeterminant)(const D3DXMATRIX *matrix);
    D3DXPLANE *(__stdcall *PlaneFromPointNormal)(
        D3DXPLANE *out, const D3DXVECTOR3 *point, const D3DXVECTOR3 *normal);
    D3DXPLANE *(__stdcall *PlaneFromPoints)(
        D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c);
    D3DXVECTOR3 *(__stdcall *Vec3Project)(
        D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
        *projection, const D3DXMATRIX *view, const D3DXMATRIX *world);
    D3DXVECTOR3 *(__stdcall *Vec3Unproject)(
        D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
        *projection, const D3DXMATRIX *view, const D3DXMATRIX *world);
    D3DXVECTOR4 *(__stdcall *Vec4Cross)(
        D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c);
    D3DXVECTOR2 *(__stdcall *Vec2Hermite)(
        D3DXVECTOR2 *out, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2,
        const D3DXVECTOR2 *t2, FLOAT t);
    D3DXMATRIX *(__stdcall *MatrixInverse)(
        D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix);
    D3DXQUATERNION *(__stdcall *QuaternionMultiply)(
        D3DXQUATERNION *out, const D3DXQUATERNION *left, const D3DXQUATERNION *right);
    D3DXQUATERNION *(__stdcall *QuaternionNormalize)(
        D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
    D3DXPLANE *(__stdcall *PlaneNormalize)(D3DXPLANE *out, const D3DXPLANE *plane);
    D3DXVECTOR3 *(__stdcall *PlaneIntersectLine)(
        D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end);
    void (__stdcall *QuaternionToAxisAngle)(
        const D3DXQUATERNION *rotation, D3DXVECTOR3 *axis, FLOAT *angle);
    D3DXQUATERNION *(__stdcall *QuaternionRotationMatrix)(
        D3DXQUATERNION *out, const D3DXMATRIX *matrix);
    D3DXQUATERNION *(__stdcall *QuaternionRotationYawPitchRoll)(
        D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
    D3DXMATRIX *(__stdcall *MatrixTranslation)(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
    D3DXMATRIX *(__stdcall *MatrixShadow)(
        D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane);
    D3DXMATRIX *(__stdcall *MatrixReflect)(D3DXMATRIX *out, const D3DXPLANE *plane);
    D3DXQUATERNION *(__stdcall *QuaternionRotationAxis)(
        D3DXQUATERNION *out, const D3DXVECTOR3 *axis, FLOAT angle);
    D3DXMATRIX *(__stdcall *MatrixRotationX)(D3DXMATRIX *out, FLOAT angle);
    D3DXMATRIX *(__stdcall *MatrixRotationY)(D3DXMATRIX *out, FLOAT angle);
    D3DXMATRIX *(__stdcall *MatrixRotationZ)(D3DXMATRIX *out, FLOAT angle);
    D3DXMATRIX *(__stdcall *MatrixScaling)(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z);
    D3DXPLANE *(__stdcall *PlaneTransform)(
        D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix);
    D3DXQUATERNION *(__stdcall *QuaternionSlerp)(
        D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t);
    D3DXQUATERNION *(__stdcall *QuaternionBaryCentric)(
        D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION
        *c, FLOAT f, FLOAT g);
    D3DXMATRIX *(__stdcall *MatrixTranspose)(D3DXMATRIX *out, const D3DXMATRIX *matrix);
    D3DXMATRIX *(__stdcall *MatrixRotationQuaternion)(
        D3DXMATRIX *out, const D3DXQUATERNION *rotation);
    D3DXMATRIX *(__stdcall *MatrixTransformation)(
        D3DXMATRIX *out, const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
        const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION
        *rotation, const D3DXVECTOR3 *translation);
    D3DXMATRIX *(__stdcall *MatrixRotationYawPitchRoll)(
        D3DXMATRIX *out, FLOAT yaw, FLOAT pitch, FLOAT roll);
    D3DXMATRIX *(__stdcall *MatrixAffineTransformation)(
        D3DXMATRIX *out, FLOAT scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION
        *rotation, const D3DXVECTOR3 *translation);
    D3DXMATRIX *(__stdcall *MatrixRotationAxis)(
        D3DXMATRIX *out, const D3DXVECTOR3 *axis, FLOAT angle);
    D3DXQUATERNION *(__stdcall *QuaternionSquad)(
        D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION
        *c, const D3DXQUATERNION *d, FLOAT t);
    D3DXQUATERNION *(__stdcall *QuaternionInverse)(
        D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
    void (__stdcall *QuaternionSquadSetup)(
        D3DXQUATERNION *outA, D3DXQUATERNION *outB, D3DXQUATERNION *outC, const D3DXQUATERNION *q0,
        const D3DXQUATERNION *q1, const D3DXQUATERNION *q2, const D3DXQUATERNION *q3);
    D3DXVECTOR2 *(__stdcall *Vec2Normalize)(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector);
    D3DXVECTOR2 *(__stdcall *Vec2CatmullRom)(
        D3DXVECTOR2 *out, const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2,
        const D3DXVECTOR2 *p3, FLOAT t);
    D3DXVECTOR2 *(__stdcall *Vec2BaryCentric)(
        D3DXVECTOR2 *out, const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f,
        FLOAT g);
    D3DXVECTOR3 *(__stdcall *Vec3Hermite)(
        D3DXVECTOR3 *out, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2,
        const D3DXVECTOR3 *t2, FLOAT t);
    D3DXVECTOR3 *(__stdcall *Vec3CatmullRom)(
        D3DXVECTOR3 *out, const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2,
        const D3DXVECTOR3 *p3, FLOAT t);
    D3DXVECTOR3 *(__stdcall *Vec3BaryCentric)(
        D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f,
        FLOAT g);
    D3DXVECTOR4 *(__stdcall *Vec4Hermite)(
        D3DXVECTOR4 *out, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2,
        const D3DXVECTOR4 *t2, FLOAT t);
    D3DXVECTOR4 *(__stdcall *Vec4CatmullRom)(
        D3DXVECTOR4 *out, const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2,
        const D3DXVECTOR4 *p3, FLOAT t);
    D3DXVECTOR4 *(__stdcall *Vec4BaryCentric)(
        D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f,
        FLOAT g);
    D3DXQUATERNION *(__stdcall *QuaternionLn)(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
    D3DXQUATERNION *(__stdcall *QuaternionExp)(D3DXQUATERNION *out, const D3DXQUATERNION *rotation);
    D3DXFLOAT16 *(__stdcall *Float32To16Array)(D3DXFLOAT16 *out, const FLOAT *in, UINT count);
    FLOAT *(__stdcall *Float16To32Array)(FLOAT *out, const D3DXFLOAT16 *in, UINT count);
    D3DXVECTOR4 *(__stdcall *Vec2TransformArray)(
        D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    D3DXVECTOR2 *(__stdcall *Vec2TransformCoordArray)(
        D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    D3DXVECTOR2 *(__stdcall *Vec2TransformNormalArray)(
        D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    D3DXVECTOR4 *(__stdcall *Vec3TransformArray)(
        D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    D3DXVECTOR3 *(__stdcall *Vec3TransformCoordArray)(
        D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    D3DXVECTOR3 *(__stdcall *Vec3TransformNormalArray)(
        D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    D3DXVECTOR4 *(__stdcall *Vec4TransformArray)(
        D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    D3DXVECTOR3 *(__stdcall *Vec3ProjectArray)(
        D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
        *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world,
        UINT count);
    D3DXVECTOR3 *(__stdcall *Vec3UnprojectArray)(
        D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
        *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world,
        UINT count);
    D3DXPLANE *(__stdcall *PlaneTransformArray)(
        D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride, const D3DXMATRIX
        *matrix, UINT count);
    void (__stdcall *SkinVertices)(
        const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const BYTE *in, BYTE *out, UINT
        count, UINT stride, const BYTE **normalsIn, BYTE **normalsOut, UINT normalCount, UINT
        restOffset, const FLOAT *weights, BOOL restFirst);
    void (__stdcall *TessellatePatch)(
        const D3DXVECTOR3 *normals, const D3DXVECTOR2 *points, UINT count, FLOAT *out, const FLOAT
        *a, const FLOAT *b, const FLOAT *c, UINT size);
};

// The table in use. It starts with functions that choose the processor first.
extern D3DXFASTTABLE g_D3DXFastTable;
// The scalar routines.
extern const D3DXFASTTABLE g_D3DXFastTableC;

// The table that D3DXCpuOptimizations has installed.
enum D3DX_CPU_OPTIMIZATION {
    D3DX_NO_OPTIMIZATION = 0,
    D3DX_3DNOW_OPTIMIZATION = 1,
    D3DX_SSE2_OPTIMIZATION = 2,
    D3DX_SSE_OPTIMIZATION = 3,
    D3DX_OPTIMIZATION_UNSELECTED = 0xffff
};

extern "C" D3DX_CPU_OPTIMIZATION __stdcall D3DXCpuOptimizations(BOOL enable);

#endif
