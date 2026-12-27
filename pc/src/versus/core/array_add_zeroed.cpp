// array_add_zeroed.cpp -- FArray::AddZeroed
#include "../object/class_core.h"
#include "app_memzero.h"

__declspec(noinline) INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// Scaffolding for the link, not part of the unit.
void Driver_AddZeroed(FArray *Array, INT Count)
{
    Array->AddZeroed(4, Count);
    Array->AddZeroed(12, Count);
}
