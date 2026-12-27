// corona_vertex_stream_constructor.cpp -- the constructor of a corona's vertex stream

#include "../build.h"
#include "../../unreal_types.h"
#include "../object/cache_ids.h"
#include "../render/render_streams.h"
#include "../render/sprite_vertex_stream.h"

#pragma pack(push, 4)

struct FVertexComponent;

#pragma pack(pop)

// FCoronaVertexStream::FCoronaVertexStream
__declspec(noinline) FCoronaVertexStream::FCoronaVertexStream()
{
    CacheId = MakeCacheID(CID_RenderVertices);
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
