// versus_emitter_new_particle_link.cpp -- functions a new particle calls
//
// Link context: these bodies give the calls their register conventions. Each one is recorded in a
// unit of its own at the RVA given above it.
#include "versus_emitter_new_particle_types.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
extern "C" __declspec(dllimport) double __cdecl floor(double);
extern "C" __declspec(dllimport) int __cdecl rand(void);
#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

inline INT appTrunc(FLOAT Value) { return (INT)Value; }

extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
void ASMTransformVector(const FCoords &Coords, const FVector &InVector, FVector &OutVector);

inline FVector TransformPointBy(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformPoint(Coords, V, Temp);
    return Temp;
}

// RVA 0xf430
__declspec(noinline) FLOAT appFrand()
{
    return rand() * (1.0f / 32767.0f);
}

extern INT GSRandSeed;
extern FLOAT GSRandTemp;
inline INT appFloor(FLOAT Value) { return (INT)floor(Value); }

// RVA 0xf450
__declspec(noinline) FLOAT appSRand()
{
    GSRandSeed = (GSRandSeed * 196314165) + 907633515;
    union { FLOAT f; INT i; } Result;
    Result.i = (*(INT *)&GSRandTemp & 0xff800000) | (GSRandSeed & 0x007fffff);
    return Result.f - appFloor(Result.f);
}

inline FLOAT InlineFrand() { return rand() * (1.0f / 32767.0f); }

// RVA 0xaf020
__declspec(noinline) FLOAT FRange::GetRand()
{
    return Min + (Max - Min) * InlineFrand();
}

// RVA 0xaf050
__declspec(noinline) FVector FRangeVector::GetRand()
{
    FLOAT RandomZ = InlineFrand();
    FLOAT RandomY = InlineFrand();
    FLOAT RandomX = InlineFrand();
    return FVector(X.Min + (X.Max - X.Min) * RandomX, Y.Min + (Y.Max - Y.Min) * RandomY,
                   Z.Min + (Z.Max - Z.Min) * RandomZ);
}

// RVA 0x40b60
__declspec(noinline) FVector FVector::TransformVectorBy(const FCoords &Coords) const
{
    FVector Temp;
    ASMTransformVector(Coords, *this, Temp);
    return Temp;
}

// RVA 0x500c0
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = appTrunc((FLOAT)atan2(Y, X) * (FLOAT)0xffff / (2.0f * PI));
    R.Pitch = appTrunc((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (FLOAT)0xffff / (2.0f * PI));
    R.Roll = 0;
    return R;
}

// RVA 0x50d30
__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

// RVA 0x40ca0
__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &Other)
{
    Origin = TransformPointBy(Origin, Other);
    XAxis = XAxis.TransformVectorBy(Other);
    YAxis = YAxis.TransformVectorBy(Other);
    ZAxis = ZAxis.TransformVectorBy(Other);
    return *this;
}

// RVA 0x40d90
__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.0f), FVector(-S, +C, 0.0f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.0f, +S), GMath_UnitY, FVector(-S, 0.0f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.0f, +C, -S), FVector(0.0f, +S, +C));
    return *this;
}

// RVA 0x40f40
__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}
