// array_add_item.h -- TArray::AddItem for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_ADD_ITEM_H
#define VERSUS_CORE_ARRAY_ADD_ITEM_H

#include "containers.h"

template<class T> inline INT TArray<T>::AddItem(const T &Item)
{
    INT Index = Add();
    (*this)(Index) = Item;
    return Index;
}

#endif
