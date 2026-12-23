// analog_track_types.h -- one bone's animation keys and the arrays that hold them
#include "../math/core_math_functions.h"

#ifndef VERSUS_MESH_ANALOG_TRACK_TYPES_H
#define VERSUS_MESH_ANALOG_TRACK_TYPES_H

#include "../build.h"
#include "../core/archive_bytes.h"
#include "../math/core_math.h"
#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"
#include "animation_keys.h"
#include "mesh_animation_data.h"

// The array serializers: 0xc2830 for FQuat, 0x86bb0 for FVector, 0x85dd0 for FLOAT, 0xcd780 for
// FCompressedQuatKey, 0xc1140 for FCompressedVectorKey and 0x99710 for short.
template <class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

#endif
