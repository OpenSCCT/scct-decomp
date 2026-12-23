// Work item 0080 (wave 3): Versus RVA 0xab180, TArray<T>::~TArray for a
// 0x48-byte element type, compiled with VC7.0 /GL and linked with /LTCG
// (`this` on the stack, ret 4). The element type is unnamed: nothing in the
// retail code names it (its destructor is retail 0x109ab240).
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

// FArray from Unreal Engine 2; Remove is retail 0x109119c0.

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// The 0x48-byte element (neutral name); destructor at retail 0x109ab240.
struct UnnamedElement_ab240
{
    DWORD Fields[18];
    ~UnnamedElement_ab240();
};

template class TArray<UnnamedElement_ab240>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ab180(TArray<UnnamedElement_ab240>* A)
{
    Escape(&GMalloc);
    A->~TArray();
}
