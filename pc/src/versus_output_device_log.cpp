// versus_output_device_log.cpp -- FOutputDevice's plain text logging
#include "versus_core_misc.h"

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

// Scaffolding for the link, not part of the unit.
void Driver_Log(FOutputDevice *Out, EName Event, const TCHAR *Text, const FString &String)
{
    Out->Log(Event, Text);
    Out->Log(Text);
    Out->Log(String);
    Out->Log(Event, Text + 1);
    Out->Log(Text + 1);
    Out->Log((&String)[1]);
}
