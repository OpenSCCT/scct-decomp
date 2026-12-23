// array_find.h -- TArray::FindItem and TArray::FindItemIndex for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_FIND_H
#define VERSUS_CORE_ARRAY_FIND_H

#include "containers.h"

// Whether Item is in the array; Index receives the position of its first copy.
template<class T> inline UBOOL TArray<T>::FindItem(const T &Item, INT &Index) const
{
    for (Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return 1;
    return 0;
}

template<class T> inline INT TArray<T>::FindItemIndex(const T &Item) const
{
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            return Index;
    return -1;
}

#endif
