// array_destroy_plain.h -- the destructor of TArray for arrays whose elements have no destructor
//
// Include it before anything that reads core/array_destroy.h, whose place it takes.
#ifndef VERSUS_CORE_ARRAY_DESTROY_H
#define VERSUS_CORE_ARRAY_DESTROY_H

#include "containers.h"

template<class T> inline TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

#endif
