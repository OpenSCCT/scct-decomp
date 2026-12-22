// versus_mem_stack_new_zeroed.cpp -- zero-filled arrays on the frame memory stack (Versus)
#include "versus_mem_stack.h"
#include "versus_app_memzero.h"

// NewZeroed: Count elements of T from Mem, aligned and cleared
template <class T> T *NewZeroed(FMemStack &Mem, INT Count, INT Align)
{
    BYTE *Result = Mem.PushBytes(Count * sizeof(T), Align);
    appMemzero(Result, Count * sizeof(T));
    return (T *)Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_NewZeroed(FMemStack *Mem, INT Count, INT Align)
{
    Escape(NewZeroed<DWORD>(*Mem, Count, Align));
    Escape(NewZeroed<DWORD>(*Mem, Count + 1, Align));
}
