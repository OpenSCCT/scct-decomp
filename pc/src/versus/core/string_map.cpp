// string_map.cpp -- the map from a name to its configuration section
//
// TMap<FString,FConfigSection> members from UE2 Core (UnTemplate.h), the map FConfigFile derives
// from (UnIni / FConfigCache.h). A pair is 0x24 bytes: HashNext, FString Key, FConfigSection Value
// (itself a TMultiMap<FString,FString>, pair 0x1c bytes).

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "../classes/object_globals.h"
#include "containers.h"
#include "array_shrink.h"
#include "array_shrink_items.h"
#include "array_clear.h"
#include "array_assign.h"
#include "string_compare.h"
#include "app_stricmp.h"
#include "array_new.h"

#define INDEX_NONE -1

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *, const TCHAR *);

inline void *operator new(unsigned int, void *Mem) { return Mem; }

inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : (TCHAR)(c + 'A' - 'a'); }

// appStrihash
DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data)
    {
        TCHAR Ch = appToUpper(*Data++);
        BYTE B = (BYTE)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (BYTE)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}

inline DWORD GetTypeHash(const TCHAR *S) { return appStrihash(S); }
inline DWORD GetTypeHash(const FString &S) { return appStrihash(*S); }

template <class TK, class TI> class TMapBase
{
public:
    class TPair
    {
    public:
        INT HashNext;
        TK Key;
        TI Value;
        TPair(const TCHAR *InKey, const TI &InValue)
            : Key(InKey), Value(InValue)
        {
        }
        TPair(const TPair &Other)
            : HashNext(Other.HashNext), Key(Other.Key), Value(Other.Value)
        {
        }
    };

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    void Rehash()
    {
        INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
        for (INT i = 0; i < HashCount; i++)
            NewHash[i] = INDEX_NONE;
        for (INT i = 0; i < Pairs.Num(); i++)
        {
            TPair &Pair = Pairs(i);
            INT iHash = (GetTypeHash(Pair.Key) & (HashCount - 1));
            Pair.HashNext = NewHash[iHash];
            NewHash[iHash] = i;
        }
        if (Hash)
            GMalloc->Free(Hash);
        Hash = NewHash;
    }
    TI &Add(const TCHAR *InKey, const TI &InValue)
    {
        TPair &Pair = *new ((TPair *)Pairs.Data + Pairs.FArray::Add(1, sizeof(TPair))) TPair(InKey, InValue);
        INT iHash = (GetTypeHash(Pair.Key) & (HashCount - 1));
        Pair.HashNext = Hash[iHash];
        Hash[iHash] = Pairs.Num() - 1;
        if (HashCount * 2 + 8 < Pairs.Num())
        {
            HashCount *= 2;
            Rehash();
        }
        return Pair.Value;
    }

public:
    TMapBase()
        : Hash(0), HashCount(8)
    {
        Rehash();
    }
    ~TMapBase();
    TMapBase(const TMapBase &Other)
        : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount)
    {
        Rehash();
    }
    TMapBase &operator=(const TMapBase &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }
    TI &Set(const TCHAR *InKey, const TI &InValue)
    {
        for (INT i = Hash[(GetTypeHash(InKey) & (HashCount - 1))]; i != INDEX_NONE;)
        {
            TPair &Pair = Pairs(i);
            if (Pair.Key == InKey)
            {
                Pair.Value = InValue;
                return Pair.Value;
            }
            i = Pair.HashNext;
        }
        return Add(InKey, InValue);
    }
    void Shrink()
    {
        Pairs.Shrink();
        while (HashCount > Pairs.Num() * 2 + 8)
            HashCount /= 2;
        Rehash();
    }
    TI *Find(const TK &Key)
    {
        for (INT i = Hash[(GetTypeHash(Key) & (HashCount - 1))]; i != INDEX_NONE; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
};

template <class TK, class TI> class TMultiMap : public TMapBase<TK, TI>
{
};

template <class TK, class TI> class TMap : public TMapBase<TK, TI>
{
};

class FConfigSection : public TMultiMap<FString, FString>
{
};

typedef TMap<FString, FConfigSection> FConfigSectionMap;

// TMapBase<FString,FConfigSection>::TMapBase() TMapBase<FString,FConfigSection>::Shrink()
// TMapBase<FString,FConfigSection>::Set() TMapBase<FString,FConfigSection>::Find()
template class TMapBase<FString, FConfigSection>;

// TMapBase destructor for a string map (TMap<FString,FString>-style layout: Pairs TArray at +0,
// Hash at +0xc, HashCount at +0x10). The Pairs array destructor is called out of line.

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

// TMapBase<FString,INT>::Add from UE2 Core (UnTemplate.h). A pair is 0x14 bytes: HashNext, FString
// Key, a 4-byte value (INT used here; the value type is not pinned down by this function).

template class TMapBase<FString, INT>;

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_14340(void *Mem) { Escape(new (Mem) FConfigSectionMap); }
void Driver_14390(FConfigSectionMap *M) { Escape(&GMalloc); M->Shrink(); }
FConfigSection *Driver_143f0(FConfigSectionMap *File, const TCHAR *Section)
{
    FConfigSection *Sec = File->Find(FString(Section));
    if (!Sec)
        Sec = &File->Set(Section, FConfigSection());
    return Sec;
}
void Driver_14480(FConfigSectionMap *M, const FString *K) { Escape(M->Find(*K)); }

TPairArray::~TPairArray()
{
    for (INT i = 0; i < ArrayNum; i++) {
        ((TPair *)Data)[i].Key.~FString();
        ((TPair *)Data)[i].Value.~FString();
    }
    FArray::Remove(0, ArrayNum, sizeof(TPair));
}
void Driver_18620(FStringMap *M) { Escape(&GMalloc); M->~FStringMap(); }

void Driver_1fa70(TMapBase<FString, INT> *M, TMapBase<FString, INT> *N, const TCHAR *K, const INT *V, INT W)
{
    Escape(&GMalloc);
    Escape(&M->Set(K, *V));
    Escape(&N->Set(L"x", W));
    Escape(&M->Set(*V ? K : L"", W));
}
