// array_destroy.h -- the destructor of TArray for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_DESTROY_H
#define VERSUS_CORE_ARRAY_DESTROY_H

#include "containers.h"

template<class T> inline TArray<T>::~TArray()
{
    Remove(0, ArrayNum);
}

#endif
