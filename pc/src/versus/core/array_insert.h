// array_insert.h -- the insertions of TArray for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_INSERT_H
#define VERSUS_CORE_ARRAY_INSERT_H

#include "containers.h"

template<class T> inline void TArray<T>::Insert(INT Index, INT Count)
{
    FArray::Insert(Index, Count, sizeof(T));
}

template<class T> inline void TArray<T>::InsertZeroed(INT Index, INT Count)
{
    FArray::InsertZeroed(Index, Count, sizeof(T));
}

template<class T> inline void TArray<T>::InsertItem(INT Index, const T &Item)
{
    FArray::Insert(Index, 1, sizeof(T));
    (*this)(Index) = Item;
}

#endif
