// string_output_device_serialize.cpp -- the output device that gathers its text in a string
#include "../build.h"
#include "../../unreal_types.h"
#include "output_device.h"

// The dynamic string; its members are units of core/string.cpp.
class FString {
public:
    FString &operator+=(const TCHAR *Str);

    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FStringOutputDevice : public FString, public FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event);
};

// FStringOutputDevice::Serialize
void FStringOutputDevice::Serialize(const TCHAR *Text, EName Event)
{
    *this += Text;
}
