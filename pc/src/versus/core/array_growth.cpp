// array_growth.cpp -- FArray: making room inside an array and changing its size

#include "../build.h"
#include "memory_allocator.h"
#include "containers.h"

// Earlier notes cite UE2.

extern "C" __declspec(dllimport) void* __cdecl memmove(void* Dest, const void* Src, unsigned int Count);

void FArray::Insert(INT Index, INT Count, INT ElementSize)
{
    INT OldNum = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax)
    {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (!Data)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, (const TCHAR*)L"FArray::Insert");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, (const TCHAR*)L"FArray");
    }
    memmove((unsigned char*)Data + (Index + Count) * ElementSize,
            (unsigned char*)Data + Index * ElementSize,
            (OldNum - Index) * ElementSize);
}

// FArray::Empty (Unreal Engine 2).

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

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_4450(FArray *A, INT Index, INT Count, INT ElementSize)
{
    Escape(&GMalloc);
    A->Insert(Index, Count, ElementSize);
    A->Insert(Count, Index, ElementSize);
}
