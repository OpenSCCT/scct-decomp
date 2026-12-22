// versus_splayercontroller_control_coords_link.cpp -- turning coordinates for the link
//
// Link context, not a unit. With these two bodies the link knows all that FRotator::Vector does,
// which gives its result a stack slot of its own in execNativeComputeControlVariables.
#include "versus_core_natives.h"

extern const FVector &GMath_UnitX;
extern const FVector &GMath_UnitY;
extern const FVector &GMath_UnitZ;

// FCoords::operator/= (retail 0x40ff0)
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

// FCoords::operator/ (retail 0x411a0)
__declspec(noinline) FCoords FCoords::operator/(const FRotator &Rot) const
{
    return FCoords(*this) /= Rot;
}
