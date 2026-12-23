// versus_resolve_info.cpp -- looking up a host name on a thread of its own
#include "versus_ipdrv_links.h"
#include "versus_critical_lock.h"

extern "C" {
__declspec(dllimport) void *__stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                   DWORD (__stdcall *Start)(void *), void *Arg,
                                                   DWORD Flags, DWORD *ThreadId);
__declspec(dllimport) int __stdcall CloseHandle(void *Handle);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
}

void appMemcpy(void *Dest, const void *Src, INT Count);
DWORD __stdcall ResolveThreadEntry(void *Arg);

extern FCriticalLock *GResolveLock;

// FResolveInfo::FResolveInfo: fills the record and starts the thread.
FResolveInfo::FResolveInfo(const TCHAR *InHostName)
{
    if (!GResolveLock)
        GResolveLock = new FCriticalLock;
    appMemcpy(HostName, appToAnsi(InHostName), wcslen(InHostName) + 1);
    *Error = 0;
    bWorking = 1;
    // The thread's own id lands in the flag that says it is still at work.
    void *Thread = CreateThread(0, 0, ResolveThreadEntry, this, 0, (DWORD *)&bWorking);
    CloseHandle(Thread);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_ResolveInfo(const TCHAR **HostNames)
{
    Escape(new (L"InternetLinkResolve") FResolveInfo(HostNames[0]));
    Escape(new (L"InternetLinkResolve") FResolveInfo(HostNames[1]));
    Escape(&GMalloc);
}
