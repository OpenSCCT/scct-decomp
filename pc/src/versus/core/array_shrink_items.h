// array_shrink_items.h -- TArray::Shrink for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_SHRINK_ITEMS_H
#define VERSUS_CORE_ARRAY_SHRINK_ITEMS_H

#include "containers.h"

template<class T> inline void TArray<T>::Shrink()
{
    FArray::Shrink(sizeof(T));
}

#endif
