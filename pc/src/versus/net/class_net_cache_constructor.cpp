// class_net_cache_constructor.cpp -- FClassNetCache::FClassNetCache
//
// UPackageMap::GetClassNetCache makes one of these for a class it meets for the first time. Class
// and member names follow object/package_map.h.
#include "../core/member_array_types.h"

// A replicated field and its number within its class.
struct FFieldNetCache {
    class UField *Field;
    _WORD FieldNetIndex;
};

// The map from a field to its entry. Its pairs come first.
class FFieldNetCacheMap {
public:
    struct FPair {
        INT HashNext;
        UObject *Key;
        FFieldNetCache *Value;
    };

    TArray<FPair> Pairs;
    INT *Hash;
    INT HashCount;

    FFieldNetCacheMap();
    ~FFieldNetCacheMap();
    void Rehash();
};

// FFieldNetCacheMap::FFieldNetCacheMap (0x4f670)
__declspec(noinline) FFieldNetCacheMap::FFieldNetCacheMap() : Hash(0), HashCount(8)
{
    Rehash();
}

// The numbered fields of a class; those of its super class come first.
class FClassNetCache {
public:
    _WORD FieldsBase;
    FClassNetCache *Super;
    UClass *Class;
    TArray<FFieldNetCache> Fields;
    FFieldNetCacheMap FieldMap;

    FClassNetCache(UClass *InClass);
};

// FClassNetCache::FClassNetCache
FClassNetCache::FClassNetCache(UClass *InClass) : Class(InClass)
{
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int Size, void *Place) { return Place; }
void Driver_ClassNetCache(FClassNetCache *Caches, UClass *Class)
{
    new(&Caches[0]) FClassNetCache(Class);
    new(&Caches[1]) FClassNetCache(Class);
}
