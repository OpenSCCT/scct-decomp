// level_array_destructors.cpp -- destructors of the arrays that a level holds
// TArray of 4-byte items.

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

struct FTransRecord {
    INT A, B, C;
    ~FTransRecord();
};

template class TArray<FTransRecord>;

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_ab180(TArray<FRegistrationEntry>* A)
{
    Escape(&GMalloc);
    A->~TArray();
}

void Driver_0ab2a0(TArray<FTransRecord> *A, INT I, INT N)
{
    Escape(&GMalloc);
    A->Remove(I, N);
    A->Remove(I + 1, N);
    A->Remove(I + 2, N);
    A->Remove(I + 3, N);
    A->Remove(I + 4, N);
    A->Remove(I + 5, N);
    A->~TArray<FTransRecord>();
}
