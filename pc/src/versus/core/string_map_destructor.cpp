// string_map_destructor.cpp -- FStringMap::~FStringMap
//
// TMapBase destructor for a string map (TMap<FString,FString>-style layout: Pairs TArray at +0,
// Hash at +0xc, HashCount at +0x10). The Pairs array destructor is called out of line.

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"

inline void appFree(void *Original) { GMalloc->Free(Original); }

struct TPair
{
    INT HashNext;
    FString Key;
    FString Value;
};

// TArray<TPair>: its destructor destroys the pairs then frees the array.
class TPairArray : public FArray
{
public:
    ~TPairArray();
};

class FStringMap
{
public:
    TPairArray Pairs;
    INT *Hash;
    INT HashCount;

    ~FStringMap();
};

// FStringMap::~FStringMap
FStringMap::~FStringMap()
{
    if (Hash)
        appFree(Hash);
    Hash = 0;
    HashCount = 0;
}

// Scaffolding for the link, not part of the units.
TPairArray::~TPairArray()
{
    for (INT i = 0; i < ArrayNum; i++) {
        ((TPair *)Data)[i].Key.~FString();
        ((TPair *)Data)[i].Value.~FString();
    }
    FArray::Remove(0, ArrayNum, sizeof(TPair));
}
void Escape(void *);
void Driver_18620(FStringMap *M) { Escape(&GMalloc); M->~FStringMap(); }
