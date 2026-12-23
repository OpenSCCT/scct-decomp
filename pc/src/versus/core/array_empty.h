// array_empty.h -- FArray::Empty for the functions that have it in line
#ifndef VERSUS_CORE_ARRAY_EMPTY_H
#define VERSUS_CORE_ARRAY_EMPTY_H

#include "containers.h"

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
