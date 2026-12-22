// versus_string_output_device_serialize.cpp -- the output device that gathers its text in a string
#include "versus_build.h"
#include "unreal_types.h"

// The dynamic string; its members are units of versus_vd1_item_0005.cpp.
class FString {
public:
    FString &operator+=(const TCHAR *Str);

    TCHAR *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event) = 0;
};

class FStringOutputDevice : public FString, public FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
};

// FStringOutputDevice::Serialize
void FStringOutputDevice::Serialize(const TCHAR *Text, INT Event)
{
    *this += Text;
}
