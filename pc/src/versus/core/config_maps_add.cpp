// config_maps_add.cpp -- TMapBase::Add, TArray<TPair>::~TArray<TPair>, TArray<TPair>::Empty and
// More
// The per-file section map of FConfigFile (UE2 Core FConfigCache.h). TPair is 0x24 bytes: HashNext,
// FString Key (+4), FConfigSection Value (+0x10, itself a TMultiMap<FString,FString>, 0x14 bytes).
// TMapBase<FString,FConfigSection>::Add
// TArray<TPair>::~TArray
// TArray<TPair>::Empty

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "../classes/object_globals.h"
#include "containers.h"
#include "array_free.h"
#include "array_destroy.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

TCHAR appToUpper(TCHAR c);

// Earlier notes cite UnMisc.cpp.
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

inline DWORD GetTypeHash(const FString &S) { return appStrihash(*S); }

class FConfigSection
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    INT *Hash;
    INT HashCount;
    FConfigSection(const FConfigSection &Other);
    ~FConfigSection();
};

struct TPair
{
    INT HashNext;
    FString Key;
    FConfigSection Value;
    TPair(const FString &InKey, const FConfigSection &InValue);
    ~TPair();
};

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, Size);
    return &Array(Index);
}

class TMapBase
{
public:
    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    void Rehash();
    FConfigSection &Add(const FString &InKey, const FConfigSection &InValue)
    {
        TPair &Pair = *new (Pairs) TPair(InKey, InValue);
        INT iHash = (GetTypeHash(Pair.Key) & (HashCount - 1));
        Pair.HashNext = Hash[iHash];
        Hash[iHash] = Pairs.ArrayNum - 1;
        if (HashCount * 2 + 8 < Pairs.ArrayNum)
        {
            HashCount *= 2;
            Rehash();
        }
        return Pair.Value;
    }
};

TPair::TPair(const FString &InKey, const FConfigSection &InValue)
    : Key(InKey), Value(InValue)
{
}

TPair::~TPair()
{
}

void TMapBase::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.ArrayNum; i++)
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

// Scaffolding for the link, not part of the units.
void Escape(void *);
FConfigSection &Driver_14ae0(TMapBase *M, const FString &K, const FConfigSection &V) { return M->Add(K, V); }
void Driver_14b60(TArray<TPair> *A) { A->~TArray<TPair>(); }
void Driver_14bd0(TArray<TPair> *A, INT Slack) { Escape(&GMalloc); A->Empty(Slack); }
