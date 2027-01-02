// simd_fast_table.cpp -- D3DX 9: the table entries for processors with SSE and SSE2

#include "simd_fast_table.h"

// A plane is transformed like a vector of four.
typedef D3DXPLANE *(__stdcall *PLANETRANSFORM)(D3DXPLANE *out, const D3DXPLANE *plane, const D3DXMATRIX *matrix);
typedef D3DXPLANE *(__stdcall *PLANETRANSFORMARRAY)(
    D3DXPLANE *out, UINT outStride, const D3DXPLANE *in, UINT inStride, const D3DXMATRIX *matrix, UINT count);

// The type of the table entry, which knows the vertices as bytes
typedef void (__stdcall *SKINVERTICES)(
    const D3DXMATRIX *bones, const D3DXMATRIX *normalBones, const BYTE *in, BYTE *out, UINT count, UINT stride,
    const BYTE **normalsIn, BYTE **normalsOut, UINT normalCount, UINT restOffset, const FLOAT *weights,
    BOOL restFirst);

// What the processor itself says with the cpuid instruction. The names are invented.
BOOL HasCpuid();
BOOL HasSse();
BOOL HasSse2();

void __cdecl sse2_D3DXInitFastTable(D3DXFASTTABLE *table);

// sse_D3DXInitFastTable: puts the SSE routines into a function table. The name is that of the same D3DX function
// in Versus.
void __cdecl sse_D3DXInitFastTable(D3DXFASTTABLE *table)
{
    table->Vec4Transform = sse_D3DXVec4Transform;
    table->PlaneTransform = (PLANETRANSFORM)sse_D3DXVec4Transform;
    table->Vec2Transform = sse_D3DXVec2Transform;
    table->Vec3Transform = sse_D3DXVec3Transform;
    table->MatrixMultiply = sse_D3DXMatrixMultiply;
    table->MatrixMultiplyTranspose = sse_D3DXMatrixMultiplyTranspose;
    table->Vec2TransformNormal = sse_D3DXVec2TransformNormal;
    table->Vec3TransformNormal = sse_D3DXVec3TransformNormal;
    table->Vec2TransformCoord = sse_D3DXVec2TransformCoord;
    table->Vec3TransformCoord = sse_D3DXVec3TransformCoord;
    table->Vec3Normalize = sse_D3DXVec3Normalize;
    table->Vec4Normalize = sse_D3DXVec4Normalize;
    table->PlaneNormalize = sse_D3DXPlaneNormalize;
    table->Vec4Cross = sse_D3DXVec4Cross;
    table->QuaternionNormalize = sse_D3DXQuaternionNormalize;
    table->QuaternionMultiply = sse_D3DXQuaternionMultiply;
    table->QuaternionRotationMatrix = sse_D3DXQuaternionRotationMatrix;
    table->QuaternionRotationYawPitchRoll = sse_D3DXQuaternionRotationYawPitchRoll;
    table->PlaneIntersectLine = sse_D3DXPlaneIntersectLine;
    table->MatrixInverse = sse_D3DXMatrixInverse;
    table->Vec3Hermite = sse_D3DXVec3Hermite;
    table->Vec3CatmullRom = sse_D3DXVec3CatmullRom;
    table->Vec3BaryCentric = sse_D3DXVec3BaryCentric;
    table->Vec4Hermite = sse_D3DXVec4Hermite;
    table->Vec4CatmullRom = sse_D3DXVec4CatmullRom;
    table->Vec4BaryCentric = sse_D3DXVec4BaryCentric;
    table->Vec2Hermite = sse_D3DXVec2Hermite;
    table->Vec2CatmullRom = sse_D3DXVec2CatmullRom;
    table->Vec2BaryCentric = sse_D3DXVec2BaryCentric;
    table->MatrixfDeterminant = sse_D3DXMatrixfDeterminant;
    table->MatrixShadow = sse_D3DXMatrixShadow;
    table->PlaneFromPoints = sse_D3DXPlaneFromPoints;
    table->MatrixReflect = sse_D3DXMatrixReflect;
    table->Float16To32Array = sse_D3DXFloat16To32Array;
    table->SkinVertices = (SKINVERTICES)sse_SkinVertices;
    table->Vec2TransformArray = sse_D3DXVec2TransformArray;
    table->Vec2TransformCoordArray = sse_D3DXVec2TransformCoordArray;
    table->Vec2TransformNormalArray = sse_D3DXVec2TransformNormalArray;
    table->Vec3TransformArray = sse_D3DXVec3TransformArray;
    table->Vec3TransformCoordArray = sse_D3DXVec3TransformCoordArray;
    table->Vec3TransformNormalArray = sse_D3DXVec3TransformNormalArray;
    table->Vec4TransformArray = sse_D3DXVec4TransformArray;
    table->PlaneTransformArray = (PLANETRANSFORMARRAY)sse_D3DXVec4TransformArray;
    table->QuaternionInverse = sse_D3DXQuaternionInverse;
}

