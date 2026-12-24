// find_target_link.cpp -- the turn of an axis system, linked in as context
//
// Never a unit of its own. FCoords::operator/= (retail 0x40ff0) only reads the rotator it is
// given. The link has to see that to load NativeFindTargetToSnap's rotator the way retail does.
#define VERSUS_COORDS_SUBTRACT_POINT_CALLED   // retail calls the copy out of line
#include "splayer_geometry.h"
#include "../../math/core_math.h"

// FCoords::operator/=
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
