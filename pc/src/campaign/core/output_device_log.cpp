// output_device_log.cpp -- lines without a format for the log
#include "containers.h"
#include "output_device.h"

// FOutputDevice::Log: one line under the name Event
void FOutputDevice::Log(EName Event, const TCHAR *S)
{
    if (!FName::SafeSuppressed(Event))
        Serialize(S, Event);
}

// FOutputDevice::Log: one line of the log
void FOutputDevice::Log(const TCHAR *S)
{
    if (!FName::SafeSuppressed(NAME_Log))
        Serialize(S, NAME_Log);
}

// FOutputDevice::Log: one line of the log
void FOutputDevice::Log(const FString &S)
{
    if (!FName::SafeSuppressed(NAME_Log))
        Serialize(*S, NAME_Log);
}
