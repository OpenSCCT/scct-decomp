// projector_matrix.cpp -- the frustum and texture matrix of a projector (Versus)

#define VERSUS_COORDS_AXES_CALLED   // retail calls the copy out of line
#define VERSUS_PLANE_POINT_NORMAL_CALLED   // defined below
#include "projector_matrix.h"
#include "../math/core_math.h"

// FAKEMATCH: the originals are the constructor and the operator in versus/math/core_math.h, with the product in
// the initializer and without the reference. The assignments and the reference to the divisor give
// retail's order of the x87 stores in this function.
inline FPlane::FPlane(const FVector &InBase, const FVector &InNormal)
{
    FLOAT Distance = InBase | InNormal;
    X = InNormal.X;
    Y = InNormal.Y;
    Z = InNormal.Z;
    W = Distance;
}

inline FVector DividedBy(const FVector &V, const FLOAT &Scale)
{
    FLOAT RScale = 1.f / Scale;
    return FVector(V.X * RScale, V.Y * RScale, V.Z * RScale);
}

// AProjector::CalcMatrix
void AProjector::CalcMatrix()
{
    if (!ProjTexture)
        return;

    FCoords Coords = GMath.UnitCoords / Rotation;
    FVector Forward = Coords.XAxis;
    FVector Up = Coords.ZAxis;
    FVector Left = -Coords.YAxis;

    FLOAT USize = ProjTexture->MaterialUSize() * DrawScale;
    FLOAT VSize = ProjTexture->MaterialVSize() * DrawScale;
    FLOAT Radius = appSqrt(USize * USize * 0.25f + VSize * VSize * 0.25f);

    if (Physics == PHYS_Rotating) {
        FrustumVertices[0] = Location + (Left + Up) * Radius;
        FrustumVertices[1] = Location + (Up - Left) * Radius;
        FrustumVertices[2] = Location + (-Up - Left) * Radius;
        FrustumVertices[3] = Location + (-Up + Left) * Radius;
    } else {
        FrustumVertices[0] = Location + (Left + Up).SafeNormal() * Radius;
        FrustumVertices[1] = Location + (Up - Left).SafeNormal() * Radius;
        FrustumVertices[2] = Location + (-Up - Left).SafeNormal() * Radius;
        FrustumVertices[3] = Location + (-Up + Left).SafeNormal() * Radius;
    }

    FrustumPlanes[0] = FPlane(Location, Forward);

    if (!FOV) {
        FrustumVertices[4] = FrustumVertices[0] + Forward * MaxTraceDistance;
        FrustumVertices[5] = FrustumVertices[1] + Forward * MaxTraceDistance;
        FrustumVertices[6] = FrustumVertices[2] + Forward * MaxTraceDistance;
        FrustumVertices[7] = FrustumVertices[3] + Forward * MaxTraceDistance;

        FrustumPlanes[1] = FPlane(FrustumVertices[0], -(Left + Up).SafeNormal());
        FrustumPlanes[2] = FPlane(FrustumVertices[1], -(Up - Left).SafeNormal());
        FrustumPlanes[3] = FPlane(FrustumVertices[2], -(-Up - Left).SafeNormal());
        FrustumPlanes[4] = FPlane(FrustumVertices[3], -(-Up + Left).SafeNormal());
        FrustumPlanes[5] = FPlane(FrustumVertices[7], -Forward);

        FCoords ProjCoords(Location + Left * 0.5f * USize + Up * 0.5f * VSize,
                           -Left / USize, -Up / VSize, Forward);
        Matrix = ProjCoords.Matrix();
    } else {
        FLOAT Angle = FOV * (PI / 360.f); // half the field of view, in radians
        FLOAT Wrapped = Angle - (INT)(Angle * (1.f / (2.f * PI))) * (2.f * PI);
        FLOAT Cos = appCos(Angle);
        DOUBLE Sin = (Abs(Wrapped) < PI ? Sgn(Wrapped) : -Sgn(Wrapped)) * appSqrt(1.f - Cos * Cos);
        FLOAT Tan = (FLOAT)(Sin / Cos);
        FVector Eye = Location - Forward * (USize * 0.5 / Tan);

        FrustumVertices[4] = FrustumVertices[0]
            + DividedBy(MaxTraceDistance * (FrustumVertices[0] - Eye).SafeNormal(), Cos);
        FrustumVertices[5] = FrustumVertices[1]
            + DividedBy(MaxTraceDistance * (FrustumVertices[1] - Eye).SafeNormal(), Cos);
        FrustumVertices[6] = FrustumVertices[2]
            + DividedBy(MaxTraceDistance * (FrustumVertices[2] - Eye).SafeNormal(), Cos);
        FrustumVertices[7] = FrustumVertices[3]
            + DividedBy(MaxTraceDistance * (FrustumVertices[3] - Eye).SafeNormal(), Cos);

        FrustumPlanes[1] = FPlane(Eye, FrustumVertices[1], FrustumVertices[0]);
        FrustumPlanes[2] = FPlane(Eye, FrustumVertices[2], FrustumVertices[1]);
        FrustumPlanes[3] = FPlane(Eye, FrustumVertices[3], FrustumVertices[2]);
        FrustumPlanes[4] = FPlane(Eye, FrustumVertices[0], FrustumVertices[3]);
        FrustumPlanes[5] = FPlane(FrustumVertices[7], -Forward);

        FMatrix WorldToCamera;
        FCoords ProjCoords(Eye, -Left, -Up, Forward);
        WorldToCamera = ProjCoords.Matrix();
        FMatrix Projection;
        appMemzero(&Projection, sizeof(Projection));
        Projection.M[0][0] = 0.5f / Tan;
        Projection.M[1][1] = 0.5f / Tan;
        Projection.M[2][0] = 0.5f;
        Projection.M[2][1] = 0.5f;
        Projection.M[2][2] = 1.f;
        Projection.M[3][3] = 1.f;
        Matrix = WorldToCamera * Projection;
    }

    if (bGradient && GradientTexture) {
        FLOAT Near = MaxTraceDistance / GradientTexture->VSize;
        FLOAT Texels = GradientTexture->VSize - 2;
        FLOAT Far = MaxTraceDistance * GradientTexture->VSize / Texels;
        FCoords GradientCoords(Location - Forward * Near, GMath_Zero, Forward / Far, GMath_Zero);
        GradientMatrix = GradientCoords.Matrix();
    }

    Box.Init();
    for (INT i = 0; i < 8; i++)
        Box += FrustumVertices[i];

    if (RenderInfo) {
        RenderInfo->Matrix = Matrix;
        RenderInfo->InvMatrix = Matrix.Inverse();
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ProjectorMatrix(AProjector *Projector)
{
    Escape((void *)&GMath_Zero);
    Escape((void *)&GMath_UnitX);
    Projector->AProjector::CalcMatrix();
    Projector->AProjector::CalcMatrix();
}

// The link reads the functions below as context. Other sources record them.

#pragma auto_inline(off)

// FVector::SafeNormal
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FPlane::FPlane, from three points
FPlane::FPlane(const FVector &A, const FVector &B, const FVector &C)
    : FVector(((B - A) ^ (C - A)).SafeNormal()),
      W(A | ((B - A) ^ (C - A)).SafeNormal())
{
}

// FCoords::FCoords
FCoords::FCoords(const FVector &InOrigin, const FVector &InX, const FVector &InY,
                 const FVector &InZ)
    : Origin(InOrigin), XAxis(InX), YAxis(InY), ZAxis(InZ)
{
}

// FCoords::operator/
FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

// FCoords::Matrix
FMatrix FCoords::Matrix() const
{
    FMatrix Result;
    Result.M[0][0] = XAxis.X;
    Result.M[0][1] = YAxis.X;
    Result.M[0][2] = ZAxis.X;
    Result.M[0][3] = 0.f;
    Result.M[1][0] = XAxis.Y;
    Result.M[1][1] = YAxis.Y;
    Result.M[1][2] = ZAxis.Y;
    Result.M[1][3] = 0.f;
    Result.M[2][0] = XAxis.Z;
    Result.M[2][1] = YAxis.Z;
    Result.M[2][2] = ZAxis.Z;
    Result.M[2][3] = 0.f;
    Result.M[3][0] = -Origin | XAxis;
    Result.M[3][1] = -Origin | YAxis;
    Result.M[3][2] = -Origin | ZAxis;
    Result.M[3][3] = 1.f;
    return Result;
}

// FMatrix::operator*
#include "../math/matrix_product.inl"

#pragma auto_inline(on)
#include "../math/matrix_determinant.inl"
#pragma auto_inline(off)

// FMatrix::Inverse
#include "../math/matrix_inverse.inl"

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// FBox::operator+=
FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.X);
        Min.Y = ::Min(Min.Y, Other.Y);
        Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X);
        Max.Y = ::Max(Max.Y, Other.Y);
        Max.Z = ::Max(Max.Z, Other.Z);
    } else {
        Max = Other;
        Min = Max;
    }
    return *this;
}

#pragma auto_inline(on)
