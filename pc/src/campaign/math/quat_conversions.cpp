// quat_conversions.cpp -- FQuat: a turn as a quaternion, made from and into the other forms
#include "quat_conversions.h"
#include "app_math.h"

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

// SlerpQuat: the turn between two others, at constant speed. The name is invented.
FQuat SlerpQuat(const FQuat &A, const FQuat &B, FLOAT Alpha)
{
    FLOAT Cosine = A.X * B.X + A.Y * B.Y + A.Z * B.Z + A.W * B.W;
    if (Cosine < 1.f) {
        FLOAT Angle = appAcos(Cosine);
        FLOAT Scale = 1.0 / appSin(Angle);
        FLOAT WeightA = appSin((1.f - Alpha) * Angle) * Scale;
        FLOAT WeightB = appSin(Angle * Alpha) * Scale;
        FQuat Quat;
        Quat.X = WeightA * A.X + WeightB * B.X;
        Quat.Y = WeightA * A.Y + WeightB * B.Y;
        Quat.Z = WeightA * A.Z + WeightB * B.Z;
        Quat.W = WeightA * A.W + WeightB * B.W;
        return Quat;
    }
    return A;
}

// FCoords::FCoords: the axes of a turn that is given as a quaternion, about the origin.
FCoords::FCoords(FQuat Quat) : Origin(0.f, 0.f, 0.f)
{
    FLOAT X2 = Quat.X + Quat.X;
    FLOAT Y2 = Quat.Y + Quat.Y;
    FLOAT Z2 = Quat.Z + Quat.Z;
    FLOAT XX = Quat.X * X2;
    FLOAT XY = Quat.X * Y2;
    FLOAT XZ = Quat.X * Z2;
    FLOAT YY = Quat.Y * Y2;
    FLOAT YZ = Quat.Y * Z2;
    FLOAT ZZ = Quat.Z * Z2;
    FLOAT WX = Quat.W * X2;
    FLOAT WY = Quat.W * Y2;
    FLOAT WZ = Quat.W * Z2;
    XAxis.X = 1.f - (YY + ZZ);
    XAxis.Y = XY - WZ;
    XAxis.Z = XZ + WY;
    YAxis.X = XY + WZ;
    YAxis.Y = 1.f - (XX + ZZ);
    YAxis.Z = YZ - WX;
    ZAxis.X = XZ - WY;
    ZAxis.Y = YZ + WX;
    ZAxis.Z = 1.f - (XX + YY);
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

// QuatToRotator: the turn as angles. The name is invented.
FRotator QuatToRotator(const FQuat &Quat)
{
    FLOAT X2 = Quat.X + Quat.X;
    FLOAT Y2 = Quat.Y + Quat.Y;
    FLOAT Z2 = Quat.Z + Quat.Z;
    FLOAT XX = Quat.X * X2;
    FLOAT XY = Quat.X * Y2;
    FLOAT XZ = Quat.X * Z2;
    FLOAT YY = Quat.Y * Y2;
    FLOAT YZ = Quat.Y * Z2;
    FLOAT ZZ = Quat.Z * Z2;
    FLOAT WX = Quat.W * X2;
    FLOAT WY = Quat.W * Y2;
    FLOAT WZ = Quat.W * Z2;
    FCoords Coords;
    Coords.XAxis.X = 1.f - (YY + ZZ);
    Coords.XAxis.Y = XY - WZ;
    Coords.XAxis.Z = XZ + WY;
    Coords.YAxis.X = XY + WZ;
    Coords.YAxis.Y = 1.f - (XX + ZZ);
    Coords.YAxis.Z = YZ - WX;
    Coords.ZAxis.X = XZ - WY;
    Coords.ZAxis.Y = YZ + WX;
    Coords.ZAxis.Z = 1.f - (XX + YY);
    FRotator Rotation;
    Rotation = Coords.OrthoRotation();
    return Rotation;
}

// InterpolateVector: the place between two others. The name follows InterpolateRotator.
FVector InterpolateVector(FLOAT Alpha, const FVector &A, const FVector &B)
{
    if (Alpha < 0.f)
        Alpha = 0.f;
    else if (Alpha > 1.f)
        Alpha = 1.f;
    FLOAT WeightA = 1.f - Alpha;
    FVector Result;
    Result.X = A.X * WeightA + B.X * Alpha;
    Result.Y = A.Y * WeightA + B.Y * Alpha;
    Result.Z = A.Z * WeightA + B.Z * Alpha;
    return Result;
}
