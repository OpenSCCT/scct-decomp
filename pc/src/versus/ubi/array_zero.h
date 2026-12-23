// array_zero.h -- the array method that clears new items, for its callers
#ifndef VERSUS_UBI_ARRAY_ZERO_H
#define VERSUS_UBI_ARRAY_ZERO_H

#include "ubi_arrays.h"
#include "../core/app_memzero.h"

// FArray::ZeroItems: clears items just added; the name is ours.
inline void FArray::ZeroItems(INT Index, INT Count, INT ElementSize)
{
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
}

#endif
