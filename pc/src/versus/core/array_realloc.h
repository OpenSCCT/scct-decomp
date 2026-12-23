// array_realloc.h -- FArray::Realloc for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_REALLOC_H
#define VERSUS_CORE_ARRAY_REALLOC_H

#include "containers.h"

inline void FArray::Realloc(INT ElementSize)
{
    if (!Data)
        Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
    else
        Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
}

#endif
