#ifndef VERSUS_ENGINE_INTERACTION_ARRAY_H
#define VERSUS_ENGINE_INTERACTION_ARRAY_H

#include "../core/array_storage.h"
#include "../core/containers.h"
#include "../core/array_clear.h"

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array);

template<class T> inline void *operator new(unsigned int Size, TArray<T> &Array)
{
    INT Index = Array.FArray::Add(1, sizeof(T));
    return &Array(Index);
}

template<class T> TArray<T> &TArray<T>::operator=(const TArray &Other)
{
    if (this != &Other) {
        Empty(Other.ArrayNum);
        for (INT i = 0; i < Other.ArrayNum; i++)
            new (*this) T(Other(i));
    }
    return *this;
}

template<class T> TArray<T>::~TArray()
{
    for (INT i = 0; i < ArrayNum; i++)
        (*this)(i).~T();
    FArray::Remove(0, ArrayNum, sizeof(T));
}

#endif
