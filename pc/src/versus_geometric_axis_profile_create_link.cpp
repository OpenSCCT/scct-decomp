// versus_geometric_axis_profile_create_link.cpp -- what FAxisProfile's constructor is linked with
//
// Link context only.
#include "versus_geometric_build_node.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src,
    unsigned int Count);

// FAKEMATCH: the original is FArray::Add (0x44e0), for the calls retail left out of line.
struct FArrayCall : public FArray {
    INT AddCall(INT Count, INT ElementSize);
};
__declspec(noinline) INT FArrayCall::AddCall(INT Count, INT ElementSize)
{
    return FArray::Add(Count, ElementSize);
}

// FArray::Remove (versus-array-remove)
void FArray::Remove(INT Index, INT Count, INT ElementSize)
{
    if (Count) {
        memmove((BYTE *)Data + Index * ElementSize, (BYTE *)Data + (Index + Count) * ElementSize,
                (ArrayNum - Index - Count) * ElementSize);
        ArrayNum -= Count;
        if ((3 * ArrayNum < 2 * ArrayMax || (ArrayMax - ArrayNum) * ElementSize >= 16384)
            && (ArrayMax - ArrayNum > 64 || ArrayNum == 0)) {
            ArrayMax = ArrayNum;
            if (!ArrayNum) {
                GMalloc->Free(Data);
                Data = 0;
            } else
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
        }
    }
}

// Keeps FArray::Remove an ordinary __thiscall function, as retail has it.
void (FArray::*GArrayRemove)(INT, INT, INT) = &FArray::Remove;
INT (FArrayCall::*GArrayAddCall)(INT, INT) = &FArrayCall::AddCall;
