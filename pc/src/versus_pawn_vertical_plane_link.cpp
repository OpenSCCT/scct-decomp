// versus_pawn_vertical_plane_link.cpp -- what a pawn on a fence calls, linked in as context
//
// The two events follow their recorded units (versus_script_event_wide_thunks.cpp and
// versus_script_event_parameter_thunks.cpp). Never a unit.
#include "versus_pawn_physics_layout.h"

struct AController_eventMyNotifyLanded_Parms {
    FVector HitNormal;
    FLOAT   TimeLeft;
    AActor *LandedOn;
    UBOOL   ReturnValue;
};

__declspec(noinline) UBOOL AController::eventMyNotifyLanded(FVector HitNormal, FLOAT TimeLeft,
                                                            AActor *LandedOn)
{
    AController_eventMyNotifyLanded_Parms Parms;
    Parms.ReturnValue = 0;
    Parms.HitNormal = HitNormal;
    Parms.TimeLeft = TimeLeft;
    Parms.LandedOn = LandedOn;
    ProcessEvent(FindFunctionChecked(NAME_MyNotifyLanded, 0), &Parms, 0);
    return Parms.ReturnValue;
}


struct AController_eventFenceTop_Parms {
    FVector  Position;
    FRotator Facing;
};

__declspec(noinline) void AController::eventFenceTop(FVector Position, FRotator Facing)
{
    AController_eventFenceTop_Parms Parms;
    Parms.Position = Position;
    Parms.Facing = Facing;
    ProcessEvent(FindFunctionChecked(NAME_FenceTop, 0), &Parms, 0);
}
