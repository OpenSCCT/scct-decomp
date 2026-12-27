// vertex_pool.cpp -- FVertexPool: a reusable vertex buffer slot that follows one vertex stream
// (Versus 0x146650, 0x146730).

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/cache_ids.h"
#include "render_globals.h"
#include "raw_streams.h"

typedef unsigned int UINT;

#define NULL 0
#define MAXINT 0x7fffffff

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

inline void operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}


#pragma pack(push, 4)

#pragma pack(pop)

// FVertexPool::FVertexPool -- starts an unused pool of InSize bytes in front of InNextPool.
__declspec(noinline) FVertexPool::FVertexPool(INT InSize, FVertexPool *InNextPool)
{
    CacheId = MakeCacheID(CID_RenderVertices);
    Size = InSize;
    LastRevision = 0;
    Stream = NULL;
    NextPool = InNextPool;
    UnusedFrames = 0;
}

// FVertexPool::GetRevision -- the stream's revision on top of the pool's own; remembers the sum.
INT FVertexPool::GetRevision()
{
    LastRevision = Stream->GetRevision() + Revision;
    return LastRevision;
}

// Scaffolding for the link, not part of the units.
__declspec(noinline) FVertexPool *GetVertexPool(FVertexStream *Stream)
{
    FVertexPool *BestPool = NULL;
    INT BestSlack = MAXINT;
    INT Size = Stream->GetSize();

    for (FVertexPool *Pool = GFirstVertexPool; Pool; Pool = Pool->NextPool)
    {
        FVertexStream *PoolStream = Pool->Stream;
        INT PoolSize = Pool->GetSize();
        if (PoolSize >= Size)
        {
            if (PoolStream == NULL)
            {
                INT Slack = PoolSize - Size;
                if (!BestPool || Slack < BestSlack)
                {
                    BestPool = Pool;
                    BestSlack = Slack;
                }
            }
            else if (PoolStream == Stream)
            {
                BestPool = Pool;
                break;
            }
        }
    }

    if (!BestPool)
    {
        GFirstVertexPool = new(L"VertexPool") FVertexPool(Size, GFirstVertexPool);
        return GFirstVertexPool;
    }

    return BestPool;
}

FVertexPool *Driver_146750(FVertexStream *Stream)
{
    return GetVertexPool(Stream);
}
