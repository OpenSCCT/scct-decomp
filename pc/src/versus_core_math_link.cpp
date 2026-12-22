// versus_core_math_link.cpp -- Core vector math, linked in as context
//
// Never a unit of its own, only ltcg_context: the natives that call these take the register
// conventions the link gives them from these bodies. They follow the recorded units in
// versus_vd3_item_0155.cpp, versus_vd3_item_0156.cpp, versus_vd3_item_0205.cpp and
// versus_vd3_item_0206.cpp.
#include "versus_core_natives.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
extern "C" __declspec(dllimport) int __cdecl rand(void);
#pragma intrinsic(sqrt, atan2)

#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

void ASMTransformPoint(const FCoords &Coords, const FVector &InVector, FVector &OutVector);
extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;
extern const FLOAT InvRandMax;

inline FVector TransformPointBy(const FVector &V, const FCoords &Coords)
{
    FVector Temp;
    ASMTransformPoint(Coords, V, Temp);
    return Temp;
}

__declspec(noinline) FCoords &FCoords::operator*=(const FCoords &Other)
{
    Origin = TransformPointBy(Origin, Other);
    XAxis = XAxis.TransformVectorBy(Other);
    YAxis = YAxis.TransformVectorBy(Other);
    ZAxis = ZAxis.TransformVectorBy(Other);
    return *this;
}

__declspec(noinline) FCoords &FCoords::operator*=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, +S, 0.f), FVector(-S, +C, 0.f), GMath_UnitZ);
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(+C, 0.f, +S), GMath_UnitY, FVector(-S, 0.f, +C));
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, +C, -S), FVector(0.f, +S, +C));
    return *this;
}

__declspec(noinline) FCoords &FCoords::operator/=(const FRotator &Rot)
{
    FLOAT S, C;
    GMath.SinCos(Rot.Roll, &S, &C);
    *this *= FCoords(GMath_Zero, GMath_UnitX, FVector(0.f, C, S), FVector(0.f, -S, C));
    GMath.SinCos(Rot.Pitch, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, 0.f, -S), GMath_UnitY, FVector(S, 0.f, C));
    GMath.SinCos(Rot.Yaw, &S, &C);
    *this *= FCoords(GMath_Zero, FVector(C, -S, 0.f), FVector(S, C, 0.f), GMath_UnitZ);
    return *this;
}

__declspec(noinline) FCoords FCoords::operator*(const FRotator &Rot) const
{
    return FCoords(*this) *= Rot;
}

__declspec(noinline) FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}

// Retail calls these three through the ordinary convention somewhere.
typedef FCoords &(FCoords::*CoordsTimesCoords)(const FCoords &);
typedef FCoords &(FCoords::*CoordsByRotator)(const FRotator &);
typedef FCoords (FCoords::*CoordsOverRotator)(const FRotator &) const;
void EscapeMember(CoordsTimesCoords);
void EscapeMember(CoordsByRotator);
void EscapeMember(CoordsOverRotator);
void Driver_math_link()
{
    EscapeMember((CoordsTimesCoords)&FCoords::operator*=);
    EscapeMember((CoordsByRotator)&FCoords::operator/=);
    EscapeMember((CoordsOverRotator)&FCoords::operator/);
}

__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f)
        return GMath_Zero;
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}

inline FLOAT appFrand() { return rand() * InvRandMax; }

__declspec(noinline) FVector VRand()
{
    FVector Result;
    do {
        Result.X = appFrand() * 2.f - 1.f;
        Result.Y = appFrand() * 2.f - 1.f;
        Result.Z = appFrand() * 2.f - 1.f;
    } while (Result.X * Result.X + Result.Y * Result.Y + Result.Z * Result.Z > 1.f);
    FLOAT Scale = 1.f / (FLOAT)sqrt(Result.X * Result.X + Result.Y * Result.Y
                                    + Result.Z * Result.Z);
    return FVector(Result.X * Scale, Result.Y * Scale, Result.Z * Scale);
}

__declspec(noinline) FQuat FQuat::operator*(const FQuat &Q) const
{
    return FQuat(W * Q.X + X * Q.W + Y * Q.Z - Z * Q.Y,
                 W * Q.Y - X * Q.Z + Y * Q.W + Z * Q.X,
                 W * Q.Z + X * Q.Y - Y * Q.X + Z * Q.W,
                 W * Q.W - X * Q.X - Y * Q.Y - Z * Q.Z);
}

inline FLOAT Dot(const FVector &A, const FVector &B) { return A.X * B.X + A.Y * B.Y + A.Z * B.Z; }

__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)((FLOAT)atan2(XAxis.Z, (FLOAT)sqrt(XAxis.X * XAxis.X + XAxis.Y * XAxis.Y))
                     * (32768.f / PI)),
               (INT)((FLOAT)atan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    FCoords S = GMath.UnitCoords / R;
    R.Roll = (INT)((FLOAT)atan2(Dot(ZAxis, S.YAxis), Dot(YAxis, S.YAxis)) * (32768.f / PI));
    return R;
}

inline FVector Scale(FLOAT S, const FVector &V) { return FVector(V.X * S, V.Y * S, V.Z * S); }
inline FVector Cross(const FVector &A, const FVector &B)
{
    return FVector(A.Y * B.Z - A.Z * B.Y, A.Z * B.X - A.X * B.Z, A.X * B.Y - A.Y * B.X);
}

__declspec(noinline) FVector FQuat::RotateVector(FVector V) const
{
    FVector Axis(X, Y, Z);
    FVector Out = Scale(2.f * W, Cross(Axis, V));
    Out += Scale((W * W) - Dot(Axis, Axis), V);
    Out += Scale(2.f * Dot(Axis, V), Axis);
    return Out;
}
