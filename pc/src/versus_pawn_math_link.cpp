// versus_pawn_math_link.cpp -- bodies for core math members, linked in as context
//
// versus_pawn_math_users.cpp holds the coordinate operator to the ordinary member convention.
// Rotation is the recorded unit at 0x500c0: the link puts it inline where it can. Never a unit.
#include "versus_pawn_physics_layout.h"

// FAKEMATCH: the original is FCoords::operator/, 0x411a0. This body only shows the link that the
// rotation's address is not kept.
__declspec(noinline) FCoords FCoords::operator/(const FRotator &R) const
{
    FCoords Coords = *this;
    Coords.XAxis.X *= (FLOAT)R.Pitch;
    Coords.YAxis.Y *= (FLOAT)R.Yaw;
    Coords.ZAxis.Z *= (FLOAT)R.Roll;
    return Coords;
}

FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * (65535.f / (2.f * 3.1415927f)));
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * (65535.f / (2.f * 3.1415927f)));
    R.Roll = 0;
    return R;
}
