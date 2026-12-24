// math_dispatch.cpp -- the D3DX 9 math functions that call through a table (d3dxmath.obj)
//
// Each function has two bodies here. The one in the table at the start of the program selects the
// processor and calls the entry again. The exported one only calls the entry.

#include "math_functions.h"

// init_D3DXFloat32To16Array: entry 57 until the processor is known.
D3DXFLOAT16 *__stdcall init_D3DXFloat32To16Array(D3DXFLOAT16 *out, const FLOAT *in, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Float32To16Array(out, in, count);
}

// D3DXFloat32To16Array: calls entry 57 of the table.
extern "C" D3DXFLOAT16 *__stdcall D3DXFloat32To16Array(
    D3DXFLOAT16 *out, const FLOAT *in, UINT count)
{
    return g_D3DXFastTable.Float32To16Array(out, in, count);
}

// init_D3DXFloat16To32Array: entry 58 until the processor is known.
FLOAT *__stdcall init_D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Float16To32Array(out, in, count);
}

// D3DXFloat16To32Array: calls entry 58 of the table.
extern "C" FLOAT *__stdcall D3DXFloat16To32Array(FLOAT *out, const D3DXFLOAT16 *in, UINT count)
{
    return g_D3DXFastTable.Float16To32Array(out, in, count);
}

// init_D3DXVec2Normalize: entry 46 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2Normalize(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2Normalize(out, vector);
}

// D3DXVec2Normalize: calls entry 46 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2Normalize(D3DXVECTOR2 *out, const D3DXVECTOR2 *vector)
{
    return g_D3DXFastTable.Vec2Normalize(out, vector);
}

// init_D3DXVec2Hermite: entry 17 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2Hermite(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *t2, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2Hermite(out, p1, t1, p2, t2, t);
}

// D3DXVec2Hermite: calls entry 17 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2Hermite(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *t1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *t2, FLOAT t)
{
    return g_D3DXFastTable.Vec2Hermite(out, p1, t1, p2, t2, t);
}

// init_D3DXVec2CatmullRom: entry 47 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2CatmullRom(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *p3, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2CatmullRom(out, p0, p1, p2, p3, t);
}

// D3DXVec2CatmullRom: calls entry 47 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2CatmullRom(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *p0, const D3DXVECTOR2 *p1, const D3DXVECTOR2 *p2,
    const D3DXVECTOR2 *p3, FLOAT t)
{
    return g_D3DXFastTable.Vec2CatmullRom(out, p0, p1, p2, p3, t);
}

// init_D3DXVec2BaryCentric: entry 48 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2BaryCentric(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f,
    FLOAT g)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2BaryCentric(out, a, b, c, f, g);
}

// D3DXVec2BaryCentric: calls entry 48 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2BaryCentric(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *a, const D3DXVECTOR2 *b, const D3DXVECTOR2 *c, FLOAT f,
    FLOAT g)
{
    return g_D3DXFastTable.Vec2BaryCentric(out, a, b, c, f, g);
}

// init_D3DXVec2Transform: entry 0 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec2Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2Transform(out, vector, matrix);
}

// D3DXVec2Transform: calls entry 0 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec2Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.Vec2Transform(out, vector, matrix);
}

// init_D3DXVec2TransformArray: entry 59 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2TransformArray(out, outStride, in, inStride, matrix, count);
}

// D3DXVec2TransformArray: calls entry 59 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec2TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    return g_D3DXFastTable.Vec2TransformArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXVec2TransformCoord: entry 9 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2TransformCoord(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2TransformCoord(out, vector, matrix);
}

// D3DXVec2TransformCoord: calls entry 9 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2TransformCoord(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *vector, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.Vec2TransformCoord(out, vector, matrix);
}

// init_D3DXVec2TransformCoordArray: entry 60 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2TransformCoordArray(out, outStride, in, inStride, matrix, count);
}

// D3DXVec2TransformCoordArray: calls entry 60 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2TransformCoordArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    return g_D3DXFastTable.Vec2TransformCoordArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXVec2TransformNormal: entry 5 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2TransformNormal(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2TransformNormal(out, normal, matrix);
}

