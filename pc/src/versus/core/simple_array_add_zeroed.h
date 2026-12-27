// simple_array_add_zeroed.h -- the body of FSArray::AddZeroed, for sources whose functions have it in line
#ifndef VERSUS_CORE_SIMPLE_ARRAY_ADD_ZEROED_H
#define VERSUS_CORE_SIMPLE_ARRAY_ADD_ZEROED_H

#include "app_memzero.h"
#include "simple_array.h"

inline INT FSArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

#endif // VERSUS_CORE_SIMPLE_ARRAY_ADD_ZEROED_H
