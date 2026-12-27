// cache_ids.h -- the counter and the kinds of the cache identifiers
#ifndef VERSUS_OBJECT_CACHE_IDS_H
#define VERSUS_OBJECT_CACHE_IDS_H

#include "../../unreal_types.h"
#include "../core/qword.h"

// The low byte of the identifiers that the render resources ask for. The names are invented.
enum ECacheIDBase {
    CID_RenderTexture = 0xe0,
    CID_RenderVertices = 0xe1,
    CID_RenderIndices = 0xe2
};

extern QWORD GCacheIdCounter;

// A new identifier: the counter above the kind.
inline QWORD MakeCacheID(ECacheIDBase Base) { return GCacheIdCounter++ * 256 + Base; }

#endif