// D3DXVec2TransformNormal: calls entry 5 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2TransformNormal(
    D3DXVECTOR2 *out, const D3DXVECTOR2 *normal, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.Vec2TransformNormal(out, normal, matrix);
}

// init_D3DXVec2TransformNormalArray: entry 61 until the processor is known.
D3DXVECTOR2 *__stdcall init_D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec2TransformNormalArray(out, outStride, in, inStride, matrix, count);
}

// D3DXVec2TransformNormalArray: calls entry 61 of the table.
extern "C" D3DXVECTOR2 *__stdcall D3DXVec2TransformNormalArray(
    D3DXVECTOR2 *out, UINT outStride, const D3DXVECTOR2 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    return g_D3DXFastTable.Vec2TransformNormalArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXVec3Normalize: entry 7 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3Normalize(out, vector);
}

// D3DXVec3Normalize: calls entry 7 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3Normalize(D3DXVECTOR3 *out, const D3DXVECTOR3 *vector)
{
    return g_D3DXFastTable.Vec3Normalize(out, vector);
}

// init_D3DXVec3Hermite: entry 49 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3Hermite(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *t2, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3Hermite(out, p1, t1, p2, t2, t);
}

// D3DXVec3Hermite: calls entry 49 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3Hermite(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *t1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *t2, FLOAT t)
{
    return g_D3DXFastTable.Vec3Hermite(out, p1, t1, p2, t2, t);
}

// init_D3DXVec3CatmullRom: entry 50 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3CatmullRom(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *p3, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3CatmullRom(out, p0, p1, p2, p3, t);
}

// D3DXVec3CatmullRom: calls entry 50 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3CatmullRom(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *p0, const D3DXVECTOR3 *p1, const D3DXVECTOR3 *p2,
    const D3DXVECTOR3 *p3, FLOAT t)
{
    return g_D3DXFastTable.Vec3CatmullRom(out, p0, p1, p2, p3, t);
}

// init_D3DXVec3BaryCentric: entry 51 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3BaryCentric(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f,
    FLOAT g)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3BaryCentric(out, a, b, c, f, g);
}

// D3DXVec3BaryCentric: calls entry 51 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3BaryCentric(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c, FLOAT f,
    FLOAT g)
{
    return g_D3DXFastTable.Vec3BaryCentric(out, a, b, c, f, g);
}

// init_D3DXVec3Transform: entry 1 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec3Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3Transform(out, vector, matrix);
}

// D3DXVec3Transform: calls entry 1 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec3Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.Vec3Transform(out, vector, matrix);
}

// init_D3DXVec3TransformArray: entry 62 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3TransformArray(out, outStride, in, inStride, matrix, count);
}

// D3DXVec3TransformArray: calls entry 62 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec3TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    return g_D3DXFastTable.Vec3TransformArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXVec3TransformCoord: entry 10 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3TransformCoord(out, vector, matrix);
}

// D3DXVec3TransformCoord: calls entry 10 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3TransformCoord(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.Vec3TransformCoord(out, vector, matrix);
}

// init_D3DXVec3TransformCoordArray: entry 63 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3TransformCoordArray(out, outStride, in, inStride, matrix, count);
}

// D3DXVec3TransformCoordArray: calls entry 63 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3TransformCoordArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    return g_D3DXFastTable.Vec3TransformCoordArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXVec3TransformNormal: entry 6 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3TransformNormal(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3TransformNormal(out, normal, matrix);
}

// D3DXVec3TransformNormal: calls entry 6 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3TransformNormal(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *normal, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.Vec3TransformNormal(out, normal, matrix);
}

// init_D3DXVec3TransformNormalArray: entry 64 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3TransformNormalArray(out, outStride, in, inStride, matrix, count);
}

