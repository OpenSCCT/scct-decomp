// versus_resolve_info_link.cpp -- FResolveInfo's constructor, linked in as context
//
// Never a unit of its own. The body follows retail 0x180480: it fills the record and starts the
// thread that looks the host name up.
#include "versus_ipdrv_links.h"

struct CRITICAL_SECTION {
    BYTE unk_0[0x18];
};

extern "C" {
__declspec(dllimport) void __stdcall InitializeCriticalSection(CRITICAL_SECTION *Section);
__declspec(dllimport) void *__stdcall CreateThread(void *Attributes, DWORD StackSize,
                                                   DWORD (__stdcall *Start)(void *), void *Arg,
                                                   DWORD Flags, DWORD *ThreadId);
__declspec(dllimport) int __stdcall CloseHandle(void *Handle);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
}

void appMemcpy(void *Dest, const void *Src, INT Count);
DWORD __stdcall ResolveThreadEntry(void *Arg);

struct FResolveLock {
    CRITICAL_SECTION *Section;

    FResolveLock()
    {
        Section = new CRITICAL_SECTION;
        InitializeCriticalSection(Section);
    }
};

extern FResolveLock *GResolveLock;

__declspec(noinline) FResolveInfo::FResolveInfo(const TCHAR *InHostName)
{
    if (!GResolveLock)
        GResolveLock = new FResolveLock;
    appMemcpy(HostName, appToAnsi(InHostName), wcslen(InHostName) + 1);
    *Error = 0;
    bWorking = 1;
    // The thread's own id lands in the flag that says it is still at work.
    void *Thread = CreateThread(0, 0, ResolveThreadEntry, this, 0, (DWORD *)&bWorking);
    CloseHandle(Thread);
}
