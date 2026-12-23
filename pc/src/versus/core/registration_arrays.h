#ifndef VERSUS_CORE_REGISTRATION_ARRAYS_H
#define VERSUS_CORE_REGISTRATION_ARRAYS_H

#include "../../unreal_types.h"

#include "memory_allocator.h"

extern const TCHAR FArrayAddTag[];      // L"FArray::Add"

#include "arrays.h"

template<class T> inline void TArray<T>::Empty()
{
    for (INT i = 0; i < ArrayNum; ++i)
        (*this)(i).~T();
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

#endif
