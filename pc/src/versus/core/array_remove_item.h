// array_remove_item.h -- TArray::RemoveItem for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_REMOVE_ITEM_H
#define VERSUS_CORE_ARRAY_REMOVE_ITEM_H

#include "containers.h"

template<class T> inline INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}

#endif
