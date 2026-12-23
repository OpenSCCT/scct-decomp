// config_cache_sections_link.cpp -- the section maps' members, linked in as context
//
// The bodies of units recorded elsewhere, under the names core/config_cache_sections.h gives them.
// Never a unit of its own.
#include "config_cache_sections.h"

inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void *operator new(unsigned int, void *Storage) { return Storage; }
DWORD appStrihash(const TCHAR *Text);

// template  void TPairArray::Empty
template <class T> __declspec(noinline) void TPairArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

// template  TPairArray::~TPairArray
template <class T> __declspec(noinline) TPairArray<T>::~TPairArray()
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Remove(0, ArrayNum, sizeof(T));
    if (Data)
        GMalloc->Free(Data);
    Data = 0;
    ArrayNum = ArrayMax = 0;
}

// template  TMapBase::TMapBase
template <class TK, class TI> __declspec(noinline) TMapBase<TK, TI>::TMapBase()
    : Hash(0), HashCount(8)
{
    Rehash();
}

// template  TMapBase::~TMapBase
template <class TK, class TI> __declspec(noinline) TMapBase<TK, TI>::~TMapBase()
{
    if (Hash)
        GMalloc->Free(Hash);
    Hash = 0;
    HashCount = 0;
}

// template  void TMapBase::Rehash
template <class TK, class TI> __declspec(noinline) void TMapBase<TK, TI>::Rehash()
{
    INT *NewHash = new (L"HashMapHash") INT[HashCount];
    INT i;
    for (i = 0; i < HashCount; i++)
        NewHash[i] = -1;
    for (i = 0; i < Pairs.Num(); i++) {
        TPair &Pair = Pairs(i);
        INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
        Pair.HashNext = NewHash[iHash];
        NewHash[iHash] = i;
    }
    if (Hash)
        GMalloc->Free(Hash);
    Hash = NewHash;
}

// template  TI *TMapBase::Find
template <class TK, class TI> __declspec(noinline) TI *TMapBase<TK, TI>::Find(const TK &Key)
{
    for (INT i = Hash[appStrihash(*Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (!_wcsicmp(*Pairs(i).Key, *Key))
            return &Pairs(i).Value;
    return 0;
}

// template  TI &TMapBase::Set
template <class TK, class TI> __declspec(noinline)
TI &TMapBase<TK, TI>::Set(const TCHAR *InKey, const TI &InValue)
{
    for (INT i = Hash[appStrihash(InKey) & (HashCount - 1)]; i != -1; ) {
        TPair &Pair = Pairs(i);
        if (!_wcsicmp(*Pair.Key, InKey)) {
            Pair.Value = InValue;
            return Pair.Value;
        }
        i = Pair.HashNext;
    }
    return Add(InKey, InValue);
}

// FConfigSection::Add
__declspec(noinline) FString &FConfigSection::Add(const TCHAR *InKey, const TCHAR *InValue)
{
    TPair &Pair = *new (&Pairs(Pairs.FArray::Add(1, sizeof(TPair)))) TPair(InKey, InValue);
    INT iHash = appStrihash(*Pair.Key) & (HashCount - 1);
    Pair.HashNext = Hash[iHash];
    Hash[iHash] = Pairs.Num() - 1;
    if (HashCount * 2 + 8 < Pairs.Num()) {
        HashCount *= 2;
        Rehash();
    }
    return Pair.Value;
}

template class TMapBase<FString, FConfigSection>;
template class TMapBase<FString, FString>;
