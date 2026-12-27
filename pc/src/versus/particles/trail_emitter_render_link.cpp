// trail_emitter_render_link.cpp -- the constructor of a trail emitter's vertex stream
//
// Context for the link, never a unit of its own. The body follows the recorded unit at 0xc5270.
#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "trail_emitter_render_types.h"
#include "../object/cache_ids.h"

inline unsigned __int64 MakeCacheID(INT Kind) { return GCacheIdCounter++ * 0x100 + Kind; }

// RVA 0xc5270
__declspec(noinline) FTrailVertexStreamBase::FTrailVertexStreamBase()
{
    CacheId = MakeCacheID(CID_RenderVertices);
}
