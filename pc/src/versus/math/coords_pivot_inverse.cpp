// coords_pivot_inverse.cpp -- FVector::Rotation, FCoords::ApplyPivot, FCoords::PivotInverse
//
// Core UnMath.cpp: FVector::Rotation, FVector::FindBestAxisVectors, FCoords::Inverse,
// FCoords::ApplyPivot and one more FCoords helper.

#include "core_math.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, atan2, fabs)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline INT appTrunc(FLOAT F) { return (INT)F; } // _ftol
inline FLOAT Abs(FLOAT A) { return (FLOAT)fabs(A); }

#define PI 3.1415926535897932f
#define MAXWORD 0xffff

inline FLOAT FTriple(const FVector &X, const FVector &Y, const FVector &Z)
{
    return (X.X * (Y.Y * Z.Z - Y.Z * Z.Y))
         + (X.Y * (Y.Z * Z.X - Y.X * Z.Z))
         + (X.Z * (Y.X * Z.Y - Y.Y * Z.X));
}

// UnMath.h's ASMTransformVector, a whole __asm body.
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// Unit axis vectors reached through references.

#pragma auto_inline(off)
FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return FVector(0.f, 0.f, 0.f);
    FLOAT Scale = 1.f / appSqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
#pragma auto_inline(on)

// FVector::Rotation
FRotator FVector::Rotation()
{
    FRotator R;
    // Find yaw.
    R.Yaw = appTrunc(appAtan2(Y, X) * (FLOAT)MAXWORD / (2.f * PI));
    // Find pitch.
    R.Pitch = appTrunc(appAtan2(Z, appSqrt(X * X + Y * Y)) * (FLOAT)MAXWORD / (2.f * PI));
    // Find roll.
    R.Roll = 0;
    return R;
}

// FVector::FindBestAxisVectors
void FVector::FindBestAxisVectors(FVector &Axis1, FVector &Axis2) const
{
    FLOAT NX = Abs(X);
    FLOAT NY = Abs(Y);
    FLOAT NZ = Abs(Z);

    // Find best basis vectors.
    if (NZ > NX && NZ > NY) Axis1 = GMath_UnitX;
    else                    Axis1 = GMath_UnitZ;

    Axis1 = (Axis1 - *this * (Axis1 | *this)).SafeNormal();
    Axis2 = Axis1 ^ *this;
}

// FCoords::Inverse
FCoords FCoords::Inverse() const
{
    FLOAT Div = FTriple(XAxis, YAxis, ZAxis);
    if (!Div) Div = 1.f;

    FLOAT RDet = 1.f / Div;
    return FCoords
    (   -Origin.TransformVectorBy(*this)
    ,   RDet * FVector
        (   (YAxis.Y * ZAxis.Z - YAxis.Z * ZAxis.Y)
        ,   (ZAxis.Y * XAxis.Z - ZAxis.Z * XAxis.Y)
        ,   (XAxis.Y * YAxis.Z - XAxis.Z * YAxis.Y) )
    ,   RDet * FVector
        (   (YAxis.Z * ZAxis.X - ZAxis.Z * YAxis.X)
        ,   (ZAxis.Z * XAxis.X - XAxis.Z * ZAxis.X)
        ,   (XAxis.Z * YAxis.X - XAxis.X * YAxis.Z) )
    ,   RDet * FVector
        (   (YAxis.X * ZAxis.Y - YAxis.Y * ZAxis.X)
        ,   (ZAxis.X * XAxis.Y - ZAxis.Y * XAxis.X)
        ,   (XAxis.X * YAxis.Y - XAxis.Y * YAxis.X) )
    );
}

// FCoords::ApplyPivot
FCoords FCoords::ApplyPivot(const FCoords &CoordsB) const
{
    // Fast solution assuming orthogonal coordinate system.
    FCoords Temp;
    Temp.Origin = CoordsB.Origin + Origin.TransformVectorBy(CoordsB);
    Temp.XAxis = CoordsB.XAxis.TransformVectorBy(*this);
    Temp.YAxis = CoordsB.YAxis.TransformVectorBy(*this);
    Temp.ZAxis = CoordsB.ZAxis.TransformVectorBy(*this);
    return Temp;
}

// Expresses this coordinate system relative to Other, using the inverses of both.
FCoords FCoords::PivotInverse(const FCoords &Other) const
{
    FCoords InvOther = Other.Inverse();
    FCoords Temp;
    Temp.Origin = (Origin - Other.Origin).TransformVectorBy(InvOther);
    FCoords InvThis = Inverse();
    Temp.XAxis = InvThis.XAxis.TransformVectorBy(InvOther);
    Temp.YAxis = InvThis.YAxis.TransformVectorBy(InvOther);
    Temp.ZAxis = InvThis.ZAxis.TransformVectorBy(InvOther);
    return Temp;
}

// Scaffolding for the link, not part of the units.
#pragma inline_depth(0)
void Escape(void *);
void Driver_500c0(FVector *V, FRotator *R) { *R = V->Rotation(); }
void Driver_50110(FVector *V, FVector *A, FVector *B) { Escape((void *)&GMath_UnitX); Escape((void *)&GMath_UnitZ); V->FindBestAxisVectors(*A, *B); }
void Driver_50220(FCoords *C, FCoords *R) { *R = C->Inverse(); }
void Driver_503c0(FCoords *A, FCoords *B, FCoords *R) { *R = A->ApplyPivot(*B); }
void Driver_50480(FCoords *A, FCoords *B, FCoords *R) { *R = A->PivotInverse(*B); }
