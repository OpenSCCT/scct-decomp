// Work item 0044 (LTCG retry): Versus RVA 0xc4e0-0xc6f2.
// UE2 dynamic arrays (UnTemplate.h) instantiated for TCHAR and FString:
//   0xc4e0 TArray<TCHAR>::~TArray
//   0xc550 TArray<FString>::TArray(const TArray&)   (Other in EDI, this on stack)
//   0xc5f0 TArray<FString>::~TArray
//   0xc660 TArray<FString>::Empty(Slack)            (this in ESI)
//   0xc6a0 TArray<FString>::operator=               (this in EAX, Other in EDI)
// 0xc7d0 is TArray<FString>::Remove (Index in EDI); it is defined here so the
// link gives it the same register convention.
#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"
#include "array_construct.h"
#include "array_free.h"
#include "array_copy.h"
#include "array_destroy.h"
#include "array_assign.h"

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
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

// Explicit instantiations so the template members are emitted.
template class TArray<TCHAR>;
template class TArray<FString>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
TArray<FString> MakeList();
TArray<FString> Driver_c550(TArray<FString> &Local)
{
    Escape(&GMalloc);
    return Local;
}
void Driver_c6a0(TArray<FString> &Dest)
{
    Dest = MakeList();
}
void MayThrow(void *);
void Driver_c4e0()
{
    TArray<TCHAR> A;
    MayThrow(&A);
    TArray<FString> B;
    MayThrow(&B);
}
void Driver_c7d0(TArray<FString> &L, INT i, INT n)
{
    L.Remove(i, n);
    L.Remove(0, 2);
    L.Remove(i);
    L.Remove(n, i);
}
void Driver_c660(TArray<FString> &L, INT n)
{
    L.Empty(n);
    L.Empty(0);
    L.Empty(4);
}
