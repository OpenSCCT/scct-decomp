// string_output_device_construct.h -- FStringOutputDevice's constructor, for the code that has it in line
#ifndef VERSUS_CORE_STRING_OUTPUT_DEVICE_CONSTRUCT_H
#define VERSUS_CORE_STRING_OUTPUT_DEVICE_CONSTRUCT_H

#include "string_output_device.h"

inline FStringOutputDevice::FStringOutputDevice(const TCHAR *InStr)
    : FString(InStr)
{
}

#endif // VERSUS_CORE_STRING_OUTPUT_DEVICE_CONSTRUCT_H
