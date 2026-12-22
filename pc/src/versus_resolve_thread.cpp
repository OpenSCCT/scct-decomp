// versus_resolve_thread.cpp -- the thread that looks up a host name
//
// The function and lock names are invented; versus_resolve_info.cpp starts the thread.
#include "versus_ipdrv_links.h"
#include "versus_app_from_ansi.h"

struct CRITICAL_SECTION {
    BYTE unk_0[0x18];
};

extern "C" {
__declspec(dllimport) void __stdcall EnterCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);
}

INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

enum { WSAHOST_NOT_FOUND = 11001, WSANO_DATA = 11004 };
enum { RESOLVE_TRIES = 3, RESOLVE_RETRY_DELAY = 1000 };

// The lock the lookup threads take turns with.
struct FResolveLock {
    CRITICAL_SECTION *Section;

    void Lock() { EnterCriticalSection(Section); }
    void Unlock() { LeaveCriticalSection(Section); }
};

extern FResolveLock *GResolveLock;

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
