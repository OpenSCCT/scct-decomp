// config_cache_teardown.cpp -- destroying the cache of configuration files

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_free.h"

// Unreal's global operator delete (appFree through GMalloc).
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

inline void *operator new(unsigned int, void *Mem) { return Mem; }

// Base destructor is a TArray destructor that destroys its elements and then frees the FArray
// storage. Written out so the linker sees it as a local function with an exception frame, which is
// what gives it the stack `this` convention.
class FConfigPairArray : public FArray {
public:
    __declspec(noinline) ~FConfigPairArray() { DestroyElements(this, ArrayNum); }
    static void DestroyElements(FConfigPairArray *Array, INT Count);
};

class FConfigSectionMap : public FConfigPairArray {
public:
    ~FConfigSectionMap();
    void *Data;
    INT ArrayNum;
};

FConfigSectionMap::~FConfigSectionMap()
{
    if (Data)
        GMalloc->Free(Data);
    Data = 0;
    ArrayNum = 0;
}

// Virtual destructor, deleting destructor ) has only the vtable. The TMap-like second base sits at
// +4; then two TArrays. Cleanup is vtable slot 11 in retail, called directly from the destructor.
// The deleting destructor is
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

class UnnamedClass_30D248 {
public:
    UnnamedClass_30D248() {}
    virtual ~UnnamedClass_30D248() {}
};

class FConfigCacheIni : public UnnamedClass_30D248, public TMapFConfigFile {
public:
    FConfigCacheIni();
    ~FConfigCacheIni();   // virtual through the base; not re-declared virtual (needed for the match)
    void Cleanup(INT A, INT B);
    FConfigString ListA;
    FConfigString ListB;
};

FConfigCacheIni::FConfigCacheIni()
{
}

FConfigCacheIni::~FConfigCacheIni()
{
    Cleanup(1, 0);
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
