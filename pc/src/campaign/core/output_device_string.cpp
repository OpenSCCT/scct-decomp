// output_device_string.cpp -- a string as a line of the log, under the name of an event
#include "../object/name.h"

// VIEW: part of FOutputDevice, to be joined with output_device.h
class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, EName Event) = 0;
    void Log(EName Event, const FString &S);
};

// FOutputDevice::Log (0x3ce030): writes the line unless the event is left out of the log
void FOutputDevice::Log(EName Event, const FString &S)
{
    if (!FName::SafeSuppressed(Event))
        Serialize(*S, Event);
}
