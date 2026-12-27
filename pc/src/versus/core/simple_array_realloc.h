// simple_array_realloc.h -- the body of FSArray::Realloc, for sources whose functions have it in line
#ifndef VERSUS_CORE_SIMPLE_ARRAY_REALLOC_H
#define VERSUS_CORE_SIMPLE_ARRAY_REALLOC_H

#include "simple_array.h"

inline void FSArray::Realloc(INT ElementSize)
{
    Data = GMalloc->Realloc(Data, ArrayNum * ElementSize, L"FSArray");
}

#endif // VERSUS_CORE_SIMPLE_ARRAY_REALLOC_H
