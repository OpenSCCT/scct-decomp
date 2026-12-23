// versus_esb_vertex_stream.cpp -- how the vertex stream of a soft body describes its vertices
#include "versus_esb_classes.h"
#include "versus_cache_ids.h"

// FRainVertexStream::GetComponents: a position, a normal and texture coordinates
INT FRainVertexStream::GetComponents(FVertexComponent *Components)
{
    Components[0].Type = 1;
    Components[0].Function = 0;
    Components[1].Type = 1;
    Components[1].Function = 1;
    Components[2].Type = 2;
    Components[2].Function = 4;
    return 3;
}

// FRainVertexStream::GetRawStreamData
void FRainVertexStream::GetRawStreamData(void **Dest, INT FirstVertex)
{
    *Dest = &Vertices(FirstVertex);
}

// Scaffolding for the link, not part of the unit.
// FRainVertexStream::FRainVertexStream (0x1fd4e0)
FRainVertexStream::FRainVertexStream() { CacheId = GCacheIdCounter++ * 0x100 + 0xe1; }
void Escape(void *);
void Driver_EsbVertexStream(EInternal *Memory) { Escape(new (Memory) FRainVertexStream); }
