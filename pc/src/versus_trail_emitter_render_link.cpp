// versus_trail_emitter_render_link.cpp -- the constructor of a trail emitter's vertex stream
//
// Context for the link, never a unit of its own. The body follows the recorded unit at 0xc5270.
#include "versus_trail_emitter_render_types.h"

extern unsigned __int64 GCacheIdCounter;
inline unsigned __int64 MakeCacheId(INT Kind) { return GCacheIdCounter++ * 0x100 + Kind; }

// RVA 0xc5270
__declspec(noinline) FTrailVertexStreamBase::FTrailVertexStreamBase()
{
    CacheId = MakeCacheId(0xe1);
}
