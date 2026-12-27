// object_maps.cpp -- the maps of the object system: from strings and from objects to values

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../classes/object_globals.h"
#include "../core/name.h"
#include "../core/containers.h"
#include "../core/array_destroy.h"
#include "../core/string_compare.h"
#include "object.h"

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR __cdecl towupper(TCHAR);
// Defined here so that the link gives it the convention of the executable.
__declspec(noinline) DWORD appStrihash(const TCHAR *Data)
{
    DWORD Hash = 0;
    while (*Data)
    {
        TCHAR Ch = towupper(*Data++);
        unsigned char B = (unsigned char)Ch;
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
        B = (unsigned char)(Ch >> 8);
        Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
    }
    return Hash;
}
inline INT appStricmp(const TCHAR *A, const TCHAR *B) { return _wcsicmp(A, B); }

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

inline void *operator new(unsigned int, void *Mem) { return Mem; }
template <class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, Size);
    return &Array(Index);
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
        TPair(const TCHAR *InKey, const TI &InValue) : Key(InKey), Value(InValue) {}
    };

    TArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;

    // outside this item, defined here only so the
    // link gives them their retail conventions.
    __declspec(noinline) void Rehash()
    {
        INT *NewHash = (INT *)GMalloc->Malloc(HashCount * sizeof(INT), L"HashMapHash");
        for (INT i = 0; i < HashCount; i++)
            NewHash[i] = -1;
        for (INT i = 0; i < Pairs.Num(); i++)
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
    __declspec(noinline) TI &Add(const TCHAR *InKey, const TI &InValue)
    {
        TPair &Pair = *new (Pairs) TPair(InKey, InValue);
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

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    TI &Set(const TCHAR *InKey, const TI &InValue)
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
    TI *Find(const TK &Key)
    {
        for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
            if (Pairs(i).Key == Key)
                return &Pairs(i).Value;
        return 0;
    }
};

template <class TK, class TI> class TMap : public TMapBase<TK, TI>
{
};

typedef TMap<FString, DWORD> FUnnamedMap_1f5d0;

#include "../core/preferences_info.h"
#include "registry_object_info.h"

// Defined here so that the link gives it the convention of the executable.
__declspec(noinline) inline FPreferencesInfo::~FPreferencesInfo() {}

// FRegistryObjectInfo::~FRegistryObjectInfo
__declspec(noinline) FRegistryObjectInfo::~FRegistryObjectInfo() {}

template void TArray<FPreferencesInfo>::Remove(INT, INT);
template void TArray<FRegistryObjectInfo>::Remove(INT, INT);

// Scaffolding for the link, not part of the units.
void Escape(void *);
FUnnamedMap_1f5d0 *Driver_1f5d0(void *Mem) { Escape(&GMalloc); return new (Mem) FUnnamedMap_1f5d0; }
void Driver_1f620(FUnnamedMap_1f5d0 *M, FString &K, DWORD V) { Escape(&GMalloc); M->Set(*K, V); Escape(&V); }
DWORD *Driver_1f690(FUnnamedMap_1f5d0 *M, const FString &K) { return M->Find(K); }
void Driver_1f720(FRegistryObjectInfo *R) { R->~FRegistryObjectInfo(); }
void Driver_1f7b0(TArray<FPreferencesInfo> *A, INT I, INT N) { A->Remove(I, N); }
void Driver_1f800(TArray<FRegistryObjectInfo> *A, INT I, INT N) { A->Remove(I, N); }

// TMap<UObject*, V>::Rehash and TMap::Add, where V is an 8-byte value (two dwords; its real type is
// unknown, so it is named FUnnamedValue_1f940).

inline DWORD GetTypeHash(const UObject *A) { return A ? A->GetIndex() : 0; }

inline void *operator new[](unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

struct FUnnamedValue_1f940
{
    INT A;
    INT B;
};

struct TPair
{
    INT HashNext;
    UObject *Key;
    FUnnamedValue_1f940 Value;
    TPair(UObject *const &InKey, const FUnnamedValue_1f940 &InValue)
        : Key(InKey), Value(InValue) {}
};

class TObjectMap
{
public:
    FArray Pairs;      // TArray<TPair>
    INT *Hash;
    INT HashCount;

    void Rehash();
    FUnnamedValue_1f940 &Add(UObject *const &InKey, const FUnnamedValue_1f940 &InValue);
    TPair *PairData() const { return (TPair *)Pairs.Data; }
};

// TObjectMap::Rehash
void TObjectMap::Rehash()
{
    INT *NewHash = new(L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = PairData()[i];
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// TObjectMap::Add
FUnnamedValue_1f940 &TObjectMap::Add(UObject *const &InKey, const FUnnamedValue_1f940 &InValue)
{
    TPair &Pair = *new((TPair *)Pairs.Data + Pairs.Add(1, sizeof(TPair))) TPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

void Driver_1f940(TObjectMap *M, UObject **K, FUnnamedValue_1f940 *V) { Escape(&GMalloc); Escape(&M->Add(*K, *V)); }
void Driver_1f8b0(TObjectMap *M) { Escape(&GMalloc); M->Rehash(); }

// TMap<UObject*,...> lookups and rehash, plus TArray helpers.

inline void* appMalloc(DWORD Count, const TCHAR* Tag) { return GMalloc->Malloc(Count, Tag); }
inline void appFree(void* Original) { GMalloc->Free(Original); }

// TMap<UObject*,INT> pair (12 bytes).
struct FObjectPair
{
    INT HashNext;
    UObject* Key;
    INT Value;
};

class FObjectPairArray : public FArray
{
public:
    FObjectPair& operator()(INT i) { return ((FObjectPair*)Data)[i]; }
    const FObjectPair& operator()(INT i) const { return ((FObjectPair*)Data)[i]; }
    FObjectPairArray& operator=(const FObjectPairArray& Other);
};

inline void* operator new(unsigned int, FObjectPairArray& Array)
{
    INT Index = Array.FArray::Add(1, sizeof(FObjectPair));
    return &((FObjectPair*)Array.Data)[Index];
}

// TMap<UObject*,INT>; the class name is not recovered.
class FObjectMap
{
public:
    FObjectPairArray Pairs;
    INT* Hash;
    INT HashCount;

    INT FindRef(UObject* const& Key);
    INT* Find(UObject* const& Key);
    void Rehash();
};

#pragma auto_inline(off)
// FObjectMap::FindRef
INT FObjectMap::FindRef(UObject* const& Key)
{
    UObject* K = Key;
    for (INT i = Hash[GetTypeHash(K) & (HashCount - 1)]; i != -1; )
    {
        FObjectPair& Pair = Pairs(i);
        if (Pair.Key == K)
            return Pair.Value;
        i = Pair.HashNext;
    }
    return 0;
}

// FObjectMap::Find
INT* FObjectMap::Find(UObject* const& Key)
{
    for (INT i = Hash[GetTypeHash(Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            return &Pairs(i).Value;
    return 0;
}

// FObjectMap::Rehash
void FObjectMap::Rehash()
{
    INT* NewHash = (INT*)appMalloc(HashCount * sizeof(INT), L"HashMapHash");
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.ArrayNum; i++)
    {
        FObjectPair& Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        appFree(Hash);
    Hash = NewHash;
}

// FObjectPairArray::operator=
FObjectPairArray& FObjectPairArray::operator=(const FObjectPairArray& Other)
{
    if (this != &Other)
    {
        Empty(sizeof(FObjectPair), Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new(*this) FObjectPair(Other(i));
    }
    return *this;
}

// A 0x44-byte record with a string first; names not recovered.

struct FRecordQuad
{
    INT A, B, C, D;
};

struct FRecord_5ac30
{
    FString Name;
    INT V0C;
    INT V10;
    FRecordQuad Quad;
    INT V24, V28, V2C, V30, V34, V38, V3C, V40;

    ~FRecord_5ac30();
    FRecord_5ac30& operator=(const FRecord_5ac30& Other);
};

// FRecord_5ac30::~FRecord_5ac30: only destroys Name (a tail jump to FString::~FString).
FRecord_5ac30::~FRecord_5ac30()
{
}

// FRecord_5ac30::operator=
FRecord_5ac30& FRecord_5ac30::operator=(const FRecord_5ac30& Other)
{
    Name = Other.Name;
    V0C = Other.V0C;
    V10 = Other.V10;
    Quad = Other.Quad;
    V24 = Other.V24;
    V28 = Other.V28;
    V2C = Other.V2C;
    V30 = Other.V30;
    V34 = Other.V34;
    V38 = Other.V38;
    V3C = Other.V3C;
    V40 = Other.V40;
    return *this;
}

#pragma auto_inline(on)

class FRecordArray : public FArray
{
public:
    void Empty(INT Slack);
};

#pragma auto_inline(off)
// FRecordArray::Empty
void FRecordArray::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        ((FRecord_5ac30*)Data)[i].FRecord_5ac30::~FRecord_5ac30();
    FArray::Empty(sizeof(FRecord_5ac30), Slack);
}
#pragma auto_inline(on)

void Use(INT);
struct FMapOwner_5aba0
{
    char unk_0[0x34];
    FObjectMap Map;
    INT Lookup(UObject* Key) { INT V = Map.FindRef(Key); if (V) Use(V); return V; }
};
extern "C" INT Driver_5aba0(FMapOwner_5aba0* O, UObject* K) { return O->Lookup(K); }
extern "C" INT* Driver_5abe0(FObjectMap* M, UObject** K) { return M->Find(*K); }
extern "C" void Driver_5aca0(FObjectMap* M) { Escape(&GMalloc); M->Rehash(); }
extern "C" FObjectPairArray* Driver_5ad70(FObjectPairArray* A, FObjectPairArray* B) { return &(*A = *B); }
extern "C" FRecord_5ac30* Driver_5ac30(FRecord_5ac30* A, FRecord_5ac30* B) { return &(*A = *B); }
extern "C" void Driver_5ad30(FRecordArray* A, FRecordArray* B, INT S)
{
    A->Empty(S); Use(1); B->Empty(0); Use(2); A->Empty(B->ArrayNum); Use(3); B->Empty(S + 1);
}
