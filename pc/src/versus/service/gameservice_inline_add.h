// gameservice_inline_add.h -- FArray::Add and FArray::AddZeroed where retail expands them
//
// Most of the game service's functions call both. The functions of the files that include this
// header hold their bodies.
#ifndef VERSUS_SERVICE_GAMESERVICE_INLINE_ADD_H
#define VERSUS_SERVICE_GAMESERVICE_INLINE_ADD_H

#include "gameservice.h"
#include "../core/app_memzero.h"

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

inline INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

#endif
