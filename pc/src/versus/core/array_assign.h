// array_assign.h -- the assignment of TArray for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_ASSIGN_H
#define VERSUS_CORE_ARRAY_ASSIGN_H

#include "containers.h"

// Needs a placement new that appends to an array, such as the one in core/array_new.h.
template<class T> inline TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) T(Other(i));
    }
    return *this;
}

#endif