// D3DXVec3TransformNormalArray: calls entry 64 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3TransformNormalArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    return g_D3DXFastTable.Vec3TransformNormalArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXVec3Project: entry 14 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3Project(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3Project(out, vector, viewport, projection, view, world);
}

// D3DXVec3Project: calls entry 14 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3Project(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    return g_D3DXFastTable.Vec3Project(out, vector, viewport, projection, view, world);
}

// init_D3DXVec3ProjectArray: entry 66 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3ProjectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3ProjectArray(
        out, outStride, in, inStride, viewport, projection, view, world, count);
}

// D3DXVec3ProjectArray: calls entry 66 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3ProjectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count)
{
    return g_D3DXFastTable.Vec3ProjectArray(
        out, outStride, in, inStride, viewport, projection, view, world, count);
}

// init_D3DXVec3Unproject: entry 15 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3Unproject(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3Unproject(out, vector, viewport, projection, view, world);
}

// D3DXVec3Unproject: calls entry 15 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3Unproject(
    D3DXVECTOR3 *out, const D3DXVECTOR3 *vector, const D3DVIEWPORT9 *viewport, const D3DXMATRIX
    *projection, const D3DXMATRIX *view, const D3DXMATRIX *world)
{
    return g_D3DXFastTable.Vec3Unproject(out, vector, viewport, projection, view, world);
}

// init_D3DXVec3UnprojectArray: entry 67 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXVec3UnprojectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec3UnprojectArray(
        out, outStride, in, inStride, viewport, projection, view, world, count);
}

// D3DXVec3UnprojectArray: calls entry 67 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXVec3UnprojectArray(
    D3DXVECTOR3 *out, UINT outStride, const D3DXVECTOR3 *in, UINT inStride, const D3DVIEWPORT9
    *viewport, const D3DXMATRIX *projection, const D3DXMATRIX *view, const D3DXMATRIX *world, UINT
    count)
{
    return g_D3DXFastTable.Vec3UnprojectArray(
        out, outStride, in, inStride, viewport, projection, view, world, count);
}

// init_D3DXVec4Cross: entry 16 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec4Cross(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec4Cross(out, a, b, c);
}

// D3DXVec4Cross: calls entry 16 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4Cross(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c)
{
    return g_D3DXFastTable.Vec4Cross(out, a, b, c);
}

// init_D3DXVec4Normalize: entry 8 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec4Normalize(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec4Normalize(out, vector);
}

// D3DXVec4Normalize: calls entry 8 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4Normalize(D3DXVECTOR4 *out, const D3DXVECTOR4 *vector)
{
    return g_D3DXFastTable.Vec4Normalize(out, vector);
}

// init_D3DXVec4Hermite: entry 52 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec4Hermite(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *t2, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec4Hermite(out, p1, t1, p2, t2, t);
}

// D3DXVec4Hermite: calls entry 52 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4Hermite(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *t1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *t2, FLOAT t)
{
    return g_D3DXFastTable.Vec4Hermite(out, p1, t1, p2, t2, t);
}

// init_D3DXVec4CatmullRom: entry 53 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec4CatmullRom(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *p3, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec4CatmullRom(out, p0, p1, p2, p3, t);
}

// D3DXVec4CatmullRom: calls entry 53 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4CatmullRom(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *p0, const D3DXVECTOR4 *p1, const D3DXVECTOR4 *p2,
    const D3DXVECTOR4 *p3, FLOAT t)
{
    return g_D3DXFastTable.Vec4CatmullRom(out, p0, p1, p2, p3, t);
}

// init_D3DXVec4BaryCentric: entry 54 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec4BaryCentric(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f,
    FLOAT g)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec4BaryCentric(out, a, b, c, f, g);
}

// D3DXVec4BaryCentric: calls entry 54 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4BaryCentric(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *a, const D3DXVECTOR4 *b, const D3DXVECTOR4 *c, FLOAT f,
    FLOAT g)
{
    return g_D3DXFastTable.Vec4BaryCentric(out, a, b, c, f, g);
}

// init_D3DXVec4Transform: entry 2 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec4Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec4Transform(out, vector, matrix);
}

