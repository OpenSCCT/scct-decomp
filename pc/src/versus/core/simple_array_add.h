// simple_array_add.h -- the body of FSArray::Add, for sources whose functions have it in line
#ifndef VERSUS_CORE_SIMPLE_ARRAY_ADD_H
#define VERSUS_CORE_SIMPLE_ARRAY_ADD_H

#include "simple_array.h"

inline INT FSArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    ArrayNum += Count;
    if (Data == 0) {
        INT Size = ArrayNum * ElementSize;
        Data = Size > 0 ? GMalloc->Malloc(Size, L"FSArray::Add") : 0;
    } else
        Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, L"FSArray");
    return Index;
}

#endif // VERSUS_CORE_SIMPLE_ARRAY_ADD_H
