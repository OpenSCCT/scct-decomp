// lazy_array_destroy.h -- the destructor of TLazyArray
#ifndef VERSUS_CORE_LAZY_ARRAY_DESTROY_H
#define VERSUS_CORE_LAZY_ARRAY_DESTROY_H

#include "lazy_array.h"

template<class T> inline TLazyArray<T>::~TLazyArray()
{
    if (SavedAr)
        SavedAr->DetachLazyLoader(this);
}

#endif
