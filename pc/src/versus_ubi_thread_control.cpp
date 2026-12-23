// versus_ubi_thread_control.cpp -- how the game service's thread object is stopped and asked
//
// Class, method and member names are ours, except those of the Windows calls.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"

extern "C" {
__declspec(dllimport) int __stdcall SetEvent(void *Event);
__declspec(dllimport) DWORD __stdcall WaitForSingleObject(void *Object, DWORD Milliseconds);
}

#define S_FALSE 1
#define E_POINTER ((INT)0x80004003)
#define E_FAIL ((INT)0x80004005)
#define STILL_ACTIVE 0x103

// FUbiThread::GetExitCode: what the finished thread returned. A running one has no code yet.
INT FUbiThread::GetExitCode(DWORD *OutCode)
{
    if (!OutCode)
        return E_POINTER;
    if (WaitForSingleObject(DoneEvent, 0)) {
        if (!Thread)
            return E_FAIL;
        *OutCode = STILL_ACTIVE;
        return S_FALSE;
    }
    *OutCode = ExitCode;
    return 0;
}

// FUbiThread::SignalStop
void FUbiThread::SignalStop()
{
    SetEvent(StopEvent);
}

// FUbiThread::WaitForStop: waits this long for the thread to finish.
INT FUbiThread::WaitForStop(DWORD Milliseconds)
{
    WaitForSingleObject(DoneEvent, Milliseconds);
    DWORD Code = 0;
    GetExitCode(&Code);
    return Code;
}

// FUbiThread::SetPriority
void FUbiThread::SetPriority(INT InPriority)
{
    Priority = InPriority;
}
