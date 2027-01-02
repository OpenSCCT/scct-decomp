// quat_products.cpp -- turns as quaternions: products, the axis of a turn and a turn as a coordinate system
#include <math.h>
#include "../core/archive.h"
#include "../math/core_math.h"

// VIEW: part of FQuat, to be joined with math/core_math.h
struct FAxisQuat : public FQuat {
    void GetAxisAndAngle(FQuat &Result) const;
};

void MultiplyQuats(FQuat &Result, const FQuat &A, const FQuat &B);

// operator<<: the four parts of a turn in a package
FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}

// FAxisQuat::GetAxisAndAngle: the axis of the turn and, as W, its angle. The name is invented.
void FAxisQuat::GetAxisAndAngle(FQuat &Result) const
{
    if (-0.99999f > W || W > 0.99999f) {
        Result.W = 0.f;
        Result.X = 0.f;
        Result.Y = 0.f;
        Result.Z = 1.f;
    } else {
        Result.W = acosf(W);
        FLOAT Scale = sinf(Result.W);
        if (Scale == 0.f) {
            Result.W = 0.f;
            Result.X = 0.f;
            Result.Y = 0.f;
            Result.Z = 1.f;
        } else {
            Scale = 1.f / Scale;
            Result.X = X * Scale;
            Result.Y = Y * Scale;
            Result.Z = Z * Scale;
            Result.W = Result.W * 2.f;
        }
    }
}

// MultiplyQuats: the product of two turns. Result may be one of them. The name is invented.
void MultiplyQuats(FQuat &Result, const FQuat &A, const FQuat &B)
{
    if (&A != &Result && &B != &Result) {
        Result.X = B.W * A.X + B.Z * A.Y + B.X * A.W - A.Z * B.Y;
        Result.Y = A.W * B.Y - B.Z * A.X + A.Y * B.W + A.Z * B.X;
        Result.Z = B.Z * A.W + A.X * B.Y - A.Y * B.X + A.Z * B.W;
        Result.W = B.W * A.W - A.X * B.X - A.Y * B.Y - A.Z * B.Z;
    } else {
        FQuat Product;
        MultiplyQuats(Product, A, B);
        Result = Product;
    }
}

// MultiplyQuatsReversed: the product of two turns, the second one first. The name is invented.
void MultiplyQuatsReversed(FQuat &Result, const FQuat &A, const FQuat &B)
{
    MultiplyQuats(Result, B, A);
}

// QuatToCoords: the coordinate system that is turned by Quat and stands at Origin. The name is invented.
void QuatToCoords(const FQuat &Quat, const FVector &Origin, FCoords &Coords)
{
    FLOAT X2 = Quat.X + Quat.X;
    FLOAT Y2 = Quat.Y + Quat.Y;
    FLOAT Z2 = Quat.Z + Quat.Z;
    FLOAT XX = X2 * Quat.X;
    FLOAT XY = Y2 * Quat.X;
    FLOAT XZ = Z2 * Quat.X;
    FLOAT YY = Y2 * Quat.Y;
    FLOAT YZ = Z2 * Quat.Y;
    FLOAT ZZ = Z2 * Quat.Z;
    FLOAT WX = X2 * Quat.W;
    FLOAT WY = Y2 * Quat.W;
    FLOAT WZ = Z2 * Quat.W;
    Coords.XAxis.X = 1.f - (YY + ZZ);
    Coords.YAxis.Y = 1.f - (XX + ZZ);
    Coords.ZAxis.Z = 1.f - (XX + YY);
    Coords.XAxis.Y = XY - WZ;
    Coords.YAxis.X = XY + WZ;
    Coords.XAxis.Z = XZ + WY;
    Coords.ZAxis.X = XZ - WY;
    Coords.YAxis.Z = YZ - WX;
    Coords.ZAxis.Y = YZ + WX;
    Coords.Origin = Origin;
}
