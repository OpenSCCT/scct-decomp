// config_file_read_link.cpp -- the configuration maps' members, linked in as context
//
// The bodies of units recorded elsewhere, at the offsets given, under the names that
// core/config_file_read.h gives them. Never a unit of its own.
#include "config_file_read.h"
#include "app_stricmp.h"
#include "string_compare.h"

extern "C" __declspec(dllimport) int __cdecl _wcsicmp(const TCHAR *A, const TCHAR *B);

inline void *operator new[](unsigned int Size, const TCHAR *Tag)
{
    return GMalloc->Malloc(Size, Tag);
}
inline void *operator new(unsigned int, void *Storage) { return Storage; }
DWORD appStrihash(const TCHAR *Text);

// template  void TArray::Empty
template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

// template  TArray::~TArray
template <class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

template <class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> inline void TArray<T>::Shrink()
{
    if (ArrayMax != ArrayNum) {
        ArrayMax = ArrayNum;
        Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
    }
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

// template  void TMapBase::Shrink
template <class TK, class TI> __declspec(noinline) void TMapBase<TK, TI>::Shrink()
{
    Pairs.Shrink();
    while (HashCount > Pairs.Num() * 2 + 8)
        HashCount /= 2;
    Rehash();
}

// template  TI *TMapBase::Find
template <class TK, class TI> __declspec(noinline) TI *TMapBase<TK, TI>::Find(const TK &Key)
{
    for (INT i = Hash[appStrihash(*Key) & (HashCount - 1)]; i != -1; i = Pairs(i).HashNext)
        if (Pairs(i).Key == Key)
            return &Pairs(i).Value;
    return 0;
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

template void TArray<TMapBase<FString, FConfigSection>::TPair>::Empty(INT Slack);
template TArray<TMapBase<FString, FString>::TPair>::~TArray();
template TMapBase<FString, FString>::~TMapBase();
template void TMapBase<FString, FString>::Rehash();
template void TMapBase<FString, FConfigSection>::Rehash();
template void TMapBase<FString, FString>::Shrink();
template void TMapBase<FString, FConfigSection>::Shrink();
template FConfigSection *TMapBase<FString, FConfigSection>::Find(const FString &Key);
