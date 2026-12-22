// versus_sbase_vector_rotation_link.cpp -- FVector::Rotation (retail 0x500c0), kept a call, as
// context for the SBase units that turn a direction into angles
#include "versus_sbase_hud_layout.h"

extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(atan2, sqrt)

inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline INT appTrunc(FLOAT Value) { return (INT)Value; }

#define PI 3.1415926535897932f
#define MAXWORD 0xffff

// FVector::Rotation
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = appTrunc(appAtan2(Y, X) * (FLOAT)MAXWORD / (2.f * PI));
    R.Pitch = appTrunc(appAtan2(Z, appSqrt(X * X + Y * Y)) * (FLOAT)MAXWORD / (2.f * PI));
    R.Roll = 0;
    return R;
}

// Scaffolding for the link, not part of the unit.
void Driver_VectorRotation(FVector *V, FRotator *R)
{
    *R = V->Rotation();
    R[1] = V[1].Rotation();
}
