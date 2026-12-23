// string_output_device.h -- FStringOutputDevice, the output device that gathers its text in a string
#ifndef VERSUS_CORE_STRING_OUTPUT_DEVICE_H
#define VERSUS_CORE_STRING_OUTPUT_DEVICE_H

#include "output_device.h"
#include "containers.h"

// The compiler puts the output device's table pointer first and the string behind it, at 0x04.
class FStringOutputDevice : public FString, public FOutputDevice {
public:
    FStringOutputDevice(const TCHAR *InStr = L"");
    virtual void Serialize(const TCHAR *Text, EName Event);
};

#endif // VERSUS_CORE_STRING_OUTPUT_DEVICE_H
