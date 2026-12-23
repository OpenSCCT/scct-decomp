// string_output_device_serialize.cpp -- the output device that gathers its text in a string
#include "../build.h"
#include "../../unreal_types.h"
#include "string_output_device.h"

// FStringOutputDevice::Serialize
void FStringOutputDevice::Serialize(const TCHAR *Text, EName Event)
{
    *this += Text;
}