// D3DXVec4Transform: calls entry 2 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4Transform(
    D3DXVECTOR4 *out, const D3DXVECTOR4 *vector, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.Vec4Transform(out, vector, matrix);
}

// init_D3DXVec4TransformArray: entry 65 until the processor is known.
D3DXVECTOR4 *__stdcall init_D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.Vec4TransformArray(out, outStride, in, inStride, matrix, count);
}

// D3DXVec4TransformArray: calls entry 65 of the table.
extern "C" D3DXVECTOR4 *__stdcall D3DXVec4TransformArray(
    D3DXVECTOR4 *out, UINT outStride, const D3DXVECTOR4 *in, UINT inStride, const D3DXMATRIX
    *matrix, UINT count)
{
    return g_D3DXFastTable.Vec4TransformArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXMatrixfDeterminant: entry 11 until the processor is known.
FLOAT __stdcall init_D3DXMatrixfDeterminant(const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixfDeterminant(matrix);
}

// D3DXMatrixfDeterminant: calls entry 11 of the table.
extern "C" FLOAT __stdcall D3DXMatrixfDeterminant(const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.MatrixfDeterminant(matrix);
}

// init_D3DXMatrixMultiply: entry 3 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixMultiply(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixMultiply(out, left, right);
}

// D3DXMatrixMultiply: calls entry 3 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixMultiply(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    return g_D3DXFastTable.MatrixMultiply(out, left, right);
}

// init_D3DXMatrixTranspose: entry 37 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixTranspose(D3DXMATRIX *out, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixTranspose(out, matrix);
}

// D3DXMatrixTranspose: calls entry 37 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixTranspose(D3DXMATRIX *out, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.MatrixTranspose(out, matrix);
}

// init_D3DXMatrixMultiplyTranspose: entry 4 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixMultiplyTranspose(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixMultiplyTranspose(out, left, right);
}

// D3DXMatrixMultiplyTranspose: calls entry 4 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixMultiplyTranspose(
    D3DXMATRIX *out, const D3DXMATRIX *left, const D3DXMATRIX *right)
{
    return g_D3DXFastTable.MatrixMultiplyTranspose(out, left, right);
}

// init_D3DXMatrixInverse: entry 18 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixInverse(
    D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixInverse(out, determinant, matrix);
}

// D3DXMatrixInverse: calls entry 18 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixInverse(
    D3DXMATRIX *out, FLOAT *determinant, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.MatrixInverse(out, determinant, matrix);
}

// init_D3DXMatrixScaling: entry 33 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixScaling(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixScaling(out, x, y, z);
}

// D3DXMatrixScaling: calls entry 33 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixScaling(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z)
{
    return g_D3DXFastTable.MatrixScaling(out, x, y, z);
}

// init_D3DXMatrixTranslation: entry 26 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixTranslation(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixTranslation(out, x, y, z);
}

// D3DXMatrixTranslation: calls entry 26 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixTranslation(D3DXMATRIX *out, FLOAT x, FLOAT y, FLOAT z)
{
    return g_D3DXFastTable.MatrixTranslation(out, x, y, z);
}

// init_D3DXMatrixRotationX: entry 30 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixRotationX(D3DXMATRIX *out, FLOAT angle)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixRotationX(out, angle);
}

// D3DXMatrixRotationX: calls entry 30 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationX(D3DXMATRIX *out, FLOAT angle)
{
    return g_D3DXFastTable.MatrixRotationX(out, angle);
}

// init_D3DXMatrixRotationY: entry 31 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixRotationY(D3DXMATRIX *out, FLOAT angle)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixRotationY(out, angle);
}

// D3DXMatrixRotationY: calls entry 31 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationY(D3DXMATRIX *out, FLOAT angle)
{
    return g_D3DXFastTable.MatrixRotationY(out, angle);
}

// init_D3DXMatrixRotationZ: entry 32 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixRotationZ(D3DXMATRIX *out, FLOAT angle)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixRotationZ(out, angle);
}

