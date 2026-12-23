// array_remove.h -- TArray::Remove for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_REMOVE_H
#define VERSUS_CORE_ARRAY_REMOVE_H

#include "containers.h"

template<class T> inline void TArray<T>::Remove(INT Index, INT Count)
{
    for (INT i = Index; i < Index + Count; i++)
        (&(*this)(i))->~T();
    FArray::Remove(Index, Count, sizeof(T));
}

#endif
