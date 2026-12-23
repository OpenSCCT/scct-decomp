// ubi_thread_stopping.cpp -- how the game service's thread asks whether to stop
//
// Class, method and member names are ours, except those of the Windows calls.
#include "../build.h"
#include "../ubi/ubi_arrays.h"
#include "ubi_client.h"

extern "C" __declspec(dllimport) DWORD __stdcall WaitForSingleObject(void *Object,
                                                                     DWORD Milliseconds);

#define WAIT_TIMEOUT 0x102

// FUbiThread::IsStopping: waits this long for someone to ask the thread to stop.
bool FUbiThread::IsStopping(DWORD Milliseconds)
{
    if (WaitForSingleObject(StopEvent, Milliseconds) == WAIT_TIMEOUT)
        return false;
    return true;
}
