// convex_volume_remove.cpp -- TArray<FConvexPlane>::Empty,
// TArray<FConvexPlane>::~TArray<FConvexPlane>,
// TArray<FConvexPlane>::Remove
// 0x10c160 TArray<T>::~TArray()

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

// 28-byte element; its destructor is called, not inlined.
struct FConvexPlane
{
    INT Fields[7];
    ~FConvexPlane();
};

template class TArray<FConvexPlane>;

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_10c100(TArray<FConvexPlane> *A, INT Slack) { A->Empty(Slack); }
void Driver_10c160(TArray<FConvexPlane> *A) { Escape(&GMalloc); A->~TArray(); }
void Driver_10c1d0(TArray<FConvexPlane> *A, INT Index, INT Count) { A->Remove(Index, Count); }
