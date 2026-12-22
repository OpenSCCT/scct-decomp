// versus_sbase_hud_shut_down_link.cpp -- the script event that ends the HUD's shut-down (retail
// 0x1fb540), kept a call, as context for ASHud::UnkFunc_10af76c0
#include "versus_sbase_hud_layout.h"

// ASHud::eventStopHudShutDown
__declspec(noinline) void ASHud::eventStopHudShutDown()
{
    ProcessEvent(FindFunctionChecked(NAME_StopHudShutDown, 0), 0, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_HudShutDownEvent(ASHud *Hud)
{
    Hud[0].eventStopHudShutDown();
    Hud[1].eventStopHudShutDown();
}
