// versus_pawn_ledge_link.cpp -- what a pawn on a ledge calls, linked in as context
//
// The events follow their recorded units (versus_script_event_mixed_thunks.cpp and
// versus_script_event_thunks.cpp). Never a unit.
#include "versus_pawn_ledge_layout.h"

struct AController_eventChangeLedge_Parms {
    INT     Corner;
    FVector First;
    FVector Second;
};

__declspec(noinline) void AController::eventChangeLedge(INT Corner, FVector First, FVector Second)
{
    AController_eventChangeLedge_Parms Parms;
    Parms.Corner = Corner;
    Parms.First = First;
    Parms.Second = Second;
    ProcessEvent(FindFunctionChecked(NAME_ChangeLedge, 0), &Parms, 0);
}

struct AController_eventTopPipe_Parms {
    UBOOL bLeft;
};

__declspec(noinline) void AController::eventTopPipe(UBOOL bLeft)
{
    AController_eventTopPipe_Parms Parms;
    Parms.bLeft = bLeft;
    ProcessEvent(FindFunctionChecked(NAME_TopPipe, 0), &Parms, 0);
}
