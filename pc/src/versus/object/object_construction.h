// object_construction.h -- allocation, arrays and strings as object constructors use them
#ifndef VERSUS_OBJECT_OBJECT_CONSTRUCTION_H
#define VERSUS_OBJECT_OBJECT_CONSTRUCTION_H

#include "../build.h"
#include "object_unmerged.h"
#include "../math/core_math.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_free.h"
#include "../core/array_destroy.h"
#include "../core/array_remove.h"

enum EInternal { EC_Internal };

inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}

// An array that also records the object it belongs to.
template<class T> class TTransArray : public TArray<T> {
public:
    UObject *Owner;
    TTransArray(UObject *InOwner, INT InNum = 0) : TArray<T>(InNum), Owner(InOwner) {}
};

// An array without a capacity field.
class FSimpleArray {
public:
    void *Data;
    INT ArrayNum;
    FSimpleArray() : Data(0), ArrayNum(0) {}
    ~FSimpleArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = 0;
    }
    void Remove(INT Index, INT Count, INT ElementSize);     // RVA 0x11aa0
};

template<class T> class TSimpleArray : public FSimpleArray {
public:
    ~TSimpleArray() { Remove(0, ArrayNum, sizeof(T)); }
};

#endif
