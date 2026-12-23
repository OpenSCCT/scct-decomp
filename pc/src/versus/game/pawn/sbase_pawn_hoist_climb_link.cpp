// sbase_pawn_hoist_climb_link.cpp -- what ASBasePawn::FindHoistClimbType calls and
// game/pawn/sbase_pawn_hoist_type_link.cpp does not hold, linked in as context
#define VERSUS_VECTOR_IS_ZERO_CALLED   // retail calls the copy out of line
#include "../objects/ledge_types.h"

extern "C" double atan2(double, double);

// FVector::Rotation: the pitch and yaw a vector points at.
__declspec(noinline) FRotator FVector::Rotation()
{
    FRotator Result;
    Result.Yaw = (INT)((FLOAT)atan2(Y, X) * 10430.378f);
    Result.Pitch = (INT)((FLOAT)atan2(Z, (FLOAT)sqrt(X * X + Y * Y)) * 10430.378f);
    Result.Roll = 0;
    return Result;
}
