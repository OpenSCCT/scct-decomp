// versus_package_map_constructor.cpp -- UPackageMap::UPackageMap
//
// The class starts empty: a list of packages, two maps and a list of name numbers. Member names
// follow versus_package_map.h.
#include "versus_member_array_types.h"

struct FPackageInfo { BYTE unk_0[0x44]; };

// The storage of a hash map. Its pairs come first; the hash table starts with eight entries.
template<class TK, class TV> class TMapBase {
public:
    struct FPair {
        INT HashNext;
        TK Key;
        TV Value;
    };

    TArray<FPair> Pairs;
    INT *Hash;
    INT HashCount;

    TMapBase();
    void Rehash();
};

// TMapBase::TMapBase (0x4f670)
template<class TK, class TV> __declspec(noinline) TMapBase<TK, TV>::TMapBase()
    : Hash(0), HashCount(8)
{
    Rehash();
}

// A hash map. The split into two classes is inferred: UPackageMap calls the constructor through
// one more inline level than the destructor.
template<class TK, class TV> class TMap : public TMapBase<TK, TV> {
public:
    TMap() {}
    ~TMap();
};

// TMap::~TMap (0x5a1a0)
template<class TK, class TV> TMap<TK, TV>::~TMap()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

struct FClassNetCache;
class ULinkerLoad;

class UPackageMap : public UObject {
public:
    TArray<FPackageInfo> List;
    TMap<UObject *, FClassNetCache *> ClassFieldIndices;
    TMap<ULinkerLoad *, INT> LinkerMap;
    TArray<INT> NameIndices;

    UPackageMap();
    virtual ~UPackageMap();
    static void InternalConstructor(void *X);
};

// UPackageMap::UPackageMap
UPackageMap::UPackageMap()
{
}

enum EInternal { EC_Internal };
inline void *operator new(unsigned int Size, EInternal *Mem) { return Mem; }
inline void operator delete(void *Object, EInternal *Mem) {}

// UPackageMap::InternalConstructor
void UPackageMap::InternalConstructor(void *X)
{
    new((EInternal *)X) UPackageMap;
}

// Scaffolding for the link, not part of the unit: the class registry takes the address of
// InternalConstructor.
void Escape(void *);
void Driver_PackageMap()
{
    Escape((void *)&UPackageMap::InternalConstructor);
}
