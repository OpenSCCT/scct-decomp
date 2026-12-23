// array_pop.h -- TArray::Pop for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_POP_H
#define VERSUS_CORE_ARRAY_POP_H

#include "containers.h"

template<class T> inline T TArray<T>::Pop()
{
    T Result = ((T *)Data)[ArrayNum - 1];
    FArray::Remove(ArrayNum - 1, 1, sizeof(T));
    return Result;
}

#endif
