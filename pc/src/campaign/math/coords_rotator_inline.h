// coords_rotator_inline.h -- the bodies of the FCoords operators that take a rotator, for the sources that had them in
// view
//
// VIEW: part of math/core_math.h. The bodies are those of coords_operators.cpp. Retail keeps one shared copy of each
// among the first objects of the engine, which shows that a header held them. The compiler knows more about a rotator
// that a caller hands on when it has seen these bodies, and keeps stores in another order.
#ifndef CAMPAIGN_MATH_COORDS_ROTATOR_INLINE_H
#define CAMPAIGN_MATH_COORDS_ROTATOR_INLINE_H

#include "core_math.h"

// FCoords::operator/=: turns the frame back by a rotator, the roll first
inline FCoords &FCoords::operator/=(const FRotator &Rot)
{
    // Apply inverse roll rotation.
    *this *= FCoords(GDefaultVector, FVector(1.f, 0.f, 0.f),
                     FVector(0.f, GMath.CosTab(Rot.Roll), GMath.SinTab(Rot.Roll)),
                     FVector(0.f, -GMath.SinTab(Rot.Roll), GMath.CosTab(Rot.Roll)));

    // Apply inverse pitch rotation.
    *this *= FCoords(GDefaultVector, FVector(GMath.CosTab(Rot.Pitch), 0.f, -GMath.SinTab(Rot.Pitch)),
                     FVector(0.f, 1.f, 0.f), FVector(GMath.SinTab(Rot.Pitch), 0.f, GMath.CosTab(Rot.Pitch)));

    // Apply inverse yaw rotation.
    *this *= FCoords(GDefaultVector, FVector(GMath.CosTab(Rot.Yaw), -GMath.SinTab(Rot.Yaw), 0.f),
                     FVector(GMath.SinTab(Rot.Yaw), GMath.CosTab(Rot.Yaw), 0.f), FVector(0.f, 0.f, 1.f));

    return *this;
}

// FCoords::operator*=: turns the frame by a rotator, the yaw first
inline FCoords &FCoords::operator*=(const FRotator &Rot)
{
    // Apply yaw rotation.
    *this *= FCoords(GDefaultVector, FVector(+GMath.CosTab(Rot.Yaw), +GMath.SinTab(Rot.Yaw), +0.f),
                     FVector(-GMath.SinTab(Rot.Yaw), +GMath.CosTab(Rot.Yaw), +0.f), FVector(+0.f, +0.f, +1.f));

    // Apply pitch rotation.
    *this *= FCoords(GDefaultVector, FVector(+GMath.CosTab(Rot.Pitch), +0.f, +GMath.SinTab(Rot.Pitch)),
                     FVector(+0.f, +1.f, +0.f), FVector(-GMath.SinTab(Rot.Pitch), +0.f, +GMath.CosTab(Rot.Pitch)));

    // Apply roll rotation.
    *this *= FCoords(GDefaultVector, FVector(+1.f, +0.f, +0.f),
                     FVector(+0.f, +GMath.CosTab(Rot.Roll), -GMath.SinTab(Rot.Roll)),
                     FVector(+0.f, +GMath.SinTab(Rot.Roll), +GMath.CosTab(Rot.Roll)));

    return *this;
}

#endif // CAMPAIGN_MATH_COORDS_ROTATOR_INLINE_H
