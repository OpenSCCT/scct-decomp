// config_maps_remove.cpp -- TMapFConfigFile::TMapFConfigFile, TMapFConfigFile::Set,
// TMapFConfigFile::Remove and more
// TMap<FString,FConfigFile> helpers (Unreal Engine 2 UnTemplate.h / FConfigCache.h), Pair layout
// (0x30 bytes): HashNext, FString Key, FConfigFile Value. FConfigFile is
// TMap<FString,FConfigSection> (0x14) + Dirty, NoSave, Quotes. Map layout: TArray<TPair> Pairs
// (+0), INT* Hash (+0xc), INT HashCount (+0x10).

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "core_globals.h"
#include "../classes/object_globals.h"
#include "output_device.h"
#include "containers.h"
#include "array_construct.h"
#include "array_free.h"
#include "string_compare.h"
#include "app_stricmp.h"
#include "string_free.h"

TCHAR appToUpper(TCHAR c);

// appStrihash.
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

// TArray<BYTE>
class TByteArray : public FArray
{
public:
    void Remove(INT Index, INT Count) { FArray::Remove(Index, Count, sizeof(BYTE)); }
    ~TByteArray() { Remove(0, ArrayNum); }
};

inline void *operator new(unsigned int, void *Mem) { return Mem; }

// TMap<FString,FConfigSection>: only what the assignment needs.
struct FSubPair    // TPair<FString,FString>
{
    INT HashNext;
    FString Key;
    FString Value;
    FSubPair(const FSubPair &Other);
    ~FSubPair();
};

class FSubPairArray : public FArray    // TArray<TPair<FString,FString> >
{
public:
    FSubPair &operator()(INT i) const { return ((FSubPair *)Data)[i]; }
    FSubPairArray(const FSubPairArray &Other);
    ~FSubPairArray();
};

// FSubPairArray::FSubPairArray
__declspec(noinline) FSubPairArray::FSubPairArray(const FSubPairArray &Other)
    : FArray(Other.ArrayNum, sizeof(FSubPair))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new(&(*this)(FArray::Add(1, sizeof(FSubPair)))) FSubPair(Other(i));
}

class FConfigSection    // TMultiMap<FString,FString>
{
public:
    FSubPairArray Pairs;
    INT *Hash;
    INT HashCount;
    void Rehash();
    FConfigSection(const FConfigSection &Other);
    ~FConfigSection();
};

// FConfigSection::FConfigSection
__declspec(noinline) FConfigSection::FConfigSection(const FConfigSection &Other)
    : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount)
{
    Rehash();
}

struct FSectionPair
{
    INT HashNext;
    FString Key;
    FConfigSection Value;
    FSectionPair(const FSectionPair &Other)
        : HashNext(Other.HashNext), Key(Other.Key), Value(Other.Value) {}
    ~FSectionPair() {}
};

class FSectionPairArray : public FArray
{
public:
    FSectionPairArray() {}
    FSectionPairArray(const FSectionPairArray &Other);
    FSectionPair &operator()(INT i) const { return ((FSectionPair *)Data)[i]; }
    void Empty(INT Slack);
    FSectionPairArray &operator=(const FSectionPairArray &Other)
    {
        if (this != &Other)
        {
            Empty(Other.ArrayNum);
            for (INT i = 0; i < Other.ArrayNum; i++)
                new(&(*this)(FArray::Add(1, sizeof(FSectionPair)))) FSectionPair(Other(i));
        }
        return *this;
    }
    ~FSectionPairArray();
};

// TArray<TPair>::Empty.
__declspec(noinline) void FSectionPairArray::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~FSectionPair();
    FArray::Empty(sizeof(FSectionPair), Slack);
}

class FConfigFile
{
public:
    FSectionPairArray Pairs;
    INT *Hash;
    INT HashCount;
    UBOOL Dirty;
    UBOOL NoSave;
    UBOOL Quotes;

