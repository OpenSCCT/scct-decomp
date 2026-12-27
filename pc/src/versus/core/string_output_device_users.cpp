// string_output_device_users.cpp -- an ordinary caller for ~FStringOutputDevice
//
// Scaffolding for the link, not part of the units.
#include "string_output_device.h"

void DestroyOutputString(FStringOutputDevice *Device)
{
    Device->~FStringOutputDevice();
}
void (*GDestroyOutputString)(FStringOutputDevice *) = &DestroyOutputString;
