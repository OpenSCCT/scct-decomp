// analog_track_array.h -- one bone's compressed animation keys
//
// The layout is AnalogTrack's in mesh/mesh_animation.h, with the destructor declared so that
// the arrays of tracks call it. Its RVA is 0xc39d0.
#ifndef VERSUS_MESH_ANALOG_TRACK_ARRAY_H
#define VERSUS_MESH_ANALOG_TRACK_ARRAY_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../static_mesh/static_mesh_arrays.h"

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
