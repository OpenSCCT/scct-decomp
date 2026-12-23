// ubi_arrays.h -- the engine's array and string classes as the game service uses them
#ifndef VERSUS_UBI_UBI_ARRAYS_H
#define VERSUS_UBI_UBI_ARRAYS_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
    void ZeroItems(INT Index, INT Count, INT ElementSize);
    void Insert(INT Index, INT Count, INT ElementSize);
    void InsertZeroed(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template<class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { Remove(0, ArrayNum); }
    INT Num() const { return ArrayNum; }
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    const T &operator()(INT Index) const { return ((T *)Data)[Index]; }
    INT AddZeroed(INT Count = 1) { return FArray::AddZeroed(sizeof(T), Count); }
    void InsertZeroed(INT Index, INT Count = 1)
    {
        FArray::Insert(Index, Count, sizeof(T));
        FArray::ZeroItems(Index, Count, sizeof(T));
    }
    void Remove(INT Index, INT Count = 1);
    void Empty(INT Slack = 0) { FArray::Empty(sizeof(T), Slack); }
    // Removes every item and keeps the storage.
    void Reset()
    {
        for (INT i = 0; i < ArrayNum; i++) {
            T *Item = &(*this)(i);
            Item->~T();
        }
        ArrayNum = 0;
    }
    INT AddItem(const T &Item)
    {
        INT Index = FArray::Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

// Destroys the elements it takes out.
template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

class FString {
public:
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    FString(const FString &Other);
    FString(const TCHAR *In);
    FString(const ANSICHAR *In);
    ~FString();
    FString &operator=(const FString &Other);
    FString &operator=(const TCHAR *Other);
    static FString __cdecl Printf(const TCHAR *Format, ...);
    FString &operator+=(const TCHAR *Str);
    void Empty();
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

#endif