// D3DXMatrixRotationZ: calls entry 32 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationZ(D3DXMATRIX *out, FLOAT angle)
{
    return g_D3DXFastTable.MatrixRotationZ(out, angle);
}

// init_D3DXMatrixRotationAxis: entry 42 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixRotationAxis(
    D3DXMATRIX *out, const D3DXVECTOR3 *axis, FLOAT angle)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixRotationAxis(out, axis, angle);
}

// D3DXMatrixRotationAxis: calls entry 42 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationAxis(
    D3DXMATRIX *out, const D3DXVECTOR3 *axis, FLOAT angle)
{
    return g_D3DXFastTable.MatrixRotationAxis(out, axis, angle);
}

// init_D3DXMatrixRotationQuaternion: entry 38 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixRotationQuaternion(
    D3DXMATRIX *out, const D3DXQUATERNION *rotation)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixRotationQuaternion(out, rotation);
}

// D3DXMatrixRotationQuaternion: calls entry 38 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationQuaternion(
    D3DXMATRIX *out, const D3DXQUATERNION *rotation)
{
    return g_D3DXFastTable.MatrixRotationQuaternion(out, rotation);
}

// init_D3DXMatrixRotationYawPitchRoll: entry 40 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixRotationYawPitchRoll(
    D3DXMATRIX *out, FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixRotationYawPitchRoll(out, yaw, pitch, roll);
}

// D3DXMatrixRotationYawPitchRoll: calls entry 40 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixRotationYawPitchRoll(
    D3DXMATRIX *out, FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    return g_D3DXFastTable.MatrixRotationYawPitchRoll(out, yaw, pitch, roll);
}

// init_D3DXMatrixTransformation: entry 39 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixTransformation(
    D3DXMATRIX *out, const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixTransformation(
        out, scalingCenter, scalingRotation, scaling, rotationCenter, rotation, translation);
}

// D3DXMatrixTransformation: calls entry 39 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixTransformation(
    D3DXMATRIX *out, const D3DXVECTOR3 *scalingCenter, const D3DXQUATERNION *scalingRotation,
    const D3DXVECTOR3 *scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION *rotation,
    const D3DXVECTOR3 *translation)
{
    return g_D3DXFastTable.MatrixTransformation(
        out, scalingCenter, scalingRotation, scaling, rotationCenter, rotation, translation);
}

// init_D3DXMatrixAffineTransformation: entry 41 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixAffineTransformation(
    D3DXMATRIX *out, FLOAT scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION
    *rotation, const D3DXVECTOR3 *translation)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixAffineTransformation(
        out, scaling, rotationCenter, rotation, translation);
}

// D3DXMatrixAffineTransformation: calls entry 41 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixAffineTransformation(
    D3DXMATRIX *out, FLOAT scaling, const D3DXVECTOR3 *rotationCenter, const D3DXQUATERNION
    *rotation, const D3DXVECTOR3 *translation)
{
    return g_D3DXFastTable.MatrixAffineTransformation(
        out, scaling, rotationCenter, rotation, translation);
}

// init_D3DXMatrixShadow: entry 27 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixShadow(
    D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixShadow(out, light, plane);
}

// D3DXMatrixShadow: calls entry 27 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixShadow(
    D3DXMATRIX *out, const D3DXVECTOR4 *light, const D3DXPLANE *plane)
{
    return g_D3DXFastTable.MatrixShadow(out, light, plane);
}

// init_D3DXMatrixReflect: entry 28 until the processor is known.
D3DXMATRIX *__stdcall init_D3DXMatrixReflect(D3DXMATRIX *out, const D3DXPLANE *plane)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.MatrixReflect(out, plane);
}

// D3DXMatrixReflect: calls entry 28 of the table.
extern "C" D3DXMATRIX *__stdcall D3DXMatrixReflect(D3DXMATRIX *out, const D3DXPLANE *plane)
{
    return g_D3DXFastTable.MatrixReflect(out, plane);
}

