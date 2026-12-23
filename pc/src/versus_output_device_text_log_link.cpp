// versus_output_device_text_log_link.cpp -- the plain text log call, linked in as context
//
// Its body gives the callers of FOutputDevice::Logf the register the link passes the device in.
// The bodies follow the recorded units versus-outputdevice-logf-text and versus-vd-121c0.
// Never a unit of its own.
#include "versus_core_natives.h"
#include "versus_malloc.h"
#include "versus_core_globals.h"

typedef char *va_list;
#define va_start(List, Last) (List = (va_list)&Last + sizeof(Last))

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
                                                         const TCHAR *Format, va_list Args);

extern UBOOL GNamesInitialized;
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);

// 0x121c0
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param)
{
    const TCHAR *Start = Stream;
    if (*Stream) {
        while ((Start = appStrfind(Start + 1, Param)) != 0) {
            if (Start > Stream && (Start[-1] == '-' || Start[-1] == '/'))
                return 1;
        }
    }
    return 0;
}

enum { NAME_Log = 588, NameFlag_Suppressed = 0x1000 };

// 0x118d0
void FOutputDevice::Logf(const TCHAR *Format, ...)
{
    if (!GNamesInitialized || !(FName_Names(NAME_Log)->Flags & NameFlag_Suppressed)) {
        TCHAR *Buffer = (TCHAR *)GMalloc->Malloc(0x10000, L"new");
        va_list Args;
        va_start(Args, Format);
        _vsnwprintf(Buffer, 0x8000, Format, Args);
        Serialize(Buffer, (EName)NAME_Log);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}
