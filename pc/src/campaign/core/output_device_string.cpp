// output_device_string.cpp -- a string as a line of the log, under the name of an event
#include "output_device.h"

// FOutputDevice::Log for a string and an event (0x3ce030): writes the line unless the event is left out of the log.
// A method in retail. It stands here as a function with the same registers because output_device.h does not declare
// it: void Log(EName Event, const FString &S). Once the class has that line this becomes the method.
void __fastcall LogStringUnderEvent(FOutputDevice *Device, INT, EName Event, const FString &S)
{
    if (!FName::SafeSuppressed(Event))
        Device->Serialize(*S, Event);
}
