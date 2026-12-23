// array_count.h -- TArray::CountBytes for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_COUNT_H
#define VERSUS_CORE_ARRAY_COUNT_H

#include "containers.h"

// Needs the class FArchive.
template<class T> inline void TArray<T>::CountBytes(FArchive &Ar)
{
    Ar.CountBytes(ArrayNum * sizeof(T), ArrayMax * sizeof(T));
}

#endif
