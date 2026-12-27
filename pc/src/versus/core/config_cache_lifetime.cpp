// config_cache_lifetime.cpp -- making and destroying the cache of configuration files

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_free.h"

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void *operator new(unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void operator delete(void *Ptr, const TCHAR *Tag) { GMalloc->Free(Ptr); }

// The pairs of a section. The destructor stays out of line, as retail has it.
class FConfigPairArray : public FArray {
public:
    __declspec(noinline) ~FConfigPairArray() { DestroyElements(this, ArrayNum); }
    static void DestroyElements(FConfigPairArray *Array, INT Count);
};

// The map from keys to values that a section is.
class FConfigSectionMap {
public:
    ~FConfigSectionMap();
    FConfigPairArray Pairs;
    INT *Hash;
    INT HashCount;
};

FConfigSectionMap::~FConfigSectionMap()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// The map from file names to files.
class TMapFConfigFile {
public:
    __declspec(noinline) TMapFConfigFile() : Hash(0), HashCount(8) { Rehash(this); }
    __declspec(noinline) ~TMapFConfigFile()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
    static void Rehash(TMapFConfigFile *Map);
    FArray Pairs;
    INT *Hash;
    INT HashCount;
};

class FConfigString {
public:
    FConfigString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FConfigString();
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class FConfigCacheBase {
public:
    FConfigCacheBase() {}
    virtual ~FConfigCacheBase() {}
};

class FConfigCacheIni : public FConfigCacheBase, public TMapFConfigFile {
public:
    FConfigCacheIni();
    // Virtual through the base. Declared virtual again it gives other bytes.
    ~FConfigCacheIni();
    void Flush(UBOOL Read, const TCHAR *Filename);
    FConfigString SystemIni;
    FConfigString UserIni;
};

// FConfigCacheIni::FConfigCacheIni
FConfigCacheIni::FConfigCacheIni()
{
}

// FConfigCacheIni::~FConfigCacheIni: writes every file that changed
FConfigCacheIni::~FConfigCacheIni()
{
    Flush(1, 0);
}

// ConstructConfigCache
FConfigCacheIni *ConstructConfigCache()
{
    return new (L"new") FConfigCacheIni;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_103a0(FConfigSectionMap *H) { Escape(&GMalloc); H->~FConfigSectionMap(); }
void *Driver_10420(void *Mem) { Escape(Mem); return new (Mem) FConfigCacheIni; }
void Driver_10480(FConfigCacheIni *A, FConfigCacheIni *B)
{
    Escape(&GMalloc);
    A->FConfigCacheIni::~FConfigCacheIni();
    B->FConfigCacheIni::~FConfigCacheIni();
    Escape(A);
}
void Driver_11610() { Escape(&GMalloc); Escape(ConstructConfigCache()); }
