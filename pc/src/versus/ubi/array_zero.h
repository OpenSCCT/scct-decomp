// array_zero.h -- the array method that clears new items, for its callers
#ifndef VERSUS_UBI_ARRAY_ZERO_H
#define VERSUS_UBI_ARRAY_ZERO_H

#include "ubi_arrays.h"
#include "../core/app_memzero.h"

// Clears items just added; the name is ours.
inline void ZeroItems(FArray &Array, INT Index, INT Count, INT ElementSize)
{
    appMemzero((BYTE *)Array.Data + Index * ElementSize, Count * ElementSize);
}

// Retail has the insertion called and the clearing in line.
template<class T> inline void TArray<T>::InsertZeroed(INT Index, INT Count)
{
    FArray::Insert(Index, Count, sizeof(T));
    ZeroItems(*this, Index, Count, sizeof(T));
}

#endif
