// RVA 0xab2a0: TArray<T>::~TArray for a 12-byte element type that holds a
// TArray of 4-byte items (element type not recovered; FElement_0ab310 is a
// neutral name, its destructor is at RVA 0xab310 and calls ~TArray at 0x17bf30). LTCG unit: the array arrives on the
// stack (ret 4); TArray::Remove (RVA 0xab250) takes Index in EDI.
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

template <class T> void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

struct FElement_0ab310 {
    INT A, B, C;
    ~FElement_0ab310();
};

template class TArray<FElement_0ab310>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_0ab2a0(TArray<FElement_0ab310> *A, INT I, INT N)
{
    Escape(&GMalloc);
    A->Remove(I, N);
    A->Remove(I + 1, N);
    A->Remove(I + 2, N);
    A->Remove(I + 3, N);
    A->Remove(I + 4, N);
    A->Remove(I + 5, N);
    A->~TArray<FElement_0ab310>();
}
