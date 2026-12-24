// quat_conversions.cpp -- FQuat: a turn as a quaternion, made from and into the other forms
#include "quat_conversions.h"

// FQuat::Normalize: brings the length to 1. The result is 0 when there is no turn to bring to length 1.
UBOOL FQuat::Normalize()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z + W * W;
    if (SquareSum >= 0.00001f) {
        FLOAT Scale = 1.f / (FLOAT)appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        W *= Scale;
        return 1;
    } else {
        X = 0.f;
        Y = 0.f;
        Z = 0.1f;
        W = 0.f;
        return 0;
    }
}

// RotatorToQuat: the turn of a rotator. The name is invented.
FQuat RotatorToQuat(const FRotator &Rotation)
{
    FLOAT SinYaw = appSin(Rotation.Yaw * (FLOAT)(PI / 65535));
    FLOAT SinPitch = appSin(Rotation.Pitch * (FLOAT)(PI / 65535));
    FLOAT SinRoll = appSin(Rotation.Roll * (FLOAT)(PI / 65535));
    FLOAT CosYaw = appCos(Rotation.Yaw * (FLOAT)(PI / 65535));
    FLOAT CosPitch = appCos(Rotation.Pitch * (FLOAT)(PI / 65535));
    FLOAT CosRoll = appCos(Rotation.Roll * (FLOAT)(PI / 65535));
    FQuat Quat;
    Quat.X = CosYaw * CosRoll * SinPitch + CosPitch * SinRoll * SinYaw;
    Quat.Y = CosPitch * CosRoll * SinYaw - CosYaw * SinRoll * SinPitch;
    Quat.Z = CosPitch * CosYaw * SinRoll - CosRoll * SinPitch * SinYaw;
    Quat.W = CosPitch * CosRoll * CosYaw + SinRoll * SinPitch * SinYaw;
    Quat.Normalize();
    return Quat;
}

// MatrixToQuat: the turn of a matrix. The name is invented.
FQuat MatrixToQuat(const FMatrix &Matrix)
{
    FQuat Quat;
    FLOAT Trace = Matrix.M[0][0] + Matrix.M[1][1] + Matrix.M[2][2];
    if (Trace > 0.f) {
        FLOAT Scale = appSqrt(Trace + 1.f);
        Quat.W = Scale * 0.5f;
        Scale = 0.5f / Scale;
        Quat.X = (Matrix.M[1][2] - Matrix.M[2][1]) * Scale;
        Quat.Y = (Matrix.M[2][0] - Matrix.M[0][2]) * Scale;
        Quat.Z = (Matrix.M[0][1] - Matrix.M[1][0]) * Scale;
    } else {
        INT Next[3] = { 1, 2, 0 };
        INT i = 0;
        if (Matrix.M[1][1] > Matrix.M[0][0])
            i = 1;
        if (Matrix.M[2][2] > Matrix.M[i][i])
            i = 2;
        INT j = Next[i];
        INT k = Next[j];
        FLOAT Scale = appSqrt(Matrix.M[i][i] - (Matrix.M[j][j] + Matrix.M[k][k]) + 1.f);
        FLOAT *Parts = &Quat.X;
        Parts[i] = Scale * 0.5f;
        Scale = 0.5f / Scale;
        Quat.W = (Matrix.M[j][k] - Matrix.M[k][j]) * Scale;
        Parts[j] = (Matrix.M[i][j] + Matrix.M[j][i]) * Scale;
        Parts[k] = (Matrix.M[i][k] + Matrix.M[k][i]) * Scale;
    }
    Quat.Normalize();
    return Quat;
}
