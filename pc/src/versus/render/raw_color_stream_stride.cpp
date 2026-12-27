// raw_color_stream_stride.cpp -- the size of one vertex of a stream of vertex colors
//
// The class is known by its vtable at 0x10c037ac. Slot names follow what their callers do.

#include "../build.h"
#include "../../unreal_types.h"
#include "../math/core_math.h"
#include "raw_streams.h"

// 0x112940: slot 2 of FRawColorStream
INT FRawColorStream::GetStride()
{
    return sizeof(FColor);
}
