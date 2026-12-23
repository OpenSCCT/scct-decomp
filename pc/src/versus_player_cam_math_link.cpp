// versus_player_cam_math_link.cpp -- Core vector math, linked in as context for the player camera
//
// Never a unit of its own: its callers take the register conventions the link gives them from
// these bodies.
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "versus_sbase_actor_layout.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

#define PI (3.1415926535897932f)

inline FLOAT Dot(const FVector &A, const FVector &B) { return A.X * B.X + A.Y * B.Y + A.Z * B.Z; }

__declspec(noinline) FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / (FLOAT)sqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GMath_Zero;
}

__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(Y, X) * (65535.f / (2.f * PI)));
    R.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (65535.f / (2.f * PI)));
    R.Roll = 0;
    return R;
}

__declspec(noinline) FRotator FCoords::OrthoRotation() const
{
    FRotator R((INT)((FLOAT)atan2(XAxis.Z, (FLOAT)sqrt(XAxis.X * XAxis.X + XAxis.Y * XAxis.Y))
                     * (32768.f / PI)),
               (INT)((FLOAT)atan2(XAxis.Y, XAxis.X) * (32768.f / PI)), 0);
    FCoords S = GMath.UnitCoords / R;
    R.Roll = (INT)((FLOAT)atan2(Dot(ZAxis, S.YAxis), Dot(YAxis, S.YAxis)) * (32768.f / PI));
    return R;
}

__declspec(noinline) FCoords FCoords::operator*(const FCoords &Coords) const
{
    return FCoords(*this) *= Coords;
}
