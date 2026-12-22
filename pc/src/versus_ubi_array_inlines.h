// versus_ubi_array_inlines.h -- the array methods the compiler could put into their callers
//
// Retail has each of them both inlined and as a function of its own. The bodies follow the units
// versus-array-add and versus-array-add-zeroed.
#ifndef VERSUS_UBI_ARRAY_INLINES_H
#define VERSUS_UBI_ARRAY_INLINES_H

#include "versus_ubi_arrays.h"
#include "versus_app_memzero.h"

#define ARRAY_SLACK(Num) ((Num) + 3 * (Num) / 8 + 32)

// FArray::Add
inline INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ARRAY_SLACK(ArrayNum);
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FArray::ZeroItems: clears items just added; the name is ours.
inline void FArray::ZeroItems(INT Index, INT Count, INT ElementSize)
{
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
}

// FArray::AddZeroed
inline INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FArray::Empty
inline void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

#endif
