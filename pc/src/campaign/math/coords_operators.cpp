// coords_operators.cpp -- coordinate frames turned by a rotator and taken into another frame
#include "core_math.h"

// FCoords::operator/=: turns the frame back by a rotator, the roll first
FCoords &FCoords::operator/=(const FRotator &Rot)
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
FCoords &FCoords::operator*=(const FRotator &Rot)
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
