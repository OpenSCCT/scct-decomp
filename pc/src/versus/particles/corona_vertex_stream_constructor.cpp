// corona_vertex_stream_constructor.cpp -- the constructor of a corona's vertex stream
//
// particles/corona_render.h has the same class with the constructor in the class body, for the code
// that expands it. This copy is the one the link left out of line.
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/cache_ids.h"

typedef unsigned __int64 QWORD;

#pragma pack(push, 4)

struct FVertexComponent;

class FVertexStream {
public:
    virtual QWORD GetCacheId();
};

inline QWORD MakeCacheID(INT Base) { return GCacheIdCounter++ * 256 + Base; }

class FCoronaVertexStream : public FVertexStream {
public:
    FCoronaVertexStream();
    virtual QWORD GetCacheId();

    BYTE  Vertices[4 * 0x18];
    QWORD CacheId;              // 0x64
};

#pragma pack(pop)

// FCoronaVertexStream::FCoronaVertexStream
__declspec(noinline) FCoronaVertexStream::FCoronaVertexStream()
{
    CacheId = MakeCacheID(0xe1);
}

QWORD FCoronaVertexStream::GetCacheId()
{
    return CacheId;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_117f30()
{
    FCoronaVertexStream First;
    FCoronaVertexStream Second;
    Escape(&First);
    Escape(&Second);
}
