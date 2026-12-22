// versus_particle_emitter_update_link.cpp -- the vector, box and range functions a particle calls
//
// Link context: these bodies give the calls their register conventions. A body with an RVA above it
// is recorded in a unit of its own at that address. The two marked FAKEMATCH do the same work as
// retail's functions with other instructions.
#include "versus_particle_update_types.h"

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

// RVA 0xaf050
__declspec(noinline) FVector FRangeVector::GetRand() const
{
    return FVector(X.GetRand(), Y.GetRand(), Z.GetRand());
}

// RVA 0x4f820
__declspec(noinline) FBox &FBox::operator+=(const FVector &Other)
{
    if (IsValid()) {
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

// RVA 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return *GMath_ZeroPtr;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// RVA 0x40ba0
__declspec(noinline) FVector FVector::RotateAngleAxis(const INT Angle, const FVector &Axis) const
{
    FLOAT S, C;
    GMath.SinCos(Angle, &S, &C);

    const FLOAT XS = Axis.X * S;
    const FLOAT YS = Axis.Y * S;
    const FLOAT ZS = Axis.Z * S;

    const FLOAT OMC = 1.f - C;

    const FLOAT XY = (Axis.Y * Axis.X) * OMC;
    const FLOAT YZ = (Axis.Z * Axis.Y) * OMC;
    const FLOAT ZX = (Axis.Z * Axis.X) * OMC;

    return FVector(
        ((Axis.X * Axis.X) * OMC + C) * X + (XY - ZS) * Y + (ZX + YS) * Z,
        (XY + ZS) * X + ((Axis.Y * Axis.Y) * OMC + C) * Y + (YZ - XS) * Z,
        (ZX - YS) * X + (YZ + XS) * Y + ((Axis.Z * Axis.Z) * OMC + C) * Z);
}

inline FVector TransformVectorBy(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformVector(Coords, V, Temp);
    return Temp;
}

// FAKEMATCH: the original is FCoords::operator*=(const FCoords &), 0x40ca0
__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &Other)
{
    Origin = Origin.TransformPointBy(Other);
    XAxis = TransformVectorBy(XAxis, Other);
    YAxis = TransformVectorBy(YAxis, Other);
    ZAxis = TransformVectorBy(ZAxis, Other);
    return *this;
}

// FAKEMATCH: the original is FCoords::operator*=(const FRotator &), 0x40d90
__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(*GMath_ZeroPtr, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(*GMath_ZeroPtr, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(*GMath_ZeroPtr, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));
    return *this;
}

// RVA 0x40f40
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}
