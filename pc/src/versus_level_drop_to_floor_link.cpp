// versus_level_drop_to_floor_link.cpp -- what ULevel::DropToFloor calls, linked in as context
//
// The bodies follow the retail functions at the given offsets. Never a unit. noinline stands for
// the callers this link does not have.
#define VERSUS_BOX_EXTENT_CALLED   // retail calls the copy out of line
#include "versus_core_math.h"

#include "versus_level_drop_to_floor.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

// 0x9e0f0
__declspec(noinline) FVector FBox::GetExtent() const
{
    return (Max - Min) * 0.5f;
}

// 0x500c0
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(Y, X) * (FLOAT)MAXWORD / (2.f * 3.1415926535897932f));
    R.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (FLOAT)MAXWORD
                    / (2.f * 3.1415926535897932f));
    R.Roll = 0;
    return R;
}
