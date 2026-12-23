// array_clear.h -- TArray::Empty for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_CLEAR_H
#define VERSUS_CORE_ARRAY_CLEAR_H

#include "containers.h"

template<class T> inline void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

#endif
