// array_free.h -- the destructor of FArray for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_FREE_H
#define VERSUS_CORE_ARRAY_FREE_H

#include "containers.h"

inline FArray::~FArray()
{
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
    }
    ArrayNum = ArrayMax = 0;
}

#endif
