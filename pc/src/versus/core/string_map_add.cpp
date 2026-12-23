// string_map_add.cpp -- TMap<FString,FConfigFile>::Add,
// TArray<TMap<FString,FConfigFile>::TPair>::~TArray<TMap<FString,FConfigFile>::TPair>,
// TArray<TMap<FString,FConfigFile>::TPair>::Remove
// Earlier notes cite UE2, UnTemplate.h, FConfigCache.h.

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "../classes/object_globals.h"
#include "containers.h"
#include "array_free.h"
#include "array_destroy.h"

inline TCHAR appToUpper(TCHAR c) { return (c < 'a' || c > 'z') ? c : (TCHAR)(c - ('a' - 'A')); }

// appStrihash.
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

// Not inlined in retail.
template <class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, Size);
    return &Array(Index);
}
inline void *operator new(unsigned int, void *Mem) { return Mem; }

inline DWORD GetTypeHash(const FString &S) { return appStrihash(*S); }

// TMap<FString,FConfigSection> base of FConfigFile; layout only.
class FConfigSectionMap
{
public:
    char unk_0[0x14];
    FConfigSectionMap(const FConfigSectionMap &Other);
    ~FConfigSectionMap();
};

class FConfigFile : public FConfigSectionMap
{
public:
    UBOOL Dirty;
    UBOOL NoSave;
    INT Extra;
};

template <class TK, class TI> class TMap
{
public:
    class TPair
    {
    public:
        INT HashNext;
        TK Key;
        TI Value;
        TPair(const TK &InKey, const TI &InValue) : Key(InKey), Value(InValue) {}
        ~TPair() {}
    };

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    void Rehash()
    {
        INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
        {
            for (INT i = 0; i < HashCount; i++)
                NewHash[i] = -1;
        }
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

    TI &Add(const TK &InKey, const TI &InValue)
    {
        TPair &Pair = *new (Pairs) TPair(InKey, InValue);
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
};

typedef TMap<FString, FConfigFile> FConfigFileMap;

// Scaffolding for the link, not part of the units.
void Escape(void *);
FConfigFile *Driver_14cc0(FConfigFileMap *Map, const FString &Key, const FConfigFile &Value)
{
    Escape(&GMalloc);
    return &Map->Add(Key, Value);
}
void Driver_14d40(TArray<FConfigFileMap::TPair> *Pairs)
{
    Escape(&GMalloc);
    Pairs->~TArray();
}
