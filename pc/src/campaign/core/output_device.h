// output_device.h -- an output device that collects text in a string
#ifndef CAMPAIGN_CORE_OUTPUT_DEVICE_H
#define CAMPAIGN_CORE_OUTPUT_DEVICE_H

#include "containers.h"
#include "../script/script_frame.h"

class FStringOutputDevice : public FOutputDevice, public FString {
public:
    FStringOutputDevice(const TCHAR *InStr = (const TCHAR *)L"") : FString(InStr) {}
    void Serialize(const TCHAR *Data, EName Event);
};

#endif // CAMPAIGN_CORE_OUTPUT_DEVICE_H