    void Rehash();
    FConfigFile(const FConfigFile &Other)
        : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount),
          Dirty(Other.Dirty), NoSave(Other.NoSave), Quotes(Other.Quotes)
    {
        Rehash();
    }
    ~FConfigFile()
    {
        if (Hash)
            GMalloc->Free(Hash);
        Hash = 0;
        HashCount = 0;
    }
    FConfigFile &operator=(const FConfigFile &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        Dirty = Other.Dirty;
        NoSave = Other.NoSave;
        Quotes = Other.Quotes;
        return *this;
    }
};

struct TPair
{
    TPair(const TCHAR *InKey, const FConfigFile &InValue)
        : Key(InKey), Value(InValue) {}
    INT HashNext;
    FString Key;
    FConfigFile Value;
    ~TPair() {}
};

class TPairArray : public FArray
{
public:
    TPair &operator()(INT i) { return ((TPair *)Data)[i]; }
    void Remove(INT Index, INT Count = 1)
    {
        for (INT i = Index; i < Index + Count; i++)
            (&(*this)(i))->~TPair();
        FArray::Remove(Index, Count, sizeof(TPair));
    }
    ~TPairArray();
};

class TMapFConfigFile
{
public:
    TPairArray Pairs;
    INT *Hash;
    INT HashCount;

    TMapFConfigFile();
    void Rehash();
    void Relax()
    {
        while (HashCount > Pairs.Num() * 2 + 8)
            HashCount /= 2;
        Rehash();
    }
    FConfigFile &Add(const TCHAR *InKey, const FConfigFile &InValue);
    FConfigFile &Set(const TCHAR *InKey, const FConfigFile &InValue);
    INT Remove(const TCHAR *InKey);
    FConfigFile *Find(const FString &Key);
    void Dump(FOutputDevice &Ar);
};

// TMap<FString,FConfigFile>::Rehash.
void TMapFConfigFile::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++)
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

// TMap<FString,FConfigSection>::Rehash.
void FConfigFile::Rehash()
{
    INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++)
    {
        FSectionPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// TMap<FString,FConfigFile>::Add.
__declspec(noinline) FConfigFile &TMapFConfigFile::Add(const TCHAR *InKey, const FConfigFile &InValue)
{
    TPair &Pair = *new(&Pairs(Pairs.FArray::Add(1, sizeof(TPair)))) TPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num())
    {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

// TMapFConfigFile::TMapFConfigFile: TMap<FString,FConfigFile>::TMap()
TMapFConfigFile::TMapFConfigFile()
    : Hash(0), HashCount(8)
{
    Rehash();
}

// TMap<FString,FConfigFile>::Set
FConfigFile &TMapFConfigFile::Set(const TCHAR *InKey, const FConfigFile &InValue)
{
    for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1; )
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

// TMap<FString,FConfigFile>::Remove
INT TMapFConfigFile::Remove(const TCHAR *InKey)
{
    INT Count = 0;
    for (INT i = Pairs.Num() - 1; i >= 0; i--)
        if (Pairs(i).Key == InKey)
        {
            Pairs.Remove(i);
            Count++;
        }
    if (Count)
        Relax();
    return Count;
}

// TMap<FString,FConfigFile>::Find
FConfigFile *TMapFConfigFile::Find(const FString &Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            return &Pairs(i).Value;
    return 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_14520(void *Mem) { Escape(new(Mem) TMapFConfigFile); }
void Driver_14570(TMapFConfigFile *M, const TCHAR *K, INT *Out)
{
    TCHAR Buf[16];
    char Local[sizeof(FConfigFile)];
    INT A = Out[0], B = Out[1], C = Out[2];
    Escape(Buf); Escape(Local);
    M->Set(Buf, *(FConfigFile *)Local);
    Out[3] = A; Out[4] = B; Out[5] = C;
    Escape(M);
}
void Driver_14610(TMapFConfigFile *M, const TCHAR *K) { Escape((void *)M->Remove(K)); }
void Driver_146f0(TMapFConfigFile *M, const FString *K) { Escape(M->Find(*K)); }
void Driver_147e0(TByteArray *A) { Escape(&GMalloc); A->~TByteArray(); }
void Driver_14cc0(TMapFConfigFile *M, const TCHAR *K, const FConfigFile *V) { Escape(&M->Add(K, *V)); }
