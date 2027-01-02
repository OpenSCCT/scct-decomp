// x3d_fast_table.cpp -- D3DX 9: the table entries for AMD processors

#include "x3d_fast_table.h"

// What GetFeatureFlags finds. The names follow those in Versus.
enum {
    CPU_MMX = 0x20,
    CPU_SSE = 0x40,
    CPU_3DNOW = 0x80,
    CPU_EXTENDED_3DNOW = 0x100,
    CPU_EXTENDED_MMX = 0x200
};

// GetFeatureFlags: asks the processor with the cpuid instruction. The name is invented.
DWORD GetFeatureFlags();

// x3d_D3DXInitFastTable: puts the routines for AMD processors into a function table. The name is that of the same
// D3DX function in Versus.
void __cdecl x3d_D3DXInitFastTable(D3DXFASTTABLE *table)
{
    DWORD flags = GetFeatureFlags();

    if ((flags & CPU_MMX) && (flags & CPU_3DNOW)) {
        table->Vec2Transform = x3d_D3DXVec2Transform;
        table->Vec3Transform = x3d_D3DXVec3Transform;
        table->Vec4Transform = x3d_D3DXVec4Transform;
        table->MatrixMultiply = x3d_D3DXMatrixMultiply;
        table->Vec2TransformNormal = x3d_D3DXVec2TransformNormal;
        table->Vec3TransformNormal = x3d_D3DXVec3TransformNormal;
        table->Vec3Normalize = x3d_D3DXVec3Normalize;
        table->Vec4Normalize = x3d_D3DXVec4Normalize;
        table->Vec2TransformCoord = x3d_D3DXVec2TransformCoord;
        table->Vec3TransformCoord = x3d_D3DXVec3TransformCoord;
        table->MatrixfDeterminant = x3d_D3DXMatrixfDeterminant;
        table->PlaneFromPointNormal = x3d_D3DXPlaneFromPointNormal;
        table->PlaneFromPoints = x3d_D3DXPlaneFromPoints;
        table->Vec3Project = x3d_D3DXVec3Project;
        table->Vec3Unproject = x3d_D3DXVec3Unproject;
        table->Vec4Cross = x3d_D3DXVec4Cross;
        table->Vec2Hermite = x3d_D3DXVec2Hermite;
        table->MatrixInverse = x3d_D3DXMatrixInverse;
        table->QuaternionMultiply = x3d_D3DXQuaternionMultiply;
        table->QuaternionNormalize = x3d_D3DXQuaternionNormalize;
        table->PlaneNormalize = x3d_D3DXPlaneNormalize;
        table->PlaneIntersectLine = x3d_D3DXPlaneIntersectLine;
        table->QuaternionToAxisAngle = x3d_D3DXQuaternionToAxisAngle;
        table->QuaternionRotationMatrix = x3d_D3DXQuaternionRotationMatrix;
        table->QuaternionRotationYawPitchRoll = x3d_D3DXQuaternionRotationYawPitchRoll;
        table->MatrixTranslation = x3d_D3DXMatrixTranslation;
        table->MatrixShadow = x3d_D3DXMatrixShadow;
        table->MatrixReflect = x3d_D3DXMatrixReflect;
        table->QuaternionRotationAxis = x3d_D3DXQuaternionRotationAxis;
        table->MatrixRotationX = x3d_D3DXMatrixRotationX;
        table->MatrixRotationY = x3d_D3DXMatrixRotationY;
        table->MatrixRotationZ = x3d_D3DXMatrixRotationZ;
        table->MatrixScaling = x3d_D3DXMatrixScaling;
        table->PlaneTransform = x3d_D3DXPlaneTransform;
        table->QuaternionSlerp = x3d_D3DXQuaternionSlerp;
        table->QuaternionBaryCentric = x3d_D3DXQuaternionBaryCentric;
        table->MatrixTranspose = x3d_D3DXMatrixTranspose;
        table->MatrixRotationQuaternion = x3d_D3DXMatrixRotationQuaternion;
        table->MatrixTransformation = x3d_D3DXMatrixTransformation;
        table->MatrixRotationYawPitchRoll = x3d_D3DXMatrixRotationYawPitchRoll;
        table->MatrixAffineTransformation = x3d_D3DXMatrixAffineTransformation;
        table->MatrixRotationAxis = x3d_D3DXMatrixRotationAxis;
        table->QuaternionSquad = x3d_D3DXQuaternionSquad;
        table->QuaternionInverse = x3d_D3DXQuaternionInverse;
        table->Vec4BaryCentric = x3d_D3DXVec4BaryCentric;
        table->Vec3BaryCentric = x3d_D3DXVec3BaryCentric;
        table->Vec2BaryCentric = x3d_D3DXVec2BaryCentric;
        table->Vec2Normalize = x3d_D3DXVec2Normalize;
        table->Vec4Hermite = x3d_D3DXVec4Hermite;
        table->Vec3Hermite = x3d_D3DXVec3Hermite;
        table->QuaternionLn = x3d_D3DXQuaternionLn;
        table->QuaternionExp = x3d_D3DXQuaternionExp;
        table->Vec4CatmullRom = x3d_D3DXVec4CatmullRom;
        table->Vec2CatmullRom = x3d_D3DXVec2CatmullRom;
        table->Vec3CatmullRom = x3d_D3DXVec3CatmullRom;
        table->MatrixMultiplyTranspose = x3d_D3DXMatrixMultiplyTranspose;
        table->QuaternionSquadSetup = x3d_D3DXQuaternionSquadSetup;
        table->Float16To32Array = AMDX3D_D3DXFloat16To32Array;
        table->Float32To16Array = AMDX3D_D3DXFloat32To16Array;
        if ((flags & CPU_EXTENDED_3DNOW) && (flags & CPU_EXTENDED_MMX)) {
            table->Vec3Unproject = x3d_D3DXVec3Unproject_K7;
            table->MatrixInverse = x3d_D3DXMatrixInverse_K7;
            table->MatrixRotationQuaternion = x3d_D3DXMatrixRotationQuaternion_K7;
            table->MatrixTransformation = x3d_D3DXMatrixTransformation_K7;
            table->QuaternionRotationMatrix = x3d_D3DXQuaternionRotationMatrix_K7;
        }
    }

    if (flags & CPU_SSE) {
        table->Vec3TransformArray = AMDSSE_D3DXVec3TransformArray;
        table->Vec3TransformCoordArray = AMDSSE_D3DXVec3TransformCoordArray;
        table->Vec3TransformNormalArray = AMDSSE_D3DXVec3TransformNormalArray;
        table->Vec2TransformArray = AMDSSE_D3DXVec2TransformArray;
        table->Vec2TransformCoordArray = AMDSSE_D3DXVec2TransformCoordArray;
        table->Vec2TransformNormalArray = AMDSSE_D3DXVec2TransformNormalArray;
        table->Vec4TransformArray = AMDSSE_D3DXVec4TransformArray;
        table->PlaneTransformArray = AMDSSE_D3DXPlaneTransformArray;
    }
}
