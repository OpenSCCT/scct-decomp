// online_threads.cpp -- the thread object behind the game's ubi.com client
//
// All names are invented, except those of the Windows calls.
#include "online_threads.h"

#define S_FALSE 1
#define E_POINTER ((INT)0x80004003)
#define E_FAIL ((INT)0x80004005)
#define CREATE_SUSPENDED 4
#define STILL_ACTIVE 0x103
#define WAIT_TIMEOUT 0x102
#define HRESULT_FROM_WIN32(X) ((INT)(X) <= 0 ? (INT)(X) : (INT)(((X) & 0xffff) | 0x80070000))

// FOnlineThread::~FOnlineThread: closes the three handles.
FOnlineThread::~FOnlineThread()
{
    CloseHandle(Thread);
    CloseHandle(StopEvent);
    CloseHandle(DoneEvent);
}

// FOnlineThread::GetThread: the handle of the running thread.
HANDLE FOnlineThread::GetThread()
{
    return Thread;
}

// FOnlineThread::GetDoneEvent: the event that the thread sets when it ends.
HANDLE FOnlineThread::GetDoneEvent()
{
    return DoneEvent;
}

// FOnlineThread::GetExitCode: what the finished thread returned. A running one has no code yet.
INT FOnlineThread::GetExitCode(DWORD *OutCode)
{
    if (!OutCode) {
        return E_POINTER;
    }
    if (WaitForSingleObject(DoneEvent, 0)) {
        if (!Thread) {
            return E_FAIL;
        }
        *OutCode = STILL_ACTIVE;
        return S_FALSE;
    }
    *OutCode = ExitCode;
    return 0;
}

// FOnlineThread::IsStopping: waits this long for someone to ask the thread to stop.
bool FOnlineThread::IsStopping(DWORD Milliseconds)
{
    bool bStopping = WaitForSingleObject(StopEvent, Milliseconds) != WAIT_TIMEOUT;
    return bStopping;
}

// FOnlineThread::SignalStop: asks the thread to stop.
void FOnlineThread::SignalStop()
{
    SetEvent(StopEvent);
}

// FOnlineThread::WaitForStop: waits this long for the thread to finish.
INT FOnlineThread::WaitForStop(DWORD Milliseconds)
{
    WaitForSingleObject(DoneEvent, Milliseconds);
    DWORD Code = 0;
    GetExitCode(&Code);
    return Code;
}

// FOnlineThread::Close: makes the object ready for another thread.
INT FOnlineThread::Close()
{
    int bClosed = CloseHandle(Thread);
    Thread = 0;
    bClosed &= ResetEvent(StopEvent);
    bClosed &= ResetEvent(DoneEvent);
    return bClosed ? 0 : E_FAIL;
}

// FOnlineThread::SetAffinityMask: names the processors on which the next thread may run.
void FOnlineThread::SetAffinityMask(DWORD Mask)
{
    AffinityMask = Mask;
}

// FOnlineThread::SetStackSize: sets the stack of the next thread.
void FOnlineThread::SetStackSize(DWORD Size)
{
    StackSize = Size;
}

// FOnlineThread::ThreadMain: runs the object in its new thread.
// BUG: Windows expects a function that removes its argument.
DWORD FOnlineThread::ThreadMain(void *Parameter)
{
    FOnlineThread *Thread = (FOnlineThread *)Parameter;
    ResetEvent(Thread->DoneEvent);
    Thread->ExitCode = 0;
    DWORD ExitCode = Thread->Run();
    Thread->ExitCode = ExitCode;
    SetEvent(Thread->DoneEvent);
    return ExitCode;
}

// FOnlineThread::Create: starts the thread, unless it exists.
INT FOnlineThread::Create(bool bSuspended, HANDLE *OutThread)
{
    if (Thread) {
        return E_FAIL;
    }
    if (!StopEvent) {
        StopEvent = CreateEventW(0, 1, 0, 0);
        if (!StopEvent) {
            return HRESULT_FROM_WIN32(GetLastError());
        }
    }
    Thread = CreateThread(0, StackSize, (DWORD (__stdcall *)(void *))ThreadMain, this,
                          bSuspended ? CREATE_SUSPENDED : 0, &ThreadId);
    if (Thread) {
        SetThreadPriority(Thread, 0);
    }
    if (AffinityMask != 1) {
        SetThreadAffinityMask(Thread, AffinityMask);
    }
    if (OutThread) {
        *OutThread = Thread;
    }
    if (!Thread) {
        return HRESULT_FROM_WIN32(GetLastError());
    }
    return 0;
}

// FOnlineLoginThread::FOnlineLoginThread
FOnlineLoginThread::FOnlineLoginThread()
{
}

// FOnlineChatThread::FOnlineChatThread
FOnlineChatThread::FOnlineChatThread()
{
}

// FOnlineAddressThread::FOnlineAddressThread
FOnlineAddressThread::FOnlineAddressThread()
{
}
