// versus_vertex_mesh_array_link.cpp -- FArray::Remove and FArray::Empty as link context
//
// Never a unit of its own. The bodies are those of the units versus-array-remove (0x119c0) and
// versus-vd-4550 (0x4550). With them the linker knows that neither keeps the array's address.
#include "versus_vertex_mesh_render.h"

extern "C" void *__cdecl memmove(void *, const void *, size_t);

void FArray::Empty(INT ElementSize, INT Slack)
{
    ArrayNum = 0;
    if (Slack) {
        if (ArrayMax != Slack) {
            ArrayMax = Slack;
            if (!Data)
                Data = GMalloc->Malloc(ElementSize * Slack, L"FArray::Empty");
            else
                Data = GMalloc->Realloc(Data, ElementSize * Slack, L"FArray");
        }
    } else if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}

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

// Objects built without link-time code generation call these too, which holds them to the
// ordinary member convention. Taking their addresses has the same effect here.
void (FArray::*GRenderRemove)(INT, INT, INT) = &FArray::Remove;
void (FArray::*GRenderEmpty)(INT, INT) = &FArray::Empty;
