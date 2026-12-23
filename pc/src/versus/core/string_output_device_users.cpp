// string_output_device_users.cpp -- an ordinary caller for ~FStringOutputDevice
//
// Compiled without link-time code generation, as other retail objects that hold an output string
// are, so the destructor keeps its ordinary convention.
// Scaffolding for the link, not part of any unit.
#include "string_output_device.h"

void DestroyOutputString(FStringOutputDevice *Device)
{
    Device->~FStringOutputDevice();
}
void (*GDestroyOutputString)(FStringOutputDevice *) = &DestroyOutputString;
