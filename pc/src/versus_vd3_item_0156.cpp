// Work item 0156: Versus RVA 0x40ff0-0x4150f.
// Core math: FCoords::operator/=(FRotator), FCoords::operator/, VRand,
// FRotator::Vector and FQuat helpers (UnMath.h / UnMath.cpp).

#include "versus_core_math.h"

extern "C" __declspec(dllimport) int __cdecl rand(void);
extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)

inline FVector FVector::UnsafeNormal() const
{
    FLOAT Scale = 1.f / (FLOAT)sqrt(X * X + Y * Y + Z * Z);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// Global math table (GMath at 0x10ccac00); UnitCoords is its first member.
// RVA 0x40950 is its sine/cosine helper for Unreal rotation units.

// Constant vectors reached through references (0x10ccacc0, c4, b8, bc).

// RVA 0x40ff0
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

// RVA 0x411a0
FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

// RVA 0x41330 is the copy that the program keeps of the inline FRotator::Vector.

extern const FLOAT InvRandMax_41260; // 0x10c10a88, 1/RAND_MAX

inline FLOAT appFrand() { return rand() * InvRandMax_41260; }

// RVA 0x41260 (LTCG: result pointer in EDI)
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

// RVA 0x41370 is the out-of-line FQuat::operator* (LTCG: this in ECX,
// Q in EDX, result in EAX).

// RVA 0x413f0 (LTCG: this in ECX, result in EAX, vector by value).
FVector FQuat::RotateVector(FVector V) const
{
    // (q.W*q.W - qv.qv) v + 2 (qv.v) qv + 2 q.W (qv x v)
    FVector qv(X, Y, Z);
    FVector vOut = 2.f * W * (qv ^ V);
    vOut += ((W * W) - (qv | qv)) * V;
    vOut += (2.f * (qv | V)) * qv;
    return vOut;
}

// Scaffolding for the link, not part of the unit.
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
