// lazy_array_unload.h -- TLazyArray::Unload for the functions that have it in line
#ifndef VERSUS_CORE_LAZY_ARRAY_UNLOAD_H
#define VERSUS_CORE_LAZY_ARRAY_UNLOAD_H

#include "lazy_array.h"

template<class T> inline void TLazyArray<T>::Unload()
{
    if (SavedPos < 0) {
        Empty();
        SavedPos = -SavedPos;
    }
}

#endif
