// versus_vertex_pool.cpp -- FVertexPool: a reusable vertex buffer slot that follows one vertex stream
// (Versus 0x146650, 0x146730).

typedef int INT;
typedef unsigned int UINT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
typedef unsigned short TCHAR;
typedef unsigned __int64 QWORD;

#define NULL 0
#define MAXINT 0x7fffffff

class FMalloc
{
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};

extern FMalloc *GMalloc;
extern QWORD GCacheIdCounter;

inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

inline void operator delete(void *Ptr)
{
    GMalloc->Free(Ptr);
}

inline QWORD MakeCacheID(INT Base)
{
    return GCacheIdCounter++ * 256 + Base;
}

#pragma pack(push, 4)

class FVertexStream
{
public:
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
    virtual INT GetStride() = 0;
    virtual INT GetSize() = 0;
};

class FVertexPool : public FVertexStream
{
public:
    QWORD CacheId;          // +0x04
    INT Size;               // +0x0c
    INT Revision;           // +0x10
    INT unk_14;             // +0x14
    FVertexStream *Stream;  // +0x18
    FVertexPool *NextPool;  // +0x1c
    INT UnusedFrames;       // +0x20

    __declspec(noinline) FVertexPool(INT InSize, FVertexPool *InNextPool);
    ~FVertexPool()
    {
        if (NextPool)
            delete NextPool;
    }

    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();
};

#pragma pack(pop)

extern FVertexPool *GFirstVertexPool;
extern const TCHAR GVertexPoolTag[]; // retail 0x10c47610: L"VertexPool"

// FVertexPool::FVertexPool -- starts an unused pool of InSize bytes in front of InNextPool.
FVertexPool::FVertexPool(INT InSize, FVertexPool *InNextPool)
{
    CacheId = MakeCacheID(0xe1);
    Size = InSize;
    unk_14 = 0;
    Stream = NULL;
    NextPool = InNextPool;
    UnusedFrames = 0;
}

// FVertexPool::GetRevision -- the stream's revision on top of the pool's own; remembers the sum.
INT FVertexPool::GetRevision()
{
    unk_14 = Stream->GetRevision() + Revision;
    return unk_14;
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
        GFirstVertexPool = new(GVertexPoolTag) FVertexPool(Size, GFirstVertexPool);
        return GFirstVertexPool;
    }

    return BestPool;
}


FVertexPool *Driver_146750(FVertexStream *Stream)
{
    return GetVertexPool(Stream);
}
