// sarray_add_zeroed.cpp -- growing a compact array by cleared items
#include "../build.h"
#include "memory_allocator.h"
#include "app_memzero.h"
#include "simple_array.h"

// FSArray::Add: the recorded unit is versus-vd-3b5e0; its body is here for the link alone.
__declspec(noinline) INT FSArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    ArrayNum += Count;
    if (!Data)
        Data = ArrayNum * ElementSize > 0
            ? (BYTE *)GMalloc->Malloc(ArrayNum * ElementSize, L"FSArray::Add") : 0;
    else
        Data = (BYTE *)GMalloc->Realloc(Data, ArrayNum * ElementSize, L"FSArray");
    return Index;
}

// FSArray::AddZeroed
__declspec(noinline) INT FSArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, ElementSize * Count);
    return Index;
}

// Scaffolding for the link, not part of the unit.
void Driver_AddZeroed(FSArray *Array, INT *Values)
{
    Values[0] = Array->AddZeroed(Values[1], Values[2]);
    Values[3] = Array[1].AddZeroed(Values[4], Values[5]);
}
