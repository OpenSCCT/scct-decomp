// cruise_missile_methods.cpp -- AECruiseMissile: states of the missile
#include "../../script/script_frame.h"
#include "cruise_missile.h"

// AECruiseMissile::execSwitchState: script native. Changes the state of the missile.
void AECruiseMissile::execSwitchState(FFrame &Stack, void *const Result)
{
    P_GET_BYTE(NewState);
    P_FINISH;
    SwitchState((eMissileState)NewState);
}
