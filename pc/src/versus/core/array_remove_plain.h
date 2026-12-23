// array_remove_plain.h -- TArray::Remove for arrays whose elements have no destructor
//
// Include it before anything that reads core/array_remove.h, whose place it takes.
#ifndef VERSUS_CORE_ARRAY_REMOVE_H
#define VERSUS_CORE_ARRAY_REMOVE_H

#include "containers.h"

template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    FArray::Remove(Index, Count, sizeof(T));
}

#endif
