// lazy_array_load.h -- TLazyArray::Load
#ifndef VERSUS_CORE_LAZY_ARRAY_LOAD_H
#define VERSUS_CORE_LAZY_ARRAY_LOAD_H

#include "lazy_array.h"

template<class T> inline void TLazyArray<T>::Load()
{
    if (SavedPos > 0) {
        INT PushedPos = SavedAr->Tell();
        SavedAr->Seek(SavedPos);
        *SavedAr << (TArray<T> &)*this;
        SavedPos *= -1;
        SavedAr->Seek(PushedPos);
    }
}

#endif
