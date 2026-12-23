// array_copy.h -- the copy constructor of TArray for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_COPY_H
#define VERSUS_CORE_ARRAY_COPY_H

#include "containers.h"

// Needs a placement new that appends to an array, such as the one in core/array_new.h.
template<class T> inline TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    ArrayNum = 0;
    for (INT i = 0; i < Other.ArrayNum; i++)
        new (*this) T(Other(i));
}

#endif
