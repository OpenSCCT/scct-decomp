// array_copy_plain.h -- the copy constructor of TArray for elements that are copied as one block
//
// Include it before anything that reads core/array_copy.h, whose place it takes. The source
// declares
// appMemcpy.
#ifndef VERSUS_CORE_ARRAY_COPY_H
#define VERSUS_CORE_ARRAY_COPY_H

#include "containers.h"

template<class T> inline TArray<T>::TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
{
    appMemcpy(Data, Other.Data, ArrayNum * sizeof(T));
}

#endif
