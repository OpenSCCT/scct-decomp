// matrix_construction.cpp -- FMatrix: building a matrix from its planes
#include "core_math.h"

// FTranslationMatrix::FTranslationMatrix: the matrix that moves a point by Delta
FTranslationMatrix::FTranslationMatrix(FVector Delta)
    : FMatrix(FPlane(1.f, 0.f, 0.f, 0.f), FPlane(0.f, 1.f, 0.f, 0.f), FPlane(0.f, 0.f, 1.f, 0.f),
              FPlane(Delta.X, Delta.Y, Delta.Z, 1.f))
{
}

// FMatrix::FMatrix: each plane becomes one row
FMatrix::FMatrix(FPlane InX, FPlane InY, FPlane InZ, FPlane InW)
{
    M[0][0] = InX.X;
    M[0][1] = InX.Y;
    M[0][2] = InX.Z;
    M[0][3] = InX.W;
    M[1][0] = InY.X;
    M[1][1] = InY.Y;
    M[1][2] = InY.Z;
    M[1][3] = InY.W;
    M[2][0] = InZ.X;
    M[2][1] = InZ.Y;
    M[2][2] = InZ.Z;
    M[2][3] = InZ.W;
    M[3][0] = InW.X;
    M[3][1] = InW.Y;
    M[3][2] = InW.Z;
    M[3][3] = InW.W;
}

// FScaleMatrix::FScaleMatrix: the matrix that scales a point along the three axes
FScaleMatrix::FScaleMatrix(FVector Scale)
    : FMatrix(FPlane(Scale.X, 0.f, 0.f, 0.f), FPlane(0.f, Scale.Y, 0.f, 0.f), FPlane(0.f, 0.f, Scale.Z, 0.f),
              FPlane(0.f, 0.f, 0.f, 1.f))
{
}
