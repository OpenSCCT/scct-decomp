// array_construct.h -- the FArray constructor that takes a size, for the functions that have it in
// line
#ifndef VERSUS_CORE_ARRAY_CONSTRUCT_H
#define VERSUS_CORE_ARRAY_CONSTRUCT_H

#include "containers.h"

// The tag is the one that retail has in this place.
inline FArray::FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
{
    if (!ArrayMax)
        Data = 0;
    else
        Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
}

#endif