// init_D3DXQuaternionToAxisAngle: entry 23 until the processor is known.
void __stdcall init_D3DXQuaternionToAxisAngle(
    const D3DXQUATERNION *rotation, D3DXVECTOR3 *axis, FLOAT *angle)
{
    D3DXCpuOptimizations(1);
    g_D3DXFastTable.QuaternionToAxisAngle(rotation, axis, angle);
}

// D3DXQuaternionToAxisAngle: calls entry 23 of the table.
extern "C" void __stdcall D3DXQuaternionToAxisAngle(
    const D3DXQUATERNION *rotation, D3DXVECTOR3 *axis, FLOAT *angle)
{
    g_D3DXFastTable.QuaternionToAxisAngle(rotation, axis, angle);
}

// init_D3DXQuaternionRotationMatrix: entry 24 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionRotationMatrix(
    D3DXQUATERNION *out, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionRotationMatrix(out, matrix);
}

// D3DXQuaternionRotationMatrix: calls entry 24 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionRotationMatrix(
    D3DXQUATERNION *out, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.QuaternionRotationMatrix(out, matrix);
}

// init_D3DXQuaternionRotationAxis: entry 29 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionRotationAxis(
    D3DXQUATERNION *out, const D3DXVECTOR3 *axis, FLOAT angle)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionRotationAxis(out, axis, angle);
}

// D3DXQuaternionRotationAxis: calls entry 29 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionRotationAxis(
    D3DXQUATERNION *out, const D3DXVECTOR3 *axis, FLOAT angle)
{
    return g_D3DXFastTable.QuaternionRotationAxis(out, axis, angle);
}

// init_D3DXQuaternionRotationYawPitchRoll: entry 25 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionRotationYawPitchRoll(out, yaw, pitch, roll);
}

// D3DXQuaternionRotationYawPitchRoll: calls entry 25 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionRotationYawPitchRoll(
    D3DXQUATERNION *out, FLOAT yaw, FLOAT pitch, FLOAT roll)
{
    return g_D3DXFastTable.QuaternionRotationYawPitchRoll(out, yaw, pitch, roll);
}

// init_D3DXQuaternionMultiply: entry 19 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionMultiply(
    D3DXQUATERNION *out, const D3DXQUATERNION *left, const D3DXQUATERNION *right)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionMultiply(out, left, right);
}

// D3DXQuaternionMultiply: calls entry 19 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionMultiply(
    D3DXQUATERNION *out, const D3DXQUATERNION *left, const D3DXQUATERNION *right)
{
    return g_D3DXFastTable.QuaternionMultiply(out, left, right);
}

// init_D3DXQuaternionNormalize: entry 20 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionNormalize(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionNormalize(out, rotation);
}

// D3DXQuaternionNormalize: calls entry 20 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionNormalize(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    return g_D3DXFastTable.QuaternionNormalize(out, rotation);
}

// init_D3DXQuaternionInverse: entry 44 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionInverse(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionInverse(out, rotation);
}

// D3DXQuaternionInverse: calls entry 44 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionInverse(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    return g_D3DXFastTable.QuaternionInverse(out, rotation);
}

// init_D3DXQuaternionLn: entry 55 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionLn(D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionLn(out, rotation);
}

// D3DXQuaternionLn: calls entry 55 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionLn(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    return g_D3DXFastTable.QuaternionLn(out, rotation);
}

// init_D3DXQuaternionExp: entry 56 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionExp(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionExp(out, rotation);
}

// D3DXQuaternionExp: calls entry 56 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionExp(
    D3DXQUATERNION *out, const D3DXQUATERNION *rotation)
{
    return g_D3DXFastTable.QuaternionExp(out, rotation);
}

// init_D3DXQuaternionSlerp: entry 35 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionSlerp(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionSlerp(out, a, b, t);
}

