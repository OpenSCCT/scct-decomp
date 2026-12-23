// array_empty_all.h -- FArray::Empty and TArray::Empty without a slack for the functions that have
// it in line
#ifndef VERSUS_CORE_ARRAY_EMPTY_ALL_H
#define VERSUS_CORE_ARRAY_EMPTY_ALL_H

#include "containers.h"

inline void FArray::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

template<class T> inline void TArray<T>::Empty()
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty();
}

#endif
