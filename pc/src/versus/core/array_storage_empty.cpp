// array_storage_empty.cpp -- FArray::Empty
//
// FArray::Empty (Unreal Engine 2).

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"

void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack)
    {
        if (ArrayMax != Slack)
        {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    }
    else if (Data)
    {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}
