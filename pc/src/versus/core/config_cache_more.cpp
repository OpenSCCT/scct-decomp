// config_cache_more.cpp -- ConstructConfigCache
// Allocates and constructs a 0x30-byte object through GMalloc.

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"

typedef unsigned int size_t;

inline void* operator new(size_t Size, const TCHAR* Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

inline void operator delete(void* Ptr, const TCHAR* Tag)
{
    GMalloc->Free(Ptr);
}

// Member at +4: a TMap-shaped hash map (Pairs, Hash, HashCount = 8, then Rehash), constructor,
// Rehash.
class TMapFConfigFile
{
public:
    TMapFConfigFile() : Hash(0), HashCount(8) { Rehash(); }
    ~TMapFConfigFile();
    void Rehash();
protected:
    FArray Pairs;
    int* Hash;
    int HashCount;
};

// Base class.
class UnnamedBase_d248
{
public:
    virtual ~UnnamedBase_d248();
};

// Derived class.
class FConfigCacheIni : public UnnamedBase_d248
{
public:
    FConfigCacheIni();
    virtual ~FConfigCacheIni();
    TMapFConfigFile Map;
    int unk_18, unk_1c, unk_20, unk_24, unk_28, unk_2c;
};

#pragma auto_inline(off)
FConfigCacheIni::FConfigCacheIni()
    : unk_18(0), unk_1c(0), unk_20(0), unk_24(0), unk_28(0), unk_2c(0)
{
}
#pragma auto_inline(on)

FConfigCacheIni* ConstructConfigCache()
{
    return new(L"new") FConfigCacheIni;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_11610() { Escape(&GMalloc); Escape(ConstructConfigCache()); }
