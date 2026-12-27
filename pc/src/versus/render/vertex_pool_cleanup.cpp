// vertex_pool_cleanup.cpp -- frees the chain of vertex pools at exit
#include "../build.h"
#include "../core/memory_allocator.h"
#include "render_globals.h"
#include "raw_streams.h"

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

#pragma pack(push, 4)
#pragma pack(pop)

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
