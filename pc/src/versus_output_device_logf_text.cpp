// versus_output_device_logf_text.cpp -- FOutputDevice's formatted logging to the plain log event
#include "versus_core_misc.h"
#include <stdarg.h>

extern "C" __declspec(dllimport) int __cdecl _vsnwprintf(TCHAR *Buffer, unsigned int Count,
    const TCHAR *Format, va_list Args);

// FOutputDevice::Logf
__declspec(noinline) void FOutputDevice::Logf(const TCHAR *Format, ...)
{
    const INT BufferChars = 32768;
    if (!FName::SafeSuppressed(NAME_Log)) {
        TCHAR *Buffer = static_cast<TCHAR *>(GMalloc->Malloc(BufferChars * sizeof(TCHAR), L"new"));
        va_list Args;
        va_start(Args, Format);
        _vsnwprintf(Buffer, BufferChars, Format, Args);
        va_end(Args);
        Serialize(Buffer, NAME_Log);
        GMalloc->Free(Buffer);
    }
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

// Scaffolding for the link, not part of the unit.
void Driver_Logf(FOutputDevice *Out, INT Value)
{
    Out->Logf(L"%i", Value);
    Out->Logf(L"%i, %i", Value, Value);
}
