// url_operators.cpp -- FURL::operator=
// The compiler makes it: it assigns member after member.

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_copy.h"
#include "../core/array_destroy.h"
#include "url.h"

template <class T> __declspec(noinline) TArray<T> &TArray<T>::operator=(const TArray<T> &Other)
{
    if (this != &Other)
    {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) T(Other(i));
    }
    return *this;
}

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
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

// Scaffolding for the link, not part of the units. The assignment stays a call here, as in the functions
// that use it.
#pragma inline_depth(0)
void Driver_e97d0(FURL &A, const FURL &B)
{
    A = B;
}
#pragma inline_depth()
