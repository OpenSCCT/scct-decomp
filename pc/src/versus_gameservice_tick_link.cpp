// versus_gameservice_tick_link.cpp -- FUbiClient::StopThread (0x172f10), linked in as context
//
// Never a unit of its own. The function is matched in versus_ubi_client_match_info.cpp; this is the
// same body for the class as versus_gameservice.h declares it. Names are invented apart from the
// Windows calls.
#include "versus_gameservice.h"

// FUbiClient::StopThread: gives the thread three seconds.
void FUbiClient::StopThread()
{
    EnterCriticalSection(&ThreadSection);
    SignalStop();
    WaitForStop(3000);
    Close();
    bThreadRunning = 0;
    LeaveCriticalSection(&ThreadSection);
}
