// resolve_info.cpp -- looking up a host name on a thread of its own
//
// The names of the thread function and of the lock are invented.
#include "ipdrv_links.h"
#include "../core/critical_lock.h"
#include "../core/core_globals.h"
#include "../core/app_from_ansi.h"

extern "C" {
__declspec(dllimport) void *__stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                   DWORD (__stdcall *Start)(void *), void *Arg,
                                                   DWORD Flags, DWORD *ThreadId);
__declspec(dllimport) int __stdcall CloseHandle(void *Handle);
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
}

enum { WSAHOST_NOT_FOUND = 11001, WSANO_DATA = 11004 };
enum { RESOLVE_TRIES = 3, RESOLVE_RETRY_DELAY = 1000 };

void appMemcpy(void *Dest, const void *Src, INT Count);
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);
DWORD __stdcall ResolveThreadEntry(void *Arg);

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

// ResolveThreadEntry: fills in the address, or the reason why there is none.
DWORD __stdcall ResolveThreadEntry(void *Arg)
{
    FResolveInfo *Info = (FResolveInfo *)Arg;
    bool bLocked;
    INT Error = 0;
    Info->Addr.S_un.S_addr = 0;
    for (INT i = 0; i < RESOLVE_TRIES; i++) {
        bLocked = true;
        GResolveLock->Lock();
        hostent *Host = gethostbyname(Info->HostName);
        if (Host) {
            if (Host->h_addrtype != AF_INET)
                break;
            Info->Addr = *(in_addr *)(*Host->h_addr_list);
            goto Done;
        }
        Error = WSAGetLastError();
        if (Error == WSAHOST_NOT_FOUND || Error == WSANO_DATA)
            break;
        bLocked = false;
        GResolveLock->Unlock();
        Sleep(RESOLVE_RETRY_DELAY);
    }
    appSprintf(Info->Error, L"Can't find host %s (%s)", appAnsiToText(Info->HostName, 0),
               SocketErrorText(Error));
Done:
    Info->bWorking = 0;
    if (bLocked)
        GResolveLock->Unlock();
    return 0;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *Address);

void Driver_ResolveInfo(const TCHAR **HostNames)
{
    Escape(new (L"InternetLinkResolve") FResolveInfo(HostNames[0]));
    Escape(new (L"InternetLinkResolve") FResolveInfo(HostNames[1]));
    Escape(&GMalloc);
}
