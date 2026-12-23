// array_empty_all_call.h -- core/array_empty_all.h for callers that retail leaves with a
// call of FArray::Empty
#ifndef VERSUS_CORE_ARRAY_EMPTY_ALL_H
#define VERSUS_CORE_ARRAY_EMPTY_ALL_H

#include "containers.h"

template<class T> inline void TArray<T>::Empty()
{
    FArray::Empty(sizeof(T), 0);
}

#endif
