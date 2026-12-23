// array_insert_zeroed.h -- FArray::InsertZeroed for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_INSERT_ZEROED_H
#define VERSUS_CORE_ARRAY_INSERT_ZEROED_H

#include "containers.h"
#include "app_memzero.h"

inline void FArray::InsertZeroed(INT Index, INT Count, INT ElementSize)
{
    Insert(Index, Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
}

#endif
