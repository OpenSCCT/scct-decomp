// versus_ubi_thread.cpp -- the thread object behind the game service's own threads
//
// Class, method and member names are ours, except those of the Windows calls.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_memory_operators.h"

typedef void *HANDLE;
typedef int BOOL;
typedef DWORD (__stdcall *FThreadFunction)(void *);

extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateEventW(void *Attributes, BOOL bManualReset, BOOL bInitialState,
    const TCHAR *Name);
__declspec(dllimport) HANDLE __stdcall CreateThread(void *Attributes, DWORD StackSize, FThreadFunction Function,
    void *Parameter, DWORD Flags, DWORD *ThreadId);
__declspec(dllimport) BOOL __stdcall SetThreadPriority(HANDLE Thread, INT Priority);
__declspec(dllimport) BOOL __stdcall SetEvent(HANDLE Event);
__declspec(dllimport) BOOL __stdcall ResetEvent(HANDLE Event);
__declspec(dllimport) BOOL __stdcall CloseHandle(HANDLE Object);
__declspec(dllimport) DWORD __stdcall GetLastError();
}

#define E_FAIL ((INT)0x80004005)
#define CREATE_SUSPENDED 4
#define HRESULT_FROM_WIN32(X) ((INT)(X) <= 0 ? (INT)(X) : (INT)(((X) & 0xffff) | 0x80070000))

class FThread {
public:
    virtual ~FThread();
    virtual INT Create(BYTE bSuspended, HANDLE *OutThread);
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void SetSuspended(INT bSuspended);
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void SignalStop();
    virtual INT WaitForStop(DWORD Milliseconds);
    virtual INT Close();
    virtual void VirtualSlot10();
    virtual DWORD Run();

    static DWORD __stdcall ThreadMain(void *Parameter);

    HANDLE StopEvent;              // 0x4
    DWORD ThreadId;                // 0x8
    HANDLE Thread;                 // 0xc
    DWORD StackSize;               // 0x10
    HANDLE DoneEvent;              // 0x14
    INT Priority;                  // 0x18
    DWORD ExitCode;                // 0x1c
    INT unk_20;                    // 0x20
};

// FThread::~FThread
FThread::~FThread()
{
    CloseHandle(Thread);
    CloseHandle(StopEvent);
    CloseHandle(DoneEvent);
}

// FThread::Create: starts the thread, unless it exists.
INT FThread::Create(BYTE bSuspended, HANDLE *OutThread)
{
    if (Thread)
        return E_FAIL;
    if (!StopEvent) {
        StopEvent = CreateEventW(0, 1, 0, 0);
        if (!StopEvent)
            return HRESULT_FROM_WIN32(GetLastError());
    }
    Thread = CreateThread(0, StackSize, ThreadMain, this, bSuspended ? CREATE_SUSPENDED : 0, &ThreadId);
    if (Priority != 1)
        SetThreadPriority(Thread, Priority);
    if (OutThread)
        *OutThread = Thread;
    if (!Thread)
        return HRESULT_FROM_WIN32(GetLastError());
    return 0;
}

// FThread::Close: makes the object ready for another thread.
INT FThread::Close()
{
    BOOL bClosed = CloseHandle(Thread);
    Thread = 0;
    bClosed &= ResetEvent(StopEvent);
    bClosed &= ResetEvent(DoneEvent);
    return bClosed ? 0 : E_FAIL;
}

// FThread::ThreadMain
DWORD __stdcall FThread::ThreadMain(void *Parameter)
{
    FThread *Thread = (FThread *)Parameter;
    ResetEvent(Thread->DoneEvent);
    Thread->ExitCode = 0;
    if (Thread->unk_20)
        Thread->ExitCode = Thread->Run();
    else
        Thread->ExitCode = Thread->Run();
    DWORD ExitCode = Thread->ExitCode;
    SetEvent(Thread->DoneEvent);
    return ExitCode;
}
