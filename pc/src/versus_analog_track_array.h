// versus_analog_track_array.h -- one bone's compressed animation keys
//
// The layout is AnalogTrack's in versus_mesh_animation.h, with the destructor declared so that
// the arrays of tracks call it. Its RVA is 0xc39d0.
#ifndef VERSUS_ANALOG_TRACK_ARRAY_H
#define VERSUS_ANALOG_TRACK_ARRAY_H

#include "versus_build.h"
#include "unreal_types.h"
#include "versus_static_mesh_arrays.h"

struct FCompressedQuatKey { short X, Y, Z, W; };
struct FCompressedVectorKey { short X, Y, Z; };

struct AnalogTrack {
    ~AnalogTrack();

    DWORD Flags;
    TArray<FCompressedQuatKey> KeyQuat;
    TArray<FCompressedVectorKey> KeyPos;
    TArray<short> KeyTime;
};

#endif
