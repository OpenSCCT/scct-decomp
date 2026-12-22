// versus_splayer_ledge_link.cpp -- script events and vector math, linked in as context
//
// Never a unit of its own: the ledge check takes the register conventions the link gives it from
// these bodies. The events are recorded from versus_script_event_thunks.cpp and are named after the
// script functions they call. SafeNormal follows the unit at 0x50d30.
#include "versus_splayer_ledge_layout.h"

__declspec(noinline) void ASPlayerController::eventLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_Ledge, 0), 0, 0);
}

__declspec(noinline) void ASPlayerController::eventWaistLedge(UBOOL bStanding)
{
    struct {
        UBOOL bStanding;
    } Parms;
    Parms.bStanding = bStanding;
    ProcessEvent(FindFunctionChecked(NAME_WaistLedge, 0), &Parms, 0);
}

__declspec(noinline) void ASPlayerController::eventAutoFeetLedge()
{
    ProcessEvent(FindFunctionChecked(NAME_AutoFeetLedge, 0), 0, 0);
}

__declspec(noinline) FVector FVector::SafeNormal() const
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum < 1.e-8f) {
        return GMath_Zero;
    }
    FLOAT Scale = 1.f / (FLOAT)sqrt(SquareSum);
    return FVector(X * Scale, Y * Scale, Z * Scale);
}
