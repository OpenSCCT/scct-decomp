// online_threads.h -- the threads of the game's ubi.com client
//
// The classes carry no names in the image. Theirs and those of the methods are invented. The Versus
// program has the same base class (versus/service/ubi_thread.cpp).
#ifndef CAMPAIGN_NETZ_ONLINE_THREADS_H
#define CAMPAIGN_NETZ_ONLINE_THREADS_H

#include "../core/memory_allocator.h"
#include "../lib/win32/kernel32.h"

typedef DWORD (__stdcall *FThreadFunction)(void *);

// VIEW: imports of kernel32.dll, to be joined with lib/win32/kernel32.h
extern "C" {
__declspec(dllimport) HANDLE __stdcall CreateEventW(void *Attributes, int bManualReset,
                                                    int bInitialState, const TCHAR *Name);
__declspec(dllimport) HANDLE __stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                    FThreadFunction Function, void *Parameter,
                                                    DWORD Flags, DWORD *ThreadId);
__declspec(dllimport) int __stdcall SetThreadPriority(HANDLE Thread, int Priority);
__declspec(dllimport) DWORD __stdcall SetThreadAffinityMask(HANDLE Thread, DWORD Mask);
__declspec(dllimport) int __stdcall SetEvent(HANDLE Event);
__declspec(dllimport) int __stdcall ResetEvent(HANDLE Event);
__declspec(dllimport) DWORD __stdcall GetLastError();
}

// FOnlineThread: a thread that runs until it is asked to stop.
class FOnlineThread {
public:
    FOnlineThread()
    {
        ThreadId = 0;
        Thread = 0;
        StackSize = 0;
        AffinityMask = 1;
        ExitCode = 0;
        StopEvent = CreateEventW(0, 1, 0, 0);
        DoneEvent = CreateEventW(0, 1, 0, 0);
    }
    virtual ~FOnlineThread();                               // 0x218f80
    virtual INT Create(bool bSuspended, HANDLE *OutThread);         // 0x219b80
    virtual HANDLE GetThread();                             // 0x218fb0
    virtual HANDLE GetDoneEvent();                          // 0x218fc0
    virtual INT GetExitCode(DWORD *OutCode);                // 0x218fd0
    virtual bool IsStopping(DWORD Milliseconds);            // 0x219030
    virtual void SignalStop();                              // 0x219050
    virtual INT WaitForStop(DWORD Milliseconds);            // 0x219060
    virtual INT Close();                                    // 0x219090
    virtual void SetAffinityMask(DWORD Mask);               // 0x2190d0
    virtual DWORD Run() = 0;
    virtual void SetStackSize(DWORD Size);                  // 0x2190e0

    static DWORD ThreadMain(void *Parameter);             // 0x219c30

    HANDLE StopEvent;               // 0x4
    DWORD ThreadId;                 // 0x8
    HANDLE Thread;                  // 0xc
    DWORD StackSize;                // 0x10
    HANDLE DoneEvent;               // 0x14
    DWORD AffinityMask;             // 0x18: 1 leaves the choice of the processor to Windows
    DWORD ExitCode;                 // 0x1c
};

// FOnlineLoginThread: takes the account through the login.
class FOnlineLoginThread : public FOnlineThread {
public:
    FOnlineLoginThread();                                   // 0x219130
    virtual DWORD Run();                                    // 0x219f50
};

// FOnlineChatThread: connects to a chat server.
class FOnlineChatThread : public FOnlineThread {
public:
    FOnlineChatThread();                                    // 0x219180
    virtual DWORD Run();                                    // 0x219c70
};

// FOnlineAddressThread: connects to a server that names the outside address of the computer.
class FOnlineAddressThread : public FOnlineThread {
public:
    FOnlineAddressThread();                                 // 0x2191d0
    virtual DWORD Run();                                    // 0x219cb0
};

extern FOnlineThread *GLoginThread;                         // 0x1122d35c
extern FOnlineThread *GChatThread;                          // 0x1122d360
extern FOnlineThread *GAddressThread;                       // 0x1122d364

#endif // CAMPAIGN_NETZ_ONLINE_THREADS_H
