// versus_config_maps.h -- the string-keyed maps of the configuration cache
//
// Retail keeps the members marked noinline out of line for callers these links do not have.
#ifndef VERSUS_CONFIG_MAPS_H
#define VERSUS_CONFIG_MAPS_H

#include "versus_core_misc.h"

inline void *operator new(unsigned int Size, FArray &Array)
{
    INT Index = Array.Add(1, Size);
    return static_cast<BYTE *>(Array.Data) + Index * Size;
}
inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}

DWORD appStrihash(const TCHAR *Text);
inline DWORD GetTypeHash(const TCHAR *Text) { return appStrihash(Text); }
inline DWORD GetTypeHash(const FString &Text) { return appStrihash(*Text); }

// A growable array whose elements have constructors and destructors.
template <class T> class TPairArray : public FArray {
public:
    TPairArray() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
    TPairArray(const TPairArray &Other);
    ~TPairArray();
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    const T &operator()(INT Index) const { return static_cast<const T *>(Data)[Index]; }
    void Empty(INT Slack);
    TPairArray &operator=(const TPairArray &Other);
};

template <class T> __declspec(noinline) TPairArray<T>::TPairArray(const TPairArray &Other)
{
    ArrayMax = ArrayNum = Other.ArrayNum;
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"Farray::protectedcstor");
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}

template <class T> __declspec(noinline) void TPairArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

template <class T> __declspec(noinline)
TPairArray<T> &TPairArray<T>::operator=(const TPairArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) T(Other(i));
    }
    return *this;
}

template <class TK, class TI> class TMapBase {
public:
    class TPair {
    public:
        TPair(const TCHAR *InKey, const TI &InValue) : Key(InKey), Value(InValue) {}
        TPair(const TPair &Other)
            : HashNext(Other.HashNext), Key(Other.Key), Value(Other.Value) {}

        INT HashNext;
        TK Key;
        TI Value;
    };

    TMapBase() : Hash(0), HashCount(8) { Rehash(); }
    TMapBase(const TMapBase &Other) : Pairs(Other.Pairs), Hash(0), HashCount(Other.HashCount)
    {
        Rehash();
    }
    ~TMapBase();
    TMapBase &operator=(const TMapBase &Other)
    {
        Pairs = Other.Pairs;
        HashCount = Other.HashCount;
        Rehash();
        return *this;
    }

    void Rehash();
    TI &Add(const TCHAR *InKey, const TI &InValue);
    TI &Set(const TCHAR *InKey, const TI &InValue);
    TI *Find(const TK &Key);
    void Dump(FOutputDevice &Out);

    TPairArray<TPair> Pairs;
    INT *Hash;
    INT HashCount;
};

template <class TK, class TI> __declspec(noinline) void TMapBase<TK, TI>::Rehash()
{
    INT *NewHash = new (L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

template <class TK, class TI> __declspec(noinline)
TI &TMapBase<TK, TI>::Add(const TCHAR *InKey, const TI &InValue)
{
    TPair &Pair = *new (Pairs) TPair(InKey, InValue);
    INT iHash = GetTypeHash(Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

template <class TK, class TI> __declspec(noinline)
TI &TMapBase<TK, TI>::Set(const TCHAR *InKey, const TI &InValue)
{
    for (INT i = Hash[GetTypeHash(InKey) & (HashCount - 1)]; i != -1; ) {
        TPair &Pair = Pairs(i);
        if (!_wcsicmp(*Pair.Key, InKey)) {
            Pair.Value = InValue;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(InKey, InValue);
}

template <class TK, class TI> __declspec(noinline)
void TMapBase<TK, TI>::Dump(FOutputDevice &Out)
{
    Out.Logf(L"TMapBase: %i items, %i hash slots", Pairs.Num(), HashCount);
    for (INT i = 0; i < HashCount; i++) {
        INT Count = 0;
        for (INT j = Hash[i]; j != -1; j = Pairs(j).HashNext)
            Count++;
        Out.Logf(L"   Hash[%i] = %i", i, Count);
    }
}

typedef TMapBase<FString, FString> FStringMap;

class FConfigSection : public FStringMap {
};

class FConfigFile : public TMapBase<FString, FConfigSection> {
public:
    UBOOL Dirty;
    UBOOL NoSave;
    UBOOL Quotes;
};

typedef TMapBase<FString, FConfigFile> FConfigFileMap;

#endif
