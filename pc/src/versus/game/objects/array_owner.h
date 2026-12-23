// array_owner.h -- the array destructors, for SBase units that own a local array
#ifndef VERSUS_GAME_OBJECTS_ARRAY_OWNER_H
#define VERSUS_GAME_OBJECTS_ARRAY_OWNER_H

#include "actor_layout.h"
#include "../../core/memory_allocator.h"

inline FArray::~FArray()
{
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
    }
    ArrayNum = ArrayMax = 0;
}

template<class T> inline TArray<T>::~TArray()
{
    for (INT i = 0; i < ArrayNum; ++i)
        ((T *)Data)[i].~T();
    FArray::Remove(0, ArrayNum, sizeof(T));
}

#endif // VERSUS_SBASE_ARRAY_OWNER_H
