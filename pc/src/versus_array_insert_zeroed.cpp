// versus_array_insert_zeroed.cpp -- FArray::InsertZeroed
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_app_memzero.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
                                                       unsigned int Count);

// The untyped storage of every dynamic array.
class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    void Insert(INT Index, INT Count, INT ElementSize);
    void InsertZeroed(INT Index, INT Count, INT ElementSize);
};

// FArray::Insert (0x4450), defined here so that the link gives it the convention of the
// executable. It is compared on its own elsewhere.
__declspec(noinline) void FArray::Insert(INT Index, INT Count, INT ElementSize)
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

// FArray::InsertZeroed
__declspec(noinline) void FArray::InsertZeroed(INT Index, INT Count, INT ElementSize)
{
    Insert(Index, Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
}

// Scaffolding for the link, not part of the unit.
void Driver_InsertZeroed(FArray *Array, INT Index, INT Count)
{
    Array->InsertZeroed(Index, Count, 4);
}
