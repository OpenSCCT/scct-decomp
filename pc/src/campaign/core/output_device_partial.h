// output_device_partial.h -- an older partial view, which output_device.h replaces
// an output device that collects text in a string
#ifndef CAMPAIGN_CORE_OUTPUT_DEVICE_H
#define CAMPAIGN_CORE_OUTPUT_DEVICE_H

#include "containers_partial.h"
#include "../script/script_frame_partial.h"

class FStringOutputDevice : public FOutputDevice, public FString {
public:
    FStringOutputDevice(const TCHAR *InStr = (const TCHAR *)L"") : FString(InStr) {}
    void Serialize(const TCHAR *Data, EName Event);
};

#endif // CAMPAIGN_CORE_OUTPUT_DEVICE_H
