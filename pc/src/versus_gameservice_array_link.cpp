// versus_gameservice_array_link.cpp -- FArray::Add linked in as context for its callers
//
// This file is never a unit of its own. Link-time code generation expands some calls of
// FArray::Add in place, so units that show it name this file as ltcg_context.
#include "versus_gameservice.h"

// FArray::Add
INT FArray::Add(INT Count, INT ElementSize)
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

// FArray::Remove
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize,
                   (BYTE *)Data + (Index + Count) * ElementSize,
                   (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (ArrayNum) {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            } else {
                GMalloc->Free(Data);
                Data = 0;
            }
        }
    }
}

// Retail also calls both from objects built without link-time code generation, so they keep the
// ordinary calling convention. Their addresses have the same effect.
INT (FArray::*GArrayLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GArrayLinkRemove)(INT, INT, INT) = &FArray::Remove;