// D3DXQuaternionSlerp: calls entry 35 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionSlerp(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, FLOAT t)
{
    return g_D3DXFastTable.QuaternionSlerp(out, a, b, t);
}

// init_D3DXQuaternionSquad: entry 43 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionSquad(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    const D3DXQUATERNION *d, FLOAT t)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionSquad(out, a, b, c, d, t);
}

// D3DXQuaternionSquad: calls entry 43 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionSquad(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    const D3DXQUATERNION *d, FLOAT t)
{
    return g_D3DXFastTable.QuaternionSquad(out, a, b, c, d, t);
}

// init_D3DXQuaternionSquadSetup: entry 45 until the processor is known.
void __stdcall init_D3DXQuaternionSquadSetup(
    D3DXQUATERNION *outA, D3DXQUATERNION *outB, D3DXQUATERNION *outC, const D3DXQUATERNION *q0,
    const D3DXQUATERNION *q1, const D3DXQUATERNION *q2, const D3DXQUATERNION *q3)
{
    D3DXCpuOptimizations(1);
    g_D3DXFastTable.QuaternionSquadSetup(outA, outB, outC, q0, q1, q2, q3);
}

// D3DXQuaternionSquadSetup: calls entry 45 of the table.
extern "C" void __stdcall D3DXQuaternionSquadSetup(
    D3DXQUATERNION *outA, D3DXQUATERNION *outB, D3DXQUATERNION *outC, const D3DXQUATERNION *q0,
    const D3DXQUATERNION *q1, const D3DXQUATERNION *q2, const D3DXQUATERNION *q3)
{
    g_D3DXFastTable.QuaternionSquadSetup(outA, outB, outC, q0, q1, q2, q3);
}

// init_D3DXQuaternionBaryCentric: entry 36 until the processor is known.
D3DXQUATERNION *__stdcall init_D3DXQuaternionBaryCentric(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    FLOAT f, FLOAT g)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.QuaternionBaryCentric(out, a, b, c, f, g);
}

// D3DXQuaternionBaryCentric: calls entry 36 of the table.
extern "C" D3DXQUATERNION *__stdcall D3DXQuaternionBaryCentric(
    D3DXQUATERNION *out, const D3DXQUATERNION *a, const D3DXQUATERNION *b, const D3DXQUATERNION *c,
    FLOAT f, FLOAT g)
{
    return g_D3DXFastTable.QuaternionBaryCentric(out, a, b, c, f, g);
}

// init_D3DXPlaneNormalize: entry 21 until the processor is known.
D3DXPLANE *__stdcall init_D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.PlaneNormalize(out, plane);
}

// D3DXPlaneNormalize: calls entry 21 of the table.
extern "C" D3DXPLANE *__stdcall D3DXPlaneNormalize(D3DXPLANE *out, const D3DXPLANE *plane)
{
    return g_D3DXFastTable.PlaneNormalize(out, plane);
}

// init_D3DXPlaneIntersectLine: entry 22 until the processor is known.
D3DXVECTOR3 *__stdcall init_D3DXPlaneIntersectLine(
    D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.PlaneIntersectLine(out, plane, start, end);
}

// D3DXPlaneIntersectLine: calls entry 22 of the table.
extern "C" D3DXVECTOR3 *__stdcall D3DXPlaneIntersectLine(
    D3DXVECTOR3 *out, const D3DXPLANE *plane, const D3DXVECTOR3 *start, const D3DXVECTOR3 *end)
{
    return g_D3DXFastTable.PlaneIntersectLine(out, plane, start, end);
}

// init_D3DXPlaneFromPointNormal: entry 12 until the processor is known.
D3DXPLANE *__stdcall init_D3DXPlaneFromPointNormal(
    D3DXPLANE *out, const D3DXVECTOR3 *point, const D3DXVECTOR3 *normal)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.PlaneFromPointNormal(out, point, normal);
}