// InitSimdFastTable: puts in the routines for the processor at hand. Nothing calls it. The name is invented.
void __stdcall InitSimdFastTable(D3DXFASTTABLE *table)
{
    if (HasCpuid()) {
        if (HasSse2()) {
            sse2_D3DXInitFastTable(table);
        } else if (HasSse()) {
            sse_D3DXInitFastTable(table);
        }
    }
}

// sse2_D3DXInitFastTable: puts the SSE2 routines into a function table. The name is that of the same D3DX function
// in Versus.
void __cdecl sse2_D3DXInitFastTable(D3DXFASTTABLE *table)
{
    table->Vec4Transform = sse2_D3DXVec4Transform;
    table->PlaneTransform = (PLANETRANSFORM)sse2_D3DXVec4Transform;
    table->Vec2Transform = sse_D3DXVec2Transform;
    table->Vec3Transform = sse2_D3DXVec3Transform;
    table->MatrixMultiply = sse2_D3DXMatrixMultiply;
    table->MatrixMultiplyTranspose = sse2_D3DXMatrixMultiplyTranspose;
    table->Vec2TransformNormal = sse_D3DXVec2TransformNormal;
    table->Vec3TransformNormal = sse2_D3DXVec3TransformNormal;
    table->Vec2TransformCoord = sse_D3DXVec2TransformCoord;
    table->Vec3TransformCoord = sse2_D3DXVec3TransformCoord;
    table->Vec3Normalize = sse2_D3DXVec3Normalize;
    table->Vec4Normalize = sse_D3DXVec4Normalize;
    table->PlaneNormalize = sse2_D3DXPlaneNormalize;
    table->Vec4Cross = sse2_D3DXVec4Cross;
    table->QuaternionNormalize = sse_D3DXQuaternionNormalize;
    table->QuaternionMultiply = sse_D3DXQuaternionMultiply;
    table->QuaternionRotationMatrix = sse2_D3DXQuaternionRotationMatrix;
    table->QuaternionRotationYawPitchRoll = sse2_D3DXQuaternionRotationYawPitchRoll;
    table->PlaneIntersectLine = sse_D3DXPlaneIntersectLine;
    table->MatrixInverse = sse2_D3DXMatrixInverse;
    table->Vec3Hermite = sse_D3DXVec3Hermite;
    table->Vec3CatmullRom = sse_D3DXVec3CatmullRom;
    table->Vec3BaryCentric = sse_D3DXVec3BaryCentric;
    table->Vec4Hermite = sse_D3DXVec4Hermite;
    table->Vec4CatmullRom = sse_D3DXVec4CatmullRom;
    table->Vec4BaryCentric = sse_D3DXVec4BaryCentric;
    table->Vec2Hermite = sse_D3DXVec2Hermite;
    table->Vec2CatmullRom = sse_D3DXVec2CatmullRom;
    table->Vec2BaryCentric = sse_D3DXVec2BaryCentric;
    table->MatrixfDeterminant = sse2_D3DXMatrixfDeterminant;
    table->MatrixShadow = sse2_D3DXMatrixShadow;
    table->PlaneFromPoints = sse2_D3DXPlaneFromPoints;
    table->MatrixReflect = sse2_D3DXMatrixReflect;
    table->Float16To32Array = sse2_D3DXFloat16To32Array;
    table->SkinVertices = (SKINVERTICES)sse_SkinVertices;
    table->Vec2TransformArray = sse2_D3DXVec2TransformArray;
    table->Vec2TransformCoordArray = sse2_D3DXVec2TransformCoordArray;
    table->Vec2TransformNormalArray = sse2_D3DXVec2TransformNormalArray;
    table->Vec3TransformArray = sse2_D3DXVec3TransformArray;
    table->Vec3TransformCoordArray = sse2_D3DXVec3TransformCoordArray;
    table->Vec3TransformNormalArray = sse2_D3DXVec3TransformNormalArray;
    table->Vec4TransformArray = sse2_D3DXVec4TransformArray;
    table->PlaneTransformArray = (PLANETRANSFORMARRAY)sse2_D3DXVec4TransformArray;
}
