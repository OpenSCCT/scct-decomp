// level_array_destructors_arrays.cpp -- TArray<FRegistrationEntry>::~TArray<FRegistrationEntry>

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

// FArray from Unreal Engine 2; Remove is.

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// The 0x48-byte element; destructor.
struct FRegistrationEntry
{
    DWORD Fields[18];
    ~FRegistrationEntry();
};

template class TArray<FRegistrationEntry>;

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_ab180(TArray<FRegistrationEntry>* A)
{
    Escape(&GMalloc);
    A->~TArray();
}
