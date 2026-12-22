// versus_sbase_mine_laser_event_link.cpp -- the script event of a laser mine (retail 0x194770),
// kept a call, as context for ASMineLaser::execCheckPresence

// ULevel::SpawnActor was compiled with FName declared a structure, which its caller follows.
struct FName;

#include "versus_sbase_hud_layout.h"

// ASMineLaser::eventDetectedPawnInLaser
__declspec(noinline) void ASMineLaser::eventDetectedPawnInLaser()
{
    ProcessEvent(FindFunctionChecked(NAME_DetectedPawnInLaser, 0), 0, 0);
}

// Scaffolding for the link, not part of the unit.
void Driver_MineLaserEvent(ASMineLaser *Mine)
{
    Mine[0].eventDetectedPawnInLaser();
    Mine[1].eventDetectedPawnInLaser();
}
