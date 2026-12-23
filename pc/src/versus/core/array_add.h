// array_add.h -- FArray::Add for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_ADD_H
#define VERSUS_CORE_ARRAY_ADD_H

#include "containers.h"

inline INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

#endif
