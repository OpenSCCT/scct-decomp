// sound_request.h -- one sound that asks for a source
#ifndef VERSUS_SOUND_SOUND_REQUEST_H
#define VERSUS_SOUND_SOUND_REQUEST_H

#include "../../unreal_types.h"

class AActor;

// The layout is the one the sound subsystem fills in; the names are invented.
struct FSoundRequest {
    AActor *Actor;
    FLOAT   Priority;                   // +0x4
    DWORD   Flags;                      // +0x8, SOURCE_ values
    INT     Id;                         // +0xc
};

#endif
