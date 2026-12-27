// simple_array.h -- FSArray and TSArray, dynamic arrays that keep no capacity
//
// The bodies that some callers have in line are in headers of their own, simple_array_*.h.
#ifndef VERSUS_CORE_SIMPLE_ARRAY_H
#define VERSUS_CORE_SIMPLE_ARRAY_H

#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "mem_stack.h"

// The untyped storage. FSArray is the tag of its allocations.
class FSArray {
public:
    void *Data;
    INT   ArrayNum;

    FSArray() : Data(0), ArrayNum(0) {}
    ~FSArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    INT Num() const { return ArrayNum; }
    void Realloc(INT ElementSize);                          // 0x11a70
    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);              // 0x53e20
    void Remove(INT Index, INT Count, INT ElementSize);     // 0x11aa0
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
    }
};

template <class T> class TSArray : public FSArray {
public:
    TSArray() {}
    ~TSArray() { FSArray::Remove(0, ArrayNum, sizeof(T)); }

    T &operator()(INT Index) { return *(T *)((BYTE *)Data + Index * sizeof(T)); }
    INT Add(INT Count = 1) { return FSArray::Add(Count, sizeof(T)); }
    INT AddZeroed(INT Count = 1) { return FSArray::AddZeroed(sizeof(T), Count); }
    void Remove(INT Index, INT Count = 1) { FSArray::Remove(Index, Count, sizeof(T)); }
};

#endif // VERSUS_CORE_SIMPLE_ARRAY_H
