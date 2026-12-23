// config_maps.cpp -- the maps of keys and values behind a configuration section
//
// TMap<FString,FString> helpers (Unreal Engine 2 UnTemplate.h). Pair layout (0x1c bytes): HashNext,
// FString Key, FString Value. Map layout: TArray<TPair> Pairs (+0), INT* Hash (+0xc), INT HashCount
// (+0x10).

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "../classes/object_globals.h"
#include "containers.h"
#include "array_free.h"

DWORD appStrihash(const TCHAR *Data);

inline void *operator new(unsigned int Size, void *Mem) { return Mem; }

inline DWORD GetTypeHash(const FString &S) { return appStrihash(*S); }

struct TPair
{
    INT HashNext;
    FString Key;
    FString Value;
    TPair(const TCHAR *InKey, const TCHAR *InValue);
    ~TPair();
};

class TPairArray : public FArray
{
public:
    TPair &operator()(INT i) { return ((TPair *)Data)[i]; }
    void Remove(INT Index, INT Count);
    void Empty(INT Slack);
    ~TPairArray() { Remove(0, ArrayNum); }
};

class TMapFString
{
public:
    TPairArray Pairs;
    INT *Hash;
    INT HashCount;

    void Rehash();
    FString &Add(const TCHAR *InKey, const TCHAR *InValue);
};

// TMap<FString,FString>::Add
FString &TMapFString::Add(const TCHAR *InKey, const TCHAR *InValue)
{
    TPair &Pair = *new(&((TPair *)Pairs.Data)[Pairs.FArray::Add(1, sizeof(TPair))]) TPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.ArrayNum - 1;
    if (HashCount * 2 + 8 < Pairs.ArrayNum)
    {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// TArray<TPair>::Empty (noinline: retail kept it out of line)
__declspec(noinline) void TPairArray::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~TPair();
    FArray::Empty(sizeof(TPair), Slack);
}

// TMap pair destructors and TArray<TMap<FString,FString>::TPair>::Remove.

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
TCHAR appToUpper(TCHAR c);
DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data)
    {
        TCHAR Ch = appToUpper(*Data++);
        unsigned char B = (unsigned char)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (unsigned char)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}
__declspec(noinline) void TPairArray::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~TPair();
    FArray::Remove(Index, Count, sizeof(TPair));
}
TPair::~TPair() {}
TPair::TPair(const TCHAR *InKey, const TCHAR *InValue) : Key(InKey), Value(InValue) {}
void TMapFString::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), 0);
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.ArrayNum; i++)
    {
        TPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}
void Escape(void *);
void Driver_14900(TMapFString *M, const TCHAR *K, const TCHAR *V) { Escape(&GMalloc); M->Add(K, V); }
void Driver_14980(TPairArray *A, TPairArray *B, INT I) { Escape(&GMalloc); A->~TPairArray(); B->Remove(I, 1); B->Remove(I + 1, 2); B->Remove(I, I); }
void Driver_149f0(TPairArray *A, TPairArray *B, INT Slack) { A->Empty(Slack); B->Empty(0); A->Empty(Slack); B->Empty(Slack + 1); A->Empty(2); }

void Driver_14e00(TPairStringString *P) { P->~TPairStringString(); }
void Driver_14e50(TPairStringMap *P) { P->~TPairStringMap(); }
void Driver_14ea0(TPairStringSection *P) { P->~TPairStringSection(); }
void Driver_14ef0(TPairStringMap *P) { Escape(&GMalloc); P->~TPairStringMap(); }
