// versus_core_output_device.h -- FOutputDevice, everything that takes lines of log text
#ifndef VERSUS_CORE_OUTPUT_DEVICE_H
#define VERSUS_CORE_OUTPUT_DEVICE_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"

class FString;

// Two virtual functions (table at 0x10c0e3f8). The first writes one line under the name of its event.
class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, EName Event) = 0;
    virtual void Flush() {}

    // The functions that name no event write under NAME_Log.
    void Log(const TCHAR *Text);
    void Log(EName Event, const TCHAR *Text);
    void Log(const FString &Text);
    void __cdecl Logf(const TCHAR *Format, ...);
    void __cdecl Logf(EName Event, const TCHAR *Format, ...);
};

extern FOutputDevice *GLog;     // the log
extern FOutputDevice *GError;   // reports a fatal error and does not come back
extern FOutputDevice *GNull;    // discards everything
extern FOutputDevice *GThrow;   // throws the text it is given; the name is invented

#endif // VERSUS_CORE_OUTPUT_DEVICE_H
