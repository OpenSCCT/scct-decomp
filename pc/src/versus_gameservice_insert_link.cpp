// versus_gameservice_insert_link.cpp -- FArray::Insert linked in as context for its callers
//
// This file is never a unit of its own. It gives the link the register convention of the call.
#include "versus_gameservice.h"

// FArray::Insert
void FArray::Insert(INT Index, INT Count, INT ElementSize)
{
    INT OldNum = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Insert");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    memmove((BYTE *)Data + (Index + Count) * ElementSize, (BYTE *)Data + Index * ElementSize,
            (OldNum - Index) * ElementSize);
}

// FString::operator!=
UBOOL FString::operator!=(const FString &Other) const
{
    return appStricmp(**this, *Other) != 0;
}

// Retail calls the operator with the ordinary calling convention.
UBOOL (FString::*GStringLinkNotEqual)(const FString &) const = &FString::operator!=;
