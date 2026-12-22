// versus_sbase_smoke_event_link.cpp -- the script event the smoke cloud sends, for the link only
#include "versus_sbase_smoke_tick.h"

struct ASSmokeEmitter_eventDetectedSPlayerController_Parms {
    ASPlayerController *Target;
};

// ASSmokeEmitter::eventDetectedSPlayerController, 0x19a210
void ASSmokeEmitter::eventDetectedSPlayerController(ASPlayerController *Target)
{
    ASSmokeEmitter_eventDetectedSPlayerController_Parms Parms;
    Parms.Target = Target;
    ProcessEvent(FindFunctionChecked(NAME_DetectedSPlayerController, 0), &Parms, 0);
}
