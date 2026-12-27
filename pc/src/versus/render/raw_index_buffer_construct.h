// raw_index_buffer_construct.h -- FRawIndexBuffer's constructor (0x1126e0), for the functions that have it in line or link it
#ifndef VERSUS_RENDER_RAW_INDEX_BUFFER_CONSTRUCT_H
#define VERSUS_RENDER_RAW_INDEX_BUFFER_CONSTRUCT_H

#include "raw_streams.h"
#include "../object/cache_ids.h"

inline FRawIndexBuffer::FRawIndexBuffer()
{
    CacheId = MakeCacheID(CID_RenderIndices);
    Revision = 0;
}

#endif
