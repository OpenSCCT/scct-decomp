// versus_gameservice_inline_add.h -- FArray::Add and FArray::AddZeroed where retail expands them
//
// Most of the game service's functions call both. The functions of the files that include this
// header hold their bodies.
#ifndef VERSUS_GAMESERVICE_INLINE_ADD_H
#define VERSUS_GAMESERVICE_INLINE_ADD_H

#include "versus_gameservice.h"
#include "versus_app_memzero.h"

inline INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FAKEMATCH: the original is TArray<T>::AddZeroed(Count). The compiler declines to expand the
// member here and expands this function with the same body.
__forceinline INT AddCleared(FArray &Array, INT ElementSize, INT Count = 1)
{
    INT Index = Array.Add(Count, ElementSize);
    appMemzero((BYTE *)Array.Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

#endif
