// versus_tazer_emitter_link.cpp -- link context for ASTazerEmitter::Tick
//
// Never a unit of its own. FVector::Rotation is recorded from versus_vd4_item_0204.cpp, which also
// defines functions that other context files define.
#include "versus_sbase_defense_layout.h"

extern "C" double __cdecl atan2(double Y, double X);
#pragma intrinsic(sqrt, atan2)

#define PI 3.1415926535897932f
#define MAXWORD 0xffff

// FVector::Rotation (retail 0x500c0)
FRotator FVector::Rotation()
{
    FRotator R;
    R.Yaw = (INT)((FLOAT)atan2(Y, X) * (FLOAT)MAXWORD / (2.f * PI));
    R.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * (FLOAT)MAXWORD / (2.f * PI));
    R.Roll = 0;
    return R;
}
