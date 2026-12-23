// array_empty_all_plain.h -- TArray::Empty for arrays whose elements have no destructor
//
// Include it before anything that reads core/array_empty_all.h, whose place it takes.
#ifndef VERSUS_CORE_ARRAY_EMPTY_ALL_H
#define VERSUS_CORE_ARRAY_EMPTY_ALL_H

#include "containers.h"

inline void FArray::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

template<class T> inline void TArray<T>::Empty()
{
    FArray::Empty();
}

#endif