// D3DXPlaneFromPointNormal: calls entry 12 of the table.
extern "C" D3DXPLANE *__stdcall D3DXPlaneFromPointNormal(
    D3DXPLANE *out, const D3DXVECTOR3 *point, const D3DXVECTOR3 *normal)
{
    return g_D3DXFastTable.PlaneFromPointNormal(out, point, normal);
}

// init_D3DXPlaneFromPoints: entry 13 until the processor is known.
D3DXPLANE *__stdcall init_D3DXPlaneFromPoints(
    D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.PlaneFromPoints(out, a, b, c);
}

// D3DXPlaneFromPoints: calls entry 13 of the table.
extern "C" D3DXPLANE *__stdcall D3DXPlaneFromPoints(
    D3DXPLANE *out, const D3DXVECTOR3 *a, const D3DXVECTOR3 *b, const D3DXVECTOR3 *c)
{
    return g_D3DXFastTable.PlaneFromPoints(out, a, b, c);
}

// init_D3DXPlaneTransform: entry 34 until the processor is known.
D3DXPLANE *__stdcall init_D3DXPlaneTransform(
    D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.PlaneTransform(out, plane, matrix);
}

// D3DXPlaneTransform: calls entry 34 of the table.
extern "C" D3DXPLANE *__stdcall D3DXPlaneTransform(
    D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix)
{
    return g_D3DXFastTable.PlaneTransform(out, plane, matrix);
}

// init_D3DXPlaneTransformArray: entry 68 until the processor is known.
D3DXPLANE *__stdcall init_D3DXPlaneTransformArray(
    D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    D3DXCpuOptimizations(1);
    return g_D3DXFastTable.PlaneTransformArray(out, outStride, in, inStride, matrix, count);
}

// D3DXPlaneTransformArray: calls entry 68 of the table.
extern "C" D3DXPLANE *__stdcall D3DXPlaneTransformArray(
    D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride, const D3DXMATRIX *matrix,
    UINT count)
{
    return g_D3DXFastTable.PlaneTransformArray(out, outStride, in, inStride, matrix, count);
}

// init_D3DXSkinVertices: entry 69 until the processor is known. The name is invented.
void __stdcall init_D3DXSkinVertices(
    const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const BYTE *in, BYTE *out, UINT count,
    UINT stride, const BYTE **normalsIn, BYTE **normalsOut, UINT normalCount, UINT restOffset,
    const FLOAT *weights, BOOL restFirst)
{
    D3DXCpuOptimizations(1);
    g_D3DXFastTable.SkinVertices(
        bones, normalBones, in, out, count, stride, normalsIn, normalsOut, normalCount, restOffset,
        weights, restFirst);
}

// D3DXSkinVertices: calls entry 69 of the table. The name is invented.
extern "C" void __stdcall D3DXSkinVertices(
    const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const BYTE *in, BYTE *out, UINT count,
    UINT stride, const BYTE **normalsIn, BYTE **normalsOut, UINT normalCount, UINT restOffset,
    const FLOAT *weights, BOOL restFirst)
{
    g_D3DXFastTable.SkinVertices(
        bones, normalBones, in, out, count, stride, normalsIn, normalsOut, normalCount, restOffset,
        weights, restFirst);
}

// init_D3DXTessellatePatch: entry 70 until the processor is known. The name is invented.
void __stdcall init_D3DXTessellatePatch(
    const D3DXVECTOR3 *normals, const D3DXVECTOR2 *points, UINT count, FLOAT *out, const FLOAT *a,
    const FLOAT *b, const FLOAT *c, UINT size)
{
    D3DXCpuOptimizations(1);
    g_D3DXFastTable.TessellatePatch(normals, points, count, out, a, b, c, size);
}

// D3DXTessellatePatch: calls entry 70 of the table. The name is invented.
extern "C" void __stdcall D3DXTessellatePatch(
    const D3DXVECTOR3 *normals, const D3DXVECTOR2 *points, UINT count, FLOAT *out, const FLOAT *a,
    const FLOAT *b, const FLOAT *c, UINT size)
{
    g_D3DXFastTable.TessellatePatch(normals, points, count, out, a, b, c, size);
}
