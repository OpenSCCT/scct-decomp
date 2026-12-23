// mem_stack.cpp -- zero-filled bytes on the frame memory stack (Versus)

#include "mem_stack_includes.h"
#include "app_memzero.h"
#include "mem_stack.h"

// FMemMark::Pop: frees the chunks added since the mark and restores the stack's top.
void FMemMark::Pop()
{
    if (SavedChunk != Mem->TopChunk)
        Mem->FreeChunks(SavedChunk);
    Mem->Top = Top;
}

// NewZeroed: Count bytes from Mem, aligned and cleared (name invented, after its 4-byte twin)
__declspec(noinline) BYTE *NewZeroed(FMemStack &Mem, INT Count, INT Align)
{
    BYTE *Result = Mem.PushBytes(Count, Align);
    appMemzero(Result, Count);
    return Result;
}

// Scaffolding for the link, not part of the units.
void Driver_Pop(FMemMark *Marks)
{
    Marks[0].Pop();
    Marks[1].Pop();
}

void Escape(void *);
void Driver_NewZeroedBytes(FMemStack *Mem, INT Count, INT Align)
{
    Escape(NewZeroed(*Mem, Count, Align));
    Escape(NewZeroed(*Mem, Count + 1, Align));
}
