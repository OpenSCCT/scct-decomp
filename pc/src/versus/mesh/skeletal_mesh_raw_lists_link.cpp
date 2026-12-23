// skeletal_mesh_raw_lists_link.cpp -- the callee body that the link of
// mesh/skeletal_mesh_raw_lists.cpp needs
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    void Remove(INT Index, INT Count, INT ElementSize);
};

// FArray::Remove, 0x119c0 (recorded as versus-array-remove)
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
            } else {
                Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
            }
        }
    }
}

// Retail reaches both from objects built without link-time code generation, which keeps their
// ordinary convention and storage.
void (FArray::*GRawListsRemove)(INT, INT, INT) = &FArray::Remove;
FMalloc **GRawListsMalloc = &GMalloc;
