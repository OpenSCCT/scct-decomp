// versus_mem_stack_new_zeroed_bytes.cpp -- zero-filled bytes on the frame memory stack (Versus)
#include "versus_mem_stack.h"
#include "versus_app_memzero.h"

// NewZeroed: Count bytes from Mem, aligned and cleared (name invented, after its 4-byte twin)
__declspec(noinline) BYTE *NewZeroed(FMemStack &Mem, INT Count, INT Align)
{
    BYTE *Result = Mem.PushBytes(Count, Align);
    appMemzero(Result, Count);
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NewZeroedBytes(FMemStack *Mem, INT Count, INT Align)
{
    Escape(NewZeroed(*Mem, Count, Align));
    Escape(NewZeroed(*Mem, Count + 1, Align));
}
