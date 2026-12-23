// versus_raw_color_stream_stride.cpp -- the size of one vertex of a stream of vertex colors
//
// The class is known by its vtable at 0x10c037ac. Slot names follow what their callers do.

#include "versus_build.h"
#include "unreal_types.h"

typedef unsigned __int64 QWORD;

struct FColor {
    BYTE B, G, R, A;
};

class FRenderResource {
public:
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
};

class FVertexStream : public FRenderResource {
public:
    virtual INT GetStride() = 0;
};

// A stream of vertex colors.
class FRawColorStream : public FVertexStream {
public:
    virtual INT GetStride();
};

// 0x112940: slot 2 of FRawColorStream
INT FRawColorStream::GetStride()
{
    return sizeof(FColor);
}
