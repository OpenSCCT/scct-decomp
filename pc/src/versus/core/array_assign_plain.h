// array_assign_plain.h -- the assignment of TArray for elements that are copied as one block
//
// Include it before anything that reads core/array_assign.h, whose place it takes. The source
// declares
// appMemcpy.
#ifndef VERSUS_CORE_ARRAY_ASSIGN_H
#define VERSUS_CORE_ARRAY_ASSIGN_H

#include "containers.h"

template<class T> inline TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    if (this != &Other) {
        FArray::Empty(sizeof(T), Other.ArrayNum);
        appMemcpy(Data, Other.Data, Other.ArrayNum * sizeof(T));
        ArrayNum = Other.ArrayNum;
    }
    return *this;
}

#endif
