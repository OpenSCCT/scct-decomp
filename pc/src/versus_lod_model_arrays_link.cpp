// versus_lod_model_arrays_link.cpp -- link context for the skeletal detail level functions
//
// The array members they call, with the inlining retail shows: Add is expanded inside loops, the
// other two are always called. It is not a unit.
#include "versus_lod_model_streams.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned Count);

// FArray::Add (versus-array-add)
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

// FAKEMATCH: the original is FArray::Add (0x44e0), for the calls retail left out of line.
struct FArrayCall : public FArray {
    INT AddCall(INT Count, INT ElementSize);
};
__declspec(noinline) INT FArrayCall::AddCall(INT Count, INT ElementSize)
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

// FArray::AddZeroed (versus-array-add-zeroed)
__declspec(noinline) INT FArray::AddZeroed(INT ElementSize, INT Count)
{
    INT Index = Add(Count, ElementSize);
    appMemzero((BYTE *)Data + Index * ElementSize, Count * ElementSize);
    return Index;
}

// FArray::Remove (versus-array-remove)
__declspec(noinline) void FArray::Remove(INT Index, INT Count, INT ElementSize)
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

// Retail also calls these from objects built without link-time code generation, which holds them
// to the ordinary member convention. Taking their addresses has the same effect here.
INT (FArray::*GLodLinkAdd)(INT, INT) = &FArray::Add;
void (FArray::*GLodLinkRemove)(INT, INT, INT) = &FArray::Remove;
INT (FArrayCall::*GLodLinkAddCall)(INT, INT) = &FArrayCall::AddCall;
