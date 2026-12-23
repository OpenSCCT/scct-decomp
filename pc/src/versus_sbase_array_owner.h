// versus_sbase_array_owner.h -- the array destructors, for SBase units that own a local array
#ifndef VERSUS_SBASE_ARRAY_OWNER_H
#define VERSUS_SBASE_ARRAY_OWNER_H

#include "versus_sbase_actor_layout.h"
#include "versus_malloc.h"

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
