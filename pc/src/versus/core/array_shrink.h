// array_shrink.h -- FArray::Shrink for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_SHRINK_H
#define VERSUS_CORE_ARRAY_SHRINK_H

#include "containers.h"

__forceinline void FArray::Shrink(INT ElementSize)
{
    if (ArrayMax != ArrayNum) {
        ArrayMax = ArrayNum;
        Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
}

#endif
