// config_maps_t_pair_string_map_destructor.cpp -- TPairStringString::~TPairStringString,
// TPairStringMap::~TPairStringMap, TPairStringSection::~TPairStringSection and more
//
// TMap pair destructors and TArray<TMap<FString,FString>::TPair>::Remove.

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_free.h"

// TMap<FString,FString>::TPair (0x1c bytes)
struct TPairStringString
{
    INT HashNext;
    FString Key;
    FString Value;
    ~TPairStringString();
};

// TArray<TMap<FString,FString>::TPair>
class TPairStringStringArray : public FArray
{
public:
    ~TPairStringStringArray();
    void Remove(INT Index, INT Count);
};

// The pairs of a configuration section.
class FConfigPairArray : public FArray
{
public:
    ~FConfigPairArray();
};

// TMap<FString,FString> (TMapBase layout: Pairs, Hash, HashCount).
class TMapStringString
{
public:
    TPairStringStringArray Pairs;
    INT *Hash;
    INT HashCount;
    ~TMapStringString();
};

// Another nested TMap<FString,?>.
class FConfigSectionMap
{
public:
    FConfigPairArray Pairs;
    INT *Hash;
    INT HashCount;
    ~FConfigSectionMap();
};

// TMap<FString,TMap<FString,FString>>::TPair
struct TPairStringMap
{
    INT HashNext;
    FString Key;
    TMapStringString Value;
    ~TPairStringMap();
};

// TMap<FString,FConfigSectionMap>::TPair
struct TPairStringSection
{
    INT HashNext;
    FString Key;
    FConfigSectionMap Value;
    ~TPairStringSection();
};

// TPairStringString::~TPairStringString
TPairStringString::~TPairStringString()
{
}

// TPairStringMap::~TPairStringMap
TPairStringMap::~TPairStringMap()
{
}

// TPairStringSection::~TPairStringSection
TPairStringSection::~TPairStringSection()
{
}

// TPairStringStringArray::Remove
void TPairStringStringArray::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&((TPairStringString *)Data)[i])->~TPairStringString();
    FArray::Remove(Index, Count, sizeof(TPairStringString));
}

// TPairStringStringArray::~TPairStringStringArray
TPairStringStringArray::~TPairStringStringArray()
{
    Remove(0, ArrayNum);
}

// TMapStringString::~TMapStringString
TMapStringString::~TMapStringString()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// FConfigSectionMap::~FConfigSectionMap
FConfigSectionMap::~FConfigSectionMap()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_14e00(TPairStringString *P) { P->~TPairStringString(); }
void Driver_14e50(TPairStringMap *P) { P->~TPairStringMap(); }
void Driver_14ea0(TPairStringSection *P) { P->~TPairStringSection(); }
void Driver_14ef0(TPairStringMap *P) { Escape(&GMalloc); P->~TPairStringMap(); }
