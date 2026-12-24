// output_device.h -- FOutputDevice, everything that takes lines of log text
#ifndef CAMPAIGN_CORE_OUTPUT_DEVICE_H
#define CAMPAIGN_CORE_OUTPUT_DEVICE_H

#define UNREAL_OUTPUT_H                 // this header takes the place of unreal_output.h

#include "../object/name.h"

// The table holds one function: writes one line under the name of its event. FFrame is an output device too,
// so that a script error is logged with the place where it happened.
class __declspec(novtable) FOutputDevice {
public:
    virtual void Serialize(const TCHAR *V, EName Event) = 0;

    // The functions that name no event write under NAME_Log.
    void Log(const TCHAR *S);
    void Log(EName Event, const TCHAR *S);          // unproved
    void Log(const FString &S);                     // unproved
    void Logf(EName Event, const TCHAR *Fmt, ...);
    void Logf(const TCHAR *Fmt, ...);
};

// Collects the text in a string.
class FStringOutputDevice : public FOutputDevice, public FString {
public:
    FStringOutputDevice(const TCHAR *InStr = L"") : FString(InStr) {}
    void Serialize(const TCHAR *Data, EName Event);
};

extern FOutputDevice *GLog;     // the log
extern FOutputDevice *GError;   // reports a fatal error and does not come back
extern FOutputDevice *GNull;    // discards everything

#endif // CAMPAIGN_CORE_OUTPUT_DEVICE_H
