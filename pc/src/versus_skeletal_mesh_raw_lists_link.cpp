// versus_skeletal_mesh_raw_lists_link.cpp -- the callee body that the link of
// versus_skeletal_mesh_raw_lists.cpp needs
#include "versus_build.h"
#include "unreal_types.h"

extern "C" __declspec(dllimport) void *__cdecl memmove(void *Dest, const void *Src, unsigned Count);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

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
