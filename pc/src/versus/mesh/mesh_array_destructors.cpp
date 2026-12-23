// mesh_array_destructors.cpp -- array members of a skeletal mesh whose elements hold lists of
// points

#include "../build.h"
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

// The group serializer at 0xc1330 writes the vertex indices before the weight index.
class UnnamedElement_a63a0
{
public:
    TArray<unsigned short> Vertices;
    INT WeightIndex;
    ~UnnamedElement_a63a0();
};

// A two-word array (data, count) whose Remove is retail 0x10911aa0
// (remove_simple_array).
class FSimpleArray
{
public:
    void* Data;
    INT ArrayNum;
    ~FSimpleArray()
    {
        if (Data)
        {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);
};

// The 48-byte element of the simple array at 0xa6400.
class UnnamedElement_a6400
{
public:
    DWORD Fields[12];
};

template<class T> class TSimpleArray : public FSimpleArray
{
public:
    // Retail callers live in other objects; noinline stands in for them.
    __declspec(noinline) ~TSimpleArray()
    {
        Remove(0, ArrayNum);
    }
    void Remove(INT Index, INT Count)
    {
        FSimpleArray::Remove(Index, Count, sizeof(T));
    }
};

template class TArray<UnnamedElement_a63a0>;

// Scaffolding for the link, not part of the unit.
void Escape(void*);
void Driver_a63a0(TArray<UnnamedElement_a63a0>* A, INT Index, INT Count)
{
    A->Remove(Index, Count);
}
void Driver_a6330(TArray<UnnamedElement_a63a0>* A)
{
    Escape(&GMalloc);
    A->~TArray<UnnamedElement_a63a0>();
}
void Driver_a6400(TSimpleArray<UnnamedElement_a6400>* A)
{
    Escape(&GMalloc);
    A->~TSimpleArray<UnnamedElement_a6400>();
}
