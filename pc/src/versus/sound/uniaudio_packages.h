// uniaudio_packages.h -- what the UNIAudio subsystem uses of strings and sound packages
//
// The offsets are those of sound/sound_package_files.h, whose own basic types do not go with the
// subsystem's header. The class and member names are invented there.
#ifndef VERSUS_SOUND_UNIAUDIO_PACKAGES_H
#define VERSUS_SOUND_UNIAUDIO_PACKAGES_H

#include "uniaudio_playback.h"
#include "../engine/engine_globals.h"

class FString : public FArray {
public:
    FString(const TCHAR *In);                           // RVA 0x46c0
    FString(const FString &Other);
    ~FString();                                         // RVA 0x48b0
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
};

#include "sound_packages.h"

#endif
