// mesh_array_destructors_arrays_3.cpp -- the destructor of an array whose elements have one

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        ((T *)Data)[i].~T();
    FArray::Remove(Index, Count, sizeof(T));
}

struct UnnamedElement_0a52a0 {
    ~UnnamedElement_0a52a0();   // 0xa52a0
    INT unk_0[6];
};

typedef TArray<UnnamedElement_0a52a0> UnnamedArray_0a51e0;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_a51e0(UnnamedArray_0a51e0 *A, UnnamedArray_0a51e0 *B)
{
    Escape(&GMalloc);
    A->~TArray();
    B->~TArray();
}
