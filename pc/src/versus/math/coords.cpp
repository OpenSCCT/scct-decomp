// coords.cpp -- FCoords: rotating, scaling and inverting coordinate systems
//
// Core math: FCoords::operator/=(FRotator), FCoords::operator/, VRand, FRotator::Vector and FQuat
// helpers (UnMath.h / UnMath.cpp).

#include "../build.h"
#include "core_math.h"
#include "../../unreal_types.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = 1.f / (FLOAT)sqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// FCoords::operator/=
FCoords &FCoords::operator/=(const FRotator &Rot)
{
    FLOAT S, C;

    // Apply inverse roll rotation.
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, C, S), FVector(0.f, -S, C));

    // Apply inverse pitch rotation.
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.f, -S), GMath_UnitY, FVector(S, 0.f, C));

    // Apply inverse yaw rotation.
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, -S, 0.f), FVector(S, C, 0.f), GMath_UnitZ);

    return *this;
}

// FCoords::operator/
FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

// This is the copy that the program keeps of the inline FRotator::Vector.

extern const FLOAT InvRandMax; // 1/RAND_MAX

inline FLOAT appFrand() { return rand() * InvRandMax; }

// VRand
FVector VRand()
{
    FVector Result;
    do
    {
        Result.X = appFrand() * 2.f - 1.f;
        Result.Y = appFrand() * 2.f - 1.f;
        Result.Z = appFrand() * 2.f - 1.f;
    } while (Result.SizeSquared() > 1.f);
    return Result.UnsafeNormal();
}

inline FQuat FQuat::operator*(const FQuat &Q) const
{
    return FQuat(
        W * Q.X + X * Q.W + Y * Q.Z - Z * Q.Y,
        W * Q.Y - X * Q.Z + Y * Q.W + Z * Q.X,
        W * Q.Z + X * Q.Y - Y * Q.X + Z * Q.W,
        W * Q.W - X * Q.X - Y * Q.Y - Z * Q.Z);
}

// FQuat::RotateVector
FVector FQuat::RotateVector(FVector V) const
{
    // (q.W*q.W - qv.qv) v + 2 (qv.v) qv + 2 q.W (qv x v)
    FVector qv(X, Y, Z);
    FVector vOut = 2.f * W * (qv ^ V);
    vOut += ((W * W) - (qv | qv)) * V;
    vOut += (2.f * (qv | V)) * qv;
    return vOut;
}

// The compiler orders the operands of a product itself; the order follows the shape of the whole
// function, so the helpers and the parentheses here are part of the match.

// The determinant of the matrix with these rows.
inline FLOAT FTriple(const FVector &X, const FVector &Y, const FVector &Z)
{
    return (X.X * (Y.Y * Z.Z - Y.Z * Z.Y)) + (X.Y * (Y.Z * Z.X - Y.X * Z.Z))
         + (X.Z * (Y.X * Z.Y - Y.Y * Z.X));
}

inline FLOAT FCoords::Determinant() const { return FTriple(XAxis, YAxis, ZAxis); }

void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

// FCoords::GetInverse: unlike FCoords::Inverse it moves the origin by the new axes and does not
// test for a zero determinant. The name is invented.
__declspec(noinline) FCoords FCoords::GetInverse() const
{
    FLOAT RDet = 1.0f / (Determinant());
    FCoords Temp;
    Temp.XAxis = RDet * FVector((YAxis.Y * ZAxis.Z - YAxis.Z * ZAxis.Y),
                                (ZAxis.Y * XAxis.Z - ZAxis.Z * XAxis.Y),
                                (XAxis.Y * YAxis.Z - XAxis.Z * YAxis.Y));
    Temp.YAxis = RDet * FVector((YAxis.Z * ZAxis.X - ZAxis.Z * YAxis.X),
                                (ZAxis.Z * XAxis.X - XAxis.Z * ZAxis.X),
                                (XAxis.Z * YAxis.X - XAxis.X * YAxis.Z));
    Temp.ZAxis = RDet * FVector((YAxis.X * ZAxis.Y - YAxis.Y * ZAxis.X),
                                (ZAxis.X * XAxis.Y - ZAxis.Y * XAxis.X),
                                (XAxis.X * YAxis.Y - XAxis.Y * YAxis.X));
    FVector NewOrigin;
    ASMTransformVector(Temp, -Origin, NewOrigin);
    return FCoords(NewOrigin, Temp.XAxis, Temp.YAxis, Temp.ZAxis);
}

// FCoords::operator+(const FVector&): translate the origin, keep the axes.

// FCoords::operator+
__declspec(noinline) FCoords FCoords::operator+(const FVector &Point) const
{
    FCoords Result(*this);
    Result.Origin += Point;
    return Result;
}

// Scaffolding for the link, not part of the units.
void Driver_GetInverse(FCoords *Out, const FCoords *In)
{
    *Out = In->GetInverse();
}

void Driver_7c470(const FCoords *C, const FVector *P, FCoords *Out) { *Out = *C + *P; }

void Escape(void *);
void Driver_41260(FVector *Out) { *Out = VRand(); }
void Driver_41370(FQuat *Out, const FQuat *A, const FQuat *B) { *Out = *A * *B; }
void Driver_413f0(FVector *Out, const FQuat *Q, FVector *V)
{
    Out[0] = Q->RotateVector(V[0]);
    Out[1] = Q[1].RotateVector(V[1]);
}
#pragma inline_depth(0)         // a caller that needs the copy
void Driver_41330(FVector *Out, FRotator *R) { *Out = R->Vector(); }
#pragma inline_depth()
