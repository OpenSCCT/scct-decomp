// array_add_zeroed.h -- FArray::AddZeroed for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_ADD_ZEROED_H
#define VERSUS_CORE_ARRAY_ADD_ZEROED_H

#include "containers.h"
#include "app_memzero.h"

inline INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

#endif
