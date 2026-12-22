// versus_sarray_add_zeroed.cpp -- growing a compact array by cleared items
#include "versus_build.h"
#include "versus_malloc.h"
#include "versus_app_memzero.h"

extern const TCHAR FSArrayAddTag[];     // "FSArray::Add"
extern const TCHAR FSArrayTag[];        // "FSArray"

// An array without a separate capacity: every change of the count reallocates it.
class FSArray {
public:
    BYTE *Data;
    INT Num;

    INT Add(INT Count, INT ElementSize);
    INT AddZeroed(INT ElementSize, INT Count);
};

// FSArray::Add: the recorded unit is versus-vd-3b5e0; its body is here for the link alone.
__declspec(noinline) INT FSArray::Add(INT Count, INT ElementSize)
{
    INT Index = Num;
    Num += Count;
    if (!Data)
        Data = Num * ElementSize > 0
            ? (BYTE *)GMalloc->Malloc(Num * ElementSize, FSArrayAddTag) : 0;
    else
        Data = (BYTE *)GMalloc->Realloc(Data, Num * ElementSize, FSArrayTag);
    return Index;
}

// FSArray::AddZeroed
__declspec(noinline) INT FSArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero(Data + Index * ElementSize, ElementSize * Count);
    return Index;
}

// Scaffolding for the link, not part of the unit.
void Driver_AddZeroed(FSArray *Array, INT *Values)
{
    Values[0] = Array->AddZeroed(Values[1], Values[2]);
    Values[3] = Array[1].AddZeroed(Values[4], Values[5]);
}
