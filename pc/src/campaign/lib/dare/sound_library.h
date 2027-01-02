// sound_library.h -- the exported functions of the sound library its C++ files call
#ifndef CAMPAIGN_LIB_DARE_SOUND_LIBRARY_H
#define CAMPAIGN_LIB_DARE_SOUND_LIBRARY_H

#include "../../core/windows_types.h"

// The function names are exports of the program. Real numbers are 16.16 fixed point.

extern "C" {
#include "options.h"
#include "snderr.h"
#include "sndspace.h"
#include "sndthread.h"
#include "sndtimer.h"
#include "sndvolume.h"
#include "sndxdmic.h"

int __stdcall SND_fn_iSoundDriverBusy(int eErrNum);
void *__stdcall SND_fn_pvMallocSnd(unsigned long size);
    void *__stdcall SND_fn_pvReAllocSnd(void *pvPtr, unsigned long ulNbBytes);
void __stdcall SND_fn_vFreeSnd(void *memory);
void __stdcall SND_fn_vMemsetSnd(void *memory, int value, unsigned long size);
void __stdcall SND_fn_vMemCopySnd(void *target, const void *source, unsigned long size);
void __stdcall SND_fn_vMemMoveSnd(void *target, const void *source, unsigned long size);
SndReal __stdcall SND_fn_rGetCurrentTime(long lTimerId);
unsigned long __cdecl SND_fn_ulGetResourceNbChannel(const void *resource);
}

#define SAFE_RELEASE(object)   \
    if (object) {              \
        (object)->Release();   \
        (object) = 0;          \
    }

#endif
