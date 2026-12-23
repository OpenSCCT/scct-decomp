// Work item 0075 (w3): Versus RVA 0xa9060 and 0xa90d0.
// TArray<T>::~TArray and TArray<T>::Remove for a 0x34-byte element whose
// destructor is retail 0xa4770. The element type is not identified (no
// vtable label or string), so it has a neutral name. Retail built this unit
// with /GL and linked with /LTCG: the destructor takes `this` on the stack
// (ret 4), Remove takes Index in EDI and `this`, Count on the stack.

#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"

// __declspec(noinline) stands in for retail call sites the LTCG inliner declined.
template <class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// Neutral name: 0x34-byte element, destructor at retail 0xa4770.
class UnnamedElement_a4770
{
public:
    INT unk_0[13];
    ~UnnamedElement_a4770(); // RVA 0xa4770
};

// RVA 0xa9060 is TArray<UnnamedElement_a4770>::~TArray,
// RVA 0xa90d0 is TArray<UnnamedElement_a4770>::Remove.
template class TArray<UnnamedElement_a4770>;

// Scaffolding for the LTCG link, not part of the unit.
void Escape(void *);
void Driver_a9060(TArray<UnnamedElement_a4770> *A)
{
    Escape(&GMalloc);
    A->~TArray();
}
