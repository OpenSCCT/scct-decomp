// array_add_unique.h -- TArray::AddUniqueItem for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_ADD_UNIQUE_H
#define VERSUS_CORE_ARRAY_ADD_UNIQUE_H

#include "containers.h"

template<class T> inline INT TArray<T>::AddUniqueItem(const T &Item)
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return AddItem(Item);
}

#endif
