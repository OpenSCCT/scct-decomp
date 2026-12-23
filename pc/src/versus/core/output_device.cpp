// output_device.cpp -- FOutputDevice's plain text logging

#include "../build.h"
#include "misc.h"
#include "../../unreal_types.h"
#include "string_output_device.h"
#include <stdarg.h>

// FStringOutputDevice::Serialize
void FStringOutputDevice::Serialize(const TCHAR *Text, EName Event)
{
    *this += Text;
}

// FOutputDevice::Log
__declspec(noinline) void FOutputDevice::Log(EName Event, const TCHAR *Text)
{
    if (!FName::SafeSuppressed(Event))
        Serialize(Text, Event);
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

// FOutputDevice::Log
__declspec(noinline) void FOutputDevice::Log(const TCHAR *Text)
{
    if (!FName::SafeSuppressed(NAME_Log))
        Serialize(Text, NAME_Log);
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

// FOutputDevice::Log
__declspec(noinline) void FOutputDevice::Log(const FString &Text)
{
    if (!FName::SafeSuppressed(NAME_Log))
        Serialize(*Text, NAME_Log);
    if (!ParseParam(GCmdLine, L"NOFLUSH"))
        Flush();
}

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

// Scaffolding for the link, not part of the units.
void Driver_Log(FOutputDevice *Out, EName Event, const TCHAR *Text, const FString &String)
{
    Out->Log(Event, Text);
    Out->Log(Text);
    Out->Log(String);
    Out->Log(Event, Text + 1);
    Out->Log(Text + 1);
    Out->Log((&String)[1]);
}

void Driver_Logf(FOutputDevice *Out, INT Value)
{
    Out->Logf(L"%i", Value);
    Out->Logf(L"%i, %i", Value, Value);
}
