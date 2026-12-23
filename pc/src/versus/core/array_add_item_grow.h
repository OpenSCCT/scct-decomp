// array_add_item_grow.h -- TArray::AddItem with FArray::Add in line in it
//
// For the sources whose other callers of FArray::Add call it. Include it before anything that reads
// core/array_add_item.h, whose place it takes.
#ifndef VERSUS_CORE_ARRAY_ADD_ITEM_H
#define VERSUS_CORE_ARRAY_ADD_ITEM_H

#include "containers.h"

template<class T> inline INT TArray<T>::AddItem(const T &Item)
{
    INT Index = ArrayNum;
    if (++ArrayNum > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * sizeof(T), L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * sizeof(T), L"FArray");
    }
    (*this)(Index) = Item;
    return Index;
}

#endif
