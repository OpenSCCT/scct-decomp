// versus_vertex_pool_cleanup.cpp -- frees the chain of vertex pools at exit
#include "versus_build.h"
#include "versus_malloc.h"

typedef unsigned __int64 QWORD;

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

class FVertexStream {
public:
    virtual QWORD GetCacheId() = 0;
    virtual INT GetRevision() = 0;
    virtual INT GetStride() = 0;
    virtual INT GetSize() = 0;
};

#pragma pack(push, 4)
class FVertexPool : public FVertexStream {
public:
    ~FVertexPool()
    {
        if (NextPool)
            delete NextPool;
    }
    virtual QWORD GetCacheId();
    virtual INT GetRevision();
    virtual INT GetStride();
    virtual INT GetSize();

    QWORD CacheId;
    INT Size;
    INT Revision;
    INT unk_14;
    FVertexStream *Stream;
    FVertexPool *NextPool;
    INT UnusedFrames;
};
#pragma pack(pop)

extern FVertexPool *GFirstVertexPool;

// Deletes the first pool, which deletes the next one in turn. The class name is invented.
struct FVertexPoolCleanup {
    ~FVertexPoolCleanup()
    {
        if (GFirstVertexPool)
            delete GFirstVertexPool;
    }
};

// The compiler generates the function that destroys this object at exit.
FVertexPoolCleanup GVertexPoolCleanup;
