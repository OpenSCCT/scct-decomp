// Work item 0326: Versus RVA 0x10c100-0x10c215.
//
// Three link-time generated (LTCG) members of a TArray whose 28-byte element
// has a destructor (0x10c140, thiscall). The element type is not recovered,
// so it is UnnamedElement_10c140.
//   0x10c100 TArray<T>::Empty(Slack)        this in ESI, ret 4
//   0x10c160 TArray<T>::~TArray()           this on the stack, ret 4
//   0x10c1d0 TArray<T>::Remove(Index,Count) Index in EDI, this on the stack, ret 8

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"

template<class T> __declspec(noinline) TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

template<class T> __declspec(noinline) void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

template<class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

// 28-byte element; its destructor at 0x10c140 is called, not inlined.
struct UnnamedElement_10c140
{
    INT Fields[7];
    ~UnnamedElement_10c140();
};

template class TArray<UnnamedElement_10c140>;

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_10c100(TArray<UnnamedElement_10c140> *A, INT Slack) { A->Empty(Slack); }
void Driver_10c160(TArray<UnnamedElement_10c140> *A) { Escape(&GMalloc); A->~TArray(); }
void Driver_10c1d0(TArray<UnnamedElement_10c140> *A, INT Index, INT Count) { A->Remove(Index, Count); }
