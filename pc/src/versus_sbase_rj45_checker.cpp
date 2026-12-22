// versus_sbase_rj45_checker.cpp -- the network cable checker of SBase
#include "versus_sbase_devices_layout.h"

// guess: the error event's type for an unplugged cable
#define LAN_ERROR_CABLE 4

// ASRJ45Checker::TimerNative: reports a lost connection once.
void ASRJ45Checker::execTimerNative(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;

    if (PreviousState != 1)
        GTravelNotifyObject->eventErrorEventLAN(LAN_ERROR_CABLE);
    PreviousState = 1;
}
