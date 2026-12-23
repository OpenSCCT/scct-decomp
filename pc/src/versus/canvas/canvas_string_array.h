// canvas_string_array.h -- arrays of strings as the canvas builds them
#ifndef VERSUS_CANVAS_CANVAS_STRING_ARRAY_H
#define VERSUS_CANVAS_CANVAS_STRING_ARRAY_H

#include "canvas_font_metrics.h"
#include "../core/app_memzero.h"
#include "../core/memory_allocator.h"
#include "../core/containers.h"
#include "../core/array_free.h"
#include "../core/array_destroy_plain.h"

// FAKEMATCH: the original is FArray::Add, 0x44e0, which the link expands in some callers.
__forceinline INT AddInPlace(FArray &Array, INT Count, INT ElementSize)
{
    INT Index = Array.ArrayNum;
    if ((Array.ArrayNum += Count) > Array.ArrayMax) {
        Array.ArrayMax = Array.ArrayNum + 3 * Array.ArrayNum / 8 + 32;
        if (!Array.Data)
            Array.Data = GMalloc->Malloc(Array.ArrayMax * ElementSize, L"FArray::Add");
        else
            Array.Data = GMalloc->Realloc(Array.Data, Array.ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FAKEMATCH: the original is FArray::AddZeroed, 0x15400, expanded with the Add inside it.
__forceinline INT AddZeroedInPlace(FArray &Array, INT ElementSize, INT Count)
{
    INT Index = AddInPlace(Array, Count, ElementSize);
    appMemzero((BYTE *)Array.Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FAKEMATCH: the original is FArray::AddZeroed, 0x15400, expanded with a call of Add.
__forceinline INT AddZeroedByCall(FArray &Array, INT ElementSize, INT Count)
{
    INT Index = Array.Add(Count, ElementSize);
    appMemzero((BYTE *)Array.Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FAKEMATCH: the original is TArray::AddZeroed; each caller names the way retail expands it.
template<class T> __forceinline INT AddZeroedInPlace(TArray<T> &Array, INT Count = 1)
{
    return AddZeroedInPlace((FArray &)Array, sizeof(T), Count);
}

// FAKEMATCH: the original is TArray::AddZeroed; each caller names the way retail expands it.
template<class T> __forceinline INT AddZeroedByCall(TArray<T> &Array, INT Count = 1)
{
    return AddZeroedByCall((FArray &)Array, sizeof(T), Count);
}

#endif
