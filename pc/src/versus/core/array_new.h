// array_new.h -- placement new that appends an element to an array
#ifndef VERSUS_CORE_ARRAY_NEW_H
#define VERSUS_CORE_ARRAY_NEW_H

#include "containers.h"

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

#endif
