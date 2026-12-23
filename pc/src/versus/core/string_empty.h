// string_empty.h -- FString::Empty for the functions that have it in line
#ifndef VERSUS_CORE_STRING_EMPTY_H
#define VERSUS_CORE_STRING_EMPTY_H

#include "containers.h"

inline void FString::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

#endif
